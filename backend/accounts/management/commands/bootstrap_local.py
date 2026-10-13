import json
import secrets

from django.conf import settings
from django.contrib.auth import get_user_model
from django.core.management.base import BaseCommand, CommandError


class Command(BaseCommand):
    help = "Create one random loopback-only development administrator. Never resets an existing account."

    def handle(self, **options):
        if not settings.LOCAL:
            raise CommandError("This command is restricted to explicit local mode")
        user_model = get_user_model()
        if user_model.objects.filter(username="local-admin").exists():
            self.stdout.write("Existing local administrator retained.")
            return
        path = settings.STATE_DIR / "local-admin.private.json"
        if path.exists():
            raise CommandError("A local credentials file already exists; inspect the state directory")
        password = secrets.token_urlsafe(24)
        with path.open("x", encoding="utf-8") as output:
            json.dump({"url": "http://127.0.0.1:8787/admin/", "username": "local-admin", "password": password}, output, indent=2)
        user_model.objects.create_superuser(username="local-admin", email="", password=password)
        self.stdout.write("Local administrator created. Credentials are in the protected local state directory.")
