"""Compare original/native summary and indicator-table PPT sections."""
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
expected = [f"summary_{theme}_{sample}" for theme in ("commercial","dark","red","green","white") for sample in range(10)]
expected += [f"table_{theme}_{columns}_{count}" for theme in ("commercial","dark","red","green","white")
             for columns in (4,6) for count in (1,2,8,9,10,11,12,13)]
for name in expected:
    original = slides(root / f"{name}-original.pptx")
    native = slides(root / f"{name}-native.pptx")
    assert len(original) == len(native) == (1 if name.startswith("summary_") and name.endswith("_0") else 2), name
    for (old_id, old), (new_id, new) in zip(original, native):
        assert old_id == new_id, name
        for query in (".//a:t", ".//a:rPr", ".//a:pPr", ".//a:tblGrid", ".//a:tcPr", ".//a:xfrm", ".//p:xfrm"):
            a = [normalized(x) for x in old.findall(query, NS) if query != ".//a:t" or x.text]
            b = [normalized(x) for x in new.findall(query, NS) if query != ".//a:t" or x.text]
            assert a == b, (name, old_id, query, next(((x,y) for x,y in zip(a,b) if x != y), (len(a),len(b))))
        assert [x.attrib for x in old.findall(".//a:tr", NS)] == [x.attrib for x in new.findall(".//a:tr", NS)], name
    if name.startswith("summary_") and not name.endswith("_0"):
        keys = {f"{group}-{index}" for group in range(1,4) for index in range(1,7)} | {"end"}
        for side in (original,native):
            texts = {x.text for x in side[0][1].findall(".//a:t", NS)}
            assert not texts.intersection(keys), (name, "visible template keys", texts.intersection(keys))
print(f"PASS {len(expected)} original/native pairs: summaries, table values/styles, row heights and page selection")
print("PASS partial summaries: no visible template keys in either generation path")
