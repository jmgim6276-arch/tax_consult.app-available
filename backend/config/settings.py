"""Issue #10. Fail closed outside explicitly selected loopback development mode."""
import os
import secrets
from pathlib import Path

from django.core.exceptions import ImproperlyConfigured

BASE_DIR = Path(__file__).resolve().parent.parent
LOCAL = os.getenv("BACKEND_LOCAL") == "1"
DEBUG = False
STATE_DIR = Path(os.getenv("BACKEND_STATE_DIR", BASE_DIR.parent / "build/backend-local"))


def secret(name):
    path = os.getenv(name + "_FILE")
    value = Path(path).read_text(encoding="utf-8").strip() if path else os.getenv(name)
    if not value:
        raise ImproperlyConfigured(f"Set {name}_FILE to a protected secret file")
    return value


if LOCAL:
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    secret_path = STATE_DIR / "django-secret.key"
    try:
        with secret_path.open("x", encoding="utf-8") as output:
            output.write(secrets.token_urlsafe(64))
    except FileExistsError:
        pass
    SECRET_KEY = secret_path.read_text(encoding="utf-8").strip()
    ALLOWED_HOSTS = ["127.0.0.1", "localhost", "testserver"]
else:
    SECRET_KEY = secret("BACKEND_SECRET_KEY")
    if len(SECRET_KEY) < 50:
        raise ImproperlyConfigured("BACKEND_SECRET_KEY must contain at least 50 random characters")
    ALLOWED_HOSTS = [v.strip() for v in os.environ["BACKEND_ALLOWED_HOSTS"].split(",")]
    if any(v in ("", "*") for v in ALLOWED_HOSTS):
        raise ImproperlyConfigured("Explicit production hosts required")

if os.getenv("BACKEND_DB_NAME"):
    DATABASES = {"default": {
        "ENGINE": "django.db.backends.postgresql",
        "NAME": os.environ["BACKEND_DB_NAME"],
        "USER": os.environ["BACKEND_DB_USER"],
        "PASSWORD": secret("BACKEND_DB_PASSWORD"),
        "HOST": os.getenv("BACKEND_DB_HOST", "127.0.0.1"),
        "PORT": os.getenv("BACKEND_DB_PORT", "5432"),
        "CONN_MAX_AGE": 60,
        "OPTIONS": {"sslmode": os.getenv("BACKEND_DB_SSLMODE", "verify-full")},
    }}
elif LOCAL:
    DATABASES = {"default": {
        "ENGINE": "django.db.backends.sqlite3", "NAME": STATE_DIR / "development.sqlite3",
        "OPTIONS": {"timeout": 20, "transaction_mode": "IMMEDIATE"},
    }}
else:
    raise ImproperlyConfigured("Production requires PostgreSQL configuration")

INSTALLED_APPS = [
    "django.contrib.admin", "django.contrib.auth", "django.contrib.contenttypes",
    "django.contrib.sessions", "django.contrib.messages", "django.contrib.staticfiles",
    "django_otp", "django_otp.plugins.otp_totp", "django_otp.plugins.otp_static",
    "rest_framework", "accounts.apps.AccountsConfig", "pensiondata.apps.PensionDataConfig",
]
MIDDLEWARE = [
    "django.middleware.security.SecurityMiddleware",
    "accounts.middleware.RequestBoundaryMiddleware",
    "django.contrib.sessions.middleware.SessionMiddleware",
    "django.middleware.common.CommonMiddleware",
    "django.middleware.csrf.CsrfViewMiddleware",
    "django.contrib.auth.middleware.AuthenticationMiddleware",
    "django_otp.middleware.OTPMiddleware",
    "django.contrib.messages.middleware.MessageMiddleware",
    "django.middleware.clickjacking.XFrameOptionsMiddleware",
]
ROOT_URLCONF = "config.urls"
TEMPLATES = [{
    "BACKEND": "django.template.backends.django.DjangoTemplates",
    "DIRS": [BASE_DIR / "templates"], "APP_DIRS": True,
    "OPTIONS": {"context_processors": [
        "django.template.context_processors.request", "django.contrib.auth.context_processors.auth",
        "django.contrib.messages.context_processors.messages",
    ]},
}]
WSGI_APPLICATION = "config.wsgi.application"
DEFAULT_AUTO_FIELD = "django.db.models.BigAutoField"
LANGUAGE_CODE = "zh-hans"
TIME_ZONE = "Asia/Shanghai"
USE_TZ = True
STATIC_URL = "/static/"
STATIC_ROOT = STATE_DIR / "static"
PASSWORD_HASHERS = [
    "django.contrib.auth.hashers.Argon2PasswordHasher",
    "django.contrib.auth.hashers.PBKDF2PasswordHasher",
]
AUTH_PASSWORD_VALIDATORS = [
    {"NAME": "django.contrib.auth.password_validation.UserAttributeSimilarityValidator"},
    {"NAME": "django.contrib.auth.password_validation.MinimumLengthValidator", "OPTIONS": {"min_length": 12}},
    {"NAME": "django.contrib.auth.password_validation.CommonPasswordValidator"},
    {"NAME": "django.contrib.auth.password_validation.NumericPasswordValidator"},
]
REST_FRAMEWORK = {
    "DEFAULT_AUTHENTICATION_CLASSES": ["accounts.authentication.AccessAuthentication"],
    "DEFAULT_PERMISSION_CLASSES": ["rest_framework.permissions.IsAuthenticated"],
    "DEFAULT_RENDERER_CLASSES": ["rest_framework.renderers.JSONRenderer"],
    "DEFAULT_PARSER_CLASSES": ["rest_framework.parsers.JSONParser"],
    "EXCEPTION_HANDLER": "accounts.api.exception_handler",
    "UNAUTHENTICATED_USER": None,
}
DATA_UPLOAD_MAX_MEMORY_SIZE = 16 * 1024
DATA_UPLOAD_MAX_NUMBER_FIELDS = 40
SESSION_COOKIE_HTTPONLY = True
SESSION_COOKIE_SAMESITE = "Strict"
SESSION_COOKIE_AGE = 8 * 3600
SESSION_EXPIRE_AT_BROWSER_CLOSE = True
SESSION_COOKIE_SECURE = not LOCAL
CSRF_COOKIE_SECURE = not LOCAL
CSRF_COOKIE_SAMESITE = "Strict"
SECURE_SSL_REDIRECT = not LOCAL
SECURE_HSTS_SECONDS = 31536000 if not LOCAL else 0
SECURE_HSTS_INCLUDE_SUBDOMAINS = False
SECURE_CONTENT_TYPE_NOSNIFF = True
# HTML POSTs under no-referrer send Origin: null in browsers, which Django
# correctly rejects. Preserve same-origin form provenance without sending
# admin URLs to other sites (Issue #10, browser CSRF regression).
SECURE_REFERRER_POLICY = "same-origin"
X_FRAME_OPTIONS = "DENY"
if os.getenv("BACKEND_TRUST_PROXY") == "1":
    SECURE_PROXY_SSL_HEADER = ("HTTP_X_FORWARDED_PROTO", "https")
CSRF_TRUSTED_ORIGINS = ["https://" + host for host in ALLOWED_HOSTS] if not LOCAL else []
ACCESS_SECONDS = 900
SESSION_DAYS = 30
DEVICE_LIMIT = 4
ADMIN_MFA_REQUIRED = not LOCAL
# A signed offline licence is deliberately not issued until the policy is agreed.
OFFLINE_LICENSE_ENABLED = False
