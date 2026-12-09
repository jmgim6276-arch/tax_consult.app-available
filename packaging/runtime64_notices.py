"""Collect redistribution notices from the exact offline build inputs."""
import hashlib
import json
import re
from pathlib import Path
import shutil


def collect(qt_source, mingw_bin, previous, program):
    qt_source = qt_source.resolve()
    third = program / "third-party"
    notices = third / "native64"
    files = {qt_source / n for n in ("LICENSE.GPL3", "LICENSE.LGPL3")}
    for attr in (qt_source / "src").rglob("qt_attribution.json"):
        content = attr.read_text("utf-8-sig")
        if not any(key in content.lower() for key in ("qtcore", "qtgui")):
            continue
        files.add(attr)
        for rel in re.findall(r'"LicenseFile"\s*:\s*"([^"]+)"', content):
            path = (attr.parent / rel).resolve()
            path.relative_to(qt_source)
            files.add(path)
    for file in files:
        dst = notices / "qt" / file.relative_to(qt_source)
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(file, dst)
    for name in ("gcc", "mingw-w64", "winpthreads"):
        shutil.copytree(mingw_bin.parent / "licenses" / name, notices / "mingw" / name)
    text = (previous / "third-party/README.txt").read_text("utf-8-sig")
    start = text.index("CPython 3.8.10:")
    end = text.index("PPT dependency notices:", start)
    text = text[:start] + "64-bit PDF and Python runtimes: native64/README.txt and native64/runtime64-lock.json.\n" + text[end:]
    (third / "README.txt").write_bytes(text.encode())
    reqs = (previous / "third-party/ppt-requirements.txt").read_text("utf-8-sig").splitlines()
    reqs = ["# CPython 3.11.18 x64; see native64/runtime64-lock.json."] + [s for s in reqs if not s.startswith("#")]
    (third / "ppt-requirements.txt").write_bytes(("\n".join(reqs) + "\n").encode())
    msvc = third / "msvc"
    msvc.mkdir(exist_ok=True)
    records = []
    for name in ("msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll"):
        with (program / "runtime/python" / name).open("rb") as f:
            records.append(dict(name=name, sha256=hashlib.file_digest(f, "sha256").hexdigest(), architecture="AMD64"))
    (msvc / "runtime-files.json").write_bytes((json.dumps(records, indent=2) + "\n").encode())
    shutil.copyfile(Path(__file__).parent / "windows/runtime64-msvc.txt", msvc / "NOTICE.txt")
