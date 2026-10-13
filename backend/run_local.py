"""Loopback WSGI entry; development mode cannot be bound to an external address."""
import os

os.environ["BACKEND_LOCAL"] = "1"

from config.wsgi import application
from waitress import serve

if __name__ == "__main__":
    serve(application, host="127.0.0.1", port=8787, threads=4,
          max_request_body_size=16 * 1024, clear_untrusted_proxy_headers=True)
