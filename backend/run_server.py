"""Single-host staging entry behind a local HTTPS reverse proxy."""
import os

from config.wsgi import application
from django.conf import settings
from waitress import serve

if __name__ == "__main__":
    if settings.LOCAL:
        raise RuntimeError("Production entry refuses BACKEND_LOCAL")
    port = int(os.getenv("BACKEND_HTTP_PORT", "8788"))
    threads = int(os.getenv("BACKEND_HTTP_THREADS", "8"))
    if not 1024 <= port <= 65535 or not 1 <= threads <= 32:
        raise RuntimeError("Invalid bounded backend port/thread configuration")
    serve(application, host="127.0.0.1", port=port, threads=threads,
          max_request_body_size=16 * 1024, trusted_proxy="127.0.0.1",
          trusted_proxy_count=1,
          trusted_proxy_headers={"x-forwarded-for", "x-forwarded-proto"},
          clear_untrusted_proxy_headers=True)
