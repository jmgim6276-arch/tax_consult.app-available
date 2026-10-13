"""Finalize an internal Qt UI candidate copied from a verified complete package.

The caller first copies only files listed by the baseline manifest plus START.cmd
to a new candidate directory. This script verifies every unchanged file, replaces
the main EXE, and writes a candidate manifest. It never deletes files or touches
the baseline package. Customer distribution needs a separate acceptance decision.
"""

import argparse
import hashlib
import json
import re
import shutil
from pathlib import Path


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def finalize(baseline, candidate, exe, source_commit, makefile):
    if not re.fullmatch(r"[0-9a-f]{40}", source_commit):
        raise ValueError("source_commit must be a full lowercase Git SHA")
    if not baseline.is_file() or not exe.is_file() or not makefile.is_file():
        raise ValueError("Baseline manifest, built EXE, and Makefile.Release are required")
    if candidate.joinpath("manifest.json").exists():
        raise ValueError("Candidate manifest already exists; preserve the existing package")
    if "-ffloat-store" not in makefile.read_text(encoding="utf-8", errors="replace"):
        raise ValueError("Candidate was not built with the recorded -ffloat-store flag")
    original = json.loads(baseline.read_text(encoding="utf-8"))
    expected = {entry["path"]: entry for entry in original["files"]}
    target_exe = "program/caishui-ui-shell.exe"
    if target_exe not in expected:
        raise ValueError("Baseline manifest has no main executable")
    actual = {path.relative_to(candidate).as_posix() for path in candidate.rglob("*") if path.is_file()}
    if actual != set(expected) | {"START.cmd"}:
        raise ValueError("Candidate files differ from baseline manifest or contain extra data")
    for relative, entry in expected.items():
        if relative == target_exe:
            continue
        path = candidate / relative
        if digest(path) != entry["sha256"].lower():
            raise ValueError("Copied resource differs from baseline: " + relative)
    shutil.copy2(exe, candidate / target_exe)
    candidate_exe = candidate / target_exe
    expected[target_exe]["bytes"] = candidate_exe.stat().st_size
    expected[target_exe]["sha256"] = digest(candidate_exe)
    original["baseSourceCommit"] = original["sourceCommit"]
    original["baseManifestSha256"] = digest(baseline)
    original["sourceCommit"] = source_commit
    original["scope"] = "internal UI redesign candidate; acceptance pending"
    original["cleanWindowsTested"] = False
    original["build"]["basis"] = "U6 Qt 5.9 MinGW release business_engine with -ffloat-store"
    manifest = candidate / "manifest.json"
    manifest.write_text(json.dumps(original, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"candidate": str(candidate), "sourceCommit": source_commit,
                      "manifestSha256": digest(manifest), "exeSha256": expected[target_exe]["sha256"],
                      "files": len(expected)}, ensure_ascii=False))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, required=True)
    parser.add_argument("--candidate", type=Path, required=True)
    parser.add_argument("--exe", type=Path, required=True)
    parser.add_argument("--source-commit", required=True)
    parser.add_argument("--makefile", type=Path, required=True)
    args = parser.parse_args()
    finalize(args.baseline, args.candidate, args.exe, args.source_commit, args.makefile)
