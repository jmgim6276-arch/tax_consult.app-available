"""Financial asset chapter assembly oracle; same PNGs do not prove raster parity."""
from pathlib import Path
from zipfile import ZipFile
import hashlib
import json
import posixpath
import runpy
import sys
import xml.etree.ElementTree as ET

root = Path(sys.argv[1]).resolve()
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}

def canonical(node):
    return node.tag, sorted(node.attrib.items()), node.text, node.tail, [canonical(c) for c in node]

def read(path):
    pages = []
    with ZipFile(path) as archive:
        assert archive.testzip() is None
        assert len(archive.namelist()) == len(set(archive.namelist()))
        # Every internal relationship must resolve, including continued pages.
        for member in archive.namelist():
            if not member.endswith('.rels'):
                continue
            base = posixpath.dirname(posixpath.dirname(member))
            for link in ET.fromstring(archive.read(member)):
                if link.get('TargetMode') == 'External':
                    continue
                target = link.attrib['Target']
                resolved = target.lstrip('/') if target.startswith('/') else posixpath.normpath(base + '/' + target).lstrip('/')
                assert resolved in archive.namelist(), (path, member, resolved)
        rels = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(archive.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + rels[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(archive.read(part))
            links = {r.attrib['Id']: r.attrib for r in ET.fromstring(archive.read(posixpath.dirname(part) + '/_rels/' + posixpath.basename(part) + '.rels'))}
            images = []
            shapes = tree.find('p:cSld/p:spTree', ns)
            for shape in list(shapes):
                if shape.tag != '{' + ns['p'] + '}pic':
                    continue
                rid = shape.find('p:blipFill/a:blip', ns).attrib['{' + ns['r'] + '}embed']
                target = links[rid]['Target']
                image = posixpath.normpath(posixpath.dirname(part) + '/' + target)
                geometry = canonical(shape.find('p:spPr', ns))
                images.append((geometry, hashlib.sha256(archive.read(image)).hexdigest()))
                shapes.remove(shape)
            pages.append((canonical(tree), images))
    return pages

runpy.run_path(str(root / 'oracle.py'))
count = 0
for native in sorted(root.glob('*-native.pptx')):
    reference = native.with_name(native.name.replace('-native.pptx', '-reference.pptx'))
    actual, expected = read(native), read(reference)
    assert len(actual) == len(expected) == 2
    for page, (a, b) in enumerate(zip(actual, expected)):
        assert a == b, (native.name, page)
    count += 1
assert count == 10, count
print('PASS five/nine asset counts / five themes / twenty page pairs: editable XML, original order, image geometry and same-PNG bytes')
