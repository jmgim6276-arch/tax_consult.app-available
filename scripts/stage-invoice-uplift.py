"""Stage one internal invoice-uplift candidate without changing existing packages."""
import argparse
import hashlib
import json
import re
import shutil
import subprocess
from pathlib import Path


def sha(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def child(root, relative):
    path = (root / relative).resolve()
    path.relative_to(root)
    return path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--base-package", type=Path, required=True)
    parser.add_argument("--rollback-package", type=Path, required=True)
    parser.add_argument("--executable", type=Path, required=True)
    parser.add_argument("--destination", type=Path, required=True)
    parser.add_argument("--source-commit", required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    base = args.base_package.resolve()
    rollback = args.rollback_package.resolve()
    destination = args.destination.resolve()
    executable = args.executable.resolve()
    if destination.exists():
        raise RuntimeError("Destination exists; preserve it and use a new candidate directory")
    git = lambda *parts: subprocess.check_output(["git", "-C", str(repo), *parts], text=True).strip()
    source_checkpoint = git("describe", "--exact-match", args.source_commit)
    if not source_checkpoint.startswith("checkpoint/"):
        raise RuntimeError("Runtime source must resolve to its exact checkpoint tag")
    if git("status", "--porcelain", "--", "app"):
        raise RuntimeError("Commit the exact application inputs before staging")
    if git("rev-parse", "HEAD:app") != git("rev-parse", args.source_commit + ":app"):
        raise RuntimeError("Runtime source does not match the application tree")
    makefile = executable.parent.parent / "Makefile.Release"
    flags = next(line.strip() for line in makefile.read_text().splitlines() if line.startswith("CXXFLAGS"))
    if re.search(r"(^|\s)-ffloat-store(\s|$)", flags) or not re.search(r"(^|\s)-O2(\s|$)", flags):
        raise RuntimeError("Expected approved Release -O2 profile without global -ffloat-store")

    manifest_path = base / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    known = {
        "program/library/templates/费用报销明细单（横版，3行）.xls":
            "48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736",
        "program/library/templates/费用报销明细单（竖版，6行）.xls":
            "dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73",
    }
    chosen = {}
    repairs = []
    for entry in manifest["files"] + manifest.get("auxiliaryFiles", []):
        relative = entry["path"]
        source = child(base, relative)
        actual = sha(source)
        if actual != entry["sha256"] or source.stat().st_size != entry["bytes"]:
            if relative not in known or actual != known[relative]:
                raise RuntimeError("Unrecognized base discrepancy: " + relative)
            replacement = child(rollback, relative)
            if sha(replacement) != entry["sha256"] or replacement.stat().st_size != entry["bytes"]:
                raise RuntimeError("Rollback source does not match the declared original: " + relative)
            repairs.append(dict(path=relative, baseActualSha256=actual,
                                baseDeclaredSha256=entry["sha256"],
                                candidateSourcePackage=str(rollback),
                                candidateSourceSha256=sha(replacement),
                                scope="replacement in this new candidate only; existing packages unchanged"))
            source = replacement
        chosen[relative] = source

    destination.mkdir(parents=True)
    for relative, source in chosen.items():
        target = child(destination, relative)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    shutil.copy2(executable, child(destination, "program/caishui-ui-shell.exe"))

    entries = []
    for entry in manifest["files"]:
        path = child(destination, entry["path"])
        digest = sha(path)
        if entry["path"] != "program/caishui-ui-shell.exe" and digest != entry["sha256"]:
            raise RuntimeError("Candidate inherited file mismatch: " + entry["path"])
        entries.append(dict(path=entry["path"], bytes=path.stat().st_size, sha256=digest))
    auxiliary = []
    for entry in manifest.get("auxiliaryFiles", []):
        path = child(destination, entry["path"])
        auxiliary.append(dict(path=entry["path"], bytes=path.stat().st_size, sha256=sha(path)))
    readme = destination / "开票加点测算-试用说明.txt"
    readme.write_text(
        "开票加点测算内部候选；用户尚未验收。\n"
        "入口：START.cmd → 智能算税 → 开票加点测算。\n"
        "检查蓝白布局、固定元、行业毛利率参考弹窗确认/取消、完整同屏结果和切页返回。\n"
        "源码：" + args.source_commit + "\n"
        "任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/74\n"
        "新包两份报销模板取自完整回退包并匹配原声明哈希；原包差异保留，见manifest。\n"
        "干净Windows、生产账号和全报告等价未验；本目录不是客户发行包。\n",
        encoding="utf-8")
    auxiliary.append(dict(path=readme.name, bytes=readme.stat().st_size, sha256=sha(readme)))
    candidate = dict(
        schemaVersion=1, scope="internal invoice-uplift UI candidate; user acceptance pending",
        issue="https://github.com/jmgim6276-arch/caishui-suiyue/issues/74",
        sourceCommit=args.source_commit,
        sourceCheckpoint=source_checkpoint,
        fixedModuleBase="11d49319e2e39cd6be86ecff55def5d5366aa50e",
        baseRuntimeSource=manifest["sourceCommit"], baseManifestSha256=sha(manifest_path),
        baseResourceManifestSha256=manifest["baseResourceManifestSha256"],
        baseModuleSources=manifest.get("moduleSources", {}),
        moduleSources={"invoice-uplift": args.source_commit},
        baseModuleUserAccepted=manifest.get("moduleUserAccepted", False),
        moduleUserAccepted=False, userIntegrationAccepted=False,
        cleanWindowsTested=False, fullReportParityTested=False,
        inheritedBaseDiscrepancies=repairs,
        build=dict(compiler="Qt 5.9 / MinGW 5.3.0 i686", configuration="Release business_engine",
                   flags=flags, artifact="build/business-engine/release/caishui-ui-shell.exe"),
        graphicsProfile="raster-widgets",
        runtimeVerification=dict(status="pending", userAcceptance="pending"),
        files=entries, auxiliaryFiles=auxiliary)
    target_manifest = destination / "manifest.json"
    target_manifest.write_text(json.dumps(candidate, ensure_ascii=False, indent=2)+"\n", encoding="utf-8")
    print(json.dumps(dict(destination=str(destination), sourceCommit=args.source_commit,
                          files=len(entries), auxiliaryFiles=len(auxiliary),
                          restoredOnlyInCandidate=len(repairs), manifestSha256=sha(target_manifest),
                          executableSha256=sha(child(destination, "program/caishui-ui-shell.exe"))),
                     ensure_ascii=False))


if __name__ == "__main__":
    main()
