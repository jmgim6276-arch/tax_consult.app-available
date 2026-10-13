"""Issue #10: bounded, open-loop HTTP benchmark on a NEW loopback PostgreSQL DB.

No production URL/database accepted. Real Argon2 verification and production
middleware are used. Forwarded IP/TLS are simulated by an owned loopback proxy.
Receipts contain counts/timings, never credentials, headers, bodies or raw IPs.
The synthetic database is retained for review, not silently dropped.
"""
import argparse
import collections
import concurrent.futures
import http.client
import json
import os
import secrets
import socket
import subprocess
import sys
import threading
import time
import uuid
from pathlib import Path

from backend_test_support import protect_directory


def arguments():
    parser = argparse.ArgumentParser()
    parser.add_argument("--password-file", type=Path)
    parser.add_argument("--user", default="backend_test")
    parser.add_argument("--postgres-port", type=int, default=55439)
    parser.add_argument("--seconds", type=int, default=60, help="Short precheck only: 1-60 seconds per scenario")
    parser.add_argument("--accounts", type=int, default=30000, help="Validated dataset size: 30000")
    parser.add_argument("--workers", type=int, default=32)
    parser.add_argument("--serve", type=int, help=argparse.SUPPRESS)
    return parser.parse_args()


def configure(args, state, database):
    for key in list(os.environ):
        if key.startswith("BACKEND_"):
            del os.environ[key]
    secret = state / "django-secret.key"
    secret.write_text(secrets.token_urlsafe(64), encoding="utf-8")
    os.environ.update(BACKEND_STATE_DIR=str(state), BACKEND_DB_NAME=database,
                      BACKEND_DB_USER=args.user, BACKEND_DB_HOST="127.0.0.1",
                      BACKEND_DB_PORT=str(args.postgres_port), BACKEND_DB_SSLMODE="disable",
                      BACKEND_DB_PASSWORD_FILE=str(args.password_file.resolve()),
                      BACKEND_SECRET_KEY_FILE=str(secret), BACKEND_ALLOWED_HOSTS="127.0.0.1",
                      BACKEND_TRUST_PROXY="1", DJANGO_SETTINGS_MODULE="config.settings")


def seed(count):
    from datetime import timedelta

    from accounts.models import (
        MODULES,
        ClientSession,
        Customer,
        Device,
        Entitlement,
        RefreshToken,
    )
    from accounts.services import digest
    from django.contrib.auth import get_user_model
    from django.contrib.auth.hashers import make_password
    from django.db import connection, transaction
    from django.utils import timezone

    now = timezone.now()
    password = secrets.token_urlsafe(24)
    # Bulk fixture uses ONE salted Argon2 hash, with unmodified production
    # parameters. Each measured login still verifies the real expensive hash.
    encoded = make_password(password)
    clients = []
    with transaction.atomic():
        for offset in range(0, count, 500):
            users = get_user_model().objects.bulk_create([
                get_user_model()(username=f"capacity-{i:05d}", password=encoded, is_active=True)
                for i in range(offset, min(count, offset + 500))])
            customers = Customer.objects.bulk_create([
                Customer(user=user, name="Synthetic capacity purchaser", activated_at=now) for user in users])
            Entitlement.objects.bulk_create([Entitlement(customer=customer, starts_at=now-timedelta(days=1),
                expires_at=now+timedelta(days=30), modules=[key for key, _ in MODULES], revision=1) for customer in customers])
            devices, sessions, refreshes = [], [], []
            for user, customer in zip(users, customers, strict=True):
                for number in range(4):
                    secret = secrets.token_urlsafe(32)
                    device = Device(customer=customer, installation_id=uuid.uuid4(), secret_digest=digest(secret),
                                    label="Synthetic device", client_version="0.3.0.914", last_seen_at=now-timedelta(minutes=3))
                    access, refresh = secrets.token_urlsafe(32), secrets.token_urlsafe(32)
                    session = ClientSession(device=device, access_digest=digest(access),
                        access_expires_at=now+timedelta(minutes=15), expires_at=now+timedelta(days=30))
                    devices.append(device)
                    sessions.append(session)
                    refreshes.append(RefreshToken(digest=digest(refresh), session=session, consumed_at=None))
                    clients.append({"username": user.username, "password": password,
                        "installation_id": str(device.installation_id), "device_secret": secret,
                        "device_name": "Synthetic device", "client_version": "0.3.0.914",
                        "access": access, "refresh": refresh, "index": len(clients)})
            Device.objects.bulk_create(devices)
            ClientSession.objects.bulk_create(sessions)
            RefreshToken.objects.bulk_create(refreshes)
    with connection.cursor() as cursor:
        cursor.execute("ANALYZE")
        cursor.execute("SELECT pg_database_size(current_database())")
        database_bytes = cursor.fetchone()[0]
    return clients, {"accounts": count, "devices": len(clients), "sessions": len(clients),
                     "database_bytes": database_bytes, "hasher": encoded.split("$", 4)[:4],
                     "fixture_hash_shared": True, "measured_logins_use_real_hash": True}


