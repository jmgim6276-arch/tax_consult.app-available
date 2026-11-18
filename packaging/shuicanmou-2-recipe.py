"""Assemble an internal complete candidate from the verified immutable1112 archive."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import subprocess
import zipfile

REPO = Path(__file__).resolve().parents[1]
ARCHIVE = Path("C:/Users/22865/Desktop/Caishui-0.4.8.1112/Caishui-0.4.8.1112.zip")
ZIP_SHA = "d9ded865fcd82d3840284109f3283d6914f9cc20c19524f208f4d6fdd50a6dc3"
BASE_SHA = "8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc"
VERSION = "2.0.0.1120"

def sha(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def main():
    parser = argparse.ArgumentParser()
    for key in ("source", "checkpoint", "exe_sha", "launcher_sha", "updater_sha"):
        parser.add_argument("--" + key.replace("_", "-"), required=True)
    for key in ("destination", "evidence", "executable", "launcher", "updater"):
        parser.add_argument("--" + key, required=True, type=Path)
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location("packager", REPO / "scripts/package-unified-tester.py")
    helper = importlib.util.module_from_spec(spec); spec.loader.exec_module(helper)
    destination, evidence = args.destination.resolve(), args.evidence.resolve()
    assert destination != evidence and destination not in evidence.parents and evidence not in destination.parents, "Evidence must be outside the package"
    assert not args.destination.exists() and not args.evidence.exists(), "Never overwrite an earlier package/evidence"
    assert helper.VERSION == VERSION and helper.CHANNEL == "stable"
    assert sha(ARCHIVE) == ZIP_SHA
    assert sha(args.executable) == args.exe_sha and sha(args.launcher) == args.launcher_sha
    assert sha(args.updater)==args.updater_sha
    assert b'CAISHUI_AUTOMATIC_TEST_CACHE' not in args.updater.read_bytes(), 'Never package the fixture helper'
    assert helper.executable_version(args.executable) == helper.executable_version(args.launcher) == VERSION
    assert subprocess.check_output(["git", "rev-parse", args.checkpoint + "^{commit}"], cwd=REPO, text=True).strip() == args.source
    assert not subprocess.check_output(["git", "diff", "--name-only", args.source, "--", "app", "packaging/desktop-launcher.cpp"], cwd=REPO, text=True).strip()
    guide = (REPO / "packaging/shuicanmou-2-guide.txt").read_bytes()
    replacements = {"program/caishui-ui-shell.exe": args.executable.read_bytes(), "财税专家.exe": args.launcher.read_bytes(), "测试说明.txt": guide, "program/social-contribution/regions.json": (REPO / "app/assets/social-contribution/regions.json").read_bytes()}
    with zipfile.ZipFile(ARCHIVE) as archive:
        raw = archive.read("manifest.json"); assert hashlib.sha256(raw).hexdigest() == BASE_SHA
        parent = json.loads(raw); entries = parent["files"]
        names = {e["path"] for e in entries}
        assert len(entries) == len(names) == len({n.casefold() for n in names}) == 6399
        assert set(archive.namelist()) == names | {"manifest.json"}
        assert set(replacements) <= names
        # Validate every original member before creating the candidate.
        for e in entries:
            helper.checked_path(args.destination.resolve(), e["path"])
            payload = archive.read(e["path"])
            assert len(payload) == e["bytes"] and hashlib.sha256(payload).hexdigest() == e["sha256"], e["path"]
        args.destination.mkdir(parents=True); args.evidence.mkdir(parents=True)
        expected = []
        for e in entries:
            payload = replacements[e["path"]] if e["path"] in replacements else archive.read(e["path"])
            output_name = "税参谋2.0.exe" if e["path"] == "财税专家.exe" else e["path"]
            target = helper.checked_path(args.destination.resolve(), output_name)
            target.parent.mkdir(parents=True, exist_ok=True); target.write_bytes(payload)
            expected.append(dict(path=output_name, bytes=len(payload), sha256=hashlib.sha256(payload).hexdigest()))
    updater_name="program/automatic-update.exe"
    updater_payload=args.updater.read_bytes();(args.destination/updater_name).write_bytes(updater_payload)
    expected.append(dict(path=updater_name,bytes=len(updater_payload),sha256=args.updater_sha));names.add(updater_name)
    expected.sort(key=lambda e: e["path"])
    names.remove("财税专家.exe"); names.add("税参谋2.0.exe")
    manifest = dict(parent, productName="税参谋2.0", launcherPath="税参谋2.0.exe", version=VERSION, sourceCommit=args.source, executableSourceCommit=args.source,
        sourceCheckpoint=args.checkpoint, baseManifestSha256=BASE_SHA, baseArchiveSha256=ZIP_SHA,
        launcherSha256=args.launcher_sha, internalOnly=True,
        distributionScope="Issue148 automatic update transition acceptance; no production publication authorized",
        updateMode="automatic-download-install-on-normal-exit", updaterSha256=args.updater_sha,
        serviceIdentityScope="Retained deployed backend67de7e3; schema2 backend2260c67 is undeployed; source review is not live acceptance",
        policyCoverage="User-confirmed actual-base defaults from workbook and scoped city references; legacy rates restored; no nationwide verified policy claim",
        recipeSha256=sha(Path(__file__)), files=expected)
    manifest.pop("liveEvidence", None); manifest.pop("expectedFilesSha256", None)
    manifest_path = args.destination / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding="utf-8")
    for e in expected:
        target = helper.checked_path(args.destination.resolve(), e["path"])
        assert target.stat().st_size == e["bytes"] and sha(target) == e["sha256"]
    assert {p.relative_to(args.destination).as_posix() for p in args.destination.rglob("*") if p.is_file()} == names | {"manifest.json"}
    result = dict(package=str(args.destination), version=VERSION, source=args.source, files=len(expected),
        manifest=sha(manifest_path), executable=args.exe_sha, launcher=args.launcher_sha, passed=True)
    (args.evidence / "assembly.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result))

if __name__ == "__main__":
    main()
