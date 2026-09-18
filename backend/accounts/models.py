import uuid

from django.conf import settings
from django.db import models
from django.db.models import F, Q

MODULES = [
    ("financial-statements", "财务报表分析"),
    ("purchase-sales-invoices", "进销项发票分析"),
    ("smart-tax", "智能算税"),
    ("tax-library", "财税文库"),
    ("contract-library", "合同下载"),
]


class Customer(models.Model):
    id = models.UUIDField(primary_key=True, default=uuid.uuid4, editable=False)
    user = models.OneToOneField(settings.AUTH_USER_MODEL, on_delete=models.PROTECT)
    name = models.CharField("购买方名称", max_length=120)
    contact = models.CharField("联系信息", max_length=160, blank=True)
    enabled = models.BooleanField("账号启用", default=True, db_index=True)
    activated_at = models.DateTimeField("激活时间", null=True, blank=True)
    created_at = models.DateTimeField("开户时间", auto_now_add=True)

    class Meta:
        verbose_name = "客户"
        verbose_name_plural = "客户"
        permissions = [("operate_customers", "开户、开通、续期与换机")]

    def __str__(self):
        return self.name


class Entitlement(models.Model):
    customer = models.OneToOneField(Customer, on_delete=models.PROTECT, primary_key=True)
    starts_at = models.DateTimeField("生效时间", null=True, blank=True)
    expires_at = models.DateTimeField("到期时间", null=True, blank=True, db_index=True)
    modules = models.JSONField("已开通模块", default=list)
    revision = models.PositiveIntegerField("授权版本", default=0)

    class Meta:
        verbose_name = "当前授权"
        verbose_name_plural = "当前授权"
        constraints = [models.CheckConstraint(
            condition=(Q(starts_at__isnull=True, expires_at__isnull=True) |
                       Q(starts_at__isnull=False, expires_at__isnull=False, expires_at__gt=F("starts_at"))),
            name="entitlement_valid_dates",
        )]


class Device(models.Model):
    id = models.UUIDField(primary_key=True, default=uuid.uuid4, editable=False)
    customer = models.ForeignKey(Customer, on_delete=models.PROTECT, related_name="devices")
    installation_id = models.UUIDField()
    secret_digest = models.CharField(max_length=64)
    label = models.CharField("设备名称", max_length=80)
    client_version = models.CharField("客户端版本", max_length=32)
    last_seen_at = models.DateTimeField("最近联网")
    released_at = models.DateTimeField("释放时间", null=True, blank=True)
    created_at = models.DateTimeField(auto_now_add=True)

    class Meta:
        verbose_name = "设备"
        verbose_name_plural = "设备"
        constraints = [models.UniqueConstraint(fields=["customer", "installation_id"], name="customer_installation")]
        indexes = [models.Index(fields=["customer", "released_at"])]


class ClientSession(models.Model):
    id = models.UUIDField(primary_key=True, default=uuid.uuid4, editable=False)
    device = models.ForeignKey(Device, on_delete=models.PROTECT, related_name="sessions")
    access_digest = models.CharField(max_length=64, unique=True)
    access_expires_at = models.DateTimeField()
    expires_at = models.DateTimeField()
    revoked_at = models.DateTimeField(null=True, blank=True)
    created_at = models.DateTimeField(auto_now_add=True)


class RefreshToken(models.Model):
    digest = models.CharField(max_length=64, primary_key=True)
    session = models.ForeignKey(ClientSession, on_delete=models.CASCADE)
    consumed_at = models.DateTimeField(null=True)


class Activation(models.Model):
    digest = models.CharField(max_length=64, primary_key=True)
    customer = models.ForeignKey(Customer, on_delete=models.PROTECT)
    expires_at = models.DateTimeField()
    consumed_at = models.DateTimeField(null=True)


class AdminOperation(models.Model):
    id = models.UUIDField(primary_key=True, editable=False)
    customer = models.ForeignKey(Customer, on_delete=models.PROTECT)
    actor = models.ForeignKey(settings.AUTH_USER_MODEL, on_delete=models.PROTECT)
    action = models.CharField(max_length=32)
    payload_digest = models.CharField(max_length=64)
    before = models.JSONField(default=dict)
    after = models.JSONField(default=dict)
    reason = models.CharField("原因", max_length=240)
    created_at = models.DateTimeField(auto_now_add=True)

    class Meta:
        verbose_name = "操作审计"
        verbose_name_plural = "操作审计"
        indexes = [models.Index(fields=["customer", "-created_at"])]


class Receipt(models.Model):
    reference = models.CharField("内部收款单号", max_length=80, unique=True)
    amount = models.DecimalField("实收金额（元）", max_digits=12, decimal_places=2)
    operation = models.OneToOneField(AdminOperation, on_delete=models.PROTECT)

    class Meta:
        verbose_name = "人工收款"
        verbose_name_plural = "人工收款"
        constraints = [models.CheckConstraint(condition=Q(amount__gt=0), name="receipt_positive_amount")]


class SecurityEvent(models.Model):
    customer = models.ForeignKey(Customer, null=True, on_delete=models.PROTECT)
    code = models.CharField(max_length=40)
    created_at = models.DateTimeField(auto_now_add=True, db_index=True)

    class Meta:
        verbose_name = "安全事件"
        verbose_name_plural = "安全事件"


class RateBucket(models.Model):
    key = models.CharField(max_length=64, primary_key=True)
    count = models.PositiveIntegerField(default=0)
    window_end = models.DateTimeField(db_index=True)
