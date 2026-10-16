"""Issue71: copy a complete, verified internal candidate into a new directory.

The two documented reimbursement-template discrepancies may use the rollback
package only when its bytes match the existing baseline manifest exactly.
Neither source package nor its manifest is ever modified.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil


REPAIRABLE = {
    "program/library/templates/费用报销明细单（横版，3行）.xls",
    "program/library/templates/费用报销明细单（竖版，6行）.xls",
}


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def safe_file(root, name):
    path = Path(name)
    if path.is_absolute() or ".." in path.parts or ":" in name or "\\" in name:
        raise ValueError("Unsafe manifest path: " + name)
    result = root / path
    if result.is_symlink() or not result.resolve().is_relative_to(root) or not result.is_file():
        raise ValueError("Missing or escaping file: " + name)
    return result


def stage(args):
    base, rollback, output = args.base.resolve(), args.rollback.resolve(), args.output.resolve()
    if output.exists():
        raise ValueError("Output must be a new directory")
    if not re.fullmatch("[0-9a-f]{40}", args.source_commit):
        raise ValueError("A full frozen source commit is required")
    application = args.application.resolve()
    if not application.is_file() or application.is_symlink():
        raise ValueError("Application must be a regular file")
    baseline_path = base / "manifest.json"
    baseline = json.loads(baseline_path.read_text(encoding="utf-8-sig"))
    sources, repairs, names = {}, [], set()
    for entry in baseline["files"]:
        name = entry["path"]
        if not name.startswith("program/"):
            continue
        if name.casefold() in names:
            raise ValueError("Duplicate manifest path: " + name)
        names.add(name.casefold())
        source = safe_file(base, name)
        actual = digest(source)
        if name == "program/caishui-ui-shell.exe":
            source = application
        elif actual != entry["sha256"].lower() or source.stat().st_size != entry["bytes"]:
            if name not in REPAIRABLE:
                raise ValueError("Unapproved dependency discrepancy: " + name)
            replacement = safe_file(rollback, name)
            if digest(replacement) != entry["sha256"].lower() or replacement.stat().st_size != entry["bytes"]:
                raise ValueError("Rollback dependency does not match baseline manifest: " + name)
            repairs.append({"path": name, "baseActualSha256": actual,
                            "expectedSha256": entry["sha256"], "replacementSource": str(replacement)})
            source = replacement
        sources[name] = (source, digest(application) if name == "program/caishui-ui-shell.exe" else entry["sha256"].lower())
    required = ("caishui-ui-shell.exe", "excel-parser.exe", "pdf-parser.exe", "pdfium.dll",
                "library/index.json", "runtime/python/python.exe", "legacy-ppt.ini")
    if any("program/" + name not in sources for name in required):
        raise ValueError("Incomplete full-product dependencies")
    output.mkdir(parents=True)
    incomplete = output / "STAGING_INCOMPLETE.txt"
    incomplete.write_text("Do not run until package verification completes.\n", encoding="utf-8")
    files = []
    for name, (source, expected_hash) in sources.items():
        target = output / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        actual_hash = digest(target)
        if actual_hash != expected_hash:
            raise ValueError("Dependency changed while copying: " + name)
        files.append({"path": name, "bytes": target.stat().st_size, "sha256": actual_hash})
    launcher = output / "START.cmd"
    launcher.write_bytes(b'@echo off\r\ncd /d "%~dp0program"\r\nstart "" "caishui-ui-shell.exe"\r\n')
    files.append({"path": "START.cmd", "bytes": launcher.stat().st_size, "sha256": digest(launcher)})
    manifest = {"schemaVersion": 1, "scope": "Issue71 internal user trial only",
                "sourceCommit": args.source_commit, "businessBase": "11d49319e2e39cd6be86ecff55def5d5366aa50e",
                "baseSourceCommit": baseline["sourceCommit"], "baseManifestSha256": digest(baseline_path),
                "dependencyRepairs": repairs, "graphicsProfile": "original-delivery", "cleanWindowsTested": False,
                "moduleUserAccepted": False, "files": files}
    (output / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding="utf-8")
    # Check destination bytes again; the copied manifest is the candidate identity.
    for entry in files:
        target = output / entry["path"]
        if target.stat().st_size != entry["bytes"] or digest(target) != entry["sha256"]:
            raise ValueError("Candidate verification failed: " + entry["path"])
    incomplete.unlink()
    print(json.dumps({"files": len(files), "repairs": repairs, "manifestSha256": digest(output / "manifest.json"),
                      "exeSha256": digest(output / "program/caishui-ui-shell.exe")}, ensure_ascii=False))


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    for name in ("base", "rollback", "output", "application"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--source-commit", required=True)
    stage(parser.parse_args())
