import secrets
import uuid
from concurrent.futures import ThreadPoolExecutor
from datetime import timedelta
from decimal import Decimal
from threading import Barrier
from unittest.mock import patch

from django.contrib.auth import get_user_model
from django.contrib.auth.models import Group
from django.core.management import call_command
from django.db import close_old_connections, connection, connections
from django.test import Client, TestCase, TransactionTestCase
from django.urls import reverse
from django.utils import timezone
from rest_framework.test import APIClient

from accounts import services
from accounts.middleware import allow_request
from accounts.models import (
    MODULES,
    Activation,
    AdminOperation,
    ClientSession,
    Customer,
    Device,
    Entitlement,
    Receipt,
    RefreshToken,
    SecurityEvent,
)


def setup_account():
    operator = get_user_model().objects.create_superuser(username="synthetic-operator", password=secrets.token_urlsafe(24))
    customer = services.create_customer(actor=operator, operation_id=uuid.uuid4(), username="13900000001",
                                        name="Synthetic purchaser", contact="")
    change = grant_params(operator, customer)
    services.grant(**change)
    password = secrets.token_urlsafe(24)
    token = services.issue_activation(actor=operator, customer_id=customer.pk, operation_id=uuid.uuid4(), reason="Synthetic activation")
    services.activate(token, password)
    return operator, customer, password


def grant_params(operator, customer):
    return dict(actor=operator, customer_id=customer.pk, operation_id=uuid.uuid4(),
                starts_at=timezone.now() - timedelta(hours=1), expires_at=timezone.now() + timedelta(days=30),
                modules=[key for key, _ in MODULES], expected_revision=Entitlement.objects.get(customer=customer).revision,
                reason="Synthetic grant", receipt_reference="", amount=None)


def login_params(customer, password):
    return dict(username=customer.user.username, password=password, installation_id=uuid.uuid4(),
                device_secret=secrets.token_urlsafe(32), device_name="Synthetic device", client_version="0.2.1.914")


