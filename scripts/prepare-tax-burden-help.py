"""Restore the two original help GIF headers into a new candidate directory."""
import argparse
import hashlib
import json
from pathlib import Path


def prepare(source: Path, output: Path):
    if output.exists():
        raise ValueError("Output must be a new directory; existing resources are preserved")
    restored = {}
    provenance = []
    for name in ("zzssfl", "zzssflyc"):
        data = (source / name).read_bytes()
        if data[:6] != b"PPPPPP":
            raise ValueError("Unexpected original header: " + name)
        gif = b"GIF89a" + data[6:]
        restored[name + ".gif"] = gif
        provenance.append({"original": name, "originalSha256": hashlib.sha256(data).hexdigest(),
                           "file": name + ".gif", "sha256": hashlib.sha256(gif).hexdigest(),
                           "bytes": len(gif), "change": "Only bytes 0..5: PPPPPP -> GIF89a"})
    output.mkdir(parents=True)
    for name, data in restored.items():
        (output / name).write_bytes(data)
    (output / "provenance.json").write_text(json.dumps({
        "issue": "https://github.com/jmgim6276-arch/caishui-suiyue/issues/79",
        "source": "Original seps assets referenced by qsflkzdlg.cpp",
        "files": provenance}, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--source", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    prepare(args.source, args.output)
