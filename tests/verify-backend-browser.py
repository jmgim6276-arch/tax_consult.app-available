"""Issue #10: real HTML form/Origin/CSRF regression, without recording secrets.

Run against the loopback backend with an isolated Edge browser profile.
Reads protected local credentials, logs in, previews (but never applies) a
synthetic account operation, then logs out. No traces, HARs, or screenshots.
"""
import argparse
import json
import sys
from pathlib import Path
from urllib.parse import urlsplit

from playwright.sync_api import sync_playwright


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--base-url", default="http://127.0.0.1:8787")
    parser.add_argument("--credentials-file", required=True, type=Path)
    parser.add_argument("--receipt", required=True, type=Path)
    args = parser.parse_args()
    base = args.base_url.rstrip("/")
    location = urlsplit(base)
    if location.scheme != "http" or location.hostname not in ("127.0.0.1", "localhost") or location.path:
        raise SystemExit("This verification only accepts a loopback HTTP backend")
    credentials = json.loads(args.credentials_file.read_text(encoding="utf-8"))
    result = {"base_url": base, "passed": False, "customer_operation_confirmed": False}
    try:
        with sync_playwright() as playwright:
            browser = playwright.chromium.launch(channel="msedge", headless=True)
            result["browser_version"] = browser.version
            context = browser.new_context()
            page = context.new_page()
            login_url = base + "/admin/login/?next=/admin/"
            response = page.goto(login_url)
            result["referrer_policy"] = response.header_value("referrer-policy")
            page.locator('input[name="username"]').fill(credentials["username"])
            page.locator('input[name="password"]').fill(credentials["password"])
            with page.expect_response(lambda r: r.request.method == "POST" and urlsplit(r.url).path == "/admin/login/") as sent:
                page.locator('input[type="submit"]').click()
            response = sent.value
            result["login_post_status"] = response.status
            result["login_origin"] = response.request.header_value("origin")
            result["csrf_rejected"] = response.status == 403
            assert response.status == 302, "Browser login did not reach the admin redirect"
            page.wait_for_url(base + "/admin/")
            assert result["login_origin"] == base, "Browser did not preserve the same-origin form source"
            assert result["referrer_policy"] == "same-origin", "Unexpected referrer policy"
            response = page.goto(base + "/admin/accounts/customer/")
            assert response.status == 200, "Customer list could not be opened"
            page.goto(base + "/admin/accounts/customer/open-account/")
            assert page.locator('input[name="password"],input[name="password1"],input[name="password2"],input[name="name"],input[name="contact"]').count() == 0
            page.locator('input[name="username"]').fill("13900000002")
            result["phone_only_customer_form"] = True
            with page.expect_response(lambda r: r.request.method == "POST" and urlsplit(r.url).path.endswith("/open-account/")) as preview:
                page.locator('input[type="submit"]').click()
            result["preview_post_status"] = preview.value.status
            result["preview_origin"] = preview.value.request.header_value("origin")
            assert preview.value.status == 200, "Browser admin preview was rejected"
            assert page.locator('input[name="confirmation"]').count() == 1, "Signed preview was not rendered"
            # Do not submit the confirmation: this is an authorization/CSRF check,
            # not permission to create a customer in the user's local database.
            with page.expect_response(lambda r: r.request.method == "POST" and urlsplit(r.url).path == "/admin/logout/") as logout:
                page.locator('form[action$="/logout/"] button').click()
            result["logout_post_status"] = logout.value.status
            assert logout.value.status in (200, 302), "Browser logout was rejected"
            context.close()
            browser.close()
            result["passed"] = True
    except Exception as error:
        # Playwright exception text may include field values. Log only the type.
        result["failure_type"] = type(error).__name__
    args.receipt.parent.mkdir(parents=True, exist_ok=True)
    args.receipt.write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result))
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