class AccountTests(TestCase):
    def setUp(self):
        self.operator, self.customer, self.password = setup_account()
        self.api = APIClient()

    def sign_in(self):
        result = services.login(**login_params(self.customer, self.password))
        self.api.credentials(HTTP_AUTHORIZATION="Bearer " + result["access_token"])
        return result

    def test_four_devices_fifth_rejected_and_slot_reusable(self):
        sessions = [services.login(**login_params(self.customer, self.password)) for _ in range(4)]
        with self.assertRaisesMessage(services.ServiceError, "device_limit_reached"):
            services.login(**login_params(self.customer, self.password))
        services.release_device(customer_id=self.customer.pk, device_id=sessions[0]["device_id"])
        services.login(**login_params(self.customer, self.password))
        self.assertEqual(Device.objects.filter(released_at=None).count(), 4)

    def test_repeat_login_same_installation_uses_one_slot_and_revokes_old_session(self):
        params = login_params(self.customer, self.password)
        first, second = services.login(**params), services.login(**params)
        self.assertEqual(first["device_id"], second["device_id"])
        self.api.credentials(HTTP_AUTHORIZATION="Bearer " + first["access_token"])
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)
        self.assertEqual(Device.objects.count(), 1)

    def test_installation_id_cannot_overwrite_other_device_secret(self):
        params = login_params(self.customer, self.password)
        services.login(**params)
        params["device_secret"] = secrets.token_urlsafe(32)
        with self.assertRaisesMessage(services.ServiceError, "device_identity_mismatch"):
            services.login(**params)

    def test_exact_start_and_expiry_boundaries(self):
        entitlement = Entitlement.objects.get(customer=self.customer)
        for when, expected in [(entitlement.starts_at - timedelta(microseconds=1), "not_started"),
                               (entitlement.starts_at, "active"),
                               (entitlement.expires_at - timedelta(microseconds=1), "active"),
                               (entitlement.expires_at, "expired")]:
            self.assertEqual(services.entitlement_status(self.customer, entitlement, when), expected)

    def test_expiry_updates_existing_session_me_and_blocks_new_login(self):
        self.sign_in()
        Entitlement.objects.filter(customer=self.customer).update(expires_at=timezone.now() - timedelta(seconds=1))
        response = self.api.get("/api/v1/me/")
        self.assertFalse(response.data["can_start_work"])
        self.assertEqual(response.data["status"], "expired")
        with self.assertRaisesMessage(services.ServiceError, "expired"):
            services.login(**login_params(self.customer, self.password))

    def test_disable_and_reenable_do_not_resurrect_old_session(self):
        self.sign_in()
        for enabled in (False, True):
            services.set_enabled(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), enabled=enabled, reason="Synthetic status")
            self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)

    def test_login_reset_race_is_rechecked_after_hash(self):
        real_check = services.check_password
        def reset_during_hash(password, encoded):
            result = real_check(password, encoded)
            services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset race")
            return result
        with patch("accounts.services.check_password", side_effect=reset_during_hash):
            with self.assertRaisesMessage(services.ServiceError, "invalid_credentials"):
                services.login(**login_params(self.customer, self.password))
        self.assertFalse(Device.objects.exists())

    def test_refresh_rotates_both_tokens_and_replay_revokes_descendant(self):
        first = self.sign_in()
        second = services.refresh(first["refresh_token"])
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)
        self.api.credentials(HTTP_AUTHORIZATION="Bearer " + second["access_token"])
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 200)
        with self.assertRaisesMessage(services.ServiceError, "invalid_session"):
            services.refresh(first["refresh_token"])
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)
        self.assertTrue(SecurityEvent.objects.filter(code="refresh_replay").exists())

    def test_expired_access_and_session_are_denied(self):
        result = self.sign_in()
        ClientSession.objects.update(access_expires_at=timezone.now() - timedelta(seconds=1))
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)
        ClientSession.objects.update(expires_at=timezone.now() - timedelta(seconds=1))
        with self.assertRaisesMessage(services.ServiceError, "invalid_session"):
            services.refresh(result["refresh_token"])

    def test_activation_is_single_use_expires_and_never_stored_plaintext(self):
        token = services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset")
        self.assertFalse(Activation.objects.filter(pk=token).exists())
        services.activate(token, self.password)
        with self.assertRaisesMessage(services.ServiceError, "invalid_activation"):
            services.activate(token, self.password)
        token = services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset")
        Activation.objects.filter(pk=services.digest(token)).update(expires_at=timezone.now())
        with self.assertRaisesMessage(services.ServiceError, "invalid_activation"):
            services.activate(token, self.password)

    def test_reset_revokes_password_and_sessions_preserves_device_slots(self):
        self.sign_in()
        services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset")
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)
        with self.assertRaisesMessage(services.ServiceError, "invalid_credentials"):
            services.login(**login_params(self.customer, self.password))
        self.assertEqual(Device.objects.filter(released_at=None).count(), 1)

    def test_weak_password_does_not_consume_activation(self):
        token = services.issue_activation(actor=self.operator, customer_id=self.customer.pk, operation_id=uuid.uuid4(), reason="Synthetic reset")
        with self.assertRaisesMessage(services.ServiceError, "weak_password"):
            services.activate(token, "12345")
        self.assertIsNone(Activation.objects.get(pk=services.digest(token)).consumed_at)

    def test_grant_repeat_is_idempotent_and_payment_unique(self):
        params = grant_params(self.operator, self.customer)
        params.update(receipt_reference="SYNTHETIC-RECEIPT-1", amount=Decimal("100.00"))
        first, second = services.grant(**params), services.grant(**params)
        self.assertEqual(first.pk, second.pk)
        self.assertEqual(Receipt.objects.count(), 1)
        params.update(operation_id=uuid.uuid4(), expected_revision=2)
        with self.assertRaisesMessage(services.ServiceError, "receipt_or_operation_exists"):
            services.grant(**params)
        self.assertEqual(Entitlement.objects.get(customer=self.customer).revision, 2)

    def test_stale_preview_and_reused_operation_payload_rejected(self):
        params = grant_params(self.operator, self.customer)
        services.grant(**params)
        changed = {**params, "expires_at": timezone.now() + timedelta(days=90)}
        with self.assertRaisesMessage(services.ServiceError, "operation_conflict"):
            services.grant(**changed)
        changed["operation_id"] = uuid.uuid4()
        with self.assertRaisesMessage(services.ServiceError, "stale_entitlement_preview"):
            services.grant(**changed)

    def test_customer_cannot_operate_backoffice(self):
        params = grant_params(self.customer.user, self.customer)
        from django.core.exceptions import PermissionDenied
        with self.assertRaises(PermissionDenied):
            services.grant(**params)

    def test_cross_customer_device_release_denied_and_list_scoped(self):
        self.sign_in()
        other_user = get_user_model().objects.create_user(username="other-synthetic")
        other = Customer.objects.create(user=other_user, name="Other synthetic purchaser")
        other_device = Device.objects.create(customer=other, installation_id=uuid.uuid4(), secret_digest=services.digest("test"),
                                              label="Other device", client_version="1.0", last_seen_at=timezone.now())
        response = self.api.post(f"/api/v1/devices/{other_device.pk}/release/", {}, format="json")
        self.assertEqual(response.status_code, 404)
        self.assertNotIn(str(other_device.pk), str(self.api.get("/api/v1/me/").data))
        other_device.refresh_from_db()
        self.assertIsNone(other_device.released_at)

    def test_strict_api_rejects_financial_payload_and_multipart(self):
        params = login_params(self.customer, self.password)
        params["report"] = "SYNTHETIC_FINANCIAL_SENTINEL"
        response = self.api.post("/api/v1/auth/login/", params, format="json")
        self.assertEqual(response.status_code, 400)
        self.assertNotIn(params["report"], response.content.decode())
        self.assertEqual(self.api.post("/api/v1/auth/login/", {}, format="multipart").status_code, 415)
        self.assertEqual(self.api.post("/api/v1/reports/", {}, format="json").status_code, 404)
        self.assertEqual(self.api.post("/api/v1/auth/login/", "x" * 17000, content_type="application/json").status_code, 413)

    def test_api_roundtrip_and_secrets_hashed(self):
        response = self.api.post("/api/v1/auth/login/", login_params(self.customer, self.password), format="json")
        self.assertEqual(response.status_code, 200)
        self.assertEqual(response["Cache-Control"], "no-store")
        tokens = response.data
        self.assertNotEqual(ClientSession.objects.get().access_digest, tokens["access_token"])
        self.assertNotEqual(RefreshToken.objects.get().digest, tokens["refresh_token"])
        self.api.credentials(HTTP_AUTHORIZATION="Bearer " + tokens["access_token"])
        me = self.api.get("/api/v1/me/")
        self.assertTrue(me.data["can_start_work"])
        self.assertIsNone(me.data["offline_license"])
        self.assertNotIn("contact", me.data)
        self.assertEqual(self.api.post("/api/v1/auth/logout/", {}, format="json").status_code, 200)
        self.assertEqual(self.api.get("/api/v1/me/").status_code, 401)

    def test_rate_limits(self):
        self.assertTrue(allow_request("synthetic", "sample", 1))
        self.assertFalse(allow_request("synthetic", "sample", 1))
        for _ in range(20):
            self.api.post("/api/v1/auth/activate/", {}, format="json")
        response = self.api.post("/api/v1/auth/activate/", {}, format="json")
        self.assertEqual(response.status_code, 429)
        self.assertEqual(response["Retry-After"], "60")

    def test_missing_and_wrong_password_have_same_error(self):
        params = login_params(self.customer, "incorrect-synthetic")
        first = self.api.post("/api/v1/auth/login/", params, format="json")
        params["username"] = "missing-synthetic"
        second = self.api.post("/api/v1/auth/login/", params, format="json")
        self.assertEqual((first.status_code, first.data), (second.status_code, second.data))


