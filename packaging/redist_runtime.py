"""Extract only the hash-pinned Microsoft app-local redist, without installing anything."""
import hashlib
import os
from pathlib import Path
import struct
import subprocess
import tempfile


def extract_bundle_cab(bundle, offset, entry, directory):
    if bundle[offset:offset+8] != b"MSCF\0\0\0\0":
        raise ValueError("Unexpected WiX Burn cabinet header")
    length = struct.unpack_from("<I", bundle, offset + 8)[0]
    if not 36 <= length <= len(bundle) - offset:
        raise ValueError("Unexpected cabinet length")
    cab = directory / (str(offset) + ".cab")
    cab.write_bytes(bundle[offset:offset+length])
    return expand(cab, entry, directory)


def expand(cab, entry, directory):
    utility = Path(os.environ["SystemRoot"]) / "System32/expand.exe"
    subprocess.run([str(utility), "-F:" + entry, str(cab), str(directory)],
                   check=True, capture_output=True, timeout=120)
    result = directory / entry
    if not result.is_file():
        raise ValueError("Redistributable archive is missing " + entry)
    return result


def install(source, lock, python, notices):
    bundle = source.read_bytes()  # The caller already validated the pinned vendor bundle.
    with tempfile.TemporaryDirectory(dir=python.parent) as work:
        root = Path(work)
        cab = extract_bundle_cab(bundle, lock["payload_cab_offset"], lock["minimum_cab_member"], root)
        if hashlib.sha256(cab.read_bytes()).hexdigest() != lock["minimum_cab_sha256"]:
            raise ValueError("Unexpected Microsoft AMD64 redistributable cabinet")
        dll = expand(cab, "msvcp140.dll_amd64", root).read_bytes()
        if hashlib.sha256(dll).hexdigest() != lock["dll_sha256"]:
            raise ValueError("Unexpected Microsoft AMD64 C++ runtime")
        (python / "msvcp140.dll").write_bytes(dll)
        license = extract_bundle_cab(bundle, lock["ux_cab_offset"], "u4", root).read_bytes()
        if hashlib.sha256(license).hexdigest() != lock["license_sha256"]:
            raise ValueError("Unexpected Microsoft redistributable license")
        notices.mkdir(parents=True, exist_ok=True)
        (notices / "Microsoft-redistributable-license.rtf").write_bytes(license)
