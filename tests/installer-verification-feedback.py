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
    # Also cover repair and uninstall paths where the helper can write arbitrary text.
    if re.search(r'(?m)^\s*MessageBox MB_ICONSTOP [^\n]*\$(?:R?\d|INSTDIR|PLUGINSDIR)', text):
        raise AssertionError("installation feedback must not interpolate paths or helper output")
    for key in ("^FileError", "^FileError_NoIgnore"):
        template = re.search(r'(?m)^LangString ' + re.escape(key) + r' \S+ "([^"\n]+)"$', text)
        if not template or "$" in template[1] or "无法写入安装文件" not in template[1]:
            raise AssertionError("the standard file-write dialog must not expose local paths")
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
    # A failing launcher can write arbitrary JSON. Neither that output nor the
    # verifier's private details should become customer-facing installation text.
    launcher = fixture / "stub.exe"
    stub = fixture / "stub.cpp"
    stub.write_text('#include <cstdio>\nint main(){std::fputs(R"({"message":"stub_detail"})",stderr);return 1;}\n',
                    encoding="ascii")
    subprocess.run([str(args.gxx.resolve()), "-static", str(stub), "-o", str(launcher)], check=True)
    cases = [
        ("missing-verifier", 'Delete "$PLUGINSDIR\\installer-verify.exe"', 21, "未能运行安装校验工具"),
        ("missing-file", 'Delete "$INSTDIR\\sample.dat"', 21, "安装文件缺失"),
        ("locked-file", 'FileOpen $R8 "$INSTDIR\\sample.dat" a', 21, "安装文件正在使用中"),
        ("failed-verifier", 'Delete "$PLUGINSDIR\\installer-verify.exe"\n'
         f'File "/oname=$PLUGINSDIR\\installer-verify.exe" "{launcher}"', 21, "未能完成安装文件校验"),
        ("corrupt-file", 'FileOpen $R0 "$INSTDIR\\sample.dat" w\nFileWrite $R0 "synthetic fault"\nFileClose $R0',
         21, "安装文件不完整"),
        ("missing-launcher", "", 24, "未能运行税参谋启动器"),
        ("failed-launcher", f'File "/oname=税参谋2.0.exe" "{launcher}"', 24, "安装后的启动检查未通过"),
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
            raise AssertionError((label, result.returncode, "unexpected feedback or installation state"))
        if any(item in shown for item in ("{", "sample.dat", "Win32", ".exe", "stub_detail", "\\", "SHA256")):
            raise AssertionError((label, "technical detail in installation feedback"))
        results[label] = {"exit": result.returncode, "expectedMessage": True, "registrationStarted": False}
    (sandbox.root / "results.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
    print(json.dumps(results))


if __name__ == "__main__":
    main()