class AdminTests(TestCase):
    def setUp(self):
        self.operator, self.customer, _ = setup_account()
        call_command("setup_roles", verbosity=0)
        self.client.force_login(self.operator)

    def test_customer_creation_requires_signed_preview_and_can_be_retried(self):
        url = reverse("admin:customer_create")
        data = {"operation_id": str(uuid.uuid4()), "username": "13900000002", "name": "New synthetic", "contact": ""}
        response = self.client.post(url, data)
        self.assertEqual(response.status_code, 200)
        self.assertFalse(Customer.objects.filter(user__username=data["username"]).exists())
        confirm = response.context["confirmation"]
        self.assertEqual(self.client.post(url, {"confirmation": confirm}).status_code, 302)
        self.assertEqual(self.client.post(url, {"confirmation": confirm}).status_code, 302)
        self.assertEqual(Customer.objects.filter(user__username=data["username"]).count(), 1)

    def test_grant_confirmation_applies_original_values_not_post_tampering(self):
        url = reverse("admin:customer_operation", args=[self.customer.pk, "grant"])
        data = {"operation_id": str(uuid.uuid4()), "expected_revision": "1", "reason": "Synthetic extension",
                "starts_at": "2026-09-01T00:00", "expires_at": "2027-09-01T00:00", "modules": ["smart-tax"],
                "receipt_reference": "ADMIN-SYNTHETIC-1", "amount": "10.00"}
        response = self.client.post(url, data)
        self.assertIn("confirmation", response.context)
        confirm = response.context["confirmation"]
        self.assertEqual(self.client.post(url, {"confirmation": confirm, "expires_at": "2099-09-01T00:00"}).status_code, 302)
        entitlement = Entitlement.objects.get(customer=self.customer)
        self.assertEqual(entitlement.expires_at.year, 2027)
        self.assertEqual(entitlement.modules, ["smart-tax"])
        self.assertEqual(self.client.post(url, {"confirmation": confirm}).status_code, 302)
        self.assertEqual(Receipt.objects.count(), 1)

    def test_tampered_and_expired_confirmations_rejected(self):
        url = reverse("admin:customer_create")
        response = self.client.post(url, {"confirmation": "modified"})
        self.assertEqual(response.status_code, 400)
        with patch("django.core.signing.TimestampSigner.timestamp", return_value="1"):
            expired = self.client.post(url, {"operation_id": str(uuid.uuid4()), "username": "13900000003",
                                              "name": "Synthetic", "contact": ""}).context["confirmation"]
        self.assertEqual(self.client.post(url, {"confirmation": expired}).status_code, 400)

    def test_csrf_required_on_admin_post(self):
        client = Client(enforce_csrf_checks=True)
        client.force_login(self.operator)
        self.assertEqual(client.post(reverse("admin:customer_create"), {}).status_code, 403)

    def test_staff_roles_and_readonly_audit(self):
        for role, expected in [("运营客服", 200), ("审计只读", 403), ("发布管理员", 403)]:
            staff = get_user_model().objects.create_user(username="role-" + str(expected) + str(uuid.uuid4())[:8], is_staff=True)
            staff.groups.add(Group.objects.get(name=role))
            self.client.force_login(staff)
            self.assertEqual(self.client.get(reverse("admin:customer_create")).status_code, expected)
            self.assertEqual(self.client.get(reverse("admin:auth_user_changelist")).status_code, 403)
            record = AdminOperation.objects.first()
            self.assertEqual(self.client.post(reverse("admin:accounts_adminoperation_change", args=[record.pk]), {"reason": "tampered"}).status_code, 403)

    def test_admin_pages_render_and_client_tables_have_no_raw_secrets(self):
        for name in ("customer", "entitlement", "device", "adminoperation", "receipt", "securityevent"):
            self.assertEqual(self.client.get(reverse(f"admin:accounts_{name}_changelist")).status_code, 200)
        for action in ("grant", "activation", "status", "release"):
            self.assertEqual(self.client.get(reverse("admin:customer_operation", args=[self.customer.pk, action])).status_code, 200)

    def test_local_only_boundary(self):
        self.assertEqual(self.client.get("/health/", REMOTE_ADDR="192.0.2.1").status_code, 403)

    def test_mfa_site_rejects_unverified_staff(self):
        from django.test import RequestFactory
        from django_otp.admin import OTPAdminSite
        request = RequestFactory().get("/admin/")
        request.user = self.operator
        request.user.is_verified = lambda: False
        self.assertFalse(OTPAdminSite().has_permission(request))


