"""Run a built invoice test with explicit Qt runtime and preserved raw output."""
import argparse
import json
import os
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("executable", type=Path)
parser.add_argument("--qt-root", required=True, type=Path)
parser.add_argument("--mingw-root", required=True, type=Path)
parser.add_argument("--log", required=True, type=Path)
parser.add_argument("--arg", action="append", default=[])
args = parser.parse_args()
env = dict(os.environ)
env["PATH"] = str(args.qt_root / "bin") + os.pathsep + str(args.mingw_root / "bin") + os.pathsep + env["PATH"]
env["QT_QPA_PLATFORM"] = "offscreen"
env["QT_LOGGING_TO_CONSOLE"] = "1"
env["QT_PLUGIN_PATH"] = str(args.qt_root / "plugins")
env["QT_QPA_FONTDIR"] = str(Path(env.get("WINDIR", "C:/Windows")) / "Fonts")
env.pop("SYY_CAPTURE_DIR", None)
run = subprocess.run([str(args.executable.resolve()), *args.arg], env=env, capture_output=True, timeout=45)
args.log.parent.mkdir(parents=True, exist_ok=True)
args.log.write_bytes(run.stdout + run.stderr)
print(json.dumps({"exit": run.returncode, "log": str(args.log),
                  "stdout": run.stdout.decode("utf-8", "replace"),
                  "stderr": run.stderr.decode("utf-8", "replace")}, ensure_ascii=True))
raise SystemExit(run.returncode)
