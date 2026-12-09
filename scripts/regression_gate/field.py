"""Admit a separately witnessed clean Windows installation; never change host antivirus settings."""
import hashlib
import json
from pathlib import Path
import re
import subprocess
from datetime import datetime


def sha(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def antivirus(ctx):
    key="antivirus-install"
    def result(status, detail, files, code=None):
        row=dict(status=status,detail=detail,evidence=files)
        if code:
            row["reasonCode"]=code
        return {key:row}
    candidate=ctx.config["desktop"].get("candidate")
    if not candidate:
        return result("blocked","当前源码尚无可供 360 实机安装的候选 EXE",[],"awaiting-candidate")
    report=ctx.config.get("field",{}).get("antivirus_install")
    if not report:
        return result("blocked","等待同一安装器的默认防护实机见证及脱敏日志",[])
    path=Path(report).resolve()
    if path.drive.upper()!="D:":
        raise ValueError("D-drive field evidence required")
    data=json.loads(path.read_bytes())
    head=subprocess.check_output(["git","-C",ctx.repo,"rev-parse","HEAD"],text=True).strip()
    if not (data.get("schema")==1 and data.get("source")==head==candidate["source"]
            and data.get("installerSha256")==candidate["installer_sha256"]==sha(Path(candidate["installer"]))
            and data.get("product")=="360" and data.get("cleanWindows") is True
            and data.get("defaultProtection") is True and data.get("exclusionsAdded") is False):
        return result("failed","现场环境或安装器身份未能对应本次提交",[])
    # Copy only a structured observation with allowlisted, non-identifying fields.
    observations={}
    for phase in ("install","firstLaunch","secondLaunch"):
        record=data["observations"][phase]
        if (type(record.get("alertCount")) is not int or record["alertCount"]<0
                or type(record.get("success")) is not bool):
            raise ValueError("Field observation incomplete")
        observations[phase]={k:record[k] for k in ("success","alertCount")}
    logged=datetime.fromisoformat(data["observedUtc"])
    if logged.tzinfo is None or not re.fullmatch(r"[0-9]+(?:\.[0-9]+){1,4}",data["antivirusVersion"]):
        raise ValueError("A dated observation and product version are required")
    record=dict(source=head,installerSha256=data["installerSha256"],antivirusVersion=data["antivirusVersion"],
                observedUtc=logged.isoformat(),observations=observations)
    name="360-default.json"
    (ctx.out/name).write_text(json.dumps(record,indent=2),encoding="utf-8")
    good=all(o["success"] and o["alertCount"]==0 for o in observations.values())
    return result("passed" if good else "failed","同一成品的人工现场回执（默认防护）",[name])


def run(ctx):
    answer=antivirus(ctx)
    key="build-identity"
    proof=ctx.config.get("field",{}).get("build_receipt")
    if not proof:
        answer[key]=dict(status="blocked",detail="缺少本次业务二进制的构建来源回执",evidence=[])
        return answer
    data=json.loads(Path(proof).read_bytes())
    source=data["sourceCommit"]
    if not re.fullmatch("[0-9a-f]{40}",source):
        raise ValueError("Malformed build source")
    head=subprocess.check_output(["git","-C",ctx.repo,"rev-parse","HEAD"],text=True).strip()
    old=subprocess.run(["git","-C",ctx.repo,"merge-base","--is-ancestor",source,head]).returncode
    files=subprocess.check_output(["git","-C",ctx.repo,"diff","--name-only","-z",source,head]).decode().strip("\0").split("\0")
    # A source change of unknown consequence always requires a new native build.
    nonruntime=("docs/","tests/",".github/",".agents/",".githooks/","scripts/regression_gate/")
    admin={"AGENTS.md","GEMINI.md","packaging/managed_release.py","scripts/install-regression-skill.py",
           "scripts/regression_gate_push.py","scripts/shuicanmou_regression_gate.py"}
    # Included only in Windows test builds; changes to the including module still require a build.
    progress=(ctx.repo/"updater/src/progress.rs").read_text(encoding="utf-8")
    if re.search(r"#\[cfg\(all\(test,\s*windows\)\)\]\s*mod tests;",progress):
        admin.add("updater/src/progress/tests.rs")
    if ".gitattributes" in files:
        def runtime_attributes(rev):
            raw=subprocess.check_output(["git","-C",ctx.repo,"show",rev+":.gitattributes"])
            return [line for line in raw.splitlines() if line != b".githooks/* text eol=lf"]
        if runtime_attributes(source)==runtime_attributes(head):
            admin.add(".gitattributes")
    changes=sum(1 for f in files if f and not f.startswith(nonruntime) and f not in admin)
    visual=ctx.config["visual"]
    binary=Path(visual["program"])/"caishui-ui-shell.exe"
    built=Path(visual["product_build"])/"release/caishui-ui-shell.exe"
    actual=sha(binary)
    ok=(old==0 and not changes and actual==sha(built)==data["businessPeSha256"])
    row=dict(head=head,buildSource=source,relatedChangedPaths=changes,businessPeSha256=actual,matched=ok)
    name="runtime-identity.json"
    (ctx.out/name).write_text(json.dumps(row,indent=2),encoding="utf-8")
    answer[key]=dict(status="passed" if ok else "failed",detail="构建来源与程序身份比对",evidence=[name])
    return answer
