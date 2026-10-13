"""Issue #10: Qt/WinHTTP/DPAPI against an isolated real Django HTTP server.

Synthetic credentials are written only to an ACL-protected ignored directory.
Neither local-admin nor the user's backend database is accessed.
"""
import argparse
import io
import json
import os
import secrets
import socket
import struct
import subprocess
import sys
import time
import uuid
from pathlib import Path

from backend_test_support import protect_directory


def fixtures(state, port):
    from datetime import timedelta

    from accounts import services
    from accounts.models import Device, Entitlement
    from accounts.tests.test_accounts import grant_params, login_params
    from django.contrib.auth import get_user_model
    from django.core.management import call_command
    from django.db import connections
    from django.utils import timezone

    call_command("migrate", interactive=False, verbosity=0)
    operator = get_user_model().objects.create_superuser(username="synthetic-operator", password=secrets.token_urlsafe(24))
    data = {"origin": f"http://127.0.0.1:{port}", "evidence": str(state), "denials": []}
    for index, name in enumerate(["active", "full", "expired", "not-started", "not-granted", "disabled", "fifth-device", "replay", "reset"]):
        customer = services.create_customer(actor=operator, operation_id=uuid.uuid4(), username=f"1390000{index:04d}",
                                            name="Synthetic desktop purchaser", contact="")
        password = secrets.token_urlsafe(24)
        params = grant_params(operator, customer)
        if name != "full":
            params["modules"] = ["smart-tax"]
        if name != "not-granted":
            services.grant(**params)
        if name == "active":
            data["active"] = {"username": customer.user.username, "password": password}
            Device.objects.create(customer=customer, installation_id=uuid.uuid4(), secret_digest=services.digest(secrets.token_urlsafe(32)),
                                  label="Synthetic other device", client_version="0.3.0.914", last_seen_at=timezone.now())
            continue
        activation = services.issue_activation(actor=operator, customer_id=customer.pk, operation_id=uuid.uuid4(), reason="Synthetic test")
        if name == "reset":
            data["reset"] = {"username": customer.user.username, "password": password, "activation": activation}
            continue
        services.activate(activation, password)
        if name == "full":
            data["full"] = {"username": customer.user.username, "password": password}
            continue
        if name == "expired":
            Entitlement.objects.filter(customer=customer).update(starts_at=timezone.now()-timedelta(days=2), expires_at=timezone.now()-timedelta(days=1))
        elif name == "not-started":
            Entitlement.objects.filter(customer=customer).update(starts_at=timezone.now()+timedelta(days=1))
        elif name == "disabled":
            customer.enabled = False
            customer.save(update_fields=["enabled"])
        elif name == "fifth-device":
            for _ in range(4):
                services.login(**login_params(customer, password))
        elif name == "replay":
            issued = services.login(**login_params(customer, password))
            services.refresh(issued["refresh_token"])
            data["consumed_refresh"] = issued["refresh_token"]
            continue
        data["denials"].append({"case": name, "username": customer.user.username, "password": password})
    connections.close_all()
    return data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--test-exe", type=Path)
    parser.add_argument("--qt-bin", type=Path)
    parser.add_argument("--runtime", type=Path)
    parser.add_argument("--synthetic-workbook", type=Path)
    parser.add_argument("--no-captures", action="store_true", help="Run functional checks without another visual capture round")
    parser.add_argument("--serve", type=int, help=argparse.SUPPRESS)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    sys.path.insert(0, str(repo / "backend"))
    if args.serve:
        from config.wsgi import application
        from waitress import serve
        observed = {"requests": 0, "unknown_json_fields": False, "financial_marker_sent": False,
                    "paths": [], "logged_values": False}
        allowed = {"/api/v1/auth/activate/": {"activation_token", "password", "phone"},
                   "/api/v1/auth/register/": {"phone", "password"},
                   "/api/v1/auth/login/": {"username", "password", "installation_id", "device_secret", "device_name", "client_version"},
                   "/api/v1/auth/refresh/": {"refresh_token"}, "/api/v1/auth/logout/": set()}

        def boundary(environ, start_response):
            path = environ.get("PATH_INFO", "")
            length = int(environ.get("CONTENT_LENGTH") or 0)
            body = environ["wsgi.input"].read(length) if length else b""
            environ["wsgi.input"] = io.BytesIO(body)
            observed["requests"] += 1
            if path not in observed["paths"]:
                observed["paths"].append(path)
            if body:
                data = json.loads(body)
                observed["unknown_json_fields"] |= bool(set(data) - allowed.get(path, set()))
            observed["financial_marker_sent"] |= b"SYNTHETIC_FINANCE_DO_NOT_SEND" in body
            (Path(os.environ["BACKEND_STATE_DIR"]) / "network-boundary.json").write_text(json.dumps(observed, indent=2), encoding="utf-8")
            return application(environ, start_response)

        serve(boundary, host="127.0.0.1", port=args.serve, threads=4,
              max_request_body_size=16*1024, clear_untrusted_proxy_headers=True)
        return
    if not args.test_exe or not args.qt_bin:
        raise SystemExit("Supply Qt test executable and installed Qt bin")
    state = repo / "build/desktop-account-verification" / uuid.uuid4().hex[:12]
    state.mkdir(parents=True)
    protect_directory(state)
    for key in list(os.environ):
        if key.startswith("BACKEND_"):
            del os.environ[key]
    os.environ.update(BACKEND_LOCAL="1", BACKEND_STATE_DIR=str(state), DJANGO_SETTINGS_MODULE="config.settings")
    with socket.socket() as probe:
        probe.bind(("127.0.0.1", 0))
        port = probe.getsockname()[1]
    import django
    django.setup()
    data = fixtures(state, port)
    data["capture_ui"] = not args.no_captures
    if args.runtime and args.synthetic_workbook:
        import shutil
        source = state / "SYNTHETIC_FINANCE_DO_NOT_SEND.xlsx"
        shutil.copyfile(args.synthetic_workbook, source)
        data["workbook"] = str(source)
        data["runtime"] = str(args.runtime.resolve())
    credentials = state / "synthetic.private.json"
    credentials.write_text(json.dumps(data, ensure_ascii=False), encoding="utf-8")
    env = dict(os.environ)
    env["PATH"] = str(args.qt_bin.resolve()) + os.pathsep + env.get("PATH", "")
    server = None
    receipt = {"production_database_touched": False, "customer_financial_files_used": False,
               "passed": False, "server_port": port}
    try:
        with (state / "server.log").open("w", encoding="utf-8") as log:
            server = subprocess.Popen([sys.executable, str(Path(__file__).resolve()), "--serve", str(port)],
                env=env, stdout=log, stderr=log, creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
            for _ in range(100):
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=.2):
                        break
                except OSError:
                    time.sleep(.1)
            else:
                raise RuntimeError("Isolated backend did not start")
            result = subprocess.run([str(args.test_exe.resolve()), str(credentials)], env=env,
                capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=180,
                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
            # Native test emits only fixed case labels, never values under test.
            (state / "test.log").write_text(result.stdout + result.stderr, encoding="utf-8")
            receipt["passed"] = result.returncode == 0
            receipt["test_exit_code"] = result.returncode
            observed = json.loads((state / "network-boundary.json").read_text(encoding="utf-8"))
            receipt["json_field_allowlist_verified"] = not observed["unknown_json_fields"]
            receipt["no_synthetic_financial_marker_sent"] = not observed["financial_marker_sent"]
            receipt["passed"] &= receipt["json_field_allowlist_verified"] and receipt["no_synthetic_financial_marker_sent"]
            screenshots = list(state.glob("*.png"))
            if screenshots:
                receipt["capture_dimensions_verified"] = all(
                    struct.unpack(">II", picture.read_bytes()[16:24]) == tuple(map(int, picture.stem.rsplit("-", 1)[1].split("x")))
                    for picture in screenshots)
                receipt["passed"] &= receipt["capture_dimensions_verified"]
    finally:
        if server:
            server.terminate()
            server.wait(timeout=20)
        receipt["isolated_server_stopped"] = True
        (state / "receipt.json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    print("Receipt: " + str(state / "receipt.json"))
    raise SystemExit(0 if receipt["passed"] else 1)


if __name__ == "__main__":
    main()
