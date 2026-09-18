import json

from django.conf import settings
from django.contrib import admin, messages
from django.contrib.auth.admin import GroupAdmin, UserAdmin
from django.contrib.auth.models import Group, User
from django.core import signing
from django.core.exceptions import PermissionDenied
from django.core.serializers.json import DjangoJSONEncoder
from django.http import HttpResponseRedirect
from django.shortcuts import get_object_or_404
from django.template.response import TemplateResponse
from django.urls import path, reverse
from django.utils import timezone
from django.utils.html import format_html
from django_otp.admin import OTPAdminSite
from django_otp.plugins.otp_static.admin import StaticDeviceAdmin
from django_otp.plugins.otp_static.models import StaticDevice
from django_otp.plugins.otp_totp.admin import TOTPDeviceAdmin
from django_otp.plugins.otp_totp.models import TOTPDevice

from . import forms, services
from .models import (
    MODULES,
    AdminOperation,
    Customer,
    Device,
    Entitlement,
    Receipt,
    SecurityEvent,
)


class OperationsSite(OTPAdminSite if settings.ADMIN_MFA_REQUIRED else admin.AdminSite):
    site_header = "财税软件 · 用户管理"
    site_title = "财税用户管理"
    index_title = "客户、授权与设备"
    index_template = "admin/accounts/index.html"

    def get_app_list(self, request, app_label=None):
        apps = super().get_app_list(request, app_label)
        labels = {"accounts": "客户与使用权限", "auth": "后台管理员",
                  "otp_totp": "管理员登录安全 · 动态验证码", "otp_static": "管理员登录安全 · 备用恢复码"}
        model_labels = {"User": "管理员账号", "Group": "管理员角色",
                        "TOTPDevice": "动态验证码（验证器）", "StaticDevice": "备用恢复码"}
        order = {"accounts": 0, "auth": 1, "otp_totp": 2, "otp_static": 3}
        for app in apps:
            app["name"] = labels.get(app["app_label"], app["name"])
            for model in app["models"]:
                model["name"] = model_labels.get(model["object_name"], model["name"])
        return sorted(apps, key=lambda app: order.get(app["app_label"], 4))


site = OperationsSite(name="admin")


class SuperuserOnly:
    def has_module_permission(self, request):
        return request.user.is_superuser

    def has_view_permission(self, request, obj=None):
        return request.user.is_superuser

    has_add_permission = has_view_permission
    has_change_permission = has_view_permission
    has_delete_permission = has_view_permission


class StaffUserAdmin(SuperuserOnly, UserAdmin):
    change_list_template = "admin/accounts/staff_list.html"
    change_form_template = "admin/accounts/staff_form.html"
    add_form_template = "admin/accounts/staff_form.html"
    def save_model(self, request, obj, form, change):
        obj.is_staff = True
        super().save_model(request, obj, form, change)

    def get_queryset(self, request):
        return super().get_queryset(request).filter(is_staff=True)


class StaffGroupAdmin(SuperuserOnly, GroupAdmin):
    pass


class AdministratorSecurityAdmin(SuperuserOnly):
    change_list_template = "admin/accounts/security_list.html"
    change_form_template = "admin/accounts/security_form.html"

    def changelist_view(self, request, extra_context=None):
        return super().changelist_view(request, extra_context={**(extra_context or {}), "title": self.security_title})

    def render_change_form(self, request, context, add=False, change=False, form_url="", obj=None):
        context["title"] = ("增加" if add else "查看或修改") + self.security_title
        return super().render_change_form(request, context, add, change, form_url, obj)

    def formfield_for_foreignkey(self, db_field, request, **kwargs):
        if db_field.name == "user":
            kwargs["queryset"] = User.objects.filter(is_staff=True)
            kwargs["label"] = "后台管理员"
        return super().formfield_for_foreignkey(db_field, request, **kwargs)


class OTPDeviceAdmin(AdministratorSecurityAdmin, TOTPDeviceAdmin):
    security_title = "管理员动态验证码"


class RecoveryDeviceAdmin(AdministratorSecurityAdmin, StaticDeviceAdmin):
    security_title = "管理员备用恢复码"


