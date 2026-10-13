"""Issue #10: transactional account operations, independent of HTTP and local finance."""
import hashlib
import hmac
import json
import re
import secrets
from datetime import timedelta

from django.conf import settings
from django.contrib.auth import get_user_model
from django.contrib.auth.hashers import check_password, make_password
from django.contrib.auth.password_validation import validate_password
from django.core.exceptions import PermissionDenied, ValidationError
from django.db import IntegrityError, transaction
from django.utils import timezone

from .models import (
    MODULES,
    Activation,
    AdminOperation,
    ClientSession,
    Customer,
    Device,
    Entitlement,
    Receipt,
    RefreshToken,
    SecurityEvent,
)


class ServiceError(Exception):
    def __init__(self, code, status=400):
        self.code, self.status = code, status
        super().__init__(code)


PHONE_PATTERN = r"1[3-9][0-9]{9}"


def valid_phone(value):
    return isinstance(value, str) and re.fullmatch(PHONE_PATTERN, value) is not None


def digest(value):
    return hashlib.sha256(value.encode("utf-8")).hexdigest()


def require_operator(actor):
    if not (actor and actor.is_active and actor.is_staff and actor.has_perm("accounts.operate_customers")):
        raise PermissionDenied


def snapshot(entitlement):
    return {
        "starts_at": entitlement.starts_at.isoformat() if entitlement.starts_at else None,
        "expires_at": entitlement.expires_at.isoformat() if entitlement.expires_at else None,
        "modules": entitlement.modules, "revision": entitlement.revision,
        "device_limit": settings.DEVICE_LIMIT,
    }


def entitlement_status(customer, entitlement, now=None):
    now = now or timezone.now()
    if not customer.enabled or not customer.user.is_active:
        return "account_disabled"
    if not entitlement.starts_at or not entitlement.modules:
        return "not_granted"
    if now < entitlement.starts_at:
        return "not_started"
    if now >= entitlement.expires_at:
        return "expired"
    return "active"


def locked_customer(customer_id):
    # Always lock the parent first. All device allocation and revocation paths
    # use this order; counting without this lock can issue a fifth licence.
    return Customer.objects.select_for_update().get(pk=customer_id)


def operation(actor, customer, operation_id, action, payload):
    fingerprint = digest(json.dumps({"actor": actor.pk, "customer": str(customer.pk),
                                     "action": action, "payload": payload}, sort_keys=True))
    previous = AdminOperation.objects.filter(pk=operation_id).first()
    if previous and previous.payload_digest != fingerprint:
        raise ServiceError("operation_conflict", 409)
    return previous, fingerprint


@transaction.atomic
def create_customer(*, actor, operation_id, username, name="", contact=""):
    require_operator(actor)
    # Phone-only operator form; preserve explicitly supplied historical metadata.
    name = name or username
    # Stable operation id also covers a lost response after a successful create.
    old = AdminOperation.objects.filter(pk=operation_id).select_related("customer__user").first()
    payload = {"username": username, "name": name, "contact": contact}
    if old:
        operation(actor, old.customer, operation_id, "create", payload)
        return old.customer
    if not valid_phone(username):
        raise ServiceError("invalid_phone")
    try:
        with transaction.atomic():
            user = get_user_model().objects.create_user(username=username, password=None)
            customer = Customer.objects.create(user=user, name=name, contact=contact)
            Entitlement.objects.create(customer=customer)
            _, fingerprint = operation(actor, customer, operation_id, "create", payload)
            AdminOperation.objects.create(id=operation_id, customer=customer, actor=actor,
                                          action="create", payload_digest=fingerprint,
                                          after={"enabled": True}, reason="人工开户")
    except IntegrityError:
        raise ServiceError("account_or_operation_exists", 409) from None
    return customer


@transaction.atomic
def grant(*, actor, customer_id, operation_id, starts_at, expires_at, modules,
          expected_revision, reason, receipt_reference="", amount=None):
    require_operator(actor)
    if starts_at >= expires_at or not modules or len(set(modules)) != len(modules):
        raise ServiceError("invalid_entitlement")
    if set(modules) - {key for key, _ in MODULES} or not reason.strip():
        raise ServiceError("invalid_entitlement")
    if bool(receipt_reference) != (amount is not None) or (amount is not None and amount <= 0):
        raise ServiceError("invalid_receipt")
    customer = locked_customer(customer_id)
    entitlement = Entitlement.objects.get(customer=customer)
    payload = {"starts_at": starts_at.isoformat(), "expires_at": expires_at.isoformat(),
               "modules": sorted(modules), "expected_revision": expected_revision,
               "reason": reason, "reference": receipt_reference, "amount": str(amount)}
    old, fingerprint = operation(actor, customer, operation_id, "grant", payload)
    if old:
        return old
    if entitlement.revision != expected_revision:
        raise ServiceError("stale_entitlement_preview", 409)
    before = snapshot(entitlement)
    entitlement.starts_at, entitlement.expires_at = starts_at, expires_at
    entitlement.modules = sorted(modules)
    entitlement.revision += 1
    try:
        with transaction.atomic():
            entitlement.save()
            record = AdminOperation.objects.create(
                id=operation_id, customer=customer, actor=actor, action="grant",
                payload_digest=fingerprint, before=before, after=snapshot(entitlement), reason=reason,
            )
            if receipt_reference:
                Receipt.objects.create(reference=receipt_reference, amount=amount, operation=record)
    except IntegrityError:
        raise ServiceError("receipt_or_operation_exists", 409) from None
    return record


