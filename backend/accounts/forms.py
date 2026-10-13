import uuid
from decimal import Decimal

from django import forms

from .models import MODULES
from .services import PHONE_PATTERN


class OperationForm(forms.Form):
    operation_id = forms.UUIDField(initial=uuid.uuid4, widget=forms.HiddenInput)
    reason = forms.CharField(label="操作原因", max_length=240)


class CreateCustomerForm(forms.Form):
    operation_id = forms.UUIDField(initial=uuid.uuid4, widget=forms.HiddenInput)
    username = forms.RegexField(r"\A" + PHONE_PATTERN + r"\Z", max_length=11, label="客户手机号",
                               help_text="11 位中国大陆手机号；客户用此号码注册和登录。开户后还需开通期限与模块。",
                               error_messages={"invalid": "请输入 11 位中国大陆手机号。"})


class GrantForm(OperationForm):
    expected_revision = forms.IntegerField(widget=forms.HiddenInput, min_value=0)
    starts_at = forms.DateTimeField(label="授权生效时间", widget=forms.DateTimeInput(attrs={"type": "datetime-local"}, format="%Y-%m-%dT%H:%M"))
    expires_at = forms.DateTimeField(label="授权到期时间", widget=forms.DateTimeInput(attrs={"type": "datetime-local"}, format="%Y-%m-%dT%H:%M"))
    modules = forms.MultipleChoiceField(label="开通模块", choices=MODULES, widget=forms.CheckboxSelectMultiple)
    receipt_reference = forms.CharField(label="内部收款单号", max_length=80, required=False,
                                       help_text="记录收款时填写唯一单号与金额；仅调整权限时可同时留空")
    amount = forms.DecimalField(label="实收金额（元）", min_value=Decimal("0.01"), max_digits=12, decimal_places=2, required=False)

    def clean(self):
        data = super().clean()
        if data.get("starts_at") and data.get("expires_at") and data["starts_at"] >= data["expires_at"]:
            raise forms.ValidationError("到期时间必须晚于生效时间。")
        if bool(data.get("receipt_reference")) != (data.get("amount") is not None):
            raise forms.ValidationError("收款单号与实收金额需同时填写。")
        return data


class StatusForm(OperationForm):
    enabled = forms.TypedChoiceField(label="账号状态", choices=[("True", "启用"), ("False", "停用")], coerce=lambda value: value == "True")


class ReleaseForm(OperationForm):
    device_id = forms.ChoiceField(label="释放设备")

    def __init__(self, *args, customer, **kwargs):
        super().__init__(*args, **kwargs)
        self.fields["device_id"].choices = [(str(d.pk), f"{d.label} · {d.client_version}") for d in customer.devices.filter(released_at=None)]
