"""Stage Issue84 into a new directory; never mutate either source package.

Run after committing the tested app sources. Only the new EXE and the two
documented, hash-verified rollback template copies differ from the base files.
"""
import argparse
import hashlib
import json
import shutil
import subprocess
from pathlib import Path


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--base", type=Path, required=True)
    parser.add_argument("--rollback", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--checkpoint", required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    exe = repo / "build/business-engine/release/caishui-ui-shell.exe"
    source = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=repo, text=True).strip()
    dirty = subprocess.check_output(["git", "status", "--porcelain", "--", "app"], cwd=repo, text=True)
    if dirty:
        raise RuntimeError("Commit the tested application sources before packaging")
    if args.output.exists():
        raise FileExistsError("Use a new directory; packages are never overwritten")
    manifest_path = args.base / "manifest.json"
    if digest(manifest_path) != "c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5":
        raise ValueError("Unexpected base manifest")
    base = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    args.output.mkdir(parents=True)
    files, repairs = [], []
    allowed_repairs = {
        "program/library/templates/费用报销明细单（横版，3行）.xls",
        "program/library/templates/费用报销明细单（竖版，6行）.xls",
    }
    for entry in base["files"]:
        relative = entry["path"]
        destination = (args.output / relative).resolve()
        destination.relative_to(args.output.resolve())
        original = args.base / relative
        actual = digest(original)
        selected = original
        if actual != entry["sha256"] or original.stat().st_size != entry["bytes"]:
            if relative not in allowed_repairs:
                raise ValueError("Unrecognized base drift: " + relative)
            selected = args.rollback / relative
            if digest(selected) != entry["sha256"] or selected.stat().st_size != entry["bytes"]:
                raise ValueError("Rollback template does not match declared baseline: " + relative)
            repairs.append({"path": relative, "baseActualSha256": actual,
                            "copiedFrom": str(selected), "copiedSha256": entry["sha256"]})
        if relative == "program/caishui-ui-shell.exe":
            selected = exe
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(selected, destination)
        files.append({"path": relative, "bytes": destination.stat().st_size,
                      "sha256": digest(destination)})
    # START.cmd is already a declared runtime file. Preserve its exact bytes.
    sample = args.base / "匿名示例.xlsx"
    sample_entry = next(item for item in base["auxiliaryFiles"] if item["path"] == sample.name)
    if digest(sample) != sample_entry["sha256"] or sample.stat().st_size != sample_entry["bytes"]:
        raise ValueError("Unexpected anonymous sample drift")
    shutil.copy2(sample, args.output / sample.name)
    note = ("Issue84 税负率倒算成本独立内部候选；不是统一包验收或客户发行。\n"
            "请用本目录 START.cmd。旧包、其他模块候选与两模板差异原现场均保留。\n"
            "源码：" + source + "\n检查点：" + args.checkpoint + "\n"
            "用户验收待本会话记录并绑定源码、EXE、manifest和PR head。\n")
    (args.output / "税负率倒算成本说明.txt").write_text(note, encoding="utf-8-sig")
    auxiliaries = []
    for path in [args.output / sample.name, args.output / "税负率倒算成本说明.txt"]:
        auxiliaries.append({"path": path.name, "bytes": path.stat().st_size, "sha256": digest(path)})
    manifest = {
        "schemaVersion": 1, "scope": "Issue84 standalone internal tax-cost candidate",
        "issue": "https://github.com/jmgim6276-arch/caishui-suiyue/issues/84",
        "sourceCommit": source, "sourceCheckpoint": args.checkpoint,
        "fixedModuleBase": "11d49319e2e39cd6be86ecff55def5d5366aa50e",
        "baseRuntimeSource": base["sourceCommit"], "baseManifestSha256": digest(manifest_path),
        "build": base["build"], "moduleUserAccepted": False, "userIntegrationAccepted": False,
        "cleanWindowsTested": False, "runtimeVerification": {"status": "pending"},
        "newCopyTemplateRestorations": repairs, "files": files, "auxiliaryFiles": auxiliaries,
    }
    target = args.output / "manifest.json"
    target.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    for entry in files + auxiliaries:
        actual_file = args.output / entry["path"]
        assert actual_file.stat().st_size == entry["bytes"] and digest(actual_file) == entry["sha256"]
    print(json.dumps({"entry": str(args.output / "START.cmd"), "source": source,
                      "manifestSha256": digest(target), "exeSha256": digest(exe),
                      "verifiedFiles": len(files), "verifiedAuxiliaryFiles": len(auxiliaries),
                      "templateRestorations": repairs}, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
