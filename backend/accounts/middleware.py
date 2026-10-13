import hashlib
import hmac
from datetime import timedelta

from django.conf import settings
from django.db import transaction
from django.http import JsonResponse
from django.utils import timezone

from .models import RateBucket


def allow_request(scope, identity, limit, seconds=60):
    # Shared database counter: independent of process count. No raw IP/account stored.
    key = hmac.new(settings.SECRET_KEY.encode(), f"{scope}:{identity}".encode(), hashlib.sha256).hexdigest()
    now = timezone.now()
    with transaction.atomic():
        RateBucket.objects.get_or_create(key=key, defaults={"window_end": now + timedelta(seconds=seconds)})
        bucket = RateBucket.objects.select_for_update().get(pk=key)
        if bucket.window_end <= now:
            bucket.window_end, bucket.count = now + timedelta(seconds=seconds), 0
        allowed = bucket.count < limit
        if allowed:
            bucket.count += 1
            bucket.save()
    return allowed


class RequestBoundaryMiddleware:
    def __init__(self, get_response):
        self.get_response = get_response

    def __call__(self, request):
        if settings.LOCAL and request.META.get("REMOTE_ADDR") not in ("127.0.0.1", "::1"):
            return JsonResponse({"code": "local_only"}, status=403)
        if request.path.startswith(("/api/", "/admin/")):
            try:
                size = int(request.META.get("CONTENT_LENGTH") or 0)
            except ValueError:
                size = settings.DATA_UPLOAD_MAX_MEMORY_SIZE + 1
            if size > settings.DATA_UPLOAD_MAX_MEMORY_SIZE:
                return JsonResponse({"code": "request_too_large"}, status=413)
            if request.method == "POST" and request.path == "/admin/login/":
                # Trust only REMOTE_ADDR; a proxy must normalize it at the WSGI layer.
                if not allow_request("admin-login", request.META.get("REMOTE_ADDR", ""), 10, 300):
                    response = JsonResponse({"code": "rate_limited"}, status=429)
                    response["Retry-After"] = "300"
                    return response
        response = self.get_response(request)
        if request.path.startswith(("/api/", "/admin/")):
            response["Cache-Control"] = "no-store"
            response["Pragma"] = "no-cache"
        return response
