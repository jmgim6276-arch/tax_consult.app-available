import hashlib
import json

from django.core.exceptions import PermissionDenied, ValidationError
from django.db import transaction

from .models import PensionBase, Publication


def canonical(value):
    return json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def digest(text):
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def draft_entries(lock=False):
    query = PensionBase.objects.order_by("region", "base_year")
    if lock:
        query = query.select_for_update()
    entries = []
    for item in query:
        item.full_clean()
        entries.append({
            "regionId": item.region, "regionName": item.get_region_display(),
            "baseYear": item.base_year, "amount": format(item.amount, ".2f"),
            "source": item.source, "sourceUrl": item.source_url, "sourceSha256": item.source_sha256,
        })
    if not entries:
        raise ValidationError("尚无数据，不能发布空版本。")
    if len(entries) > 10000:
        raise ValidationError("一个数据版本最多10000条记录。")
    return entries


def publish(actor, reason, expected_draft_sha256):
    if not actor.is_active or not actor.is_staff or not actor.has_perm("pensiondata.publish_pensiondata"):
        raise PermissionDenied
    if not reason.strip() or len(reason) > 240:
        raise ValidationError("请填写240字以内的发布说明。")
    with transaction.atomic():
        # Lock existing draft rows while freezing them; the database assigns
        # unique versions. The fingerprint detects changes since the preview.
        entries = draft_entries(lock=True)
        if digest(canonical(entries)) != expected_draft_sha256:
            raise ValidationError("草稿已变化，请重新核对后发布。")
        # Allocate the version inside this transaction, then fill the snapshot
        # before commit. No empty/incomplete publication is externally visible.
        publication = Publication.objects.create(
            published_by=actor, reason=reason.strip(), payload="", sha256="", entry_count=len(entries)
        )
        payload = canonical({
            "schemaVersion": 1, "dataset": "pension-calculation-base", "version": publication.pk,
            "publishedAt": publication.published_at.isoformat(), "unit": "CNY/month", "entries": entries,
        })
        checksum = digest(payload)
        if len(payload.encode("utf-8")) > 4 * 1024 * 1024:
            raise ValidationError("数据快照超过4MiB，不能发布。")
        Publication.objects.filter(pk=publication.pk).update(payload=payload, sha256=checksum)
        publication.payload, publication.sha256 = payload, checksum
        return publication
