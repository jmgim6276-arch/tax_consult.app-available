"""Issue69: assemble a new complete internal candidate without altering its source package."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def digest(path):
    with path.open("rb") as stream:
        result = hashlib.sha256()
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(block)
        return result.hexdigest()


def record(root, path):
    return {"path": path.relative_to(root).as_posix(), "bytes": path.stat().st_size, "sha256": digest(path)}


def child(root, relative):
    path = (root / relative).resolve()
    if root not in path.parents:
        raise ValueError("Manifest path leaves package: " + relative)
    return path


parser = argparse.ArgumentParser()
parser.add_argument("source_package", type=Path)
parser.add_argument("candidate", type=Path)
parser.add_argument("source_commit")
parser.add_argument("checkpoint")
args = parser.parse_args()
repo = Path(__file__).resolve().parents[1]
source = args.source_package.resolve()
target = args.candidate.resolve()
if target.exists():
    raise SystemExit("Candidate already exists; preserve it and choose a new path")
if source in target.parents:
    raise SystemExit("The candidate must not be created inside the preserved source package")
if subprocess.check_output(["git", "status", "--porcelain", "--untracked-files=all", "--", "app"], cwd=repo):
    raise SystemExit("Freeze all application sources before packaging")
if subprocess.check_output(["git", "diff", args.source_commit, "--", "app", "*.cpp", "*.h"], cwd=repo):
    raise SystemExit("Runtime source differs from the frozen source commit")
manifest_path = source / "manifest.json"
old_digest = digest(manifest_path)
if old_digest != "c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5":
    raise SystemExit("Source package manifest identity changed")
old = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
known = {
    "program/library/templates/费用报销明细单（横版，3行）.xls": "48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736",
    "program/library/templates/费用报销明细单（竖版，6行）.xls": "dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73",
}
differences = []
for item in old["files"]:
    path = child(source, item["path"])
    actual = digest(path)
    if path.stat().st_size != item["bytes"]:
        raise SystemExit("Source length changed: " + item["path"])
    if actual != item["sha256"]:
        if known.get(item["path"]) != actual:
            raise SystemExit("Unexpected source difference: " + item["path"])
        differences.append({"path": item["path"], "sourceManifestExpected": item["sha256"], "sourceActual": actual})
if len(differences) != 2:
    raise SystemExit("Reconcile the known two template differences before proceeding")
build = repo / "build/business-engine"
makefile = (build / "Makefile.Release").read_text(encoding="utf-8-sig")
flags = next(line for line in makefile.splitlines() if line.startswith("CXXFLAGS "))
if "-O2" not in flags or "-ffloat-store" in flags or "-DCAISHUI_BUSINESS_ENGINE" not in makefile:
    raise SystemExit("Unexpected runtime build configuration")
target.mkdir(parents=True)
runtime = []
for item in old["files"]:
    destination = child(target, item["path"])
    destination.parent.mkdir(parents=True, exist_ok=True)
    origin = build / "release/caishui-ui-shell.exe" if item["path"] == "program/caishui-ui-shell.exe" else child(source, item["path"])
    shutil.copy2(origin, destination)
    runtime.append(record(target, destination))
if not (target / "START.cmd").is_file():
    raise SystemExit("The source manifest did not include the complete launch entry")
shutil.copy2(source / "匿名示例.xlsx", target / "匿名示例.xlsx")
shutil.copy2(manifest_path, target / "来源包原始清单.json")
notes = (
    "个人卖房算税内部候选，尚未获得用户验收，未替代统一现役包。\n"
    "任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/69\n"
    f"运行源码：{args.source_commit}\n检查点：{args.checkpoint}\n"
    "双击START.cmd，进入个人卖房算税；住宅/非住宅单选，唯一住房复选；非住宅契税在主表。\n"
    "输入后计算，完整税种与公司购房后原说明在结果栏显示；保存仍导出完整HTML。\n"
    "补充条件支持确定、取消和关闭恢复；请在1248×828及更大窗口试用。\n"
    "已知限制：旧包两报销模板与旧清单hash不符，来源差异见manifest.json；本候选未覆盖旧包或修改旧清单。\n"
    "Qt快速连续覆盖同一路径的压力失败仍保留，具体占用来源未确定；独立样本与普通覆盖另有实测。\n"
    "奖金额外39px历史压力失败、干净Windows/生产账号/全部原报告等价、统一包整体用户验收均未新增通过结论。\n"
    "运行回退：使用相邻财税工资_统一整合_20261010_02整目录；保留本候选和旧包。\n"
)
(target / "试用说明.txt").write_text(notes, encoding="utf-8-sig")
manifest = {
    "schemaVersion": 1, "scope": "internal-property-sale-candidate-issue69",
    "sourceCommit": args.source_commit, "sourceCheckpoint": args.checkpoint,
    "fixedModuleBase": "11d49319e2e39cd6be86ecff55def5d5366aa50e",
    "baseRuntimeSource": old["sourceCommit"], "baseManifestSha256": old_digest,
    "baseResourceManifestSha256": old["baseResourceManifestSha256"],
    "moduleSources": dict(old["moduleSources"], **{"69": args.source_commit}),
    "build": {"compiler": "Qt5.9/MinGW5.3 i686", "configuration": "Release business_engine", "flags": flags},
    "graphicsProfile": old.get("graphicsProfile"),
    "moduleUserAccepted": False, "userIntegrationAccepted": False, "cleanWindowsTested": False,
    "runtimeVerification": {"status": "pending"},
    "sourcePackageDifferences": differences,
    "files": runtime,
    "auxiliaryFiles": [record(target, target / name) for name in ("匿名示例.xlsx", "来源包原始清单.json", "试用说明.txt")],
}
(target / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding="utf-8")
print(json.dumps({"entry": str(target / "START.cmd"), "sourceCommit": args.source_commit,
                  "manifestSha256": digest(target / "manifest.json"),
                  "exeSha256": digest(target / "program/caishui-ui-shell.exe"),
                  "files": len(runtime), "inheritedTemplateDifferences": len(differences)}, ensure_ascii=False))
