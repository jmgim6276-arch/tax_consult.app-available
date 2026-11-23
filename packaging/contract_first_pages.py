"""Build and verify the external first-page images used by Contract Downloads."""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import tempfile
import zipfile


FORMATS = {".doc", ".docx", ".xls", ".xlsx", ".ppt", ".pptx", ".pdf"}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def material_name(info):
    name = info.filename
    if not info.flag_bits & 0x800:
        try:
            name = name.encode("cp437").decode("gb18030")
        except UnicodeError:
            pass
    return name


def other_materials(index):
    return [row for row in index["entries"] if row["collection"] == "contracts" and row["group"] == "资料其他"]


def first_document(path):
    if path.suffix.lower() != ".zip":
        return path.name, path.read_bytes()
    with zipfile.ZipFile(path) as archive:
        for info in archive.infolist():
            name = material_name(info)
            member = PurePosixPath(name.replace("\\", "/"))
            if (not info.is_dir() and not member.name.startswith(("~$", "."))
                    and "__MACOSX" not in member.parts and member.suffix.lower() in FORMATS):
                if info.file_size > 100 * 1024 * 1024:
                    raise ValueError(f"Preview member too large: {path.name}/{name}")
                return name, archive.read(info)
    raise ValueError(f"No previewable document in {path.name}")


def read_bundle(bundle, index_bytes):
    index = json.loads(index_bytes)
    rows = {row["id"]: row for row in other_materials(index)}
    images = {}
    with zipfile.ZipFile(bundle) as archive:
        manifest = json.loads(archive.read("pages.json"))
        if manifest["indexSha256"] != digest(index_bytes):
            raise ValueError("First-page bundle belongs to a different library index")
        for item in manifest["pages"]:
            key = item["id"]
            if key not in rows or key in images or not re.fullmatch(r"doc-[0-9a-f]{16}", key):
                raise ValueError(f"Unexpected or duplicate first-page ID: {key}")
            if item["sourceSha256"] != index["files"][rows[key]["path"]]:
                raise ValueError(f"Document fingerprint mismatch: {key}")
            image = archive.read(f"first-pages/{key}.png")
            if digest(image) != item["pngSha256"] or not image.startswith(b"\x89PNG\r\n\x1a\n"):
                raise ValueError(f"Incorrect first-page image: {key}")
            images[key] = image
        if not {key for key, row in rows.items() if not row["preview"]} <= images.keys():
            raise ValueError("First-page bundle is incomplete")
    return {f"program/library/first-pages/{key}.png": data for key, data in images.items()}


def build(library, destination):
    from PIL import Image
    import pypdfium2 as pdfium

    library = library.resolve()
    index_bytes = (library / "index.json").read_bytes()
    index = json.loads(index_bytes)
    pages = []
    if destination.exists():
        raise FileExistsError(destination)
    with tempfile.TemporaryDirectory() as work:
        temp = Path(work)
        for row in other_materials(index):
            preview = row.get("preview")
            if preview and (library / preview).is_file():
                try:
                    with Image.open(library / preview) as original:
                        original.load()
                    continue
                except OSError:
                    pass
            source = (library / row["path"]).resolve()
            if library not in source.parents or not re.fullmatch(r"doc-[0-9a-f]{16}", row["id"]):
                raise ValueError("Invalid library entry")
            source_hash = digest(source.read_bytes())
            if source_hash != index["files"][row["path"]]:
                raise ValueError(f"Source differs from library index: {row['id']}")
            member, data = first_document(source)
            suffix = PurePosixPath(member).suffix.lower()
            if suffix not in FORMATS:
                raise ValueError(f"Unsupported preview format: {member}")
            document_hash = digest(data)
            (temp / (document_hash + suffix)).write_bytes(data)
            pages.append(dict(id=row["id"], sourceSha256=source_hash, member=member, documentSha256=document_hash))
        renderer = Path(__file__).with_name("render-contract-pages.ps1")
        subprocess.run(["powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass",
                        "-File", str(renderer), str(temp)], check=True, timeout=900)
        for item in pages:
            stem = temp / item["documentSha256"]
            png = stem.with_suffix(".png")
            if not png.exists():
                with pdfium.PdfDocument(stem.with_suffix(".pdf")) as pdf:
                    page = pdf[0]
                    image = page.render(scale=560 / max(page.get_size())).to_pil().convert("RGB")
                    image.save(png)
            with Image.open(png) as image:
                image.thumbnail((560, 560), Image.Resampling.LANCZOS)
                image.convert("RGB").save(temp / (item["id"] + ".png"), optimize=True)
            item["pngSha256"] = digest((temp / (item["id"] + ".png")).read_bytes())
        manifest = dict(indexSha256=digest(index_bytes), pages=pages)
        with tempfile.TemporaryDirectory(dir=destination.parent) as staging:
            archive_path = Path(staging) / "pages.zip"
            with zipfile.ZipFile(archive_path, "w", compression=zipfile.ZIP_DEFLATED) as archive:
                archive.writestr("pages.json", json.dumps(manifest, ensure_ascii=False, indent=2))
                for item in pages:
                    archive.write(temp / (item["id"] + ".png"), f"first-pages/{item['id']}.png")
            read_bundle(archive_path, index_bytes)
            archive_path.rename(destination)
    print(f"{len(pages)} first pages saved to {destination}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    build(args.library, args.output)
