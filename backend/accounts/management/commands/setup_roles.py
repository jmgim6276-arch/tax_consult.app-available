from django.contrib.auth.models import Group, Permission
from django.core.management.base import BaseCommand


class Command(BaseCommand):
    help = "Create least-privilege staff roles; does not add users to any group."

    def handle(self, **options):
        visible = ["view_customer", "view_entitlement", "view_device", "view_adminoperation", "view_receipt", "view_securityevent"]
        for name, permissions in [
            ("运营客服", visible + ["operate_customers"]),
            ("审计只读", visible),
            ("发布管理员", []),
        ]:
            group, _ = Group.objects.get_or_create(name=name)
            group.permissions.set(Permission.objects.filter(content_type__app_label="accounts", codename__in=permissions))
        self.stdout.write("Staff roles synchronized. Publishing permissions remain unassigned until phase D.")
