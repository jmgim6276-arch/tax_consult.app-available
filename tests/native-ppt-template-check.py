"""Independent ZIP/XML contract for the native template editor's ten fixtures.

Usage: python tests/native-ppt-template-check.py TEMPLATE_DIRECTORY OUTPUT_DIRECTORY
Does not create the candidate, and requires no Office or python-pptx imports.
"""
from pathlib import Path
import posixpath
import sys
import xml.etree.ElementTree as ET
import zipfile

NS = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
      "a": "http://schemas.openxmlformats.org/drawingml/2006/main",
      "r": "http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def package(path):
    with zipfile.ZipFile(path) as archive:
        assert archive.testzip() is None, "CRC failure"
        entries = {name: archive.read(name) for name in archive.namelist() if not name.endswith("/")}
    for name, data in entries.items():
        if name.endswith((".xml", ".rels")):
            ET.fromstring(data)  # includes namespace well-formedness
        if name.endswith(".rels"):
            base = posixpath.dirname(posixpath.dirname(name))
            for rel in ET.fromstring(data):
                if rel.get("TargetMode") == "External":
                    continue
                target = rel.attrib["Target"]
                resolved = target.lstrip("/") if target.startswith("/") else posixpath.normpath(posixpath.join(base, target))
                assert resolved in entries, f"Missing relationship target {resolved}"
    return entries


def slide_ids(entries):
    root = ET.fromstring(entries["ppt/presentation.xml"])
    return [(node.attrib["id"], node.attrib[f"{{{NS['r']}}}id"]) for node in root.find("p:sldIdLst", NS)]


def normalized(node):
    return (node.tag, tuple(sorted(node.attrib.items())), node.text or "", tuple(normalized(c) for c in node))


templates, output = map(Path, sys.argv[1:3])
for kind in ("cw", "sw"):
    for theme in ("commercial", "dark", "red", "green", "white"):
        name = f"{kind}_{theme}"
        source = package(templates / f"{name}.pptx")
        roundtrip = package(output / f"{name}-roundtrip.pptx")
        assert source == roundtrip, f"{name}: unedited part bytes changed"
        edited = package(output / f"{name}-edited.pptx")
        table_name = f"ppt/slides/slide{38 if kind == 'cw' else 105}.xml"
        changed = {"ppt/presentation.xml", "ppt/slides/slide1.xml", "ppt/slides/slide2.xml",
                   "ppt/slides/_rels/slide2.xml.rels", table_name, "[Content_Types].xml"}
        for part, data in source.items():
            if part not in changed:
                assert edited[part] == data, f"{name}: unexpected change to {part}"
        assert slide_ids(edited) == [sid for i, sid in enumerate(slide_ids(source)) if i not in (2, 3)]
        cover = ET.fromstring(edited["ppt/slides/slide1.xml"])
        runs = cover.findall("./p:cSld/p:spTree/p:sp/p:txBody/a:p/a:r", NS)
        company = [r for r in runs if r.findtext("a:t", namespaces=NS) == "匿名原生模板测试 & <中文>"]
        assert len(company) == 1 and company[0].find("a:rPr", NS).attrib["sz"] == "3200"
        assert any(r.findtext("a:t", namespaces=NS) == "2026年二季度原模板编辑验收" for r in runs)
        original_table = ET.fromstring(source[table_name]).find(".//a:tbl", NS)
        edited_table = ET.fromstring(edited[table_name]).find(".//a:tbl", NS)
        old_rows = original_table.findall("a:tr", NS)
        new_rows = edited_table.findall("a:tr", NS)
        assert len(old_rows) == len(new_rows)
        assert normalized(old_rows[0]) == normalized(new_rows[0]), "Header changed"
        expected_rows = [("合成营业收入", "1,000,000.00", "1,200,000.00"),
                         ("合成营业成本", "650,000.00", "720,000.00")]
        for row, expected in zip(new_rows[1:3], expected_rows):
            assert tuple("".join(t.text or "" for t in cell.findall(".//a:t", NS)) for cell in row.findall("a:tc", NS)) == expected
        for index in range(3, len(old_rows)):
            assert normalized(old_rows[index]) == normalized(new_rows[index]), "Untouched data row changed"
        expanded = package(output / f"{name}-expanded.pptx")
        expanded_table = ET.fromstring(expanded[table_name]).find(".//a:tbl", NS)
        expanded_rows = expanded_table.findall("a:tr", NS)
        assert len(expanded_rows) == 17, "Table extension lost rows"
        for index, row in enumerate(expanded_rows[1:]):
            assert tuple("".join(t.text or "" for t in cell.findall(".//a:t", NS)) for cell in row.findall("a:tc", NS)) == (f"ROW-{index}", str(index), str(-index))
        assert normalized(expanded_rows[-1].find("a:tc/a:tcPr", NS)) == normalized(old_rows[1].find("a:tc/a:tcPr", NS)), "Cloned row lost cell style"
        slide = ET.fromstring(edited["ppt/slides/slide2.xml"])
        pictures = [p for p in slide.findall("./p:cSld/p:spTree/p:pic", NS)
                    if p.find("p:nvPicPr/p:cNvPr", NS).attrib["name"] == "Synthetic chart"]
        assert len(pictures) == 1
        pic = pictures[0]
        assert pic.find("p:spPr/a:xfrm/a:off", NS).attrib == {"x": "1000000", "y": "1200000" if kind == "cw" else "2700000"}
        assert pic.find("p:spPr/a:xfrm/a:ext", NS).attrib == {"cx": "8000000", "cy": "4000000" if kind == "cw" else "3000000"}
        rid = pic.find("p:blipFill/a:blip", NS).attrib[f"{{{NS['r']}}}embed"]
        rels = ET.fromstring(edited["ppt/slides/_rels/slide2.xml.rels"])
        image = next(rel.attrib["Target"] for rel in rels if rel.attrib["Id"] == rid)
        assert edited[posixpath.normpath("ppt/slides/" + image)] == (output / "chart.png").read_bytes()
        ids = [x.attrib["id"] for x in slide.findall(".//p:cNvPr", NS)]
        assert len(ids) == len(set(ids)), "Duplicate drawing id"
        print(f"PASS {name}: original bytes, editable text/table, image relationship/geometry, stable deletion")
