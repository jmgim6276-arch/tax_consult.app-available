from django.utils import timezone
from rest_framework import authentication, exceptions

from . import services
from .models import ClientSession


class AccessAuthentication(authentication.BaseAuthentication):
    def authenticate_header(self, request):
        return "Bearer"

    def authenticate(self, request):
        header = authentication.get_authorization_header(request).split()
        if not header:
            return None
        if len(header) != 2 or header[0] != b"Bearer" or len(header[1]) > 128:
            raise exceptions.AuthenticationFailed()
        try:
            token = header[1].decode("ascii")
        except UnicodeDecodeError:
            raise exceptions.AuthenticationFailed() from None
        session = ClientSession.objects.select_related("device__customer__user").filter(
            access_digest=services.digest(token)).first()
        now = timezone.now()
        if not session or session.access_expires_at <= now or not services.session_valid(session, now):
            raise exceptions.AuthenticationFailed()
        return session.device.customer.user, session
