"""Compare actual original python-pptx output with native section output.

Run the emitted oracle.py with the existing isolated legacy oracle environment
before this script. Neither is a product dependency. Usage: SCRIPT OUTPUT_DIR
"""
from pathlib import Path
import posixpath
import sys
import xml.etree.ElementTree as ET
import zipfile

NS = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
      "a": "http://schemas.openxmlformats.org/drawingml/2006/main",
      "r": "http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def normalized(node):
    if node is None:
        return None
    return (node.tag, sorted(node.attrib.items()), node.text or "",
            [normalized(child) for child in node])


def slides(path):
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        rels = ET.fromstring(z.read("ppt/_rels/presentation.xml.rels"))
        targets = {r.attrib["Id"]: r.attrib["Target"] for r in rels}
        presentation = ET.fromstring(z.read("ppt/presentation.xml"))
        result = []
        for sid in presentation.find("p:sldIdLst", NS):
            target = targets[sid.attrib[f"{{{NS['r']}}}id"]]
            name = target.lstrip("/") if target.startswith("/") else posixpath.normpath("ppt/" + target)
            result.append((sid.attrib["id"], ET.fromstring(z.read(name))))
        return result


root = Path(sys.argv[1])
count = 0
for kind in ("cw", "sw"):
    for theme in ("commercial", "dark", "red", "green", "white"):
        for variant in range(10):
            name = f"{kind}_{theme}_{variant}"
            original = slides(root / f"{name}-original.pptx")
            native = slides(root / f"{name}-native.pptx")
            assert len(original) == len(native) == 3, name
            for (old_id, old), (new_id, new) in zip(original, native):
                assert old_id == new_id, name
                # Every visible text run, editable cell, font and color, table
                # grid, cell format and shape geometry must match the oracle.
                for query in (".//a:t", ".//a:rPr", ".//a:pPr", ".//a:tblGrid",
                              ".//a:tcPr", ".//a:xfrm", ".//p:xfrm"):
                    a = [normalized(x) for x in old.findall(query, NS)]
                    b = [normalized(x) for x in new.findall(query, NS)]
                    assert a == b, (name, old_id, query, next(((x, y) for x, y in zip(a, b) if x != y), (len(a), len(b))))
                old_rows = [x.attrib for x in old.findall(".//a:tr", NS)]
                new_rows = [x.attrib for x in new.findall(".//a:tr", NS)]
                assert old_rows == new_rows, (name, "row heights")
            count += 1
        print(f"PASS {kind}_{theme}: ten original/native cover and statement pairs")
assert count == 100
print("PASS 100 pairs / 300 slides: text, table cells, fonts/colors, geometry and order")
special = slides(root / "special-native.pptx")
assert '匿名"引号" & <公司>{值}\\路径' in [t.text for t in special[0][1].findall(".//a:t", NS)]
assert '比较期 & <原值>"甲"' in [t.text for t in special[37][1].findall(".//a:t", NS)]
print("PASS native text boundary: quotes, XML characters, braces and backslash remain literal")
