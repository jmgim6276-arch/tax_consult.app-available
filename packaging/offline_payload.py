"""Prepare the offline 1210 asset tree from the reviewed, immutable 1209 input."""
import argparse
import hashlib
import io
import json
import shutil
import tempfile
from pathlib import Path, PurePosixPath

from PIL import Image
from managed_release import digest, member


PINNED_1209 = "d2e52c4160e69e4b8e9389816f2c4e6b5e4a0001804b267d57d6922755e1dacf"
LIBRARY = "program/library/"
CATALOG = LIBRARY + "index.json"
SITE = "program/runtime/python/Lib/site-packages/"
TEST_ONLY_PACKAGES = {"numpy", "matplotlib", "mpl_toolkits", "importlib_resources"}
FONT_VIEW = "program/invoicebatch-ofd/scm-ofd-font-view.jar"
FONT_VIEW_SHA = "1f62d8fb205263f5a9b72546f99e16dbef713faff7d998ac836505d883acc821"
APP = Path(__file__).resolve().parents[1] / "app"
NATIVE_CONTROLS = set("cwtj dccwtj dcswtj lrje report return bfbblue bfbgreen bfbyellow".split())
RETIRED = {"program/assets/original-help/" + key + ".gif" for key in NATIVE_CONTROLS}
RETIRED.update({"program/invoicebatch-ofd/lib/batik-all-1.19.jar", "program/imageformats/qicns.dll",
                "program/imageformats/qtga.dll", "program/imageformats/qwbmp.dll"})
HELP_CATALOG = "program/assets/original-help/catalog.json"
SOURCE_ASSETS = {
    "program/invoicebatch-ofd/NOTICE.txt": APP / "invoicebatch-ofd/NOTICE.txt",
    "program/invoicebatch-ofd/dependencies.lock.json": APP / "invoicebatch-ofd/dependencies.lock.json",
    "program/social-contribution/regions.json": APP / "assets/social-contribution/regions.json",
    "program/pension-data/initial.json": APP / "assets/retirement-pension/initial.json",
}


def development_only(name):
    if not name.startswith(SITE):
        return False
    parts = PurePosixPath(name[len(SITE):]).parts
    return (parts[0] in TEST_ONLY_PACKAGES and "tests" in parts[1:-1]
            or parts[:3] == ("numpy", "core", "include"))


def encode_preview(source):
    with Image.open(source) as original:
        if original.format != "PNG" or original.width * original.height > 8_000_000:
            raise ValueError(f"Unexpected contract preview: {source}")
        rgba = original.convert("RGBA")
        paper = Image.new("RGB", rgba.size, "white")
        paper.paste(rgba, mask=rgba.getchannel("A"))
        paper.thumbnail((264, 426), Image.Resampling.LANCZOS)
        target = io.BytesIO()
        paper.save(target, "JPEG", quality=82, subsampling=0, optimize=True)
        return target.getvalue()


def write_json(path, data):
    path.write_bytes(json.dumps(data, ensure_ascii=False, separators=(",", ":")).encode("utf-8"))


