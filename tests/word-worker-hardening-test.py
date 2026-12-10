"""Run on a genuine, unsigned build of the x64 Word worker on Windows."""
import argparse
from pathlib import Path
import struct
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from regression_gate.word_worker_pe import verify_word_worker


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("worker", type=Path)
    args = parser.parse_args()
    evidence = verify_word_worker(args.worker)
    original = args.worker.read_bytes()
    pe = struct.unpack_from("<I", original, 60)[0]
    optional = pe + 24
    flags = struct.unpack_from("<H", original, optional + 70)[0]
    characteristics = struct.unpack_from("<H", original, pe + 22)[0]
    edits = [
        ("AMD64", pe + 4, struct.pack("<H", 0x14c)),
        ("large-address-aware", pe + 22, struct.pack("<H", characteristics & ~0x20)),
        ("DYNAMIC_BASE", optional + 70, struct.pack("<H", flags & ~0x40)),
        ("NX_COMPAT", optional + 70, struct.pack("<H", flags & ~0x100)),
        ("empty relocation", optional + 112 + 5 * 8, bytes(8)),
    ]
    reloc_rva = struct.unpack_from("<I", original, optional + 112 + 5 * 8)[0]
    sections = struct.unpack_from("<H", original, pe + 6)[0]
    section_table = optional + struct.unpack_from("<H", original, pe + 20)[0]
    for i in range(sections):
        section = section_table + 40 * i
        base, raw_size, file_offset = struct.unpack_from("<III", original, section + 12)
        if base <= reloc_rva < base + raw_size:
            first_block = file_offset + reloc_rva - base
            break
    # Keep a nonempty, file-backed directory while replacing every fixup with padding.
    reloc_size = struct.unpack_from("<I", original, optional + 116 + 5 * 8)[0]
    padding_block = struct.pack("<II", 0, reloc_size) + bytes(reloc_size - 8)
    edits.append(("no usable AMD64 DIR64", first_block, padding_block))
    for marker, encoding, text in [("asInvoker", "utf8", "asInvoker"),
                                   ("OriginalFilename", "utf-16-le", "word-export-worker.exe"),
                                   ("Chinese version strings", "utf-16-le", "税参谋 Word 报告导出")]:
        encoded = text.encode(encoding)
        if original.count(encoded) != 1:
            raise AssertionError(f"Expected a unique {marker} resource value")
        edits.append((marker, original.index(encoded), ("x" + text[1:]).encode(encoding)))
    with tempfile.TemporaryDirectory() as directory:
        for reason, offset, value in edits:
            # Use a separate file per case. Windows caches loaded resource files by path.
            path = Path(directory) / (str(offset) + "-" + reason + ".exe")
            path.write_bytes(original[:offset] + value + original[offset + len(value):])
            try:
                verify_word_worker(path)
            except ValueError as exc:
                if reason not in str(exc):
                    raise
            else:
                raise AssertionError(f"Accepted invalid worker: {reason}")
            print("Rejected", reason)
    print("PASS", evidence)


if __name__ == "__main__":
    main()

