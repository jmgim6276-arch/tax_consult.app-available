"""Issue #10: stage a reviewable source-only backend bundle; no deployment side effects."""
import hashlib
import json
import subprocess
import uuid
import zipfile
from pathlib import Path


def main():
    repo = Path(__file__).resolve().parent.parent
    source = repo / "backend"
    output = repo / "build/backend-deployment" / uuid.uuid4().hex[:12]
    output.mkdir(parents=True)
    files = []
    for path in sorted(source.rglob("*")):
        relative = path.relative_to(source)
        if (not path.is_file() or path.is_symlink() or "__pycache__" in relative.parts
                or "tests" in relative.parts or path.suffix not in {".py", ".html", ".md", ".in", ".lock"}):
            continue
        if path.name in {"run_local.py", "bootstrap_local.py"}:
            continue
        files.append(path)
    archive = output / "caishui-backend-source.zip"
    manifest = {"issue": "https://github.com/jmgim6276-arch/caishui-suiyue/issues/10",
                "kind": "source-deployment-candidate", "deployed": False, "signed": False,
                "head": subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=repo, text=True).strip(),
                "includes_working_tree_changes": True,
                "files": [{"path": p.relative_to(repo).as_posix(), "bytes": p.stat().st_size,
                           "sha256": hashlib.sha256(p.read_bytes()).hexdigest()} for p in files]}
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as package:
        for path in files:
            package.write(path, path.relative_to(repo).as_posix())
        package.writestr("release.json", json.dumps(manifest, ensure_ascii=False, indent=2))
    with zipfile.ZipFile(archive) as package:
        assert package.testzip() is None
        for item in manifest["files"]:
            assert hashlib.sha256(package.read(item["path"])).hexdigest() == item["sha256"]
        assert not any(name.endswith((".sqlite3", ".key", ".private.json", ".log")) for name in package.namelist())
    receipt = {"archive": str(archive), "bytes": archive.stat().st_size,
               "sha256": hashlib.sha256(archive.read_bytes()).hexdigest(), "source_files": len(files),
               "archive_hashes_verified": True, "deployed": False}
    (output / "receipt.json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    print(json.dumps(receipt, indent=2))


if __name__ == "__main__":
    main()
