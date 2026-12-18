"""Stage the x64 Python and PDF runtime into a new payload overlay.
All upstream artifacts have a fixed SHA-256. No machine Python paths are inherited.
"""
import argparse
from functools import partial
import hashlib
import json
from pathlib import Path, PurePosixPath
import shutil
import struct
import tarfile
import tempfile
from urllib.request import urlopen
import zipfile

from runtime64_notices import collect
from redist_runtime import install as install_msvc
from wheel_compatibility import member_overrides
from customer_payload import SITE, reviewed_exclusion

ROOT = Path(__file__).resolve().parent
LOCK = ROOT / "windows/runtime64-lock.json"
PDF_HELPERS = ("pdf-parser.exe", "invoice-processing-pdf-worker.exe")
GCC = ("libgcc_s_seh-1.dll", "libstdc++-6.dll", "libwinpthread-1.dll")


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def source(row, cache, download):
    cached = cache / row["file"]
    if not cached.is_file() and download:
        with tempfile.NamedTemporaryFile(dir=cache, delete=False) as out:
            temp = Path(out.name)
        try:
            with urlopen(row["url"], timeout=90) as remote, temp.open("wb") as out:
                shutil.copyfileobj(remote, out)
            if digest(temp) != row["sha256"]:
                raise ValueError("Download checksum mismatch: " + row["file"])
            temp.replace(cached)
        finally:
            temp.unlink(missing_ok=True)
    if digest(cached) != row["sha256"]:
        raise ValueError("Cache checksum mismatch: " + row["file"])
    return cached


def member(name):
    path = PurePosixPath(name)
    if not path.parts or path.is_absolute() or any(i in {"", ".", ".."} or ":" in i or "\\" in i for i in path.parts):
        raise ValueError("Invalid archive path")
    return path


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("xb") as out:
        out.write(data)


def python_runtime(archive, out):
    stdlib = {}
    with tarfile.open(archive, "r:gz") as bundle:
        for item in bundle:
            if not item.isfile():
                continue
            path = member(item.name).relative_to("python")
            parts = path.parts
            if len(parts) == 1 and (path.suffix.lower() in {".dll", ".exe"} or path.name == "LICENSE.txt"):
                write(out / path.name, bundle.extractfile(item).read())
            elif parts[0] == "DLLs" and path.suffix.lower() in {".pyd", ".dll"}:
                if not path.name.startswith(("_test", "_ctypes_test", "_tkinter", "tk86", "tcl86")):
                    write(out / path.name, bundle.extractfile(item).read())
            elif parts[0] == "Lib" and not {"test", "tests", "__pycache__", "site-packages", "ensurepip", "tkinter", "idlelib"} & set(parts[1:-1]):
                if path.suffix in {".py", ".txt", ".pem", ".pickle"}:
                    stdlib[path.relative_to("Lib").as_posix()] = bundle.extractfile(item).read()
    with zipfile.ZipFile(out / "python311.zip", "x") as dest:
        for name in sorted(stdlib):
            entry = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
            entry.external_attr = 0o644 << 16
            dest.writestr(entry, stdlib[name], compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
    write(out / "python311._pth", b"python311.zip\n.\nLib/site-packages\nimport site\n")


def dependency_wheel(wheel, site):
    with zipfile.ZipFile(wheel) as bundle:
        overrides = member_overrides(bundle)
        for item in bundle.infolist():
            if item.is_dir():
                continue
            path = member(item.filename)
            if path.parts[0].endswith(".data"):
                # Wheels can also contain pip command wrappers or development headers.
                if path.parts[1] not in ("purelib", "platlib"):
                    continue
                path = PurePosixPath(*path.parts[2:])
            if path.parts[0] in {"numpy", "matplotlib", "mpl_toolkits", "importlib_resources"} and "tests" in path.parts[1:-1]:
                continue
            if path.parts[:3] == ("numpy", "core", "include"):
                continue
            if reviewed_exclusion(SITE + path.as_posix()):
                continue
            write(site / path, overrides[item.filename] if item.filename in overrides else bundle.read(item))


def pdfium_runtime(archive, native, notices):
    with tarfile.open(archive, "r:gz") as bundle:
        for item in bundle:
            if not item.isfile():
                continue
            path = member(item.name)
            if path.as_posix() == "bin/pdfium.dll":
                write(native / path.name, bundle.extractfile(item).read())
            elif path.parts[0] == "licenses" or path.as_posix() in {"LICENSE", "VERSION", "args.gn"}:
                write(notices / path, bundle.extractfile(item).read())


def require_amd64(path):
    with path.open("rb") as stream:
        header = stream.read(64)
        if header[:2] != b"MZ":
            raise ValueError("Not a PE: " + path.name)
        stream.seek(struct.unpack_from("<I", header, 60)[0])
        if stream.read(6) != b"PE\0\0\x64\x86":
            raise ValueError("Expected AMD64: " + path.name)


def stage(args):
    args.cache.mkdir(parents=True, exist_ok=True)
    lock = json.loads(LOCK.read_bytes())
    get = partial(source, cache=args.cache, download=args.fetch)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    if args.output.exists():
        raise ValueError("Provide a fresh output directory")
    with tempfile.TemporaryDirectory(dir=args.output.parent, prefix="prepare-native-") as temp:
        root = Path(temp) / "overlay"
        program = root / "program"
        python = program / "runtime/python"
        native = program / "runtime/native64"
        notices = program / "third-party/native64"
        site = python / "Lib/site-packages"
        python_runtime(get(lock["python"]), python)
        install_msvc(get(lock["msvcp140"]), lock["msvcp140"], python, program / "third-party/msvc")
        for wheel in lock["wheels"]:
            dependency_wheel(get(wheel), site)
        write(site / "sitecustomize.py", b"import sys\nsys.dont_write_bytecode = True\n")
        pdfium_runtime(get(lock["pdfium"]), native, notices / "pdfium")
        for row in lock["python_notices"]:
            shutil.copyfile(get(row), notices / row["file"])
        shutil.copyfile(LOCK, notices / "runtime64-lock.json")
        shutil.copyfile(ROOT / "windows/runtime64-notices.txt", notices / "README.txt")
        for name in PDF_HELPERS:
            shutil.copyfile(args.helpers / name, native / name)
        shutil.copyfile(args.qt / "Qt5Core.dll", native / "Qt5Core.dll")
        for name in GCC:
            shutil.copyfile(args.mingw / name, native / name)
        collect(args.qt_source, args.mingw, args.previous_program, program)
        for path in (program / "runtime").rglob("*"):
            if path.is_file() and path.suffix.lower() in {".pyd", ".dll", ".exe"}:
                require_amd64(path)
        root.rename(args.output)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for option in ("output", "cache", "helpers", "qt", "mingw", "previous-program", "qt-source"):
        cli.add_argument("--" + option, type=Path, required=True)
    cli.add_argument("--fetch", action="store_true", help="Fetch absent artifacts from their pinned source")
    stage(cli.parse_args())
