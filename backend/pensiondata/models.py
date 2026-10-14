from decimal import Decimal

from django.conf import settings
from django.core.exceptions import ValidationError
from django.core.validators import MinValueValidator, MaxValueValidator, RegexValidator
from django.db import models

from .regions import REGIONS


class PensionBase(models.Model):
    region = models.CharField("退休地区", max_length=48, choices=REGIONS)
    base_year = models.PositiveSmallIntegerField(
        "基数年度", validators=[MinValueValidator(1900), MaxValueValidator(2200)]
    )
    amount = models.DecimalField(
        "计发基数（元/月）", max_digits=12, decimal_places=2,
        validators=[MinValueValidator(Decimal("0.01"))],
    )
    source = models.CharField("数据来源", max_length=240)
    source_url = models.URLField("来源链接", blank=True)
    source_sha256 = models.CharField(
        "来源文件SHA256", max_length=64, blank=True,
        validators=[RegexValidator(r"\A[0-9a-f]{64}\Z", "请输入64位小写SHA256。")],
    )
    updated_at = models.DateTimeField("草稿更新时间", auto_now=True)

    class Meta:
        verbose_name = "地区年度基数草稿"
        verbose_name_plural = "地区年度基数草稿"
        ordering = ("-base_year", "region")
        constraints = [models.UniqueConstraint(fields=("region", "base_year"), name="pension_region_year_unique")]

    def clean(self):
        super().clean()
        if not self.source.strip():
            raise ValidationError({"source": "请填写可追溯的数据来源。"})

    def __str__(self):
        return f"{self.get_region_display()} · {self.base_year}年 · {self.amount}元/月"


class Publication(models.Model):
    # AutoField provides a monotonic public version. Uncommitted rows are never served.
    id = models.AutoField(primary_key=True)
    published_at = models.DateTimeField("发布时间", auto_now_add=True)
    published_by = models.ForeignKey(settings.AUTH_USER_MODEL, on_delete=models.PROTECT, verbose_name="发布人")
    reason = models.CharField("发布说明", max_length=240)
    payload = models.TextField("冻结快照")
    sha256 = models.CharField("内容SHA256", max_length=64)
    entry_count = models.PositiveIntegerField("数据条数")

    class Meta:
        verbose_name = "已发布数据版本"
        verbose_name_plural = "已发布数据版本"
        ordering = ("-id",)
        permissions = [("publish_pensiondata", "可以发布养老金计发基数")]

    def save(self, *args, **kwargs):
        if not self._state.adding:
            raise ValidationError("发布版本不可覆盖；请发布新版本。")
        return super().save(*args, **kwargs)

    def delete(self, *args, **kwargs):
        raise ValidationError("发布版本不可删除。")

    def __str__(self):
        return f"版本 {self.pk} · {self.entry_count} 条"
