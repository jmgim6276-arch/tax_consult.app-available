"""Issue #10: explicit local start/reopen/stop/restart regression, no customer writes.

This operates the owned development service on 8787 and leaves it running.
Only counts and boolean preservation results are saved, never credentials.
"""
import hashlib
import json
import sqlite3
import subprocess
import urllib.request
from pathlib import Path


def main():
    repo = Path(__file__).resolve().parent.parent
    state = repo / "build/backend-local"
    credentials = [state / "local-admin.private.json", state / "django-secret.key"]
    before = [hashlib.sha256(path.read_bytes()).digest() for path in credentials]

    def counts():
        database = sqlite3.connect((state / "development.sqlite3").as_uri() + "?mode=ro", uri=True)
        try:
            return [database.execute("SELECT count(*) FROM " + name).fetchone()[0]
                    for name in ("auth_user", "accounts_customer", "accounts_entitlement")]
        finally:
            database.close()

    before_counts = counts()

    def run(script):
        result = subprocess.run(["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
                                 str(repo / "scripts" / script), *(["-NoBrowser"] if script.startswith("start-") else [])],
                                cwd=repo, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                                stderr=subprocess.DEVNULL, timeout=45, creationflags=subprocess.CREATE_NO_WINDOW)
        assert result.returncode == 0, "Local launcher operation failed: " + script

    initial = json.loads((state / "server-process.json").read_text("utf-8-sig"))
    run("start-backend-local.ps1")
    run("start-backend-local.ps1")
    reopened = json.loads((state / "server-process.json").read_text("utf-8-sig"))
    assert initial == reopened, "Repeated launch must reuse the existing service"
    run("stop-backend-local.ps1")
    try:
        urllib.request.urlopen("http://127.0.0.1:8787/health/", timeout=2)
    except OSError:
        stopped = True
    else:
        stopped = False
    # Always restore the user's owned service before reporting a stop failure.
    run("start-backend-local.ps1")
    run("start-backend-local.ps1")
    assert stopped, "Stop must also stop the base-interpreter child"
    with urllib.request.urlopen("http://127.0.0.1:8787/admin/login/", timeout=3) as response:
        assert response.status == 200 and response.headers.get("Referrer-Policy") == "same-origin"
    assert before_counts == counts(), "Customer/account counts changed"
    assert before == [hashlib.sha256(path.read_bytes()).digest() for path in credentials], "Credentials changed"
    result = {"repeat_launch_reuses_service": True, "stop_releases_listener": True,
              "restart_healthy": True, "credentials_preserved": True, "customer_counts_preserved": True,
              "csrf_referrer_policy_preserved": True, "left_running": True}
    target = repo / "build/knowledge-closeout-backend-20260914/local-launcher-regression.json"
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