@transaction.atomic
def set_enabled(*, actor, customer_id, operation_id, enabled, reason):
    require_operator(actor)
    customer = locked_customer(customer_id)
    old, fingerprint = operation(actor, customer, operation_id, "status", {"enabled": enabled, "reason": reason})
    if old:
        return old
    before = {"enabled": customer.enabled}
    customer.enabled = enabled
    customer.save(update_fields=["enabled"])
    if not enabled:
        ClientSession.objects.filter(device__customer=customer, revoked_at=None).update(revoked_at=timezone.now())
    return AdminOperation.objects.create(id=operation_id, customer=customer, actor=actor, action="status",
                                         payload_digest=fingerprint, before=before,
                                         after={"enabled": enabled}, reason=reason)


@transaction.atomic
def issue_activation(*, actor, customer_id, operation_id, reason):
    require_operator(actor)
    customer = locked_customer(customer_id)
    old, fingerprint = operation(actor, customer, operation_id, "activation", {"reason": reason})
    if old:
        raise ServiceError("activation_already_issued", 409)
    now = timezone.now()
    Activation.objects.filter(customer=customer, consumed_at=None).update(consumed_at=now)
    ClientSession.objects.filter(device__customer=customer, revoked_at=None).update(revoked_at=now)
    customer.user.set_unusable_password()
    customer.user.save(update_fields=["password"])
    customer.activated_at = None
    customer.save(update_fields=["activated_at"])
    token = secrets.token_urlsafe(32)
    Activation.objects.create(digest=digest(token), customer=customer, expires_at=now + timedelta(hours=24))
    AdminOperation.objects.create(id=operation_id, customer=customer, actor=actor, action="activation",
                                  payload_digest=fingerprint, after={"previous_sessions_revoked": True}, reason=reason)
    return token


def register(*, phone, password):
    """Claim a manually opened phone once; never create/grant/reset an account."""
    if not valid_phone(phone):
        raise ServiceError("invalid_phone")
    candidate = Customer.objects.filter(user__username=phone).values_list("pk", flat=True).first()
    if not candidate:
        raise ServiceError("registration_not_available", 403)
    with transaction.atomic():
        customer = locked_customer(candidate)
        if customer.user.is_staff or entitlement_status(customer, Entitlement.objects.get(customer=customer)) != "active":
            raise ServiceError("registration_not_available", 403)
        if customer.activated_at or customer.user.has_usable_password():
            raise ServiceError("already_registered", 409)
        # Password reset removes the password and activated_at. A registration
        # must never bypass the operator-issued reset credential, even expired.
        if Activation.objects.filter(customer=customer).exists():
            raise ServiceError("reset_required", 409)
        try:
            validate_password(password, customer.user)
        except ValidationError:
            raise ServiceError("weak_password") from None
        customer.user.set_password(password)
        customer.user.save(update_fields=["password"])
        customer.activated_at = timezone.now()
        customer.save(update_fields=["activated_at"])
        SecurityEvent.objects.create(customer=customer, code="account_registered")


def activate(token, password, phone=None):
    candidate = Activation.objects.filter(pk=digest(token)).values_list("customer_id", flat=True).first()
    if not candidate:
        raise ServiceError("invalid_activation", 401)
    with transaction.atomic():
        customer = locked_customer(candidate)
        record = Activation.objects.select_for_update().get(pk=digest(token))
        now = timezone.now()
        if (record.consumed_at or now >= record.expires_at or not customer.enabled or not customer.user.is_active
                or (phone is not None and customer.user.username != phone)):
            raise ServiceError("invalid_activation", 401)
        try:
            validate_password(password, customer.user)
        except ValidationError:
            raise ServiceError("weak_password") from None
        customer.user.set_password(password)
        customer.user.save(update_fields=["password"])
        customer.activated_at = now
        customer.save(update_fields=["activated_at"])
        record.consumed_at = now
        record.save(update_fields=["consumed_at"])
        SecurityEvent.objects.create(customer=customer, code="account_activated")