def percentile(values, percentage):
    return round(sorted(values)[min(len(values)-1, int((len(values)-1)*percentage))], 2) if values else None


def benchmark(port, clients, rate, seconds, workers, kind):
    local = threading.local()
    pending = set()
    results, status_counts, latencies = [], collections.Counter(), []
    accepted, dropped = 0, 0
    start = time.perf_counter()

    def request(index, scheduled):
        client = clients[index % len(clients)]
        # Unique per simulated installed device; doesn't disable server limits.
        address = f"10.{1 + client['index']//65536}.{(client['index']//256)%256}.{client['index']%256}"
        headers = {"Content-Type": "application/json", "X-Forwarded-For": address, "X-Forwarded-Proto": "https"}
        action = "login" if kind == "login" else ("refresh" if index % 25 < 3 else "me")
        if action == "me":
            method, path, body = "GET", "/api/v1/me/", None
            headers["Authorization"] = "Bearer " + client["access"]
        elif action == "refresh":
            method, path, body = "POST", "/api/v1/auth/refresh/", json.dumps({"refresh_token": client["refresh"]})
        else:
            method, path = "POST", "/api/v1/auth/login/"
            body = json.dumps({k: client[k] for k in ("username", "password", "installation_id", "device_secret", "device_name", "client_version")})
        if not hasattr(local, "connection"):
            local.connection = http.client.HTTPConnection("127.0.0.1", port, timeout=5)
        try:
            local.connection.request(method, path, body=body, headers=headers)
            response = local.connection.getresponse()
            raw = response.read(65537)
            data = json.loads(raw) if len(raw) <= 65536 else {}
            code = str(response.status)
            if response.status == 200 and action != "me":
                if "access_token" not in data or "refresh_token" not in data:
                    code = "invalid_body"
                else:
                    client["access"], client["refresh"] = data["access_token"], data["refresh_token"]
            elif response.status == 200 and data.get("can_start_work") is not True:
                code = "invalid_body"
        except Exception:
            code = "transport_error"
            local.connection.close()
            del local.connection
        return code, (time.perf_counter()-scheduled)*1000

    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as executor:
        for index in range(rate * seconds):
            due = start + index / rate
            remaining = due - time.perf_counter()
            if remaining > 0:
                time.sleep(remaining)
            done = {future for future in pending if future.done()}
            for future in done:
                results.append(future.result())
            pending -= done
            # Count overload explicitly instead of building an unbounded queue
            # or allowing a closed-loop client to hide unmet offered load.
            if len(pending) >= workers * 2:
                dropped += 1
            else:
                pending.add(executor.submit(request, index, due))
                accepted += 1
        for future in concurrent.futures.as_completed(pending):
            results.append(future.result())
    duration = time.perf_counter()-start
    for code, elapsed in results:
        status_counts[code] += 1
        latencies.append(elapsed)
    success = status_counts["200"]
    expected_denials = sum(status_counts[str(code)] for code in (400, 401, 403, 409, 429))
    p95 = percentile(latencies, .95)
    return {"kind": kind, "offered_rps": rate, "scheduled_requests": rate*seconds,
            "dispatched": accepted, "generator_dropped": dropped, "responses": dict(status_counts),
            "successful_rps": round(success/duration, 2), "elapsed_seconds": round(duration, 2),
            "offered_seconds": seconds, "p50_ms": percentile(latencies, .5), "p95_ms": p95,
            "p99_ms": percentile(latencies, .99), "expected_denials": expected_denials,
            "latency_includes_generator_queue": True,
            "load_target_met": success >= rate*seconds*.999 and p95 is not None and p95 < (2000 if kind == "login" else 500)}


