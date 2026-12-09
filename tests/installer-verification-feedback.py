"""Run the actual NSIS verification branches with a private user hive and synthetic inputs."""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys

sys.dont_write_bytecode = True
from installer_fixture import InstallerSandbox


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--compiler", type=Path, required=True)
    cli.add_argument("--gxx", type=Path, required=True)
    cli.add_argument("--evidence", type=Path, required=True)
    args = cli.parse_args()
    sandbox = InstallerSandbox(args.evidence)
    source = sandbox.source()
    script = source / "packaging/unified-tester.nsi"
    text = script.read_text(encoding="utf-8-sig")
    # Silent NSIS suppresses the dialog. Capture its expanded text in the fixture
    # while leaving the real child processes, return codes and Abort intact.
    pattern = r'(?m)^(\s*)MessageBox MB_ICONSTOP ("[^"\n]*") /SD IDOK$'
    def instrument(match):
        indent, quoted = match.groups()
        return (f'{indent}FileOpen $R7 "$INSTDIR\\feedback.txt" w\n'
                f'{indent}FileWriteUTF16LE $R7 {quoted}\n{indent}FileClose $R7\n{match[0]}')
    script.write_text(re.sub(pattern, instrument, text), encoding="utf-8-sig")
    os.environ["PATH"] = str(args.gxx.resolve().parent) + os.pathsep + os.environ["PATH"]
    fixture = sandbox.root / "inputs"
    fixture.mkdir()
    sample = fixture / "sample.dat"
    sample.write_bytes(b"synthetic asset")
    sandbox.build_verifier(source, fixture, [sample], fixture, args.gxx.resolve())
    (fixture / "payload-remove.nsh").write_text('Delete "$INSTDIR\\sample.dat"\n', encoding="utf-8-sig")
    cases = [
        ("missing-verifier", 'Delete "$PLUGINSDIR\\installer-verify.exe"', 21, "未能运行安装校验工具"),
        ("missing-file", 'Delete "$INSTDIR\\sample.dat"', 21, "sample.dat"),
        ("missing-launcher", "", 24, "未能运行税参谋启动器"),
    ]
    results = {}
    for label, fault, expected, message in cases:
        target = sandbox.root / label
        binary = fixture / (label + ".exe")
        (fixture / "payload-files.nsh").write_text(
            f'SetOutPath "$INSTDIR"\nFile "{sample}"\n{fault}\n', encoding="utf-8-sig")
        subprocess.run([str(args.compiler.resolve()), "-V2", "-INPUTCHARSET", "UTF8",
                        "-DAppVersion=2.0.0.1211", "-DProductId=ScmVerificationFixture", "-DAppName=Fixture",
                        "-DManagedReleaseId=fixture", "-DMaxInstallDirLength=240", "-DIncludeDir="+str(fixture),
                        "-DInstallerOutput="+str(binary), "-DDefaultInstallDir="+str(target), str(script)], check=True)
        result = subprocess.run([str(binary), "/S"], timeout=60)
        shown = (target / "feedback.txt").read_text(encoding="utf-16-le")
        if result.returncode != expected or message not in shown or (target / "installation.ini").exists():
            raise AssertionError((label, result.returncode, shown))
        results[label] = {"exit": result.returncode, "expectedMessage": True, "registrationStarted": False}
    (sandbox.root / "results.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
    print(json.dumps(results))


if __name__ == "__main__":
    main()
