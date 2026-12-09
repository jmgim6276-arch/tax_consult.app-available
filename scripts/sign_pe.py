"""Apply the release's optional Windows publisher signature before hashing its PE."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess
from urllib.parse import urlsplit


WORKERS = {"excel-parser.exe", "pdf-parser.exe", "invoice-processing-pdf-worker.exe", "word-export-worker.exe"}
LEGACY_BOOTSTRAP = "ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76"


def nsis_uninstaller(path):
    tmp = os.environ.get("CAISHUI_NSIS_SIGN_TMP")
    if not tmp or path.parent != Path(tmp).resolve(strict=True) or path.stat().st_nlink != 1:
        return False
    with path.open("rb") as stream:
        header = stream.read(64)
        if len(header) != 64 or header[:2] != b"MZ":
            return False
        stream.seek(struct.unpack_from("<I", header, 60)[0])
        coff = stream.read(24)
        if len(coff) != 24 or coff[:4] != b"PE\0\0":
            return False
        flags = struct.unpack_from("<H", coff, 22)[0]
        return flags & 0x2002 == 2  # executable, not DLL


def sign(role, path, verify_only=False):
    mode = os.environ.get("CAISHUI_SIGN_MODE", "off")
    path = Path(path).resolve(strict=True)
    if role == "uninstaller" and not nsis_uninstaller(path):
        raise ValueError("Expected an NSIS-generated executable in this private build directory")
    if (role != "uninstaller" and path.suffix.casefold() != ".exe") or path.name.casefold() in {"java.exe", "python.exe"}:
        raise ValueError("Expected a first-party Windows executable")
    if path.name.casefold() in {"税参谋2.0.exe", "launcher.exe"} and role != "new-bootstrap":
        raise ValueError("Use the dedicated first-build launcher signing step")
    names = {"business": "caishui-ui-shell.exe", "verifier": "installer-verify.exe"}
    if role in names and path.name.casefold() != names[role]:
        raise ValueError("Unexpected PE name for this build step")
    if role == "installer" and not (path.name.endswith("-完整安装包.exe")
            or path.name.startswith("Caishui-Test-") and path.name.endswith("-Setup.exe")):
        raise ValueError("Unexpected installer name")
    if role == "worker" and path.name.casefold() not in WORKERS:
        raise ValueError("Unexpected worker")
    if role == "new-bootstrap":
        if path.name.casefold() not in {"税参谋2.0.exe", "launcher.exe"}:
            raise ValueError("Unexpected launcher filename")
        with path.open("rb") as stream:
            if hashlib.file_digest(stream, "sha256").hexdigest() == LEGACY_BOOTSTRAP:
                raise ValueError("The released 1201 launcher is frozen")
            stream.seek(0x3c)
            pe = struct.unpack("<I", stream.read(4))[0]
            stream.seek(pe)
            if stream.read(4) != b"PE\0\0":
                raise ValueError("Invalid native launcher header")
            stream.seek(pe + 24)
            magic = struct.unpack("<H", stream.read(2))[0]
            directory = {0x10b: 96, 0x20b: 112}[magic]
            stream.seek(pe + 24 + directory + 4 * 8)
            _, signature_bytes = struct.unpack("<II", stream.read(8))
            if signature_bytes and not verify_only:
                raise ValueError("Already signed launcher must be reused and verified")
    if role not in {"business", "verifier", "installer", "uninstaller", "worker", "new-bootstrap"}:
        raise ValueError("Unknown PE role")
    if mode == "off":
        return
    if mode != "required":
        raise ValueError("CAISHUI_SIGN_MODE must be off or required")
    tool = Path(os.environ["CAISHUI_SIGNTOOL"])
    cert = os.environ["CAISHUI_SIGN_CERT_SHA1"]
    if not tool.is_absolute() or not tool.is_file() or tool.name.casefold() != "signtool.exe":
        raise ValueError("Configure the Windows SDK signtool.exe absolute path")
    if not re.fullmatch(r"[0-9A-Fa-f]{40}", cert):
        raise ValueError("Configure the certificate store SHA-1 thumbprint")
    if not verify_only:
        timestamp = os.environ["CAISHUI_SIGN_TIMESTAMP_URL"]
        url = urlsplit(timestamp)
        if url.scheme != "https" or not url.hostname or url.username or url.password or url.fragment:
            raise ValueError("Configure an HTTPS RFC3161 timestamp service")
        subprocess.run([str(tool), "sign", "/fd", "SHA256", "/sha1", cert, "/tr", timestamp,
                        "/td", "SHA256", str(path)], check=True)
    subprocess.run([str(tool), "verify", "/pa", "/all", "/tw", str(path)], check=True)
    env = {**os.environ, "SCM_PE_VERIFY_PATH": str(path)}
    # Bind the signer identity as well as Windows policy, including on direct qmake builds.
    powershell = Path(os.environ["SystemRoot"]) / "System32/WindowsPowerShell/v1.0/powershell.exe"
    fingerprint = subprocess.check_output([str(powershell), "-NoProfile", "-NonInteractive", "-Command",
        "(Get-AuthenticodeSignature -LiteralPath $env:SCM_PE_VERIFY_PATH).SignerCertificate.Thumbprint"],
        env=env, text=True).strip()
    if fingerprint.casefold() != cert.casefold():
        raise ValueError("The PE is signed with a different publisher certificate")



if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify-only", action="store_true")
    parser.add_argument("role", choices=("business", "worker", "new-bootstrap", "verifier", "uninstaller", "installer"))
    parser.add_argument("file", type=Path)
    args = parser.parse_args()
    sign(args.role, args.file, args.verify_only)
