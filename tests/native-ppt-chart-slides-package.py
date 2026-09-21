"""Compare actual original/native chart slide packages; never asserts raster parity."""
from pathlib import Path
import posixpath
import sys
import xml.etree.ElementTree as ET
from zipfile import ZipFile

root = Path(sys.argv[1]).resolve()
ns = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
      "a": "http://schemas.openxmlformats.org/drawingml/2006/main",
      "r": "http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def slides(path):
    result = []
    with ZipFile(path) as package:
        assert package.testzip() is None, path
        presentation = ET.fromstring(package.read("ppt/presentation.xml"))
        rels = {r.attrib["Id"]: r.attrib["Target"] for r in ET.fromstring(package.read("ppt/_rels/presentation.xml.rels"))}
        for slide_id in presentation.findall("p:sldIdLst/p:sldId", ns):
            target = rels[slide_id.attrib["{" + ns["r"] + "}id"]]
            part = posixpath.normpath("ppt/" + target)
            tree = ET.fromstring(package.read(part))
            picture = tree.findall("p:cSld/p:spTree/p:pic", ns)[-1]
            geometry = picture.find("p:spPr/a:xfrm", ns)
            transform = {node.tag.split("}")[-1]: dict(node.attrib) for node in geometry}
            rid = picture.find("p:blipFill/a:blip", ns).attrib["{" + ns["r"] + "}embed"]
            relpart = posixpath.dirname(part) + "/_rels/" + posixpath.basename(part) + ".rels"
            rels_slide = {r.attrib["Id"]: r.attrib["Target"] for r in ET.fromstring(package.read(relpart))}
            media = package.read(posixpath.normpath(posixpath.dirname(part) + "/" + rels_slide[rid]))
            texts = [node.text for node in tree.findall(".//a:t", ns)]
            result.append((transform, media, texts))
    assert len(result) == 3, (path, len(result))
    return result


count = 0
for native in sorted(root.glob("*-native.pptx")):
    original = native.with_name(native.name.replace("-native.pptx", "-original.pptx"))
    for a, b in zip(slides(native), slides(original)):
        assert a[2] == b[2], (native, "template text changed")
        assert a[0]["off"] == b[0]["off"], (native, "position", a[0], b[0])
        assert a[0]["ext"]["cy"] == b[0]["ext"]["cy"], (native, "height")
        if "-placement-" in native.name:
            assert a[:2] == b[:2], (native, "same-image placement differs", a[0], b[0])
        else:
            assert a[1] != b[1], (native, "candidate must use actual Qt image")
    count += 1
assert count == 60, count
print("PASS 60 original/native package pairs: 30 identical image placements, 30 Qt candidate placements")
