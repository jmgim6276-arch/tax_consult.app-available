"""Check original/candidate narrative text, order and text-run formatting."""
from pathlib import Path
import sys
from zipfile import ZipFile
import xml.etree.ElementTree as ET
import posixpath

root = Path(sys.argv[1]).resolve()
ns = {"p":"http://schemas.openxmlformats.org/presentationml/2006/main",
      "a":"http://schemas.openxmlformats.org/drawingml/2006/main",
      "r":"http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def canonical(node):
    # XML attribute order has no meaning; preserve all attribute values, child
    # order, text and tails rather than comparing serializer byte order.
    return (node.tag, sorted(node.attrib.items()), node.text, node.tail,
            [canonical(child) for child in node])


def paragraphs(path):
    with ZipFile(path) as z:
        assert z.testzip() is None, path
        assert len(z.namelist()) == len(set(z.namelist())), (path,"duplicate package part")
        rels = {r.attrib["Id"]:r.attrib["Target"] for r in ET.fromstring(z.read("ppt/_rels/presentation.xml.rels"))}
        slides = ET.fromstring(z.read("ppt/presentation.xml")).findall("p:sldIdLst/p:sldId",ns)
        assert len(slides)==3, path
        result=[]
        for slide in slides:
            part=posixpath.normpath("ppt/"+rels[slide.attrib["{"+ns["r"]+"}id"]])
            tree=ET.fromstring(z.read(part))
            content=tree.findall(".//a:p",ns)
            # Both writers retain editable runs and paragraph properties.
            result.append([canonical(p) for p in content])
            texts=[n.text for n in tree.findall(".//a:t",ns)]
            assert not any(text in ("1","2","3","4") for text in texts), (path,"unfilled narrative slot")
        return result


count=0
for native in sorted(root.glob("*-native.pptx")):
    original=native.with_name(native.name.replace("-native.pptx","-original.pptx"))
    assert paragraphs(native)==paragraphs(original), native
    count+=1
assert count==45,count
print("PASS 45 actual PPTX pairs: text, editable paragraph/run formatting, section order and filled slots")
