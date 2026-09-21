"""Compare tax summary content and actual inserted gauge/radar geometry/media."""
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
        images=[]
        for part,tree in zip(parts,trees):
            shape_tree=tree.find('p:cSld/p:spTree',ns)
            picture=shape_tree.findall('p:pic',ns)[-1]
            geometry=picture.find('p:spPr/a:xfrm',ns)
            rid=picture.find('p:blipFill/a:blip',ns).attrib['{'+ns['r']+'}embed']
            relpart=posixpath.dirname(part)+'/_rels/'+posixpath.basename(part)+'.rels'
            target=next(r.attrib['Target'] for r in ET.fromstring(z.read(relpart)) if r.attrib['Id']==rid)
            media=z.read(posixpath.normpath(posixpath.dirname(part)+'/'+target))
            images.append((geometry,media))
            shape_tree.remove(picture)
        return [canonical(t) for t in trees],images
count=0
themes=['commercial','dark','red','green','white']
for native in sorted(root.glob('*-native.pptx')):
    original=native.with_name(native.name.replace('-native.pptx','-original.pptx'))
    a,b=content(native),content(original)
    assert a[0]==b[0],(native,'summary text/bars differs')
    variant,dimensions,theme=native.stem.split('-')[:3]
    case=charts/f'case-{variant}-{dimensions}-{6+themes.index(theme)}'
    for i,(candidate,reference) in enumerate(zip(a[1],b[1])):
        ca,ra=candidate[0],reference[0]
        assert ca.find('a:off',ns).attrib==ra.find('a:off',ns).attrib,(native,'chart position')
        assert ca.find('a:ext',ns).attrib['cy']==ra.find('a:ext',ns).attrib['cy'],(native,'chart height')
        if i==0:assert canonical(ca)==canonical(ra),(native,'gauge geometry')
        assert candidate[1]==(case/('gauge-native.png' if i==0 else 'radar-native.png')).read_bytes()
        assert reference[1]==(case/'report/pic'/('fs.png' if i==0 else 'radar.png')).read_bytes()
        # Width must preserve each renderer's real PNG aspect ratio; font metrics
        # may change the tight-cropped radar width, so do not claim pixel parity.
        from PIL import Image
        from io import BytesIO
        for geometry,media in (candidate,reference):
            size=Image.open(BytesIO(media)).size
            extent=geometry.find('a:ext',ns).attrib
            assert abs(int(extent['cx'])-int(extent['cy'])*size[0]/size[1])<=1
    count+=1
assert count==60,count
print('PASS 60 tax summaries: original text/bars, gauge/radar positions/heights, media bytes and image aspect ratios')
