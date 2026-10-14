import json
from pathlib import Path
from decimal import Decimal

from django.contrib.auth.models import Permission, User
from django.core.exceptions import PermissionDenied, ValidationError
from django.core.management import call_command, CommandError
from django.test import TestCase
from django.urls import reverse

from pensiondata.models import PensionBase, Publication
from pensiondata.services import canonical, digest, draft_entries, publish


class PensionDataTests(TestCase):
    @classmethod
    def setUpTestData(cls):
        cls.admin = User.objects.create_superuser("pension-admin", password="synthetic-test-only-password")
        cls.staff = User.objects.create_user("pension-reader", password="synthetic-test-only-password", is_staff=True)
        cls.entry = PensionBase.objects.create(region="liaoning-shenyang", base_year=2025, amount="2025.00", source="匿名历史样例")

    def publish(self):
        return publish(self.admin, "匿名样例发布", digest(canonical(draft_entries())))

    def test_no_publication_and_read_only(self):
        response = self.client.get("/api/v1/pension/latest/")
        self.assertEqual(response.status_code, 404)
        self.assertEqual(response.json()["code"], "pension_data_not_published")
        self.assertEqual(self.client.post("/api/v1/pension/latest/", {}).status_code, 405)

    def test_frozen_publication_and_next_version(self):
        first = self.publish()
        self.entry.amount = Decimal("2468.50")
        self.entry.save()
        response = self.client.get("/api/v1/pension/latest/")
        self.assertEqual(response.status_code, 200)
        envelope = response.json()
        self.assertEqual(digest(envelope["payload"]), envelope["sha256"])
        document = json.loads(envelope["payload"])
        self.assertEqual(document["entries"][0]["amount"], "2025.00")
        self.assertEqual(document["entries"][0]["baseYear"], 2025)
        self.assertEqual(document["unit"], "CNY/month")
        second = self.publish()
        self.assertGreater(second.pk, first.pk)
        first.refresh_from_db()
        self.assertEqual(first.payload, envelope["payload"])
        self.assertEqual(json.loads(second.payload)["entries"][0]["amount"], "2468.50")
        with self.assertRaises(ValidationError):
            first.save()
        with self.assertRaises(ValidationError):
            first.delete()

    def test_invalid_draft_and_preview_change(self):
        fingerprint = digest(canonical(draft_entries()))
        self.entry.amount = Decimal("3000.00")
        self.entry.save()
        with self.assertRaisesMessage(ValidationError, "草稿已变化"):
            publish(self.admin, "旧预览", fingerprint)
        self.assertFalse(Publication.objects.exists())
        for amount in (Decimal("0"), Decimal("-1"), Decimal("1.001")):
            self.entry.amount = amount
            with self.assertRaises(ValidationError):
                self.entry.full_clean()
        self.entry.amount = Decimal("3000")
        self.entry.source = "  "
        with self.assertRaises(ValidationError):
            self.entry.full_clean()
        duplicate = PensionBase(region="liaoning-shenyang", base_year=2025, amount="2025", source="样例")
        with self.assertRaises(ValidationError):
            duplicate.full_clean()

    def test_permissions_and_publish_confirmation(self):
        url = reverse("admin:pensiondata_publish")
        self.assertEqual(self.client.get(url).status_code, 302)
        self.client.force_login(self.staff)
        self.assertEqual(self.client.get(url).status_code, 403)
        with self.assertRaises(PermissionDenied):
            publish(self.staff, "无授权", digest(canonical(draft_entries())))
        self.client.force_login(self.admin)
        listing = self.client.get(reverse("admin:pensiondata_pensionbase_changelist"), {"q": "沈阳"})
        self.assertEqual(listing.status_code, 200)
        self.assertEqual(listing.context["cl"].result_count, 1)
        self.assertEqual(self.client.get(url).status_code, 200)
        self.assertFalse(Publication.objects.exists())
        response = self.client.post(url, {"reason": "核对后发布", "fingerprint": digest(canonical(draft_entries()))})
        self.assertEqual(response.status_code, 302)
        self.assertEqual(Publication.objects.count(), 1)
        publication = Publication.objects.get()
        self.assertEqual(self.client.post(reverse("admin:pensiondata_publication_change", args=[publication.pk]), {"reason": "覆盖"}).status_code, 403)

    def test_publish_permission_can_be_assigned_without_customer_operations(self):
        self.staff.user_permissions.add(Permission.objects.get(codename="publish_pensiondata"))
        self.staff = User.objects.get(pk=self.staff.pk)
        self.assertFalse(self.staff.has_perm("accounts.operate_customers"))
        publication = publish(self.staff, "参数维护员", digest(canonical(draft_entries())))
        self.assertEqual(publication.published_by, self.staff)

    def test_empty_release_and_csrf(self):
        PensionBase.objects.all().delete()
        with self.assertRaises(ValidationError):
            self.publish()
        from django.test import Client
        client = Client(enforce_csrf_checks=True)
        client.force_login(self.admin)
        self.assertEqual(client.post(reverse("admin:pensiondata_publish"), {"reason": "缺CSRF"}).status_code, 403)

    def test_user_confirmed_seed_preview_import_and_no_overwrite(self):
        PensionBase.objects.all().delete()
        seed = Path(__file__).resolve().parents[1] / "seed/legacy-2025.json"
        from io import StringIO
        call_command("import_pension_bases", str(seed), stdout=StringIO())
        self.assertEqual(PensionBase.objects.count(), 0)
        call_command("import_pension_bases", str(seed), apply=True, stdout=StringIO())
        self.assertEqual(PensionBase.objects.count(), 37)
        self.assertEqual(set(PensionBase.objects.values_list("base_year", flat=True)), {2025})
        self.assertEqual(set(PensionBase.objects.values_list("amount", flat=True)), {Decimal("2025.00")})
        with self.assertRaises(CommandError):
            call_command("import_pension_bases", str(seed), apply=True, stdout=StringIO())
        self.assertEqual(PensionBase.objects.count(), 37)
        publication = self.publish()
        self.assertEqual(publication.entry_count, 37)
        self.assertEqual(len(json.loads(publication.payload)["entries"]), 37)