def tokens(session, now):
    access, refresh = secrets.token_urlsafe(32), secrets.token_urlsafe(32)
    session.access_digest = digest(access)
    session.access_expires_at = min(now + timedelta(seconds=settings.ACCESS_SECONDS), session.expires_at)
    session.save()
    RefreshToken.objects.create(digest=digest(refresh), session=session)
    return {"access_token": access, "refresh_token": refresh, "token_type": "Bearer",
            "expires_in": max(0, int((session.access_expires_at - now).total_seconds())),
            "server_time": now.isoformat(), "device_id": str(session.device_id)}


def login(*, username, password, installation_id, device_secret, device_name, client_version):
    user = get_user_model().objects.filter(username=username).first()
    if user is None:
        make_password(password)  # Keep the missing-user path at the password-hash cost.
        raise ServiceError("invalid_credentials", 401)
    if not check_password(password, user.password) or not user.is_active or user.is_staff:
        raise ServiceError("invalid_credentials", 401)
    customer_id = Customer.objects.filter(user=user).values_list("pk", flat=True).first()
    if not customer_id:
        raise ServiceError("invalid_credentials", 401)
    checked_password = user.password
    with transaction.atomic():
        customer = locked_customer(customer_id)
        # A concurrent reset/disable may occur during the expensive password check.
        if not customer.enabled or not customer.user.is_active or customer.user.password != checked_password:
            raise ServiceError("invalid_credentials", 401)
        status = entitlement_status(customer, Entitlement.objects.get(customer=customer))
        if status != "active":
            raise ServiceError(status, 403)
        now = timezone.now()
        device = Device.objects.filter(customer=customer, installation_id=installation_id).first()
        if device and not hmac.compare_digest(device.secret_digest, digest(device_secret)):
            raise ServiceError("device_identity_mismatch", 403)
        if device is None or device.released_at is not None:
            if Device.objects.filter(customer=customer, released_at=None).count() >= settings.DEVICE_LIMIT:
                raise ServiceError("device_limit_reached", 409)
        if device is None:
            device = Device(customer=customer, installation_id=installation_id, secret_digest=digest(device_secret))
        device.label, device.client_version = device_name, client_version
        device.last_seen_at, device.released_at = now, None
        device.save()
        ClientSession.objects.filter(device=device, revoked_at=None).update(revoked_at=now)
        session = ClientSession(device=device, expires_at=now + timedelta(days=settings.SESSION_DAYS))
        result = tokens(session, now)
        SecurityEvent.objects.create(customer=customer, code="login_succeeded")
        return result


def session_valid(session, now):
    customer = session.device.customer
    return (not session.revoked_at and session.expires_at > now and not session.device.released_at
            and customer.enabled and customer.user.is_active)


def refresh(token):
    candidate = RefreshToken.objects.filter(pk=digest(token)).values(
        "session_id", "session__device__customer_id").first()
    if not candidate:
        raise ServiceError("invalid_session", 401)
    replay = False
    with transaction.atomic():
        customer = locked_customer(candidate["session__device__customer_id"])
        session = ClientSession.objects.select_for_update().select_related("device__customer__user").get(pk=candidate["session_id"])
        record = RefreshToken.objects.select_for_update().get(pk=digest(token))
        now = timezone.now()
        if record.consumed_at:
            session.revoked_at = now
            session.save(update_fields=["revoked_at"])
            SecurityEvent.objects.create(customer=customer, code="refresh_replay")
            replay = True
        elif not session_valid(session, now):
            raise ServiceError("invalid_session", 401)
        else:
            record.consumed_at = now
            record.save(update_fields=["consumed_at"])
            result = tokens(session, now)
    # Raising inside atomic would roll back the replay revocation.
    if replay:
        raise ServiceError("invalid_session", 401)
    return result


@transaction.atomic
def release_device(*, customer_id, device_id, actor=None, operation_id=None, reason=""):
    if actor is not None:
        require_operator(actor)
    customer = locked_customer(customer_id)
    device = Device.objects.filter(customer=customer, pk=device_id).first()
    if not device:
        raise ServiceError("device_not_found", 404)
    if actor:
        old, fingerprint = operation(actor, customer, operation_id, "release", {"device_id": str(device_id), "reason": reason})
        if old:
            return
    now = timezone.now()
    if device.released_at is None:
        device.released_at = now
        device.save(update_fields=["released_at"])
    ClientSession.objects.filter(device=device, revoked_at=None).update(revoked_at=now)
    if actor:
        AdminOperation.objects.create(id=operation_id, customer=customer, actor=actor, action="release",
                                      payload_digest=fingerprint, after={"device_id": str(device_id)}, reason=reason)
    else:
        SecurityEvent.objects.create(customer=customer, code="device_released")
