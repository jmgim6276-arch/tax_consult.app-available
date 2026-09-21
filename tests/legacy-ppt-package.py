"""Check visible legacy PPT slides and preservation of the original template.

Usage: python tests/legacy-ppt-package.py OUTPUT_DIRECTORY TEMPLATE_DIRECTORY
Checks packaging and template structure, not full HTML/PPTX accounting parity.
"""
import pathlib
import posixpath
import re
import sys
import xml.etree.ElementTree as ET
import zipfile

NS = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
      "a": "http://schemas.openxmlformats.org/drawingml/2006/main",
      "r": "http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def read_deck(path):
    with zipfile.ZipFile(path) as archive:
        assert archive.testzip() is None, "Corrupt Office package"
        entries = set(archive.namelist())
        presentation = ET.fromstring(archive.read("ppt/presentation.xml"))
        rels = ET.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))
        targets = {rel.attrib["Id"]: rel.attrib["Target"] for rel in rels}
        slides = []
        for item in presentation.find("p:sldIdLst", NS):
            target = targets[item.attrib["{" + NS["r"] + "}id"]]
            name = posixpath.normpath(posixpath.join("ppt", target))
            slide = ET.fromstring(archive.read(name))
            texts = [node.text or "" for node in slide.findall(".//a:t", NS)]
            slides.append((item.attrib["id"], name, texts))
        assert slides, "No visible slides"
        for name in entries:
            if name.endswith(".rels"):
                base = posixpath.dirname(posixpath.dirname(name))
                for rel in ET.fromstring(archive.read(name)):
                    if rel.attrib.get("TargetMode") == "External":
                        continue
                    target = rel.attrib["Target"]
                    resolved = target.lstrip("/") if target.startswith("/") else posixpath.normpath(posixpath.join(base, target))
                    assert resolved in entries, "Broken Office relationship"
        masters = {name: archive.read(name) for name in entries
                   if re.fullmatch(r"ppt/(slideMasters|slideLayouts|theme)/[^/]+\.xml", name)}
        images = len([name for name in entries if name.startswith("ppt/media/")])
        return presentation.find("p:sldSz", NS).attrib, slides, masters, images


def check(path, template):
    size, slides, masters, images = read_deck(path)
    original_size, original_slides, original_masters, original_images = read_deck(template)
    assert size == original_size, "Slide dimensions changed"
    assert len(slides) <= len(original_slides), "Unexpected additional slides"
    original_ids = {slide[0] for slide in original_slides}
    assert all(slide[0] in original_ids for slide in slides), "Lost original slide identities"
    # XML serialization may change namespace prefixes; compare parsed structures.
    def normalized(xml):
        def visit(node):
            return node.tag, sorted(node.attrib.items()), node.text or "", [visit(child) for child in node]
        return visit(ET.fromstring(xml))
    assert masters.keys() == original_masters.keys(), "Template master/layout inventory changed"
    for name in masters:
        assert normalized(masters[name]) == normalized(original_masters[name]), "Template master or theme changed"
    assert images > original_images, "No generated charts were embedded"
    text = "\n".join(text for _, _, texts in slides for text in texts)
    assert "suggest" not in text and "replace_map" not in text, "Unresolved script placeholders"
    # Exact synthetic amounts from legacy-ppt-reuse.cpp, in the native tables.
    for amount in ("1,200,000.00", "720,000.00"):
        assert amount in text, "Unreadable or altered report amount"
    if path.parent.name == "special":
        assert '匿名"A"\\测试{1+2}' in text, "Spreadsheet text was interpreted as Python"
        if path.stem == "financial":
            assert "引号'与\"及{1+2}" in text and "第二行" in text, "Narrative text escaping failed"
    print(f"PASS {path.parent.name}/{path.name}: {len(slides)} slides; original masters, themes and charts")


if __name__ == "__main__":
    root, templates = map(pathlib.Path, sys.argv[1:3])
    themes = {6: "commercial", 7: "dark", 8: "red", 9: "green", 10: "white"}
    files = list(root.rglob("*.pptx"))
    assert files, "No generated PPTX files"
    for path in files:
        theme = themes[int(path.parent.name[6:])] if path.parent.name.startswith("theme-") else "commercial"
        prefix = "cw" if path.stem == "financial" else "sw"
        check(path, templates / f"{prefix}_{theme}.pptx")
