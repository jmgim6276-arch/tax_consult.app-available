"""Issue #10: pre-opened phone registration. All numbers here are synthetic fixtures."""
import secrets
import uuid
from concurrent.futures import ThreadPoolExecutor
from datetime import timedelta
from threading import Barrier

from django.contrib.auth import get_user_model
from django.db import close_old_connections, connection, connections
from django.test import TestCase, TransactionTestCase
from django.urls import reverse
from django.utils import timezone
from rest_framework.test import APIClient

from accounts import services
from accounts.models import (
    Activation,
    ClientSession,
    Customer,
    Device,
    Entitlement,
    SecurityEvent,
)
from accounts.tests.test_accounts import grant_params, login_params


def opened_phone():
    operator = get_user_model().objects.create_superuser(username="synthetic-phone-operator", password=secrets.token_urlsafe(24))
    customer = services.create_customer(actor=operator, operation_id=uuid.uuid4(), username="13900000001",
                                        name="Synthetic phone purchaser", contact="")
    services.grant(**grant_params(operator, customer))
    return operator, customer


class PhoneRegistrationTests(TestCase):
    def setUp(self):
        self.operator, self.customer = opened_phone()
        self.password = secrets.token_urlsafe(24)
        self.api = APIClient()

    def register(self, phone=None, password=None, **extra):
        return self.api.post("/api/v1/auth/register/", {"phone": phone or self.customer.user.username,
                             "password": password or self.password, **extra}, format="json")

    def test_preopened_phone_registers_self_password_then_logs_in(self):
        before = services.snapshot(Entitlement.objects.get(customer=self.customer))
        result = self.register()
        self.assertEqual((result.status_code, result.data), (201, {"code": "registered"}))
        self.assertEqual(result["Cache-Control"], "no-store")
        self.customer.refresh_from_db()
        self.assertIsNotNone(self.customer.activated_at)
        self.assertTrue(self.customer.user.check_password(self.password))
        self.assertTrue(self.customer.user.password.startswith("argon2$"))
        self.assertEqual(Device.objects.count(), 0)
        self.assertEqual(ClientSession.objects.count(), 0)
        self.assertEqual(Activation.objects.count(), 0)
        self.assertEqual(before, services.snapshot(Entitlement.objects.get(customer=self.customer)))
        self.assertEqual(self.api.post("/api/v1/auth/login/", login_params(self.customer, self.password), format="json").status_code, 200)

    def test_unknown_phone_cannot_create_customer_or_entitlement(self):
        counts = (Customer.objects.count(), get_user_model().objects.count(), Entitlement.objects.count())
        result = self.register(phone="13900000002")
        self.assertEqual((result.status_code, result.data), (403, {"code": "registration_not_available"}))
        self.assertEqual(counts, (Customer.objects.count(), get_user_model().objects.count(), Entitlement.objects.count()))

    def test_disabled_ungranted_future_expired_or_staff_cannot_register(self):
        now = timezone.now()
        for scenario in ("disabled", "inactive", "staff", "ungranted", "future", "expired"):
            with self.subTest(scenario=scenario):
                Customer.objects.filter(pk=self.customer.pk).update(enabled=scenario != "disabled")
                get_user_model().objects.filter(pk=self.customer.user_id).update(is_active=scenario != "inactive", is_staff=scenario == "staff")
                Entitlement.objects.filter(customer=self.customer).update(
                    starts_at=now + timedelta(days=1) if scenario == "future" else now - timedelta(days=2),
                    expires_at=now - timedelta(days=1) if scenario == "expired" else now + timedelta(days=30),
                    modules=[] if scenario == "ungranted" else ["smart-tax"])
                with self.assertRaisesMessage(services.ServiceError, "registration_not_available"):
                    services.register(phone=self.customer.user.username, password=self.password)
        self.customer.refresh_from_db()
        self.assertIsNone(self.customer.activated_at)
        self.assertFalse(self.customer.user.has_usable_password())

    def test_duplicate_registration_cannot_replace_password_or_revoke_session(self):
        self.assertEqual(self.register().status_code, 201)
        token = services.login(**login_params(self.customer, self.password))["access_token"]
        result = self.register(password=secrets.token_urlsafe(24))
        self.assertEqual((result.status_code, result.data), (409, {"code": "already_registered"}))
        self.customer.user.refresh_from_db()
        self.assertTrue(self.customer.user.check_password(self.password))
        self.api.credentials(HTTP_AUTHORIZATION="Bearer " + token)
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 200)
        self.assertEqual(SecurityEvent.objects.filter(code="account_registered").count(), 1)

    def test_reset_requires_credential_and_matching_phone_not_reregistration(self):
        self.register()
        token = services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset")
        self.assertEqual(self.register().data, {"code": "reset_required"})
        data = {"phone": "13900000002", "activation_token": token, "password": self.password}
        self.assertEqual(self.api.post("/api/v1/auth/activate/", data, format="json").status_code, 401)
        self.assertIsNone(Activation.objects.get().consumed_at)
        data["phone"] = self.customer.user.username
        self.assertEqual(self.api.post("/api/v1/auth/activate/", data, format="json").status_code, 200)
        self.assertEqual(self.register().data, {"code": "already_registered"})
        token = services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic expired reset")
        Activation.objects.filter(pk=services.digest(token)).update(expires_at=timezone.now())
        self.assertEqual(self.register().data, {"code": "reset_required"})

    def test_weak_password_keeps_phone_available_for_corrected_registration(self):
        result = self.register(password="12345")
        self.assertEqual((result.status_code, result.data), (400, {"code": "weak_password"}))
        self.customer.refresh_from_db()
        self.assertIsNone(self.customer.activated_at)
        self.assertEqual(self.register().status_code, 201)

    def test_invalid_phone_and_financial_fields_rejected_without_echo(self):
        for phone in ("not-a-phone", "12900000001", "1390000000", "139000000001", "１３９０００００００１"):
            self.assertEqual(self.register(phone=phone).status_code, 400)
        result = self.register(report="SYNTHETIC_FINANCE_DO_NOT_SEND")
        self.assertEqual(result.status_code, 400)
        self.assertNotIn("SYNTHETIC_FINANCE_DO_NOT_SEND", result.content.decode())
        self.assertNotIn(self.password, result.content.decode())

    def test_phone_registration_rate_limit(self):
        for _ in range(5):
            self.register(phone="13900000002")
        result = self.register(phone="13900000002")
        self.assertEqual(result.status_code, 429)
        self.assertEqual(result["Retry-After"], "300")

    def test_admin_opening_requires_phone_preview_and_grant(self):
        self.client.force_login(self.operator)
        url = reverse("admin:customer_create")
        page = self.client.get(url)
        self.assertEqual([field.name for field in page.context["form"].visible_fields()], ["username"])
        data = {"operation_id": str(uuid.uuid4()), "username": "old-style-name"}
        result = self.client.post(url, data)
        self.assertNotIn("confirmation", result.context)
        data["username"] = "13900000002"
        result = self.client.post(url, data)
        self.assertIn("confirmation", result.context)
        self.assertEqual(self.client.post(url, {"confirmation": result.context["confirmation"]}).status_code, 302)
        self.assertEqual(self.register(phone=data["username"]).status_code, 403)
        customer = Customer.objects.get(user__username=data["username"])
        self.assertFalse(customer.user.has_usable_password())
        self.assertEqual(customer.contact, "")
        self.assertIsNone(customer.activated_at)
        services.grant(**grant_params(self.operator, customer))
        self.assertEqual(self.register(phone=data["username"]).status_code, 201)

    def test_create_service_rejects_non_phone_even_without_form(self):
        with self.assertRaisesMessage(services.ServiceError, "invalid_phone"):
            services.create_customer(actor=self.operator, operation_id=uuid.uuid4(), username="not-a-phone", name="Synthetic", contact="")


class PhoneRegistrationConcurrencyTests(TransactionTestCase):
    def test_two_registrations_cannot_overwrite_first_password(self):
        if connection.vendor != "postgresql":
            self.skipTest("Requires real PostgreSQL row locking")
        _, customer = opened_phone()
        passwords = [secrets.token_urlsafe(24), secrets.token_urlsafe(24)]
        barrier = Barrier(2)

        def register(index):
            close_old_connections()
            try:
                barrier.wait(timeout=20)
                services.register(phone=customer.user.username, password=passwords[index])
                return index, "registered"
            except services.ServiceError as error:
                return index, error.code
            finally:
                connections.close_all()

        with ThreadPoolExecutor(max_workers=2) as pool:
            results = list(pool.map(register, range(2)))
        self.assertEqual(sorted(code for _, code in results), ["already_registered", "registered"])
        winner = next(index for index, code in results if code == "registered")
        customer.user.refresh_from_db()
        self.assertTrue(customer.user.check_password(passwords[winner]))
        self.assertFalse(customer.user.check_password(passwords[1 - winner]))
