"""Compare complete selected slide XML and preserved layout/master/theme parts."""
from pathlib import Path
import posixpath
import sys
from zipfile import ZipFile
import xml.etree.ElementTree as ET

ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(node):return (node.tag,sorted(node.attrib.items()),node.text,node.tail,[canonical(c) for c in node])
def part_content(name,data):
    root=ET.fromstring(data)
    if name.endswith('.rels'):
        ids=[child.attrib['Id'] for child in root]
        assert len(ids)==len(set(ids)),name
        root[:]=sorted(root,key=lambda child:child.attrib['Id'])
    return canonical(root)
def read(path):
    with ZipFile(path) as z:
        assert z.testzip() is None and len(z.namelist())==len(set(z.namelist()))
        rels={n.attrib['Id']:n.attrib['Target'] for n in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        slides=ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns)
        assert len(slides)==1,path
        part=posixpath.normpath('ppt/'+rels[slides[0].attrib['{'+ns['r']+'}id']])
        # python-pptx reserializes XML declarations and attribute order; compare
        # complete parsed content, preserving text, tails and all attributes.
        return canonical(ET.fromstring(z.read(part))),{name:part_content(name,z.read(name)) for name in z.namelist() if name.startswith(('ppt/slideLayouts/','ppt/slideMasters/','ppt/theme/'))}
root=Path(sys.argv[1]);count=0
for candidate in sorted(root.glob('*-native.pptx')):
    reference=candidate.with_name(candidate.name.replace('-native.pptx','-original.pptx'))
    a,b=read(candidate),read(reference)
    assert a[0]==b[0],(candidate,'selected slide content/font/style mismatch')
    assert a[1]==b[1],(candidate,'layout/master/theme mismatch')
    count+=1
assert count==245,count
print('PASS 245 risk page pairs: whole-slide XML, layouts, masters and themes')
