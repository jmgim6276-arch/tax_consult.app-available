"""Verify the actual packaged x64 Word worker without executing it."""
import hashlib
import struct
from xml.etree import ElementTree

from .windows_resources import pe_resources


def verify_word_worker(path):
    data = path.read_bytes()

    def require(ok, message):
        if not ok:
            raise ValueError(f"{path.name}: {message}")

    require(data.startswith(b"MZ") and len(data) >= 64, "missing DOS header")
    pe = struct.unpack_from("<I", data, 60)[0]
    require(pe + 24 <= len(data) and data[pe:pe + 4] == b"PE\0\0", "missing PE header")
    machine, sections = struct.unpack_from("<HH", data, pe + 4)
    opt_size, attributes = struct.unpack_from("<HH", data, pe + 20)
    opt = pe + 24
    require(machine == 0x8664 and opt_size >= 160 and opt + opt_size + sections * 40 <= len(data),
            "expected an AMD64 image")
    require(struct.unpack_from("<H", data, opt)[0] == 0x20b, "expected PE32+")
    require(attributes & 0x20 and attributes & 2 and not attributes & 0x2000,
            "expected a large-address-aware executable")
    flags = struct.unpack_from("<H", data, opt + 70)[0]
    require(flags & 0x40, "missing DYNAMIC_BASE")
    require(flags & 0x100, "missing NX_COMPAT")
    require(not attributes & 1 and struct.unpack_from("<I", data, opt + 108)[0] >= 6,
            "missing base relocations")
    rva, size = struct.unpack_from("<II", data, opt + 112 + 5 * 8)
    require(rva and size >= 10, "empty relocation directory")
    for i in range(sections):
        pos = opt + opt_size + i * 40
        base, raw_size, raw_at = struct.unpack_from("<III", data, pos + 12)
        if base <= rva and rva + size <= base + raw_size:
            start = raw_at + rva - base
            break
    else:
        raise ValueError(f"{path.name}: relocation directory has no file backing")
    end = start + size
    require(end <= len(data), "truncated relocations")
    image_size = struct.unpack_from("<I", data, opt + 56)[0]
    fixups = 0
    while start < end:
        require(start + 8 <= end, "truncated relocation block header")
        page, length = struct.unpack_from("<II", data, start)
        require(length >= 8 and length % 2 == 0 and start + length <= end, "invalid relocation block")
        for (entry,) in struct.iter_unpack("<H", data[start + 8:start + length]):
            if entry >> 12 == 10:
                require(page + (entry & 0xfff) + 8 <= image_size, "relocation outside image")
                fixups += 1
        start += length
    require(fixups, "no usable AMD64 DIR64 relocations")

    manifest = pe_resources(path, 24).get(1)
    require(manifest, "missing application manifest at ID 1")
    levels = ElementTree.fromstring(manifest).findall(
        "./{urn:schemas-microsoft-com:asm.v3}trustInfo/{urn:schemas-microsoft-com:asm.v3}security/"
        "{urn:schemas-microsoft-com:asm.v3}requestedPrivileges/{urn:schemas-microsoft-com:asm.v3}requestedExecutionLevel")
    require(len(levels) == 1 and levels[0].get("level") == "asInvoker"
            and levels[0].get("uiAccess", "false") == "false", "expected asInvoker without uiAccess")
    version = pe_resources(path, 16).get(1, b"")
    require(b"\xbd\x04\xef\xfe" in version and "word-export-worker.exe".encode("utf-16-le") in version,
            "missing Word worker VersionInfo or OriginalFilename")
    for text in ("税参谋 Word 报告导出", "税参谋2.0"):
        require((text + "\0").encode("utf-16-le") in version, "incorrect Chinese version strings")
    return dict(role=path.name, sha256=hashlib.sha256(data).hexdigest(), architecture="AMD64",
                LAA=True, DYNAMIC_BASE=True, DEP=True, relocations=size, dir64Fixups=fixups,
                requestedLevel=[levels[0].attrib], versionInfo=True, helper=True)