site.register(User, StaffUserAdmin)
site.register(Group, StaffGroupAdmin)
site.register(TOTPDevice, OTPDeviceAdmin)
site.register(StaticDevice, RecoveryDeviceAdmin)


class ReadOnlyAdmin(admin.ModelAdmin):
    list_per_page = 50
    show_full_result_count = False
    actions = None

    def has_add_permission(self, request):
        return False

    def has_change_permission(self, request, obj=None):
        return False

    def has_delete_permission(self, request, obj=None):
        return False

    def get_readonly_fields(self, request, obj=None):
        return [field.name for field in self.model._meta.fields]


@admin.register(Customer, site=site)
class CustomerAdmin(ReadOnlyAdmin):
    list_display = ["login_name", "registration_status", "enabled", "access_status", "expires", "operation_links"]
    search_fields = ["name", "user__username", "contact"]
    list_filter = ["enabled", "entitlement__expires_at"]
    list_select_related = ["user", "entitlement"]
    change_list_template = "admin/accounts/customer_list.html"

    @admin.display(description="手机号 / 原登录账号")
    def login_name(self, obj):
        return obj.user.username

    @admin.display(description="注册状态")
    def registration_status(self, obj):
        return "客户已设置密码" if obj.user.has_usable_password() else "等待客户设置密码"

    @admin.display(description="到期时间", ordering="entitlement__expires_at")
    def expires(self, obj):
        return obj.entitlement.expires_at

    @admin.display(description="授权状态")
    def access_status(self, obj):
        return {"active": "有效", "expired": "已到期", "not_granted": "未开通",
                "not_started": "未生效", "account_disabled": "已停用"}[services.entitlement_status(obj, obj.entitlement)]

    @admin.display(description="操作")
    def operation_links(self, obj):
        return format_html('<a href="{}">开通 / 续期</a> · <a href="{}">重置密码</a> · <a href="{}">启停</a> · <a href="{}">换机</a>',
                           *[reverse("admin:customer_operation", args=[obj.pk, action]) for action in ("grant", "activation", "status", "release")])

    def changelist_view(self, request, extra_context=None):
        context = {"can_operate": request.user.has_perm("accounts.operate_customers")}
        return super().changelist_view(request, extra_context=context)

    def get_urls(self):
        return [
            path("open-account/", self.admin_site.admin_view(self.operation_view), name="customer_create"),
            path("<uuid:customer_id>/operate/<str:action>/", self.admin_site.admin_view(self.operation_view), name="customer_operation"),
        ] + super().get_urls()

    def operation_view(self, request, customer_id=None, action="create"):
        services.require_operator(request.user)
        definitions = {
            "create": ("客户开户", forms.CreateCustomerForm, services.create_customer),
            "grant": ("开通 / 续期", forms.GrantForm, services.grant),
            "status": ("启用 / 停用", forms.StatusForm, services.set_enabled),
            "activation": ("生成密码重置凭证", forms.OperationForm, services.issue_activation),
            "release": ("释放设备名额", forms.ReleaseForm, services.release_device),
        }
        if action not in definitions or (action == "create") != (customer_id is None):
            raise PermissionDenied
        title, form_type, apply_operation = definitions[action]
        customer = get_object_or_404(Customer, pk=customer_id) if customer_id else None
        initial = {}
        if action == "grant":
            entitlement = customer.entitlement
            initial = {"expected_revision": entitlement.revision, "starts_at": entitlement.starts_at or timezone.now(),
                       "expires_at": entitlement.expires_at, "modules": entitlement.modules}
        elif action == "status":
            initial = {"enabled": str(customer.enabled)}
        kwargs = {"customer": customer} if action == "release" else {}
        data = request.POST if request.method == "POST" else None
        context = {**self.admin_site.each_context(request), "title": title, "customer": customer,
                   "opts": self.model._meta, "action": action}
        if request.method == "POST" and "confirmation" in request.POST:
            try:
                confirmed = signing.loads(request.POST["confirmation"], salt="admin-operation-v1", max_age=600)
            except signing.BadSignature:
                return TemplateResponse(request, "admin/accounts/operation.html", {**context, "error": "确认已过期或无效，请重新打开操作页面。"}, status=400)
            if confirmed["actor"] != request.user.pk or confirmed["action"] != action or confirmed["customer"] != str(customer_id):
                raise PermissionDenied
            data = confirmed["data"]
        form = form_type(data, initial=initial, **kwargs)
        context["form"] = form
        if request.method == "POST" and form.is_valid():
            if "confirmation" not in request.POST:
                serialized = json.loads(json.dumps(form.cleaned_data, cls=DjangoJSONEncoder))
                context["confirmation"] = signing.dumps({"actor": request.user.pk, "action": action,
                    "customer": str(customer_id), "data": serialized}, salt="admin-operation-v1")
                preview = []
                for name, field in form.fields.items():
                    if field.widget.is_hidden:
                        continue
                    value = form.cleaned_data.get(name)
                    if name == "modules":
                        value = "、".join(dict(MODULES)[key] for key in value)
                    elif name in ("starts_at", "expires_at"):
                        value = timezone.localtime(value).strftime("%Y-%m-%d %H:%M")
                    elif name == "enabled":
                        value = "启用" if value else "停用"
                    elif name == "device_id":
                        value = dict(field.choices).get(value, value)
                    preview.append((field.label, value if value not in (None, "") else "未填写"))
                context["preview"] = preview
                if customer:
                    context["current_entitlement"] = customer.entitlement
                    context["current_modules"] = "、".join(dict(MODULES)[key] for key in customer.entitlement.modules)
            else:
                params = {"actor": request.user, **form.cleaned_data}
                if customer:
                    params["customer_id"] = customer.pk
                try:
                    result = apply_operation(**params)
                except services.ServiceError as error:
                    context["error"] = {
                        "stale_entitlement_preview": "授权已被其他操作修改，请重新打开页面核对。",
                        "receipt_or_operation_exists": "该收款单号或操作已经使用，请检查已有记录。",
                        "account_or_operation_exists": "手机号或操作已经存在，请检查客户列表。",
                        "activation_already_issued": "重置凭证已生成，不会重复重置。需要新凭证时请重新发起操作。",
                        "operation_conflict": "操作标识冲突，请重新打开页面。",
                    }.get(error.code, "操作未完成，请检查输入后重新发起。")
                else:
                    if action == "activation":
                        context = {**context, "activation_token": result, "form": None}
                    else:
                        messages.success(request, "操作已完成并记录审计。")
                        return HttpResponseRedirect(reverse("admin:accounts_customer_changelist"))
        return TemplateResponse(request, "admin/accounts/operation.html", context)


