"""Assemble the complete 1126 client from the verified 1123 runtime and contract pages."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import subprocess

from contract_first_pages import read_bundle

REPO = Path(__file__).resolve().parents[1]
BASE_MANIFEST = "9be5f169f47f9cb219273bb0e1e708cc837522033e25ac86bc9f3f0f3b98c642"
FIRST_PAGES = "61952f59f9c486259ead394ec74569ee39464ea4597695d21d6a4db9dcaa8644"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("source", "checkpoint", "exe-sha", "launcher-sha"):
        parser.add_argument("--" + key, required=True)
    for key in ("base-package", "destination", "evidence", "executable", "launcher", "contract-first-pages"):
        parser.add_argument("--" + key, required=True, type=Path)
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location("packager", REPO / "scripts/package-unified-tester.py")
    helper = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(helper)
    destination = args.destination.resolve()
    base = args.base_package.resolve()
    evidence = args.evidence.resolve()
    for left, right in ((base, destination), (base, evidence), (destination, evidence)):
        if left == right or left in right.parents or right in left.parents:
            raise ValueError("Use separate package, base and evidence directories")
    if destination.exists() or evidence.exists():
        raise FileExistsError("Choose a new destination and evidence directory")
    if subprocess.check_output(["git", "rev-parse", args.checkpoint + "^{commit}"], cwd=REPO, text=True).strip() != args.source:
        raise ValueError("Checkpoint does not identify the supplied source")
    subprocess.run(["git", "diff", "--exit-code", args.source, "--", "app", "packaging", "scripts"], cwd=REPO, check=True)
    if helper.VERSION != "2.0.0.1126" or helper.CHANNEL != "stable":
        raise ValueError("Unexpected release configuration")
    for binary, expected in ((args.executable, args.exe_sha), (args.launcher, args.launcher_sha)):
        if helper.sha(binary) != expected or helper.executable_version(binary) != helper.VERSION:
            raise ValueError(f"Wrong build: {binary}")

    raw = (base / "manifest.json").read_bytes()
    if sha(raw) != BASE_MANIFEST or helper.sha(args.contract_first_pages) != FIRST_PAGES:
        raise ValueError("Unexpected base manifest or contract bundle")
    manifest = json.loads(raw)
    pages = read_bundle(args.contract_first_pages, (base / "program/library/index.json").read_bytes())
    entries = manifest["files"]
    base_names = {entry["path"].casefold() for entry in entries}
    if len(entries) != 6400 or len(base_names) != len(entries) or len(pages) != 44 or base_names.intersection(name.casefold() for name in pages):
        raise ValueError("Unexpected file inventory")
    replacements = {
        "program/caishui-ui-shell.exe": args.executable.read_bytes(),
        manifest["launcherPath"]: args.launcher.read_bytes(),
        "测试说明.txt": (REPO / "packaging/shuicanmou-2-guide.txt").read_bytes(),
    }
    if not set(replacements) <= {entry["path"] for entry in entries}:
        raise ValueError("Base lacks a required replacement")
    destination.mkdir(parents=True)
    for entry in entries:
        name = entry["path"]
        data = helper.checked_path(base, name).read_bytes()
        if len(data) != entry["bytes"] or sha(data) != entry["sha256"]:
            raise ValueError(f"Base file changed: {name}")
        data = replacements.get(name, data)
        output = helper.checked_path(destination, name)
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(data)
        entry.update(bytes=len(data), sha256=sha(data))
    for name, data in pages.items():
        target = helper.checked_path(destination, name)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        entries.append(dict(path=name, bytes=len(data), sha256=sha(data)))
    entries.sort(key=lambda entry: entry["path"])
    manifest.update(version=helper.VERSION, sourceCommit=args.source, executableSourceCommit=args.source,
                    sourceCheckpoint=args.checkpoint, baseManifestSha256=BASE_MANIFEST,
                    contractFirstPagesSha256=FIRST_PAGES, launcherSha256=args.launcher_sha,
                    internalOnly=False, distributionScope="stable release candidate for administrator publication",
                    recipeSha256=helper.sha(Path(__file__)))
    manifest_path = destination / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding="utf-8")
    result = dict(package=str(destination), version=helper.VERSION, source=args.source, files=len(entries),
                  manifest=helper.sha(manifest_path), executable=args.exe_sha, launcher=args.launcher_sha,
                  updater=helper.sha(destination / "program/automatic-update.exe"))
    evidence.mkdir(parents=True)
    (evidence / "assembly.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result))


if __name__ == "__main__":
    import sys
    if sys.argv[1:2] in (["stage-managed"], ["seal-managed"]):
        from managed_release import main as managed_main
        managed_main()
    else:
        main()