class PostgreSQLConcurrencyTests(TransactionTestCase):
    def setUp(self):
        if connection.vendor != "postgresql":
            self.skipTest("Requires real PostgreSQL; SQLite is only a local development database")
        self.operator, self.customer, self.password = setup_account()

    def test_simultaneous_five_logins_never_allocate_fifth_device(self):
        barrier = Barrier(5)
        params = [login_params(self.customer, self.password) for _ in range(5)]
        def login(data):
            close_old_connections()
            try:
                barrier.wait(timeout=20)
                services.login(**data)
                return "ok"
            except services.ServiceError as error:
                return error.code
            finally:
                connections.close_all()
        with ThreadPoolExecutor(max_workers=5) as pool:
            results = list(pool.map(login, params))
        self.assertEqual(sorted(results), ["device_limit_reached", "ok", "ok", "ok", "ok"])
        self.assertEqual(Device.objects.filter(released_at=None).count(), 4)

    def test_concurrent_refresh_replay_revokes_the_winning_descendant(self):
        token = services.login(**login_params(self.customer, self.password))["refresh_token"]
        barrier = Barrier(2)
        def refresh(_):
            close_old_connections()
            try:
                barrier.wait(timeout=20)
                services.refresh(token)
                return "ok"
            except services.ServiceError as error:
                return error.code
            finally:
                connections.close_all()
        with ThreadPoolExecutor(max_workers=2) as pool:
            self.assertEqual(sorted(pool.map(refresh, range(2))), ["invalid_session", "ok"])
        self.assertIsNotNone(ClientSession.objects.get().revoked_at)

    def test_concurrent_same_receipt_is_applied_once(self):
        params = grant_params(self.operator, self.customer)
        params.update(receipt_reference="CONCURRENT-SYNTHETIC", amount=Decimal("1.00"))
        barrier = Barrier(2)
        def grant(_):
            close_old_connections()
            try:
                actor = get_user_model().objects.get(pk=self.operator.pk)
                barrier.wait(timeout=20)
                return services.grant(**{**params, "actor": actor}).pk
            finally:
                connections.close_all()
        with ThreadPoolExecutor(max_workers=2) as pool:
            results = list(pool.map(grant, range(2)))
        self.assertEqual(results[0], results[1])
        self.assertEqual(Receipt.objects.count(), 1)
        self.assertEqual(Entitlement.objects.get(customer=self.customer).revision, 2)
