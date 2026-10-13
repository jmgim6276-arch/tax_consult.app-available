from datetime import timedelta

from django.core.management.base import BaseCommand
from django.utils import timezone

from accounts.models import Activation, ClientSession, RateBucket, SecurityEvent


class Command(BaseCommand):
    help = "Prune expired rate buckets, sessions and security events. Preserve customers, receipts and operator audit."

    def handle(self, **options):
        now = timezone.now()
        RateBucket.objects.filter(window_end__lt=now - timedelta(days=1)).delete()
        Activation.objects.filter(expires_at__lt=now - timedelta(days=7)).delete()
        # Keep consumed refresh hashes until their whole family expires, so replay
        # still revokes a valid descendant. Never prune only consumed refresh rows.
        ClientSession.objects.filter(expires_at__lt=now - timedelta(days=7)).delete()
        SecurityEvent.objects.filter(created_at__lt=now - timedelta(days=90)).delete()
        self.stdout.write("Expired ephemeral records pruned; operator audit and receipts preserved.")
