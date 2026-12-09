"""Packaging constraints for updates consumed by the shipped 1210 Windows launcher."""
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo


def check_paths(previous, target):
    """A clean 1210 install cannot copy an old read-only content object to a new path."""
    old_paths = {item["path"]: item["sha256"] for item in previous}
    old_hashes = set(old_paths.values())
    collisions = [item["path"] for item in target if item["sha256"] in old_hashes
                  and old_paths.get(item["path"]) != item["sha256"]]
    if collisions:
        raise ValueError("Frozen 1210 launcher cannot migrate read-only content to: "
                         + ", ".join(sorted(collisions)))


def collect_component_licenses(files, output):
    """Keep original vendor notice bytes and hierarchy in a single Explorer-readable ZIP."""
    prefix = "program/third-party/native64/"
    groups = {"mingw", "pdfium", "qt"}
    licenses = {name: path for name,path in files.items()
                if name.startswith(prefix) and name[len(prefix):].split("/",1)[0].casefold() in groups}
    if {name[len(prefix):].split("/",1)[0].casefold() for name in licenses} != groups:
        raise ValueError("The native runtime license groups are incomplete")
    archive = Path(output) / "component-licenses.zip"
    with ZipFile(archive,"x",compression=ZIP_DEFLATED) as package:
        for name, path in sorted(licenses.items()):
            relative = name[len(prefix):]
            entry = ZipInfo(relative)
            entry.create_system = 0
            package.writestr(entry,path.read_bytes(),compress_type=ZIP_DEFLATED,compresslevel=6)
    with ZipFile(archive) as package:
        for name,path in licenses.items():
            if package.read(name[len(prefix):]) != path.read_bytes():
                raise ValueError("License archive differs from source: " + name)
    return {**{n:p for n,p in files.items() if n not in licenses}, prefix+archive.name:archive}