def stage(base, output, font_view):
    base = base.resolve(strict=True)
    output = output.resolve()
    if output.exists() or base == output or base in output.parents or output in base.parents:
        raise ValueError("Choose a new output directory outside the input tree")
    manifest_path = member(base, "candidate.json")
    if digest(manifest_path) != PINNED_1209:
        raise ValueError("Review the new input manifest before staging a different baseline")
    if digest(font_view) != FONT_VIEW_SHA:
        raise ValueError("The OFDRW font adapter differs from the reproducible build")
    rows = json.loads(manifest_path.read_bytes())["files"]
    payload = base / "payload"
    index_bytes = member(payload, CATALOG).read_bytes()
    expected = {row["path"]: row for row in rows}
    if hashlib.sha256(index_bytes).hexdigest() != expected[CATALOG]["sha256"]:
        raise ValueError("Contract index failed verification")
    index = json.loads(index_bytes)
    previews = {row["preview"] for row in index["entries"] if row.get("preview")}
    documents = {row["path"] for row in index["entries"] if row.get("path")}
    if len(previews) != 1307 or previews & documents or any(
            not p.startswith("contracts/") or not p.endswith(".png") or p not in index["files"]
            for p in previews):
        raise ValueError("Contract preview inventory changed")

    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as temporary:
        work = Path(temporary) / "stage"
        target = work / "payload"
        target.mkdir(parents=True)
        preview_paths, converted, pruned, retired = {}, {}, [], []
        generated = {}
        for row in rows:
            name = row["path"]
            source = member(payload, name)
            if source.stat().st_size != row["size"] or digest(source) != row["sha256"]:
                raise ValueError(f"Input failed verification: {name}")
            if development_only(name):
                pruned.append(row)
                continue
            if name in RETIRED:
                retired.append(row)
                continue
            if name == CATALOG:
                continue
            if name == HELP_CATALOG:
                catalog = json.loads(source.read_bytes())
                if {r["id"] for r in catalog if r["id"] in NATIVE_CONTROLS} != NATIVE_CONTROLS:
                    raise ValueError("Unexpected native control inventory")
                destination = target / name
                destination.parent.mkdir(parents=True, exist_ok=True)
                write_json(destination, [r for r in catalog if r["id"] not in NATIVE_CONTROLS])
                continue
            if name in SOURCE_ASSETS:
                destination = target / name
                destination.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(SOURCE_ASSETS[name], destination)
                continue
            relative = name.removeprefix(LIBRARY)
            if name.startswith(LIBRARY) and relative in previews:
                if index["files"].pop(relative) != row["sha256"]:
                    raise ValueError(f"Index preview hash differs: {relative}")
                if row["sha256"] not in converted:
                    data = encode_preview(source)
                    checksum = hashlib.sha256(data).hexdigest()
                    preview_name = f"contract-previews/{checksum}.jpg"
                    destination = target / LIBRARY / preview_name
                    destination.parent.mkdir(parents=True, exist_ok=True)
                    if not destination.exists():
                        destination.write_bytes(data)
                    converted[row["sha256"]] = preview_name
                    generated[preview_name] = checksum
                preview_paths[relative] = converted[row["sha256"]]
                continue
            destination = target / name
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, destination)
        if set(preview_paths) != previews:
            raise ValueError("One or more contract previews are absent from the manifest")
        for entry in index["entries"]:
            if entry.get("preview"):
                entry["preview"] = preview_paths[entry["preview"]]
        index["files"].update(generated)
        write_json(target / CATALOG, index)
        shutil.copyfile(font_view, target / FONT_VIEW)
        for name, checksum in index["files"].items():
            if digest(member(target / LIBRARY, name)) != checksum:
                raise ValueError(f"Final library index mismatch: {name}")
        originals = [e for e in rows if e["path"].removeprefix(LIBRARY) in previews]
        final_rows = []
        for path in sorted(v for v in target.rglob("*") if v.is_file()):
            final_rows.append({"path": path.relative_to(target).as_posix(), "size": path.stat().st_size,
                               "sha256": digest(path)})
        actual = {r["path"]: r for r in final_rows}
        if {r["path"] for r in retired} != RETIRED:
            raise ValueError("Pinned input missing a retired component")
        for name, input_path in SOURCE_ASSETS.items():
            if actual[name]["sha256"] != digest(input_path):
                raise ValueError(f"Staged source asset differs: {name}")
        changed = {CATALOG, HELP_CATALOG} | set(SOURCE_ASSETS) | RETIRED | {r["path"] for r in pruned + originals}
        additions = {LIBRARY + p for p in generated} | {FONT_VIEW}
        if actual[FONT_VIEW]["sha256"] != FONT_VIEW_SHA or set(actual).difference(expected) != additions or any(
                actual.get(name) != row for name, row in expected.items() if name not in changed):
            raise ValueError("Unexpected changes outside the asset allowlist")
        write_json(work / "files.json", final_rows)
        stats = {"sourceManifestSha256": PINNED_1209, "sourceMembers": len(rows),
                 "outputMembers": len(final_rows), "contractPreviews": len(previews),
                 "uniqueJpegs": len(generated), "untouchedContractDocuments": len({
                     e['path'] for e in index['entries'] if e['collection']=='contracts' and e.get('path')}),
                 "previewPngBytes": sum(r["size"] for r in originals),
                 "previewJpegBytes": sum(actual[LIBRARY + p]["size"] for p in generated),
                 "prunedDevelopmentFiles": len(pruned), "prunedDevelopmentBytes": sum(r["size"] for r in pruned),
                 "retiredRuntimeFiles": retired,
                 "sourceBytes": sum(r["size"] for r in rows), "outputBytes": sum(r["size"] for r in final_rows)}
        write_json(work / "asset-report.json", stats)
        write_json(work / "removed-development-files.json", pruned)
        work.rename(output)
    return stats


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", required=True, type=Path, help="1209 staging directory containing candidate.json and payload/")
    parser.add_argument("--output", required=True, type=Path, help="Fresh directory on the build volume")
    parser.add_argument("--font-view", required=True, type=Path, help="Output of ofdrw/build_font_view.py")
    args = parser.parse_args()
    print(json.dumps(stage(args.base, args.output, args.font_view), ensure_ascii=False, indent=2))
