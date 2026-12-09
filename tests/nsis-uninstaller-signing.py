"""Run the real NSIS finalizer against its generated temporary PE in signing-off mode."""
import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile


def run(nsis, root):
    repo = Path(__file__).resolve().parents[1]
    with tempfile.TemporaryDirectory(dir=root) as work:
        out = Path(work)
        tmp = out / "独立临时文件"
        tmp.mkdir()
        env = {**os.environ, "CAISHUI_SIGN_MODE": "off", "TMP": str(tmp), "TEMP": str(tmp),
               "CAISHUI_NSIS_SIGN_TMP": str(tmp)}
        hook = repo/"scripts/sign_pe.py"
        script = out/"probe.nsi"
        script.write_text(f'''Unicode true
RequestExecutionLevel user
OutFile "{out/'probe.exe'}"
!uninstfinalize '"{sys.executable}" -B "{hook}" uninstaller "%1"' = 0
Section
WriteUninstaller "$INSTDIR\\uninstall.exe"
SectionEnd
Section "Uninstall"
SectionEnd
''', encoding="utf-8-sig")
        subprocess.run([nsis,"-V2",script],env=env,check=True)
        for target in (out/"probe.exe", tmp/"invalid.tmp"):
            if not target.exists():
                target.write_bytes(b"unrelated text")
            bad = subprocess.run([sys.executable,"-B",hook,"uninstaller",target],
                                 env=env,capture_output=True)
            if bad.returncode == 0:
                raise ValueError("Unexpected signing acceptance")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--nsis", type=Path, required=True)
    parser.add_argument("--temp-root", type=Path, required=True)
    args = parser.parse_args()
    run(args.nsis,args.temp_root)
    print("NSIS temporary uninstaller accepted. Out-of-scope PE and non-PE refused.")
