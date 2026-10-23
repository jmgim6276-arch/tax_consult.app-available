"""Verify a pinned complete package without running it or rewriting its manifest."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import sys


def sha(path):
    value = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            value.update(block)
    return value.hexdigest()


def inside(root, relative):
    if not isinstance(relative, str) or not relative or "\\" in relative or ":" in relative:
        raise ValueError("invalid-relative-path")
    parts = relative.split("/")
    if PurePosixPath(relative).is_absolute() or any(p in ("", ".", "..") for p in parts):
        raise ValueError("invalid-relative-path")
    path = (root / relative).resolve()
    path.relative_to(root)
    return path


def verify_package(package, expected_source, expected_manifest, expected_exe, repo=None):
    root = Path(package).resolve()
    record = {"checkedAtUtc": datetime.now(timezone.utc).isoformat(), "package": str(root),
              "sourceCommit": None, "manifestSha256": None, "exeSha256": None,
              "declaredFiles": 0, "verifiedFiles": 0, "errors": [],
              "scope": "declared file sizes and SHA256 at this time; no runtime or business acceptance claim"}
    errors = record["errors"]
    try:
        manifest_path = inside(root, "manifest.json")
        record["manifestSha256"] = sha(manifest_path)
        if record["manifestSha256"] != expected_manifest:
            raise ValueError("manifest-identity-mismatch")
        manifest = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
        if not isinstance(manifest, dict) or manifest.get("sourceCommit") != expected_source:
            raise ValueError("runtime-source-mismatch")
        record["sourceCommit"] = manifest["sourceCommit"]
        entries = manifest.get("files")
        if not isinstance(entries, list) or not entries:
            raise ValueError("invalid-file-list")
        record["declaredFiles"] = len(entries)
        seen, valid = set(), []
        for entry in entries:
            if not isinstance(entry, dict):
                errors.append({"error": "invalid-file-entry"})
                continue
            name = entry.get("path")
            try:
                path = inside(root, name)
                if name.casefold() in seen:
                    raise ValueError("duplicate-path")
                seen.add(name.casefold())
                if type(entry.get("bytes")) is not int or entry["bytes"] < 0:
                    raise ValueError("invalid-file-size")
                if not re.fullmatch(r"[0-9a-f]{64}", entry.get("sha256", "")):
                    raise ValueError("invalid-file-hash")
                valid.append((entry, path))
            except (ValueError, TypeError):
                errors.append({"path": name, "error": "invalid-or-duplicate-file-entry"})
        if "program/caishui-ui-shell.exe" not in seen:
            errors.append({"error": "main-executable-not-declared"})

        def check(item):
            entry, path = item
            try:
                if not path.is_file():
                    return {"path": entry["path"], "error": "missing-file"}
                if path.stat().st_size != entry["bytes"]:
                    return {"path": entry["path"], "error": "size-mismatch"}
                if sha(path) != entry["sha256"]:
                    return {"path": entry["path"], "error": "hash-mismatch"}
            except OSError:
                return {"path": entry["path"], "error": "unreadable-file"}
            return None

        with ThreadPoolExecutor(max_workers=8) as pool:
            for result in pool.map(check, valid):
                if result:
                    errors.append(result)
                else:
                    record["verifiedFiles"] += 1
        exe = inside(root, "program/caishui-ui-shell.exe")
        record["exeSha256"] = sha(exe)
        if record["exeSha256"] != expected_exe:
            errors.append({"error": "executable-identity-mismatch"})
        if repo is not None:
            checkpoint = manifest.get("sourceCheckpoint")
            if not isinstance(checkpoint, str) or not checkpoint.startswith("checkpoint/"):
                raise ValueError("missing-runtime-checkpoint")
            ref = "refs/tags/" + checkpoint
            subprocess.run(["git", "check-ref-format", ref], check=True, capture_output=True)
            resolved = subprocess.check_output(["git", "-C", str(repo), "rev-parse", "--verify", ref + "^{commit}"], text=True, stderr=subprocess.PIPE).strip()
            if resolved != expected_source:
                errors.append({"error": "runtime-checkpoint-mismatch"})
        if sha(manifest_path) != expected_manifest:
            errors.append({"error": "manifest-changed-during-verification"})
    except (OSError, ValueError, TypeError, subprocess.SubprocessError) as error:
        errors.append({"error": str(error) if isinstance(error, ValueError) else "invalid-or-unreadable-package"})
    record["passed"] = not errors
    return record


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--package", type=Path, required=True)
    parser.add_argument("--expected-source", required=True)
    parser.add_argument("--expected-manifest", required=True)
    parser.add_argument("--expected-exe", required=True)
    parser.add_argument("--repo", type=Path, help="Also verify the runtime checkpoint against this local repository")
    parser.add_argument("--output", type=Path, help="Write a new receipt outside the package; existing files are preserved")
    args = parser.parse_args()
    for value, length in ((args.expected_source, 40), (args.expected_manifest, 64), (args.expected_exe, 64)):
        if not re.fullmatch(r"[0-9a-f]{%d}" % length, value):
            parser.error("Expected identities must be full lowercase hexadecimal hashes")
    if args.output:
        output = args.output.resolve()
        if output == args.package.resolve() or args.package.resolve() in output.parents or output.exists():
            parser.error("Receipt must be a new file outside the package")
    result = verify_package(args.package, args.expected_source, args.expected_manifest, args.expected_exe, args.repo)
    text = json.dumps(result, ensure_ascii=False, indent=2) + "\n"
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        with args.output.open("x", encoding="utf-8", newline="\n") as stream:
            stream.write(text)
    print(text, end="")
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
