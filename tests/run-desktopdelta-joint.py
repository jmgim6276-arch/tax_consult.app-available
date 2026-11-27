"""Run #162 in an isolated Windows directory using the fixed C/E sources and local toolchains."""
import argparse
import io
import json
import os
from pathlib import Path
import shutil
import subprocess
import zipfile

C = "b4b0d9e0a38d2656348457f1a2a5bf80da0bd54f"
E = "ff339bdc92f62e44955bd87ec2da09659ec3e583"
repo = Path(__file__).resolve().parents[1]


def git(*args):
    return subprocess.check_output(["git", *args], cwd=repo)


def run(cmd, cwd, env, log):
    with log.open("wb") as out:
        code = subprocess.run(cmd, cwd=cwd, env=env, stdout=out, stderr=subprocess.STDOUT).returncode
    if code:
        raise SystemExit(f"Failed ({code}), see {log}")
    print(log, flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tools", required=True, type=Path)
    p.add_argument("--vendor-config", required=True, type=Path)
    p.add_argument("--output", required=True, type=Path, help="New evidence/build directory")
    args = p.parse_args()
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    # git archive contains only these tracked paths from the named E commit.
    archive = git("archive", "--format=zip", E, "updater", "app/winupdatelifecycle.h")
    with zipfile.ZipFile(io.BytesIO(archive)) as files:
        files.extractall(out)
    rust = out / "updater"
    for name in ("src/manifest.rs", "src/publisher.rs"):
        (rust / name).write_bytes(git("show", f"{C}:updater/{name}"))
    for src in [repo / "updater/src/source.rs", *sorted((repo / "updater/src").glob("desktopdelta*.rs"))]:
        shutil.copy2(src, rust / "src" / src.name)
    tools = args.tools.resolve()
    rustbin = tools / "rustup/toolchains/1.88.0-x86_64-pc-windows-gnu/bin"
    linker = rustbin.parent / "lib/rustlib/x86_64-pc-windows-gnu/bin/self-contained/x86_64-w64-mingw32-gcc.exe"
    mingw = tools / "Qt/Tools/mingw810_64/bin"
    env = os.environ.copy()
    env.pop("RUSTFLAGS", None)
    env.update(CARGO_HOME=str(tools / "cargo"), RUSTUP_HOME=str(tools / "rustup"),
               CARGO_TARGET_DIR=str(out / "target"), SYY_WINDRES=str(mingw / "windres.exe"),
               CARGO_TARGET_X86_64_PC_WINDOWS_GNU_LINKER=str(linker),
               CARGO_ENCODED_RUSTFLAGS="-C\x1fdlltool=" + (mingw / "dlltool.exe").as_posix())
    env["PATH"] = os.pathsep.join(map(str, [mingw, rustbin, linker.parent, env["PATH"]]))
    cmd = [str(rustbin / "cargo.exe"), "--config", str(args.vendor_config.resolve()),
           "test", "--locked", "--offline", "--features", "local-source"]
    run(cmd + ["--", "--nocapture"], rust, env, out / "rust.log")
    artifacts = subprocess.check_output(cmd + ["--lib", "--no-run", "--message-format=json"], cwd=rust, env=env)
    unit = next(item["executable"] for line in artifacts.splitlines() if (item := json.loads(line)).get("executable")
                and item["target"]["kind"] == ["lib"] and item["profile"]["test"])
    qt = out / "qt"
    qt.mkdir()
    qtbin = tools / "Qt/5.9/mingw53_32/bin"
    makebin = tools / "Qt/Tools/mingw530_32/bin"
    env.update(PATH=os.pathsep.join(map(str, [qtbin, makebin, os.environ["PATH"]])),
               QT_PLUGIN_PATH=str(qtbin.parent / "plugins"), SYY_DELTA_RUST_TEST=unit,
               SYY_DELTA_UI_EVIDENCE=str(out))
    run([str(qtbin / "qmake.exe"), str(repo / "tests/desktopdelta-ui-test.pro"),
         "SYY_LIFECYCLE_INCLUDE=" + (out / "app").as_posix()], qt, env, out / "qmake.log")
    run([str(makebin / "mingw32-make.exe"), "-j3"], qt, env, out / "qt-build.log")
    run([str(qt / "release/desktopdelta-ui-test.exe")], qt, env, out / "windows-ui.log")


if __name__ == "__main__":
    main()
