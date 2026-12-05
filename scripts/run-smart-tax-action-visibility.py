"""Run the release-gate binary on native Windows Qt with isolated 150%/300% profiles."""
import argparse
import json
import os
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
for name in ("executable", "qt", "mingw", "output"):
    parser.add_argument("--" + name, type=Path, required=True)
args = parser.parse_args()
output = args.output.resolve()
output.mkdir(parents=True, exist_ok=False)
for dpi, four_k in ((144, False), (288, False), (144, True), (288, True)):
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
