"""Stage the isolated x64 Word worker under a candidate's program directory."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess


QT_SOURCE_SHA = "6bc369d0a9d24f185abcd718ee0f003b8da09ddeef4f90b35088bd46152b7507"
QT_SOURCE = "https://download.qt.io/archive/qt/5.15/5.15.2/submodules/qtbase-everywhere-src-5.15.2.zip"
SYSTEM_DLLS = set("advapi32 d3d11 dxgi gdi32 kernel32 mpr msvcrt netapi32 ole32 opengl32 shell32 user32 userenv version winmm ws2_32".split())


def sha(path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for data in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(data)
    return h.hexdigest()


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("worker", "qt-build", "qt-source-zip", "qt-source", "mingw", "program", "receipt"):
        cli.add_argument("--" + name, type=Path, required=True)
    args = cli.parse_args()
    if sha(args.qt_source_zip) != QT_SOURCE_SHA:
        raise RuntimeError("Unexpected Qt source archive")
    config = (args.qt_build / "mkspecs/qconfig.pri").read_text()
    if not all(row in config.splitlines() for row in ["QT_EDITION = OpenSource", "QT_ARCH = x86_64", "QT_VERSION = 5.15.2"]):
        raise RuntimeError("Qt 5.15.2 open-source x64 shared SDK required")
    if "shared" not in next(row for row in config.splitlines() if row.startswith("QT_CONFIG +=")).split():
        raise RuntimeError("Dynamically linked SDK required")
    runtime = Path("runtime/native64")
    notice = Path("third-party/native64")
    files = {runtime / "word-export-worker.exe": args.worker}
    for name in ["Qt5Core.dll", "Qt5Gui.dll"]:
        files[runtime / name] = args.qt_build / "bin" / name
    for name in ["libstdc++-6.dll", "libwinpthread-1.dll", "libgcc_s_seh-1.dll"]:
        files[runtime / name] = args.mingw / "bin" / name
    names = {p.name.lower() for p in files}
    imports = {}
    for rel, source in files.items():
        with source.open("rb") as stream:
            stream.seek(60)
            stream.seek(struct.unpack("<I", stream.read(4))[0])
            if stream.read(6) != b"PE\0\0\x64\x86":
                raise RuntimeError("Non-x64 binary: " + str(source))
        output = subprocess.check_output([args.mingw / "bin/objdump.exe", "-p", source], text=True)
        deps = sorted(dep.lower() for dep in re.findall(r"DLL Name:\s*(\S+)", output))
        if not deps or any(dep not in names and Path(dep).stem not in SYSTEM_DLLS for dep in deps):
            raise RuntimeError("Unexpected dependency for " + str(rel) + ": " + repr(deps))
        imports[str(rel)] = deps
    for name in ["LICENSE.GPL3", "LICENSE.LGPL3"]:
        files[notice / "Qt" / name] = args.qt_source / name
    for file in (args.qt_source / "src").rglob("*"):
        if not file.is_file():
            continue
        name = file.name.lower()
        if name == "qt_attribution.json" or name.startswith(("license", "licence", "copying", "copyright")):
            files[notice / "Qt" / file.relative_to(args.qt_source)] = file
        if name == "qt_attribution.json":
            metadata = json.loads(file.read_text(encoding="utf-8-sig"), strict=False)
            for entry in metadata if isinstance(metadata, list) else [metadata]:
                licenses = entry.get("LicenseFile", [])
                for item in [licenses] if isinstance(licenses, str) else licenses:
                    original = (file.parent / item).resolve()
                    if original.is_file():
                        files[notice / "Qt" / original.relative_to(args.qt_source.resolve())] = original
    for directory in ["gcc", "mingw-w64", "winpthreads", "zlib"]:
        for file in (args.mingw / "licenses" / directory).glob("*"):
            if file.is_file():
                files[notice / "MinGW" / directory / file.name] = file
    files[notice / "Qt/config.summary"] = args.qt_build / "config.summary"
    provenance = Path(__file__).with_name("word-native64-source.txt")
    files[notice / "sources.txt"] = provenance
    hashes = {rel.as_posix(): sha(source) for rel, source in files.items()}
    for rel in files:
        destination = args.program / rel
        if destination.exists() and sha(destination) != hashes[rel.as_posix()]:
            raise RuntimeError("Conflicting staged content: " + str(destination))
    for rel, source in files.items():
        destination = args.program / rel
        if not destination.exists():
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, destination)
        if sha(destination) != hashes[rel.as_posix()]:
            raise RuntimeError("Staged bytes differ: " + str(destination))
    args.receipt.write_text(json.dumps({"qtSource": QT_SOURCE, "sourceSha256": QT_SOURCE_SHA,
        "imports": imports, "sha256": hashes}, indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
