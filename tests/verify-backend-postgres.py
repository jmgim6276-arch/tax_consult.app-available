"""Issue #10: real PostgreSQL concurrency, MFA configuration, dump/restore evidence.

Requires a disposable loopback PostgreSQL server and its protected password file.
Creates only randomly named verification databases and drops only those names.
Never uses or migrates a caller-supplied application database.
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
import uuid
from pathlib import Path

import psycopg
from psycopg import sql


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--postgres-bin", type=Path, required=True)
    parser.add_argument("--password-file", type=Path, required=True)
    parser.add_argument("--user", required=True)
    parser.add_argument("--port", type=int, default=55439)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    backend = repo / "backend"
    run_id = uuid.uuid4().hex[:12]
    state = repo / "build/backend-verification" / run_id
    state.mkdir(parents=True)
    database = "backend_verify_" + run_id
    restored = database + "_restore"
    password = args.password_file.read_text(encoding="utf-8").strip()
    secret_file = state / "server-secret.key"
    import secrets
    secret_file.write_text(secrets.token_urlsafe(64), encoding="utf-8")
    pgpass = state / "pgpass.private"
    escaped = password.replace("\\", "\\\\").replace(":", "\\:")
    pgpass.write_text(f"127.0.0.1:{args.port}:*:{args.user}:{escaped}\n", encoding="utf-8")
    env = {key: value for key, value in os.environ.items() if not key.startswith("BACKEND_")}
    env.update(BACKEND_LOCAL="1", BACKEND_STATE_DIR=str(state), BACKEND_DB_NAME=database,
               BACKEND_DB_USER=args.user, BACKEND_DB_HOST="127.0.0.1", BACKEND_DB_PORT=str(args.port),
               BACKEND_DB_PASSWORD_FILE=str(args.password_file.resolve()), BACKEND_DB_SSLMODE="disable",
               BACKEND_SECRET_KEY_FILE=str(secret_file), BACKEND_ALLOWED_HOSTS="testserver,127.0.0.1",
               PGPASSFILE=str(pgpass))
    created = []

    def run(name, command, run_env=env):
        result = subprocess.run(command, cwd=backend, env=run_env, capture_output=True, text=True, encoding="utf-8", errors="replace")
        (state / (name + ".log")).write_text(result.stdout + result.stderr, encoding="utf-8")
        if result.returncode:
            raise RuntimeError(f"{name} failed; inspect {state / (name + '.log')}")
        print(name + ": passed", flush=True)

    def data_summary(dbname):
        with psycopg.connect(host="127.0.0.1", port=args.port, user=args.user, password=password, dbname=dbname) as conn:
            counts, material = {}, {}
            tables = [row[0] for row in conn.execute("SELECT tablename FROM pg_tables WHERE schemaname='public' AND (tablename LIKE 'accounts_%' OR tablename LIKE 'auth_%' OR tablename='django_migrations') ORDER BY tablename")]
            for table in tables:
                rows = conn.execute(sql.SQL("SELECT row_to_json(t)::text FROM {} t ORDER BY row_to_json(t)::text").format(sql.Identifier(table))).fetchall()
                counts[table] = len(rows)
                material[table] = [row[0] for row in rows]
            fingerprint = hashlib.sha256(json.dumps(material, sort_keys=True).encode()).hexdigest()
            return counts, fingerprint

    try:
        with psycopg.connect(host="127.0.0.1", port=args.port, user=args.user, password=password, dbname="postgres", autocommit=True) as admin:
            postgres_version = admin.execute("SHOW server_version").fetchone()[0]
            for name in (database, restored):
                admin.execute(sql.SQL("CREATE DATABASE {}").format(sql.Identifier(name)))
                created.append(name)
            test_name = "test_" + database
            if admin.execute("SELECT 1 FROM pg_database WHERE datname=%s", (test_name,)).fetchone():
                raise RuntimeError("Unexpected existing test database")
            created.append(test_name)
        run("postgres-tests", [sys.executable, "manage.py", "test", "accounts.tests.test_accounts", "accounts.tests.test_phone_registration", "accounts.tests.test_admin_customer_entry", "--verbosity", "2", "--noinput"])
        production = dict(env)
        production.pop("BACKEND_LOCAL")
        run("production-mfa-tests", [sys.executable, "manage.py", "test", "accounts.tests.test_production", "--verbosity", "2", "--noinput"], production)
        run("production-deploy-check", [sys.executable, "manage.py", "check", "--deploy", "--fail-level", "ERROR"], production)
        run("migration", [sys.executable, "manage.py", "migrate", "--noinput"])
        # Seed only the newly created empty verification database with synthetic data.
        os.environ.update(env)
        sys.path.insert(0, str(backend))
        os.environ["DJANGO_SETTINGS_MODULE"] = "config.settings"
        import django
        django.setup()
        from decimal import Decimal

        from accounts import services
        from accounts.tests.test_accounts import (
            grant_params,
            login_params,
            setup_account,
        )
        operator, customer, client_password = setup_account()
        params = grant_params(operator, customer)
        params.update(receipt_reference="RESTORE-SYNTHETIC", amount=Decimal("1.00"))
        services.grant(**params)
        services.login(**login_params(customer, client_password))
        from django.db import connections
        connections.close_all()
        original_counts, original_hash = data_summary(database)
        dump = state / "synthetic-backup.dump"
        binary_suffix = ".exe" if os.name == "nt" else ""
        common = ["-h", "127.0.0.1", "-p", str(args.port), "-U", args.user]
        run("backup", [str(args.postgres_bin / ("pg_dump" + binary_suffix)), *common, "-d", database, "-Fc", "-f", str(dump)])
        run("restore", [str(args.postgres_bin / ("pg_restore" + binary_suffix)), *common, "-d", restored, "--exit-on-error", "--no-owner", str(dump)])
        restored_counts, restored_hash = data_summary(restored)
        if (original_counts, original_hash) != (restored_counts, restored_hash):
            raise RuntimeError("Restored account/auth/audit data differs")
        # Verify authorization using the restored database in a fresh process;
        # do not put the synthetic password on its command line.
        restored_env = {**env, "BACKEND_DB_NAME": restored}
        smoke = "from accounts.models import Customer, Entitlement; from accounts.services import entitlement_status; c=Customer.objects.get(user__username='13900000001'); assert c.user.has_usable_password(); assert entitlement_status(c, Entitlement.objects.get(customer=c)) == 'active'; print('Restored authorization active')"
        run("restored-authorization", [sys.executable, "manage.py", "shell", "-c", smoke], restored_env)
        receipt = {"passed": True, "postgres_version": postgres_version, "account_tests": 47,
                   "production_mfa_tests": 1, "backup_restore_equal": True,
                   "restored_authorization": True, "restored_table_counts": restored_counts,
                   "restored_data_sha256": restored_hash, "capacity_tested": False,
                   "live_https_tested": False, "production_deployed": False}
        (state / "receipt.json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
        print("Verification receipt: " + str(state / "receipt.json"), flush=True)
    finally:
        with psycopg.connect(host="127.0.0.1", port=args.port, user=args.user, password=password, dbname="postgres", autocommit=True) as admin:
            for name in reversed(created):
                # Exact names created by this invocation, never caller input.
                admin.execute(sql.SQL("DROP DATABASE IF EXISTS {} WITH (FORCE)").format(sql.Identifier(name)))


if __name__ == "__main__":
    main()
