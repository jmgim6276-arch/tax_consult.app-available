"""Check the actual resource table and PE flags of the four customer-facing helpers."""
import argparse
import ctypes
from ctypes import wintypes
import json
from pathlib import Path
import struct
import xml.etree.ElementTree as ET


def check(path):
    raw = path.read_bytes()
    pe = struct.unpack_from("<I", raw, 60)[0]
    if raw[pe:pe + 4] != b"PE\0\0":
        raise ValueError(f"Invalid PE in {path.name}")
    optional = pe + 24
    flags = struct.unpack_from("<H", raw, optional + 70)[0]
    data = optional + {0x10b: 96, 0x20b: 112}[struct.unpack_from("<H", raw, optional)[0]]
    reloc_rva, reloc_length = struct.unpack_from("<II", raw, data + 5 * 8)
    if flags & 0x140 != 0x140 or not reloc_rva or not reloc_length:
        raise ValueError(f"Missing ASLR, DEP or relocation data in {path.name}")
    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel.LoadLibraryExW.argtypes = [wintypes.LPCWSTR, wintypes.HANDLE, wintypes.DWORD]
    kernel.LoadLibraryExW.restype = wintypes.HMODULE
    kernel.FreeLibrary.argtypes = [wintypes.HMODULE]
    for name, args, result in [
            ("FindResourceW", [wintypes.HMODULE, ctypes.c_void_p, ctypes.c_void_p], wintypes.HANDLE),
            ("SizeofResource", [wintypes.HMODULE, wintypes.HANDLE], wintypes.DWORD),
            ("LoadResource", [wintypes.HMODULE, wintypes.HANDLE], wintypes.HANDLE),
            ("LockResource", [wintypes.HANDLE], ctypes.c_void_p)]:
        function = getattr(kernel, name)
        function.argtypes, function.restype = args, result
    handle = kernel.LoadLibraryExW(str(path.resolve()), None, 0x2)  # data only
    if not handle:
        raise ctypes.WinError(ctypes.get_last_error())
    try:
        def resource(kind):
            r = kernel.FindResourceW(handle, 1, kind)
            n = kernel.SizeofResource(handle, r) if r else 0
            ptr = kernel.LockResource(kernel.LoadResource(handle, r)) if n else None
            if not ptr:
                raise ValueError(f"Missing resource {kind} in {path.name}")
            return ctypes.string_at(ptr, n)

        level = ET.fromstring(resource(24)).find(".//{urn:schemas-microsoft-com:asm.v3}requestedExecutionLevel")
        if level is None or level.attrib != {"level": "asInvoker", "uiAccess": "false"}:
            raise ValueError(f"Unexpected manifest in {path.name}")
        strings = resource(16).decode("utf-16-le")
        for value in ("税参谋2.0", "2.0.0.1210", path.name):
            if value not in strings:
                raise ValueError(f"Missing version information in {path.name}: {value}")
    finally:
        kernel.FreeLibrary(handle)
    return dict(file=path.name, asInvoker=True, ASLR=True, DEP=True, relocationBytes=reloc_length)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("helpers", type=Path, nargs=4)
    args = parser.parse_args()
    expected = {"installer-verify.exe", "excel-parser.exe", "pdf-parser.exe", "invoice-processing-pdf-worker.exe"}
    if {p.name for p in args.helpers} != expected:
        parser.error("Supply the four built helpers")
    print(json.dumps([check(p) for p in args.helpers], indent=2))
