"""Issue #10: stage a fresh local account preview from a verified runtime manifest.

No deletions and no customer state collection. This is not a signed release.
The source update manifest was verified by the rehearsal updater; this script
checks its file hashes again and records every staged file.
"""
import argparse
import base64
import hashlib
import json
import shutil
from pathlib import Path


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("runtime", "manifest", "program", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    runtime = args.runtime.resolve()
    output = args.output.resolve()
    if output.exists() or output.is_relative_to(runtime) or runtime.is_relative_to(output):
        raise ValueError("A fresh, separate output directory is required")
    envelope = json.loads(args.manifest.read_text("utf-8"))
    manifest = json.loads(base64.b64decode(envelope["payload"]))
    if manifest["release_id"] != "preview-2":
        raise ValueError("Only the accepted local preview-2 runtime is supported")
    approved = []
    for item in manifest["files"]:
        name = item["path"]
        relative = Path(name)
        if relative.is_absolute() or ".." in relative.parts or ":" in name or "\\" in name:
            raise ValueError("Invalid runtime relative path")
        source = runtime / relative
        if any(part.is_symlink() for part in [source, *source.parents]):
            raise ValueError("Linked runtime files are not allowed")
        if not source.resolve().is_relative_to(runtime) or not source.is_file():
            raise ValueError("Missing or escaping runtime file")
        if source.stat().st_size != item["size"] or digest(source) != item["sha256"]:
            raise ValueError("Runtime differs from the accepted manifest: " + name)
        if name not in {"caishui-ui-shell.exe", "使用说明.txt"}:
            approved.append((source, relative))
    (output / "app").mkdir(parents=True, exist_ok=False)
    for source, relative in approved:
        target = output / "app" / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        assert digest(target) == digest(source)
    shutil.copy2(args.program, output / "app/caishui-ui-shell.exe")
    repo = Path(__file__).resolve().parent.parent
    shutil.copy2(repo / "packaging/account-local-guide.txt", output / "使用说明.txt")
    files = [{"path": p.relative_to(output).as_posix(), "sha256": digest(p), "bytes": p.stat().st_size}
             for p in sorted(output.rglob("*")) if p.is_file()]
    receipt = {"kind": "local-account-verification-only", "customer_release": False,
               "signed": False, "version": "0.3.1.918", "origin": "http://127.0.0.1:8787",
               "runtime_source_release": "preview-2", "source_manifest_sha256": digest(args.manifest),
               "runtime_hashes_verified": True, "file_count": len(files), "files": files}
    (output / "receipt.json").write_text(json.dumps(receipt, ensure_ascii=False, indent=2), encoding="utf-8")
    print(json.dumps({k: v for k, v in receipt.items() if k != "files"}, ensure_ascii=False))


if __name__ == "__main__":
    main()
