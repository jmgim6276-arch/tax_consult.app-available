"""Compare tax summary content and actual inserted gauge geometry/media."""
from pathlib import Path
import posixpath
import sys
import xml.etree.ElementTree as ET
from zipfile import ZipFile

root=Path(sys.argv[1]).resolve();charts=Path(sys.argv[2]).resolve()
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(node):return(node.tag,sorted(node.attrib.items()),node.text,node.tail,[canonical(c) for c in node])
def content(path):
    with ZipFile(path) as z:
        assert z.testzip() is None and len(z.namelist())==len(set(z.namelist())),path
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        ids=ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns)
        assert len(ids)==2,path
        parts=[posixpath.normpath('ppt/'+rels[s.attrib['{'+ns['r']+'}id']]) for s in ids]
        trees=[ET.fromstring(z.read(part)) for part in parts]
        shape_tree=trees[0].find('p:cSld/p:spTree',ns)
        picture=shape_tree.findall('p:pic',ns)[-1]
        geometry=canonical(picture.find('p:spPr/a:xfrm',ns))
        rid=picture.find('p:blipFill/a:blip',ns).attrib['{'+ns['r']+'}embed']
        relpart=posixpath.dirname(parts[0])+'/_rels/'+posixpath.basename(parts[0])+'.rels'
        target=next(r.attrib['Target'] for r in ET.fromstring(z.read(relpart)) if r.attrib['Id']==rid)
        media=z.read(posixpath.normpath(posixpath.dirname(parts[0])+'/'+target))
        shape_tree.remove(picture)
        return [canonical(t) for t in trees],geometry,media
count=0
themes=['commercial','dark','red','green','white']
for native in sorted(root.glob('*-native.pptx')):
    original=native.with_name(native.name.replace('-native.pptx','-original.pptx'))
    a,b=content(native),content(original)
    assert a[:2]==b[:2],(native,'summary text/bars or gauge geometry differs')
    variant,dimensions,theme=native.stem.split('-')[:3]
    case=charts/f'case-{variant}-{dimensions}-{6+themes.index(theme)}'
    assert a[2]==(case/'gauge-native.png').read_bytes(),(native,'native gauge media')
    assert b[2]==(case/'report/pic/fs.png').read_bytes(),(original,'original gauge media')
    count+=1
assert count==60,count
print('PASS 60 tax summaries: original text/bars and gauge placement; correct original/native PNG bytes')
