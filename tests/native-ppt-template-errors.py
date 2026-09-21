"""Reject damaged native template inputs without replacing a previous report."""
from pathlib import Path
import struct
import subprocess
import sys
import zipfile

exe, template, root = map(Path, sys.argv[1:4])
root.mkdir(parents=True, exist_ok=True)
source = template.read_bytes()
cases = {"truncated": source[:100], "not-zip": b"not a presentation"}
bad_crc = bytearray(source)
central = bad_crc.index(b"PK\x01\x02")
struct.pack_into("<I", bad_crc, central + 16, struct.unpack_from("<I", bad_crc, central + 16)[0] ^ 1)
cases["bad-crc"] = bad_crc
for name, data in cases.items():
    (root / (name + ".pptx")).write_bytes(data)
with zipfile.ZipFile(template) as archive:
    parts = {name: archive.read(name) for name in archive.namelist()}
for name, omit in (("missing-slide", "ppt/slides/slide1.xml"), ("missing-layout", "ppt/slideLayouts/slideLayout1.xml")):
    with zipfile.ZipFile(root / (name + ".pptx"), "w", zipfile.ZIP_DEFLATED) as archive:
        for part, data in parts.items():
            if part != omit:
                archive.writestr(part, data)
for path in sorted(root.glob("*.pptx")):
    output = root / "previous-report.bin"
    output.write_bytes(b"prior successful output")
    run = subprocess.run([str(exe.resolve()), "--copy", str(path.resolve()), str(output.resolve())], capture_output=True, timeout=20)
    assert run.returncode == 20 and run.stderr, f"{path.name}: invalid template was not explicitly rejected"
    assert output.read_bytes() == b"prior successful output", "Failed job replaced previous report"
    print("PASS reject without changing output:", path.name)
