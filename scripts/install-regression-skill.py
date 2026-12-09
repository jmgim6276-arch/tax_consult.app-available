"""Sync identical agent skills; optionally connect this clone to its D-drive gate profile."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import uuid

REPO = Path(__file__).resolve().parents[1]
NAME = "shuicanmou-regression-gate"


def main():
    cmd = argparse.ArgumentParser(description=__doc__)
    cmd.add_argument("--profile",type=Path,help="Existing D-drive machine JSON; installs pre-push for this clone")
    cmd.add_argument("--check",action="store_true")
    args = cmd.parse_args()
    source = (REPO/".agents"/"skills"/NAME/"SKILL.md").read_bytes()
    home = Path.home()
    for base in (home/".codex/skills",home/".gemini/config/skills"):
        target = base/NAME/"SKILL.md"
        if not args.check and (not target.is_file() or target.read_bytes() != source):
            target.parent.mkdir(parents=True,exist_ok=True)
            stage = target.with_name(".skill-"+uuid.uuid4().hex)
            try:
                with stage.open("xb") as stream:
                    stream.write(source)
                stage.replace(target)
            finally:
                stage.unlink(missing_ok=True)
        if target.read_bytes() != source:
            raise ValueError("Skill differs: "+str(target))
        print(hashlib.sha256(source).hexdigest(),target)
    if args.profile:
        cfg=args.profile.resolve()
        if cfg.drive.upper() != "D:" or not cfg.is_file():
            raise ValueError("A machine profile on D is required")
        def git(*args):
            return subprocess.run(["git","-C",str(REPO),*args],text=True, capture_output=True)
        prior=git("config","--get","core.hooksPath").stdout.strip()
        if prior and prior != ".githooks":
            raise ValueError("Existing hook chain must be preserved; append .githooks/pre-push to it")
        hooks=Path(git("rev-parse","--absolute-git-dir").stdout.strip())/"hooks"
        if not prior and any(x.is_file() and not x.name.endswith(".sample") for x in hooks.glob("*")):
            raise ValueError("Active hooks found; chain the pre-push hook before changing hooksPath")
        for key,value in (("shuicanmou.profile",str(cfg)),("shuicanmou.python",str(Path(sys.executable).resolve())),
                          ("core.hooksPath",".githooks")):
            if args.check:
                if git("config","--local","--get",key).stdout.strip() != value:
                    raise ValueError("Missing clone registration: "+key)
            else:
                git("config","--local",key,value).check_returncode()


if __name__ == "__main__":
    main()
