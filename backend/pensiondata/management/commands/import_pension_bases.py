import json
import hashlib
from pathlib import Path

from django.core.exceptions import ValidationError
from django.core.management.base import BaseCommand, CommandError
from django.db import IntegrityError, transaction

from pensiondata.models import PensionBase


class Command(BaseCommand):
    help = "校验养老金基数JSON；默认只预览，--apply只向无重复地区年度的草稿添加。"

    def add_arguments(self, parser):
        parser.add_argument("file")
        parser.add_argument("--apply", action="store_true")

    def handle(self, *args, **options):
        try:
            content = Path(options["file"]).read_bytes()
            rows = json.loads(content.decode("utf-8"))
            if not isinstance(rows, list) or not rows or len(rows) > 10000:
                raise ValueError("数据必须是1至10000条记录的数组")
            objects, keys = [], set()
            for row in rows:
                if not isinstance(row, dict) or set(row) - {"region", "base_year", "amount", "source", "source_url", "source_sha256"}:
                    raise ValueError("记录含不支持的字段")
                item = PensionBase(**row)
                if not item.source_sha256:
                    item.source_sha256 = hashlib.sha256(content).hexdigest()
                item.full_clean()
                key = (item.region, item.base_year)
                if key in keys:
                    raise ValueError("导入数据中存在重复地区年度")
                keys.add(key)
                objects.append(item)
            if options["apply"]:
                with transaction.atomic():
                    # Keep existing data: uniqueness is rechecked by the database.
                    for item in objects:
                        item.save(force_insert=True)
            self.stdout.write(f"{'已添加草稿' if options['apply'] else '校验通过，尚未写入'}：{len(objects)} 条。未发布。")
        except (OSError, ValueError, TypeError, ValidationError, IntegrityError) as error:
            raise CommandError(str(error)) from error
