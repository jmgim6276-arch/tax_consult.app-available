"""Confirm the customer executable cannot run the old unauthenticated report command."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time


def verify(package: Path, evidence: Path) -> None:
    package = package.resolve()
    evidence = evidence.resolve()
    evidence.mkdir(parents=True, exist_ok=False)
    executable = package / "program" / "caishui-ui-shell.exe"
    workbook = package / "samples" / "synthetic-financial.xlsx"
    report = evidence / "unauthenticated-reports.json"
    if not executable.is_file() or not workbook.is_file():
        raise ValueError("Expected packaged executable and anonymized workbook")
    environment = os.environ.copy()
    environment["QT_QPA_PLATFORM"] = "offscreen"
    process = subprocess.Popen(
        [str(executable), "--verify-install", str(workbook), str(report)],
        cwd=evidence,
        env=environment,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        creationflags=subprocess.CREATE_NO_WINDOW,
    )
    try:
        time.sleep(3)
        if process.poll() is not None:
            raise AssertionError(f"Customer executable exited before login: {process.returncode}")
        if report.exists():
            raise AssertionError("Unauthenticated report command created output")
    finally:
        process.terminate()
        process.wait(timeout=10)
    if report.exists():
        raise AssertionError("Unauthenticated report command created output")
    (evidence / "result.json").write_text(
        json.dumps({"status": "passed", "unauthenticatedReportOutput": False,
                    "scope": "offscreen startup and old CLI bypass only"}, indent=2),
        encoding="utf-8",
    )
    print("Packaged startup stayed at the login gate; no report was generated.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--package", type=Path, required=True)
    parser.add_argument("--evidence", type=Path, required=True)
    args = parser.parse_args()
    verify(args.package, args.evidence)
