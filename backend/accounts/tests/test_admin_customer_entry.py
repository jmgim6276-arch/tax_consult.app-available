"""Issue #10: customer phone opening is separate from staff passwords and MFA."""
import secrets
import uuid

from django.contrib.auth import get_user_model
from django.contrib.auth.models import Group
from django.core.exceptions import ValidationError
from django.core.management import call_command
from django.test import RequestFactory, TestCase
from django.urls import reverse
from django_otp.plugins.otp_static.models import StaticDevice
from django_otp.plugins.otp_totp.models import TOTPDevice

from accounts.admin import site
from accounts.models import Customer
from accounts.tests.test_accounts import setup_account


class AdminCustomerEntryTests(TestCase):
    def setUp(self):
        self.operator, self.customer, self.password = setup_account()
        self.customer.user.refresh_from_db()
        self.client.force_login(self.operator)

    def test_phone_only_opening_ignores_customer_password_and_is_idempotent(self):
        url = reverse("admin:customer_create")
        injected_password = secrets.token_urlsafe(24)
        result = self.client.post(url, {"operation_id": str(uuid.uuid4()), "username": "13900000002", "password": injected_password})
        self.assertNotContains(result, injected_password)
        confirmation = result.context["confirmation"]
        self.assertEqual(self.client.post(url, {"confirmation": confirmation}).status_code, 302)
        self.assertEqual(self.client.post(url, {"confirmation": confirmation}).status_code, 302)
        customer = Customer.objects.get(user__username="13900000002")
        self.assertFalse(customer.user.has_usable_password())
        self.assertIsNone(customer.activated_at)
        self.assertFalse(customer.user.is_staff)

    def test_customer_password_not_exposed_through_customer_or_staff_pages(self):
        for url in [reverse("admin:accounts_customer_changelist"),
                    reverse("admin:accounts_customer_change", args=[self.customer.pk])]:
            response = self.client.get(url)
            self.assertNotContains(response, self.password)
            self.assertNotContains(response, self.customer.user.password)
        self.assertEqual(self.client.get(reverse("admin:auth_user_change", args=[self.customer.user_id])).status_code, 302)
        response = self.client.get(reverse("admin:auth_user_changelist"))
        self.assertNotContains(response, self.customer.user.username)
        self.assertContains(response, "内部管理员")

    def test_home_labels_guide_phone_opening_and_separate_staff_security(self):
        response = self.client.get(reverse("admin:index"))
        for label in ["用手机号开户", "后台管理员", "动态验证码（验证器）", "备用恢复码", "无需提供或知道客户密码"]:
            self.assertContains(response, label)
        for label in ["Static devices", "TOTP devices", "Otp_Static", "Otp_Totp"]:
            self.assertNotContains(response, label)
        for name in ["otp_totp_totpdevice", "otp_static_staticdevice"]:
            response = self.client.get(reverse("admin:" + name + "_changelist"))
            self.assertContains(response, "不占客户的四台电脑名额")

    def test_security_binding_field_accepts_staff_and_rejects_customers(self):
        request = RequestFactory().get("/admin/")
        request.user = self.operator
        for model in (TOTPDevice, StaticDevice):
            field = site._registry[model].formfield_for_foreignkey(model._meta.get_field("user"), request)
            self.assertEqual(field.clean(self.operator.pk), self.operator)
            with self.assertRaises(ValidationError):
                field.clean(self.customer.user_id)

    def test_operator_can_open_phone_but_cannot_manage_staff_or_otp(self):
        call_command("setup_roles", verbosity=0)
        staff = get_user_model().objects.create_user(username="synthetic-phone-operator", password=secrets.token_urlsafe(24), is_staff=True)
        staff.groups.add(Group.objects.get(name="运营客服"))
        self.client.force_login(staff)
        self.assertEqual(self.client.get(reverse("admin:customer_create")).status_code, 200)
        response = self.client.get(reverse("admin:index"))
        self.assertNotContains(response, 'class="app-otp_')
        for name in ["auth_user", "otp_totp_totpdevice", "otp_static_staticdevice"]:
            self.assertEqual(self.client.get(reverse("admin:" + name + "_changelist")).status_code, 403)
