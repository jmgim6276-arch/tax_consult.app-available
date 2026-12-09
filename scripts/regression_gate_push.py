"""Run the full local gate once per proposed checkout; refuse unverified delivery refs."""
from datetime import datetime, timezone
from pathlib import Path
import os
import subprocess
import sys
import uuid

from shuicanmou_regression_gate import REPO, digest, git, identity, load, on_d, program_hash, verify


def delivery_ref(ref):
    return (ref in {"refs/heads/main","refs/heads/master","refs/heads/stable"}
            or ref.startswith(("refs/heads/integrate/","refs/heads/release/"))
            or ref.startswith("refs/tags/") and not ref.startswith("refs/tags/checkpoint/"))


def main():
    after_commit = sys.argv[1:] == ["--post-commit"]
    proposed = [] if after_commit else [s.split() for s in sys.stdin if s.strip()]
    active = [(oid,ref) for _,oid,ref,_ in proposed if oid.strip("0")]
    if not active and not after_commit:
        return 0
    protected = any(delivery_ref(ref) for _,ref in active)
    cfg = Path(git("config","--local","--get","shuicanmou.profile").decode().strip())
    settings = load(cfg)
    program = on_d(settings["visual"]["program"])
    root = on_d(settings["evidence_root"])
    repo_state = identity()
    if not repo_state["clean"] or any(git("rev-parse",oid+"^{commit}").decode().strip() != repo_state["head"] for oid,_ in active):
        print("Push one clean tested checkout at a time", file=sys.stderr)
        return 1
    last = root/"last-run.txt"
    if last.exists() and not after_commit:
        try:
            receipt = on_d(last.read_text(encoding="utf-8"))
            shell = digest(program/"caishui-ui-shell.exe")
            tree = program_hash(program)
            verify(receipt,repo_state["head"],shell,tree,preseal=not protected)
            if not protected and any(r["status"]!="passed" for r in load(receipt)["checks"].values()):
                print("Review only: final installer observations are pending.",file=sys.stderr)
            return 0
        except (ValueError, KeyError, OSError):
            pass
    label = "commit-" if after_commit else "push-"
    new = root/(label+datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ")+"-"+uuid.uuid4().hex[:10])
    result = subprocess.run([sys.executable,"-B",REPO/"scripts/shuicanmou_regression_gate.py","run",
                             "--config",cfg,"--program",program,"--out",new],cwd=REPO)
    receipt = new/"regression.json"
    if not receipt.is_file():
        return 1
    tip = root/("last-" + uuid.uuid4().hex + ".tmp")
    tip.write_text(str(receipt),encoding="utf-8")
    tip.replace(last)
    if result.returncode:
        print("Uncleared historical checks; review branches only. Receipt: " + str(receipt),file=sys.stderr)
        return 1 if protected else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
