"""Stage Issue73 into a new directory, preserving the existing runtime and drift evidence."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def inside(root, relative):
    path = (root / relative).resolve()
    if not path.is_relative_to(root) or Path(relative).is_absolute():
        raise ValueError("Package path escapes its directory: " + relative)
    return path


def package(args):
    repo = Path(__file__).resolve().parents[1]
    source = subprocess.check_output(["git", "rev-parse", args.source + "^{commit}"], cwd=repo, text=True).strip()
    subprocess.run(["git", "diff", "--exit-code", source, "--", "app"], cwd=repo, check=True)
    if subprocess.check_output(["git", "ls-files", "--others", "--exclude-standard", "app"], cwd=repo):
        raise ValueError("Untracked application sources cannot be packaged")
    baseline, destination = args.baseline.resolve(), args.destination.resolve()
    if destination.exists() or destination.is_relative_to(baseline) or baseline.is_relative_to(destination):
        raise ValueError("Require a new destination separate from the preserved baseline")
    manifest_path = baseline / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    if sha(manifest_path) != "c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5":
        raise ValueError("Unexpected baseline manifest")
    known = {
        "program/library/templates/费用报销明细单（横版，3行）.xls": "48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736",
        "program/library/templates/费用报销明细单（竖版，6行）.xls": "dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73",
    }
    drift = []
    for entry in manifest["files"] + manifest["auxiliaryFiles"]:
        path = inside(baseline, entry["path"])
        actual = sha(path)
        if actual != entry["sha256"] or path.stat().st_size != entry["bytes"]:
            if actual != known.get(entry["path"]) or path.stat().st_size != entry["bytes"]:
                raise ValueError("Unexpected baseline difference: " + entry["path"])
            drift.append({"path": entry["path"], "expectedSha256": entry["sha256"], "actualSha256": actual,
                          "action": "inherited actual bytes; original package and manifest preserved; separate acceptance pending"})
    if len(drift) != 2:
        raise ValueError("Baseline drift changed; re-audit before packaging")
    if not args.exe.is_file():
        raise ValueError("Missing compiled business_engine executable")
    destination.mkdir(parents=True)
    incomplete = destination / "STAGING_INCOMPLETE.txt"
    incomplete.write_text("Staging in progress; do not launch.\n", encoding="utf-8")
    for entry in manifest["files"] + manifest["auxiliaryFiles"]:
        target = inside(destination, entry["path"])
        target.parent.mkdir(parents=True, exist_ok=True)
        # Python bytecode validation depends on source mtimes as well as bytes.
        # Preserve baseline metadata so importing sitecustomize cannot regenerate
        # a declared cache before its dont_write_bytecode setting takes effect.
        shutil.copy2(inside(baseline, entry["path"]), target)
    shutil.copyfile(args.exe, destination / "program/caishui-ui-shell.exe")
    guide = destination / "出资方式评估试用说明.txt"
    guide.write_text(
        f"出资方式评估 Issue73 内部试用候选\n源码：{source}\n检查点：{args.checkpoint}\n"
        "入口：双击本目录 START.cmd，进入智能算税／出资方式评估。\n"
        "本页按货币、债权、实物、无形资产分组选择，输入出资价值（元），计算后直接显示完整原版正文。清空结果保留输入。\n"
        "用户已确认社保／专项弹窗为模板残留，本模块不增加这两个弹窗。用户试用验收待进行。\n"
        "旧九模块验收只属于基线。旧模板两项哈希差异的实际文件原样继承，明细见 manifest.json baselineDrift，相关验收单列待进行。\n"
        "旧统一包和本候选独立保留。回退请运行财税工资_统一整合_20261010_02整目录，不替换单个EXE。\n"
        "干净Windows、生产账号及全部原报告等价未验。旧说明文件只作基线历史资料。\n", encoding="utf-8")
    manifest["scope"] = "internal capital-assessment candidate; Issue73; user acceptance pending"
    manifest["baseRuntimeSource"] = manifest["sourceCommit"]
    manifest["baseManifestSha256"] = sha(manifest_path)
    manifest["baseModuleUserAccepted"] = manifest.get("moduleUserAccepted", False)
    manifest["moduleUserAccepted"] = False
    manifest["capitalAssessmentUserAccepted"] = False
    manifest["userIntegrationAccepted"] = False
    manifest["runtimeVerification"] = "pending"
    manifest["sourceCommit"] = source
    manifest["sourceCheckpoint"] = args.checkpoint
    manifest["fixedModuleBase"] = "11d49319e2e39cd6be86ecff55def5d5366aa50e"
    manifest["baselineDrift"] = drift
    manifest["issue"] = "https://github.com/jmgim6276-arch/caishui-suiyue/issues/73"
    manifest["buildArtifactSha256"] = sha(args.exe)
    manifest["auxiliaryFiles"].append({"path": guide.name})
    for entry in manifest["files"] + manifest["auxiliaryFiles"]:
        path = inside(destination, entry["path"])
        entry["bytes"], entry["sha256"] = path.stat().st_size, sha(path)
    (destination / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    # This marker was created above in the new, verified destination only.
    incomplete.unlink()
    print(json.dumps({"entry": str(destination / "START.cmd"), "sourceCommit": source,
                      "manifestSha256": sha(destination / "manifest.json"), "exeSha256": sha(args.exe),
                      "files": len(manifest["files"]), "auxiliaryFiles": len(manifest["auxiliaryFiles"]),
                      "baselineDrift": drift}, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("baseline", "destination", "exe"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--source", required=True)
    parser.add_argument("--checkpoint", required=True)
    package(parser.parse_args())
