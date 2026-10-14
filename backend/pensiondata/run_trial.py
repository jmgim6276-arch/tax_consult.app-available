"""Foreground local trial only; never binds an external interface."""
from django.conf import settings
from django.core.exceptions import ImproperlyConfigured
from config.wsgi import application
from waitress import serve

if not settings.LOCAL or settings.STATE_DIR.name != "pension-trial-72":
    raise ImproperlyConfigured("Use pensiondata/start-trial.ps1 with its isolated state directory")

if __name__ == "__main__":
    serve(application, host="127.0.0.1", port=18772, threads=4,
          max_request_body_size=16 * 1024, clear_untrusted_proxy_headers=True)
