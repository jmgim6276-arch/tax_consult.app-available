"""Read-only preflight. A pass does not certify TLS, failover or capacity."""
import json

from django.conf import settings
from django.core.management.base import BaseCommand, CommandError
from django.db import connection
from django.db.migrations.executor import MigrationExecutor


class Command(BaseCommand):
    help = "Read-only production settings/database/migration preflight; never writes secrets or data"

    def handle(self, *args, **options):
        checks = {"production_mode": not settings.LOCAL, "debug_disabled": not settings.DEBUG,
                  "admin_mfa_required": settings.ADMIN_MFA_REQUIRED,
                  "https_redirect_required": settings.SECURE_SSL_REDIRECT,
                  "postgresql": connection.vendor == "postgresql"}
        if connection.vendor == "postgresql":
            with connection.cursor() as cursor:
                cursor.execute("SELECT current_setting('server_version_num')::integer, rolsuper FROM pg_roles WHERE rolname=current_user")
                version, superuser = cursor.fetchone()
                checks["database_version_supported"] = version >= 140000
                checks["application_role_not_superuser"] = not superuser
            executor = MigrationExecutor(connection)
            checks["migrations_current"] = not executor.migration_plan(executor.loader.graph.leaf_nodes())
        else:
            checks["application_role_not_superuser"] = False
            checks["migrations_current"] = False
        self.stdout.write(json.dumps({"checks": checks, "passed": all(checks.values()),
                                      "live_https_verified": False, "capacity_verified": False}, indent=2))
        if not all(checks.values()):
            raise CommandError("Production preflight incomplete; see boolean checks above")
