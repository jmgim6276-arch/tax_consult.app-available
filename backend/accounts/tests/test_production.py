"""Run separately with real production settings against a disposable PostgreSQL DB."""
import secrets

from django.conf import settings
from django.contrib.auth import get_user_model
from django.test import TestCase
from django.urls import reverse
from django_otp.oath import totp
from django_otp.plugins.otp_totp.models import TOTPDevice


class ProductionSettingsTests(TestCase):
    def setUp(self):
        if settings.LOCAL:
            self.skipTest("Run separately without BACKEND_LOCAL to exercise production settings")

    def test_https_and_mfa_are_enforced_on_actual_admin_site(self):
        self.assertEqual(self.client.get("/admin/login/").status_code, 301)
        password = secrets.token_urlsafe(24)
        user = get_user_model().objects.create_superuser(username="synthetic-mfa-admin", password=password)
        self.client.force_login(user)
        self.assertEqual(self.client.get(reverse("admin:index"), secure=True).status_code, 302)
        self.client.logout()
        device = TOTPDevice.objects.create(user=user, name="Synthetic authenticator", confirmed=True)
        token = str(totp(device.bin_key)).zfill(6)
        response = self.client.post("/admin/login/?next=/admin/", {
            "username": user.username, "password": password, "otp_device": device.persistent_id,
            "otp_token": token, "next": "/admin/",
        }, secure=True)
        self.assertEqual(response.status_code, 302)
        self.assertEqual(self.client.get(reverse("admin:index"), secure=True).status_code, 200)
        self.assertTrue(self.client.cookies[settings.SESSION_COOKIE_NAME]["secure"])
        self.client.logout()
        response = self.client.post("/admin/login/?next=/admin/", {
            "username": user.username, "password": password, "otp_device": device.persistent_id,
            "otp_token": token, "next": "/admin/",
        }, secure=True)
        self.assertEqual(response.status_code, 200)  # A TOTP value cannot be replayed.
        self.assertEqual(self.client.get(reverse("admin:index"), secure=True).status_code, 302)
