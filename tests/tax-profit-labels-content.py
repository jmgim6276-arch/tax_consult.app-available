"""Label placement must preserve all amounts, categories and editable chapter content."""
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

def pages(path):
    result = []
    with ZipFile(path) as archive:
        assert archive.testzip() is None
        rels = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(archive.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + rels[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(archive.read(part))
            if len(result) == 1:
                shapes = tree.find('p:cSld/p:spTree', ns)
                picture = list(shapes)[-1]
                assert picture.tag == '{' + ns['p'] + '}pic'
                # Only the chart raster and its aspect-ratio-dependent width may change.
                geometry = picture.find('p:spPr/a:xfrm', ns)
                result.append(('chart-position', dict(geometry.find('a:off', ns).attrib),
                               geometry.find('a:ext', ns).get('cy')))
                shapes.remove(picture)
            result.append(canonical(tree))
    return result

count = 0
for case in sorted(after.glob('case-*')):
    models = []
    for root in (before, after):
        model = json.loads((root / case.name / 'native.json').read_text(encoding='utf8'))
        for key in ('plot', 'script', 'nativeIntersections'):
            model.pop(key)
        # Palettes remain random between independent runs. Each run separately
        # compares its exact original/candidate colors in the Matplotlib oracle.
        for series in model['series']:
            series.pop('colors')
        model['lines'] = ['    lrcs_png_path = <output>/lrcs.png' if line.startswith('    lrcs_png_path = os.path.join(')
                          else line for line in model['lines']]
        models.append(model)
    assert models[0] == models[1], (case.name, 'business model or original text changed')
    assert pages(before / case.name / 'native.pptx') == pages(case / 'native.pptx'), (case.name, 'editable chapter changed')
    count += 1
assert count == 320, count
print('PASS 320 before/after business models and editable PPT chapters; chart position/height unchanged')
