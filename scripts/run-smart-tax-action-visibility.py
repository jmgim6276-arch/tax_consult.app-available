"""Run the release-gate binary on native Windows Qt with isolated 150%/300% profiles."""
import argparse
import hashlib
import re
import json
import os
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
for name in ("executable", "qt", "mingw", "output"):
    parser.add_argument("--" + name, type=Path, required=True)
parser.add_argument("--product", type=Path, help="Final Qt business EXE linked from the same Release objects")
parser.add_argument("--source-commit", help="Full source commit of the tested build")
args = parser.parse_args()
if bool(args.product) != bool(args.source_commit):
    parser.error("--product and --source-commit must be supplied together")
if args.source_commit and not re.fullmatch(r"[0-9a-f]{40}", args.source_commit):
    parser.error("Expected a full lowercase source commit")
cases = {}
output = args.output.resolve()
output.mkdir(parents=True, exist_ok=False)
for dpi, four_k in ((96, False), (144, False), (288, False), (144, True), (288, True)):
    case = output / (str(dpi) + ("-4k" if four_k else "-host"))
    case.mkdir()
    env = os.environ.copy()
    for key in ("TEMP", "TMP", "USERPROFILE", "APPDATA", "LOCALAPPDATA", "QT_SHADER_CACHE_PATH"):
        dest = case / key
        dest.mkdir()
        env[key] = str(dest)
    env.update(PATH=os.pathsep.join([str(args.qt.resolve() / "bin"), str(args.mingw.resolve() / "bin"), env["PATH"]]),
               QT_PLUGIN_PATH=str(args.qt.resolve() / "plugins"), QT_QPA_PLATFORM="windows")
    with (case / "probe.log").open("wb") as log:
        command = [args.executable.resolve(), str(dpi), case]
        if four_k:
            command.append("--4k-workarea")
        result = subprocess.run(command, env=env, cwd=case,
                                stdout=log, stderr=subprocess.STDOUT, timeout=300)
    if result.returncode:
        raise SystemExit(f"DPI {dpi} failed (exit {result.returncode}). See {case}")
    receipt = json.loads((case / "action-visibility.json").read_bytes())
    if not receipt["passed"] or not receipt["observations"]:
        raise SystemExit(f"DPI {dpi} produced an incomplete receipt")
    print(f"DPI {dpi}: {len(receipt['observations'])} observations passed.", flush=True)
    cases[case.name] = receipt

if args.product:
    with args.product.open("rb") as product:
        program_hash = hashlib.file_digest(product, "sha256").hexdigest()
    (output / "dpi-release.json").write_text(json.dumps({
        "source": args.source_commit, "programSha256": program_hash, "cases": cases,
    }, ensure_ascii=False), encoding="utf-8")
