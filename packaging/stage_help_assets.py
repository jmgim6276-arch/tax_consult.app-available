"""Stage the two externalized Qt resource collections beside the application."""
import argparse
import hashlib
import json
import xml.etree.ElementTree as ET
from pathlib import Path, PurePosixPath

COLLECTIONS = ("assets/original-help/originalhelp.qrc", "dialogs/sourceinfo.qrc")


def mappings(app):
    seen = set()
    for collection in COLLECTIONS:
        qrc = app / collection
        for group in ET.parse(qrc).findall("qresource"):
            prefix = group.attrib["prefix"].strip("/")
            for file in group.findall("file"):
                name = prefix + "/" + file.get("alias", file.text)
                if (not name or any(part in ("", ".", "..") for part in name.split("/"))
                        or "\\" in name or ":" in name or name.casefold() in seen):
                    raise ValueError(f"Invalid or duplicate alias: {name}")
                seen.add(name.casefold())
                source = (qrc.parent / file.text).resolve(strict=True)
                if app.resolve() not in source.parents:
                    raise ValueError(f"Source outside app: {source}")
                yield PurePosixPath("assets") / name, source


def stage(app, destination, inventory=None):
    rows = []
    for name, source in mappings(app):
        target = destination / name
        target.parent.mkdir(parents=True, exist_ok=True)
        data = source.read_bytes()
        if not target.exists() or target.read_bytes() != data:
            target.write_bytes(data)
        rows.append(dict(path="program/" + name.as_posix(), size=len(data),
                         sha256=hashlib.sha256(data).hexdigest()))
    if inventory:
        inventory.write_text(json.dumps(sorted(rows, key=lambda r: r["path"]), ensure_ascii=False,
                                        separators=(",", ":")), encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("app", type=Path)
    parser.add_argument("program", type=Path)
    parser.add_argument("--inventory", type=Path)
    args = parser.parse_args()
    stage(args.app, args.program, args.inventory)
