"""Prepare only owned Windows executables in a private build staging directory."""
import argparse
import hashlib
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from sign_pe import WORKERS, sign
from regression_gate.word_worker_pe import verify_word_worker


def prepare(payload, launcher, frozen, require_native64=False):
    # Never sign through a link into an installed or already frozen copy.
    program = payload / "program"
    files = [("business", program / "caishui-ui-shell.exe")]
    native = program / "runtime" / "native64"
    has_native = native.is_dir() or require_native64
    for name in sorted(WORKERS):
        if name == "word-export-worker.exe" and not has_native:
            continue
        directory = native if has_native and name != "excel-parser.exe" else program
        files.append(("worker", directory / name))
    files.append(("new-bootstrap", launcher))
    for _, path in files:
        if path.is_symlink() or not path.is_file() or path.stat().st_nlink != 1:
            raise ValueError(f"Expected a private staging copy of {path.name}")
    if has_native:
        verify_word_worker(native / "word-export-worker.exe")
    if frozen:
        with launcher.open("rb") as stream:
            if hashlib.file_digest(stream, "sha256").hexdigest() != frozen:
                raise ValueError("Launcher does not match the frozen 1210 bootstrap")
    for role, path in files:
        sign(role, path, verify_only=(role == "new-bootstrap" and frozen is not None))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--payload", type=Path, required=True)
    parser.add_argument("--launcher", type=Path, required=True)
    parser.add_argument("--require-native64", action="store_true", help="Require all 1211+ native PDF and Word workers")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--first-1210-build", action="store_true", help="Initialize the new bootstrap before freezing it")
    group.add_argument("--frozen-bootstrap-sha256", help="Reuse the exact previously signed bootstrap")
    args = parser.parse_args()
    prepare(args.payload, args.launcher, args.frozen_bootstrap_sha256, args.require_native64)
