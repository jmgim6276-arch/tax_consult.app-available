"""Optional Windows end-to-end test against the actual Qt/WinHTTP client."""
import os
import json
from pathlib import Path
import subprocess
import tempfile
from unittest import skipUnless

from django.contrib.auth.models import User
from django.test import LiveServerTestCase

from pensiondata.models import PensionBase
from pensiondata.services import canonical, digest, draft_entries, publish


@skipUnless(os.getenv("PENSION_DESKTOP_TEST_EXE"), "Set the compiled Issue70 Qt test executable for desktop integration")
class DesktopContractTests(LiveServerTestCase):
    def setUp(self):
        actor = User.objects.create_superuser("synthetic-desktop-publisher", password="synthetic-test-only-password")
        PensionBase.objects.create(region="liaoning-shenyang", base_year=2025, amount="3456.78", source="匿名跨端合同样例")
        publish(actor, "匿名跨端样例", digest(canonical(draft_entries())))

    def run_desktop(self, mode):
        executable = Path(os.environ["PENSION_DESKTOP_TEST_EXE"]).resolve()
        with tempfile.TemporaryDirectory(prefix="pension-contract-") as directory:
            environment = os.environ.copy()
            environment.update(QT_QPA_PLATFORM="offscreen", SYY_PENSION_TEST_ORIGIN=self.live_server_url.replace("localhost", "127.0.0.1"),
                               SYY_PENSION_TEST_MODE=mode, SYY_PENSION_CACHE_FILE=str(Path(directory) / "published.json"))
            environment.pop("SYY_RETIREMENT_CAPTURE_DIR", None)
            result = subprocess.run([str(executable), "dataUpdateFromServer"], cwd=executable.parent, env=environment,
                                    stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=45)
            self.assertEqual(result.returncode, 0, result.stdout.decode("utf-8", errors="replace"))

    def test_published_data_updates_desktop_and_offline_preserves_cache(self):
        self.run_desktop("normal")

    def test_changed_input_rejects_late_data(self):
        self.run_desktop("stale")

    def test_leaving_page_rejects_late_data(self):
        self.run_desktop("leave")

    @skipUnless(os.getenv("PENSION_ADMIN_BROWSER") == "1", "Set PENSION_ADMIN_BROWSER=1 with the pinned browser test environment")
    def test_actual_admin_browser_edits_draft_then_confirms_publication(self):
        from playwright.sync_api import sync_playwright
        from pensiondata.models import Publication
        key = PensionBase.objects.get(region="liaoning-shenyang").pk
        initial_version = Publication.objects.get().pk
        with sync_playwright() as playwright:
            browser = playwright.chromium.launch(channel="msedge", headless=True)
            try:
                page = browser.new_page(viewport={"width": 1248, "height": 828})
                page.goto(self.live_server_url + "/admin/login/")
                page.locator("#id_username").fill("synthetic-desktop-publisher")
                page.locator("#id_password").fill("synthetic-test-only-password")
                page.locator('input[type="submit"]').click()
                page.wait_for_url(self.live_server_url + "/admin/")
                page.goto(self.live_server_url + f"/admin/pensiondata/pensionbase/{key}/change/")
                page.locator("#id_amount").fill("4567.89")
                page.locator('input[name="_save"]').click()
                page.wait_for_url(self.live_server_url + "/admin/pensiondata/pensionbase/")
                before = page.request.get(self.live_server_url + "/api/v1/pension/latest/").json()
                self.assertEqual(json.loads(before["payload"])["entries"][0]["amount"], "3456.78")
                self.assertEqual(json.loads(before["payload"])["version"], initial_version)
                page.get_by_text("核对并发布全部草稿", exact=True).click()
                self.assertIn("4567.89", page.locator("#content form table").inner_text())
                page.locator("#id_reason").fill("匿名浏览器确认发布")
                page.get_by_role("button", name="确认发布新版本", exact=True).click()
                page.wait_for_url("**/admin/pensiondata/publication/*/change/")
                latest = page.request.get(self.live_server_url + "/api/v1/pension/latest/").json()
                self.assertEqual(json.loads(latest["payload"])["entries"][0]["amount"], "4567.89")
                self.assertGreater(json.loads(latest["payload"])["version"], initial_version)
                self.assertEqual(page.locator('input[name="_save"]').count(), 0)
            finally:
                browser.close()
        self.assertEqual(Publication.objects.count(), 2)
