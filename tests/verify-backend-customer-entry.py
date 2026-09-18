"""Issue #10: isolated browser proof of phone-only opening and clear staff/OTP navigation."""
import argparse
import json
import os
import secrets
import socket
import subprocess
import sys
import time
import uuid
from pathlib import Path

from backend_test_support import protect_directory


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--serve", type=int, help=argparse.SUPPRESS)
    parser.add_argument("--no-captures", action="store_true")
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    sys.path.insert(0, str(repo / "backend"))
    if args.serve:
        from config.wsgi import application
        from waitress import serve
        serve(application, host="127.0.0.1", port=args.serve, threads=4, clear_untrusted_proxy_headers=True)
        return
    state = repo / "build/backend-customer-entry" / uuid.uuid4().hex[:12]
    state.mkdir(parents=True)
    protect_directory(state)
    for key in list(os.environ):
        if key.startswith("BACKEND_"):
            del os.environ[key]
    os.environ.update(BACKEND_LOCAL="1", BACKEND_STATE_DIR=str(state), DJANGO_SETTINGS_MODULE="config.settings")
    import django
    django.setup()
    from accounts.models import Customer
    from django.contrib.auth import get_user_model
    from django.core.management import call_command
    from django.db import connections
    from django.urls import reverse
    from django.utils import timezone
    from playwright.sync_api import sync_playwright

    call_command("migrate", interactive=False, verbosity=0)
    password = secrets.token_urlsafe(24)
    get_user_model().objects.create_superuser(username="synthetic-admin", password=password)
    connections.close_all()
    with socket.socket() as probe:
        probe.bind(("127.0.0.1", 0))
        port = probe.getsockname()[1]
    base = f"http://127.0.0.1:{port}"
    server = None
    receipt = {"passed": False, "customer_database_touched": False, "screenshots_contain_only_synthetic_data": True}
    try:
        with (state / "server.log").open("w", encoding="utf-8") as log:
            server = subprocess.Popen([sys.executable, str(Path(__file__).resolve()), "--serve", str(port)],
                stdout=log, stderr=log, creationflags=subprocess.CREATE_NO_WINDOW)
            for _ in range(100):
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=.2):
                        break
                except OSError:
                    time.sleep(.1)
            else:
                raise RuntimeError("Isolated backend startup failed")
            with sync_playwright() as playwright:
                browser = playwright.chromium.launch(channel="msedge", headless=True)
                context = browser.new_context(viewport={"width": 1280, "height": 900}, color_scheme="light")
                page = context.new_page()
                page.goto(base + "/admin/login/")
                page.locator('input[name="username"]').fill("synthetic-admin")
                page.locator('input[name="password"]').fill(password)
                page.locator('input[type="submit"]').click()
                page.wait_for_url(base + "/admin/")
                screenshots = []
                targets = [("home", "/admin/"), ("open-phone", reverse("admin:customer_create")),
                           ("dynamic-code", reverse("admin:otp_totp_totpdevice_changelist")),
                           ("recovery-code", reverse("admin:otp_static_staticdevice_changelist"))]
                for name, url in ([] if args.no_captures else targets):
                    for viewport, width, height in [("desktop", 1280, 900), ("mobile", 390, 844)]:
                        page.set_viewport_size({"width": width, "height": height})
                        assert page.goto(base + url).status == 200
                        if name == "open-phone":
                            assert page.locator('input[name="password"],input[name="password1"],input[name="password2"],input[name="name"],input[name="contact"]').count() == 0
                            assert page.locator('input[name="username"]').count() == 1
                        if name == "home":
                            assert page.get_by_role("link", name="用手机号开户", exact=True).count() == 1
                            assert page.get_by_role("link", name="动态验证码（验证器）", exact=True).count() == 1
                        if name.endswith("code"):
                            assert "不占客户的四台电脑名额" in page.locator("#content").inner_text()
                        assert page.evaluate("document.documentElement.scrollWidth <= innerWidth"), "Unexpected horizontal overflow"
                        image_name = f"{name}-{viewport}.png"
                        page.screenshot(path=str(state / image_name), full_page=True, animations="disabled")
                        screenshots.append(image_name)
                page.set_viewport_size({"width": 1280, "height": 900})
                page.goto(base + reverse("admin:customer_create"))
                page.locator('input[name="username"]').fill("13900000002")
                page.locator('input[type="submit"]').click()
                assert page.locator('input[name="confirmation"]').count() == 1
                page.locator('input[type="submit"]').click()
                page.wait_for_url(base + reverse("admin:accounts_customer_changelist"))
                assert "等待客户设置密码" in page.locator("#content").inner_text()
                receipt["phone_only_opening_and_preview"] = True
                client_password = secrets.token_urlsafe(24)
                data = {"phone": "13900000002", "password": client_password}
                assert context.request.post(base + "/api/v1/auth/register/", data=data).status == 403
                page.get_by_role("link", name="开通 / 续期", exact=True).click()
                now = timezone.localtime()
                page.locator('input[name="starts_at"]').fill((now-timezone.timedelta(hours=1)).strftime("%Y-%m-%dT%H:%M"))
                page.locator('input[name="expires_at"]').fill((now+timezone.timedelta(days=30)).strftime("%Y-%m-%dT%H:%M"))
                page.locator('input[name="modules"][value="smart-tax"]').check()
                page.locator('input[name="reason"]').fill("Synthetic browser verification")
                page.locator('input[type="submit"]').click()
                assert page.locator('input[name="confirmation"]').count() == 1
                page.locator('input[type="submit"]').click()
                page.wait_for_url(base + reverse("admin:accounts_customer_changelist"))
                assert context.request.post(base + "/api/v1/auth/register/", data=data).status == 201
                receipt["customer_sets_own_password_after_operator_grant"] = True
                assert client_password not in page.content() and "argon2$" not in page.content()
                receipt["password_not_in_admin_html"] = True
                receipt["screenshots"] = screenshots
                receipt["browser_version"] = browser.version
                context.close()
                browser.close()
            # Playwright's sync driver uses an event loop. Query Django only
            # after leaving that context, not from its greenlet.
            customer = Customer.objects.get()
            assert customer.user.check_password(client_password)
            receipt["passed"] = True
    except Exception as error:
        # Browser exception messages may contain values. Keep only exception type.
        receipt["failure_type"] = type(error).__name__
    finally:
        if server:
            server.terminate()
            server.wait(timeout=20)
        connections.close_all()
        (state / "receipt.json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    print("Receipt: " + str(state / "receipt.json"))
    return 0 if receipt["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
