"""Keep asset chapter content and nonzero layout unchanged across the zero-label repair."""
from pathlib import Path
from zipfile import ZipFile
import json
import posixpath
import sys
import xml.etree.ElementTree as ET

before, after = map(Path, sys.argv[1:])
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}

def canonical(node):
    return node.tag, sorted(node.attrib.items()), node.text, node.tail, [canonical(c) for c in node]

def text_pages(path):
    pages = []
    with ZipFile(path) as package:
        assert package.testzip() is None
        links = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(package.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(package.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + links[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(package.read(part))
            shapes = tree.find('p:cSld/p:spTree', ns)
            for picture in shapes.findall('p:pic', ns):
                shapes.remove(picture)
            pages.append(canonical(tree))
    return pages

cases = controls = 0
for path in sorted(after.glob('case-*/native.json')):
    prior = before/path.parent.name
    old, new = (json.loads(p.read_text(encoding='utf8')) for p in (prior/'native.json', path))
    for key in ('theme', 'line', 'title', 'axisTitle', 'categories', 'deleted', 'wideOverview',
                'size', 'limits', 'ticks', 'tickLabels', 'labelOffsetX', 'labelOffsetPoints', 'labelOffsetsData'):
        assert old[key] == new[key], (path, key)
    for a, b in zip(old['series'], new['series']):
        assert a['values'] == b['values'] and a['labels'] == b['labels'], (path, 'series')
    assert len(old['series']) == len(new['series']) == 2
    assert text_pages(prior/'native.pptx') == text_pages(path.parent/'native.pptx'), (path, 'editable pages changed')
    if not any(a == b == 0 for a, b in zip(new['series'][0]['values'], new['series'][1]['values'])):
        assert old['plot'] == new['plot'], (path, 'native nonzero plot moved')
        a, b = (json.loads(p.read_text(encoding='utf8')) for p in (prior/'original.json', path.parent/'original.json'))
        assert a['bounds'] == b['bounds'] and a['labelBoxIntersections'] == b['labelBoxIntersections'], (path, 'original nonzero labels moved')
        controls += 1
    cases += 1
assert cases == 240 and controls == 180, (cases, controls)
print('PASS 240 unchanged asset models/editable chapters; 180 unchanged nonzero layouts')