@admin.register(Entitlement, site=site)
class EntitlementAdmin(ReadOnlyAdmin):
    list_display = ["customer", "starts_at", "expires_at", "revision"]
    list_select_related = ["customer"]
    search_fields = ["customer__name", "customer__user__username"]


@admin.register(Device, site=site)
class DeviceAdmin(ReadOnlyAdmin):
    list_display = ["customer", "label", "client_version", "last_seen_at", "released_at"]
    list_select_related = ["customer"]
    search_fields = ["customer__name", "customer__user__username", "label"]
    exclude = ["secret_digest"]

    def get_readonly_fields(self, request, obj=None):
        return [name for name in super().get_readonly_fields(request, obj) if name != "secret_digest"]


@admin.register(AdminOperation, site=site)
class AuditAdmin(ReadOnlyAdmin):
    list_display = ["customer", "actor", "action", "reason", "created_at"]
    list_select_related = ["customer", "actor"]
    list_filter = ["action", "created_at"]
    search_fields = ["customer__user__username", "customer__name"]


@admin.register(Receipt, site=site)
class ReceiptAdmin(ReadOnlyAdmin):
    list_display = ["reference", "amount", "operation"]
    search_fields = ["reference"]


@admin.register(SecurityEvent, site=site)
class SecurityEventAdmin(ReadOnlyAdmin):
    list_display = ["customer", "code", "created_at"]
    list_filter = ["code", "created_at"]
    list_select_related = ["customer"]
