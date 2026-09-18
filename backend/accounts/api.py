from django.http import JsonResponse
from django.utils import timezone
from rest_framework import exceptions, serializers
from rest_framework.permissions import AllowAny
from rest_framework.response import Response
from rest_framework.views import APIView
from rest_framework.views import exception_handler as drf_exception_handler

from . import services
from .middleware import allow_request
from .models import Device, Entitlement


def exception_handler(exc, context):
    if isinstance(exc, services.ServiceError):
        return Response({"code": exc.code}, status=exc.status)
    response = drf_exception_handler(exc, context)
    if response is not None:
        # Never echo input values, bearer credentials, or unknown financial fields.
        code = "invalid_request"
        if response.status_code == 401:
            code = "invalid_session"
        elif response.status_code == 429:
            code = "rate_limited"
        elif response.status_code == 403:
            code = "forbidden"
        response.data = {"code": code}
    return response


class StrictSerializer(serializers.Serializer):
    def to_internal_value(self, data):
        if not isinstance(data, dict) or set(data) - set(self.fields):
            raise serializers.ValidationError({"non_field_errors": ["unsupported_fields"]})
        return super().to_internal_value(data)


class LoginInput(StrictSerializer):
    username = serializers.RegexField(r"^[a-z0-9][a-z0-9_.@+-]{2,79}$", max_length=80)
    password = serializers.CharField(max_length=128, trim_whitespace=False)
    installation_id = serializers.UUIDField()
    device_secret = serializers.RegexField(r"^[A-Za-z0-9_-]{43,128}$", max_length=128, trim_whitespace=False)
    device_name = serializers.CharField(max_length=80)
    client_version = serializers.RegexField(r"^[0-9]+(?:\.[0-9]+){1,3}$", max_length=32)


class ActivateInput(StrictSerializer):
    activation_token = serializers.CharField(max_length=128, trim_whitespace=False)
    password = serializers.CharField(max_length=128, trim_whitespace=False)
    phone = serializers.RegexField(r"\A" + services.PHONE_PATTERN + r"\Z", max_length=11, required=False)


class RegisterInput(StrictSerializer):
    phone = serializers.RegexField(r"\A" + services.PHONE_PATTERN + r"\Z", max_length=11)
    password = serializers.CharField(max_length=128, trim_whitespace=False)


class RefreshInput(StrictSerializer):
    refresh_token = serializers.CharField(max_length=128, trim_whitespace=False)


def parse(serializer_type, request):
    serializer = serializer_type(data=request.data)
    serializer.is_valid(raise_exception=True)
    return serializer.validated_data


class PublicView(APIView):
    authentication_classes = []
    permission_classes = [AllowAny]

    def initial(self, request, *args, **kwargs):
        super().initial(request, *args, **kwargs)
        limit = 120 if request.path.endswith("refresh/") else 20
        if not allow_request("public:" + request.path, request.META.get("REMOTE_ADDR", ""), limit):
            raise exceptions.Throttled(wait=60)


class ActivateView(PublicView):
    def post(self, request):
        data = parse(ActivateInput, request)
        services.activate(data["activation_token"], data["password"], data.get("phone"))
        return Response({"code": "activated"})


class RegisterView(PublicView):
    def post(self, request):
        data = parse(RegisterInput, request)
        if not allow_request("register-phone", data["phone"], 5, 300):
            raise exceptions.Throttled(wait=300)
        services.register(**data)
        return Response({"code": "registered"}, status=201)


class LoginView(PublicView):
    def post(self, request):
        data = parse(LoginInput, request)
        if not allow_request("login-account", data["username"], 10, 300):
            raise exceptions.Throttled(wait=300)
        return Response(services.login(**data))


class RefreshView(PublicView):
    def post(self, request):
        data = parse(RefreshInput, request)
        return Response(services.refresh(data["refresh_token"]))


def device_data(device):
    return {"id": str(device.pk), "name": device.label, "client_version": device.client_version,
            "last_seen_at": device.last_seen_at.isoformat(), "released_at": None}


class MeView(APIView):
    def get(self, request):
        customer = request.auth.device.customer
        entitlement = Entitlement.objects.get(customer=customer)
        now = timezone.now()
        # Throttle last-seen writes, not every authorized request.
        Device.objects.filter(pk=request.auth.device_id,
                              last_seen_at__lt=now - timezone.timedelta(minutes=2)).update(last_seen_at=now)
        status = services.entitlement_status(customer, entitlement, now)
        return Response({
            "account_id": str(customer.pk), "username": customer.user.username,
            "status": status, "can_start_work": status == "active",
            "entitlement": services.snapshot(entitlement), "server_time": now.isoformat(),
            "offline_license": None,
            "devices": [device_data(device) for device in customer.devices.filter(released_at=None).order_by("created_at")],
        })


class LogoutView(APIView):
    def post(self, request):
        parse(StrictSerializer, request)
        services.release_device(customer_id=request.auth.device.customer_id, device_id=request.auth.device_id)
        return Response({"code": "logged_out"})


class ReleaseView(APIView):
    def post(self, request, device_id):
        parse(StrictSerializer, request)
        services.release_device(customer_id=request.auth.device.customer_id, device_id=device_id)
        return Response({"code": "device_released"})


def health(request):
    return JsonResponse({"status": "ok", "service": "caishui-accounts", "api_version": 1})
