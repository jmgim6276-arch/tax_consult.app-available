"""Stage a new internal Issue77 candidate, preserving every previous package."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def asset(root, name):
    relative = Path(name)
    if relative.is_absolute() or ".." in relative.parts or ":" in name:
        raise ValueError("Invalid manifest path")
    path = (root / relative).resolve()
    if not path.is_relative_to(root.resolve()) or not path.is_file():
        raise ValueError("Missing/escaping asset: " + name)
    return path


def main():
    parser = argparse.ArgumentParser()
    for name in ("base", "rollback", "exe", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--source", required=True)
    parser.add_argument("--checkpoint", required=True)
    args = parser.parse_args()
    if len(args.source) != 40:
        raise ValueError("Full committed source SHA required")
    repo = Path(__file__).resolve().parents[1]
    subprocess.run(["git", "diff", "--exit-code", args.source, "--", "app"], cwd=repo, check=True)
    if subprocess.check_output(["git", "ls-files", "--others", "--exclude-standard", "app"], cwd=repo).strip():
        raise ValueError("Untracked application source cannot be packaged")
    manifest_path = args.base / "manifest.json"
    if sha(manifest_path) != "c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5":
        raise ValueError("Unexpected unified package manifest")
    original = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    rollback_manifest = args.rollback / "manifest.json"
    if sha(rollback_manifest) != "cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5":
        raise ValueError("Unexpected rollback manifest")
    allowed_drift = {"program/library/templates/费用报销明细单（横版，3行）.xls",
                     "program/library/templates/费用报销明细单（竖版，6行）.xls"}
    args.output.mkdir(parents=True, exist_ok=False)
    files, repairs = [], []
    for entry in original["files"]:
        name = entry["path"]
        source = asset(args.base, name)
        actual = sha(source)
        if name == "program/caishui-ui-shell.exe":
            source = args.exe.resolve()
        elif actual != entry["sha256"] or source.stat().st_size != entry["bytes"]:
            if name not in allowed_drift:
                raise ValueError("Unexpected package drift: " + name)
            restored = asset(args.rollback, name)
            if sha(restored) != entry["sha256"] or restored.stat().st_size != entry["bytes"]:
                raise ValueError("Rollback resource does not match declared identity")
            repairs.append({"path": name, "expected": entry["sha256"], "baseActual": actual,
                            "restoredFrom": str(restored), "rollbackManifestSha256": sha(rollback_manifest)})
            source = restored
        target = args.output / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        files.append({"path": name, "bytes": target.stat().st_size, "sha256": sha(target)})
    sample = next(item for item in original["auxiliaryFiles"] if item["path"] == "匿名示例.xlsx")
    source = asset(args.base, sample["path"])
    if sha(source) != sample["sha256"]:
        raise ValueError("Anonymous fixture drift")
    shutil.copy2(source, args.output / sample["path"])
    note = args.output / "个人代开发票阶段测试说明.txt"
    note.write_text("个人代开发票算税阶段测试包（Issue77），请运行本目录START.cmd。\n"
                    "页面与原计算正文待用户试用验收，不替换现役统一包。\n"
                    "本版按2026-10-16参考图显示紧凑计算正文；保存和复制保留完整测算单，底部六个资料入口已接入。原生定向与两种窗口尺寸通过；最终用户验收仍待完成。\n"
                    "其他模块沿用共同基线；干净Windows、生产账号、所有原报告等价未验。\n"
                    "两份费用报销模板仅在本新目录从已验回退包恢复，原包与证据均保留。\n"
                    "运行回退使用财税工资_统一整合_20261010_02整目录。\n"
                    f"源码：{args.source}\n检查点：{args.checkpoint}\n", encoding="utf-8-sig")
    auxiliary = [sample, {"path": note.name, "bytes": note.stat().st_size, "sha256": sha(note)}]
    manifest = {"schemaVersion": 1, "scope": "Issue77 internal personal-invoice candidate; user acceptance pending",
                "sourceCommit": args.source, "sourceCheckpoint": args.checkpoint,
                "fixedModuleBase": "11d49319e2e39cd6be86ecff55def5d5366aa50e",
                "baseRuntimeSource": original["sourceCommit"], "baseManifestSha256": sha(manifest_path),
                "build": {"compiler": "Qt5.9/MinGW5.3 i686", "configuration": "Release business_engine -O2; no global -ffloat-store",
                          "applicationVersion": "0.2.0.1015"},
                "moduleUserAccepted": False, "userIntegrationAccepted": False, "cleanWindowsTested": False,
                "resourceRestorations": repairs, "runtimeVerification": {"status": "pending"},
                "files": files, "auxiliaryFiles": auxiliary}
    (args.output / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    for entry in files + auxiliary:
        path = asset(args.output, entry["path"])
        if sha(path) != entry["sha256"] or path.stat().st_size != entry["bytes"]:
            raise ValueError("Candidate verification failed: " + entry["path"])
    print(json.dumps({"filesVerified": len(files) + len(auxiliary), "restoredResources": repairs,
                      "manifestSha256": sha(args.output / "manifest.json"), "exeSha256": sha(args.output / "program/caishui-ui-shell.exe")}, ensure_ascii=False))


if __name__ == "__main__":
    main()