def main():
    args = arguments()
    repo = Path(__file__).resolve().parent.parent
    sys.path.insert(0, str(repo / "backend"))
    if args.serve:
        from config.wsgi import application
        from waitress import serve
        serve(application, host="127.0.0.1", port=args.serve, threads=8,
              max_request_body_size=16*1024, trusted_proxy="127.0.0.1", trusted_proxy_count=1,
              trusted_proxy_headers={"x-forwarded-for", "x-forwarded-proto"}, clear_untrusted_proxy_headers=True)
        return
    if not args.password_file or args.accounts != 30000 or not 1 <= args.seconds <= 60 or not 1 <= args.workers <= 64:
        raise SystemExit("Supply protected loopback PostgreSQL credentials; this precheck supports 30000 accounts and 1-60 seconds only")
    import psycopg
    from psycopg import sql
    run_id = uuid.uuid4().hex[:12]
    state = repo / "build/backend-capacity" / run_id
    state.mkdir(parents=True)
    protect_directory(state)
    database = "backend_capacity_" + run_id
    configure(args, state, database)
    secret = args.password_file.read_text(encoding="utf-8").strip()
    with psycopg.connect(host="127.0.0.1", port=args.postgres_port, user=args.user,
                        password=secret, dbname="postgres", autocommit=True) as conn:
        version = conn.execute("SHOW server_version").fetchone()[0]
        conn.execute(sql.SQL("CREATE DATABASE {}").format(sql.Identifier(database)))
    receipt = {"database": database, "postgres_version": version, "production_deployed": False,
               "live_https_tested": False, "production_capacity_accepted": False,
               "database_retained_for_review": True, "scenarios": []}
    output = state / "receipt.json"
    output.write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    import django
    django.setup()
    from django.core.management import call_command
    from django.db import connections
    with (state / "migration.log").open("w", encoding="utf-8") as log:
        call_command("migrate", interactive=False, stdout=log)
    print("Seeding synthetic dataset", flush=True)
    clients, dataset = seed(args.accounts)
    receipt["dataset"] = dataset
    connections.close_all()
    with socket.socket() as probe:
        probe.bind(("127.0.0.1", 0))
        port = probe.getsockname()[1]
    server = None
    try:
        with (state / "server.log").open("w", encoding="utf-8") as log:
            server = subprocess.Popen([sys.executable, str(Path(__file__).resolve()), "--serve", str(port)],
                env=os.environ.copy(), stdout=log, stderr=log,
                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
            for _ in range(100):
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=.2):
                        break
                except OSError:
                    time.sleep(.1)
            else:
                raise RuntimeError("Owned benchmark server did not start")
            receipt["server_threads"] = 8
            receipt["generator_workers"] = args.workers
            receipt["host_cpu_count"] = os.cpu_count()
            receipt["tls_proxy_simulated"] = True
            for rate, kind in [(50, "regular"), (1140, "regular"), (2500, "regular"), (400, "login")]:
                # Reuse synthetic clients across sequential short phases.
                # A long soak requires per-device refresh scheduling and
                # in-flight exclusion before extending this time limit.
                result = benchmark(port, clients, rate, args.seconds, args.workers, kind)
                receipt["scenarios"].append(result)
                output.write_text(json.dumps(receipt, indent=2), encoding="utf-8")
                print(json.dumps(result), flush=True)
            receipt["completed"] = True
            receipt["all_local_load_targets_met"] = all(item["load_target_met"] for item in receipt["scenarios"])
    finally:
        if server:
            server.terminate()
            server.wait(timeout=20)
        receipt["test_server_stopped"] = True
        output.write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    print("Receipt: " + str(output), flush=True)


if __name__ == "__main__":
    main()
