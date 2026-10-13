"""Keep real CSRF enforcement on admin forms while fixing browser navigation."""
import secrets

from django.conf import settings
from django.contrib.auth import get_user_model
from django.test import Client, TestCase


class AdminCsrfTests(TestCase):
    def setUp(self):
        self.password = secrets.token_urlsafe(24)
        self.user = get_user_model().objects.create_superuser(username="synthetic-csrf-admin", password=self.password)
        self.client = Client(enforce_csrf_checks=True)
        response = self.client.get("/admin/login/")
        self.assertEqual(response.status_code, 200)
        self.token = self.client.cookies[settings.CSRF_COOKIE_NAME].value

    def post_login(self, origin, token):
        return self.client.post("/admin/login/", {
            "username": self.user.username, "password": self.password,
            "csrfmiddlewaretoken": token, "next": "/admin/",
        }, HTTP_ORIGIN=origin)

    def test_correct_same_origin_cookie_and_token_allow_login(self):
        response = self.post_login("http://testserver", self.token)
        self.assertEqual(response.status_code, 302)
        self.assertEqual(self.client.get("/admin/").status_code, 200)

    def test_null_or_foreign_origin_remains_forbidden_even_with_valid_token(self):
        for origin in ("null", "https://untrusted.example"):
            with self.subTest(origin=origin):
                self.assertEqual(self.post_login(origin, self.token).status_code, 403)

    def test_missing_or_wrong_token_remains_forbidden_on_same_origin(self):
        for token in ("", "x" * 64):
            with self.subTest(token_present=bool(token)):
                self.assertEqual(self.post_login("http://testserver", token).status_code, 403)
