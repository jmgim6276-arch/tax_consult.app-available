"""Exercise actual NSIS extraction and auto destination with synthetic data and a private hive."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time
import winreg

sys.dont_write_bytecode = True
from installer_fixture import InstallerSandbox


def main():
    cli = argparse.ArgumentParser()
    for arg in ("compiler", "gxx", "evidence"):
        cli.add_argument("--" + arg, type=Path, required=True)
    args = cli.parse_args()
    fixture = InstallerSandbox(args.evidence)
    root = fixture.root
    script = fixture.source() / "packaging/unified-tester.nsi"
    scratch = root / "temp"
    scratch.mkdir()
    env = dict(os.environ, TEMP=str(scratch), TMP=str(scratch), TMPDIR=str(scratch))
    env["PATH"] = str(args.gxx.resolve().parent) + os.pathsep + env["PATH"]
    # Stub only the signed reader's output. Production signature checks run in the upgrade matrix.
    reader = root / "reader.cpp"
    reader.write_text(r'''
#include <cstdio>
#include <cwchar>
#include <windows.h>
int wmain(int argc, wchar_t** argv) {
    if (argc != 4 || wcscmp(argv[1], L"--root") || wcscmp(argv[3], L"installed-version")) return 1;
    if (wcsstr(argv[2], L"unverified")) return 2;
    std::fputs(wcsstr(argv[2], L"already-current") ? "2.0.0.1222" : "2.0.0.1221", stdout);
    return 0;
}
''', encoding="ascii")
    stub = root / "installer-verify.exe"
    subprocess.run([args.gxx.resolve(), "-municode", "-static", "-s", reader, "-o", stub], env=env, check=True)
    sample = root / "sample.bin"
    sample.write_bytes(b"SCM-test" * (1024 * 1024))
    # Stop before verification/registration. Keep the installer alive long enough
    # to observe the otherwise delete-on-close NSIS decompression scratch file.
    (root / "payload-files.nsh").write_text(
        f'SetOutPath "$INSTDIR"\nFile "{sample}"\nSleep 250\nSetErrorLevel 97\nQuit\n',
        encoding="utf-8-sig")
    (root / "payload-remove.nsh").write_text('Delete "$INSTDIR\\sample.bin"\n', encoding="utf-8-sig")
    setup = root / "fixture.exe"
    default = root / "default"
    product = "Storage" + fixture.id
    version = "2.0.0.1222"
    subprocess.run([args.compiler.resolve(), "-V2", "-INPUTCHARSET", "UTF8",
                    "-DAppVersion=" + version, "-DProductId=" + product, "-DAppName=" + product,
                    "-DIncludeDir=" + str(root), "-DManagedBootstrapFile=" + str(stub),
                    "-DDefaultInstallDir=" + str(default), "-DMaxInstallDirLength=220",
                    "-DInstallerOutput=" + str(setup), script], env=env, check=True)
    results = {}
    expected = hashlib.sha256(sample.read_bytes()).digest()
    failures = []

    def run(name, dest, *, auto=True, explicit=None, expected_exit=97):
        command = subprocess.list2cmdline([str(setup), "/S"] + (["/AUTOUPDATE"] if auto else []))
        if explicit:
            command += " /D=" + str(explicit)
        peak = 0
        limit = time.monotonic() + 30
        with subprocess.Popen(command, cwd=root, env=env) as child:
            while child.poll() is None:
                if time.monotonic() > limit:
                    child.kill()
                    raise TimeoutError(name)
                for file in scratch.glob("*"):
                    try:
                        if file.is_file():
                            peak = max(peak, file.stat().st_size)
                    except FileNotFoundError:
                        pass
                time.sleep(.01)
        ok = child.returncode == expected_exit
        if dest is not None:
            path = dest / "sample.bin"
            ok = ok and path.is_file() and hashlib.sha256(path.read_bytes()).digest() == expected
        if name != "explicit-default" and dest != default and (default / "sample.bin").exists():
            ok = False
        if peak >= sample.stat().st_size // 2 or not ok:
            failures.append(name)
        results[name] = dict(exit=child.returncode, destination_ok=ok, peak_temp_file=peak)

    def register(folder):
        (folder / "state").mkdir(parents=True)
        (folder / "state/current.json").write_text("{}", encoding="ascii")
        (folder / "state/operation.lock").touch()
        with winreg.CreateKey(winreg.HKEY_CURRENT_USER, fixture.state + "\\" + product) as key:
            winreg.SetValueEx(key, "InstallLocation", 0, winreg.REG_SZ, str(folder))
            winreg.SetValueEx(key, "DisplayVersion", 0, winreg.REG_SZ, "2.0.0.1220")

    previous = root / "安装 目录" / "old"
    register(previous)
    target = previous.parent / version
    run("verified-sibling", target)
    run("occupied-sibling", target.with_name(version + "-copy-2"))
    collision = target.with_name(version + "-copy-3")
    collision.write_bytes(b"unrelated")
    run("occupied-file", target.with_name(version + "-copy-4"))
    if collision.read_bytes() != b"unrelated":
        raise AssertionError("Existing file modified")
    chosen = root / "chosen path"
    run("explicit-path", chosen, explicit=chosen)
    (previous / "state/current.json").unlink()
    run("missing-state", None, expected_exit=25)
    register(root / "unverified")
    run("unverified", None, expected_exit=25)
    current = root / "already-current"
    register(current)
    (current / "税参谋2.0.exe").write_bytes(b"synthetic")
    run("already-current", None, expected_exit=0)
    register(root / "ordinary")
    run("manual-default", default, auto=False)
    run("explicit-default", default.with_name("default-copy-2"), explicit=default)
    if not list(root.glob("fixture.hiv.install.*.ok")) or (previous / "sample.bin").exists():
        raise AssertionError("Missing isolated hive receipt or previous directory modified")
    (root / "result.json").write_text(json.dumps(results, indent=2), encoding="utf8")
    if failures:
        raise AssertionError(failures)
    print(json.dumps(results))


if __name__ == "__main__":
    main()
