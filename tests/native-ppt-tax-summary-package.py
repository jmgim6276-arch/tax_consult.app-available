"""Compare whole summary slide XML, including score-bar widths and run styles."""
from pathlib import Path
import sys
from zipfile import ZipFile
import xml.etree.ElementTree as ET
import posixpath

root=Path(sys.argv[1]).resolve()
ns={"p":"http://schemas.openxmlformats.org/presentationml/2006/main",
    "r":"http://schemas.openxmlformats.org/officeDocument/2006/relationships"}


def canonical(node):
    return (node.tag,sorted(node.attrib.items()),node.text,node.tail,[canonical(child) for child in node])


def slides(path):
    with ZipFile(path) as z:
        assert z.testzip() is None and len(z.namelist())==len(set(z.namelist())),path
        rels={r.attrib["Id"]:r.attrib["Target"] for r in ET.fromstring(z.read("ppt/_rels/presentation.xml.rels"))}
        ids=ET.fromstring(z.read("ppt/presentation.xml")).findall("p:sldIdLst/p:sldId",ns)
        assert len(ids)==2,(path,len(ids))
        return [canonical(ET.fromstring(z.read(posixpath.normpath("ppt/"+rels[s.attrib["{"+ns["r"]+"}id"]])))) for s in ids]


count=0
for native in sorted(root.glob("*-native.pptx")):
    original=native.with_name(native.name.replace("-native.pptx","-original.pptx"))
    a,b=slides(native),slides(original)
    for index,(left,right) in enumerate(zip(a,b)):
        assert left==right,(native,index,"whole slide differs")
    count+=1
assert count==60,count
print("PASS 60 actual tax summary pairs: whole-slide XML, text/styles/score widths, two-page order")
