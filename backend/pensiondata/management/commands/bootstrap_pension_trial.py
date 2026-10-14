"""Create synthetic local trial state, never publish data or reset credentials."""
import json
from pathlib import Path
import secrets

from django.conf import settings
from django.contrib.auth import get_user_model
from django.core.management import call_command
from django.core.management.base import BaseCommand, CommandError

from pensiondata.models import PensionBase, Publication


class Command(BaseCommand):
    help = "Prepare only the isolated Issue72 trial; preserve accounts, drafts and publications."

    def handle(self, **options):
        state = settings.STATE_DIR.resolve()
        if (not settings.LOCAL or state.name != "pension-trial-72"
                or not (state / "pension-trial.marker").is_file()
                or settings.DATABASES["default"]["ENGINE"] != "django.db.backends.sqlite3"
                or Path(settings.DATABASES["default"]["NAME"]).resolve().parent != state):
            raise CommandError("This command requires the isolated local trial directory and SQLite database")
        users = get_user_model()
        name = "pension-trial-admin"
        credentials = state / "pension-admin.private.json"
        if not users.objects.filter(username=name).exists():
            if credentials.exists() or users.objects.exists():
                raise CommandError("Existing credentials or unrelated users found; trial state preserved")
            password = secrets.token_urlsafe(24)
            with credentials.open("x", encoding="utf-8") as output:
                json.dump({"url": "http://127.0.0.1:18772/admin/", "username": name, "password": password}, output)
            users.objects.create_superuser(username=name, email="", password=password)
        if not PensionBase.objects.exists() and not Publication.objects.exists():
            seed = Path(__file__).resolve().parents[2] / "seed" / "legacy-2025.json"
            call_command("import_pension_bases", str(seed), apply=True, stdout=self.stdout)
        self.stdout.write("Trial prepared. Existing state retained. No data version was published.")
