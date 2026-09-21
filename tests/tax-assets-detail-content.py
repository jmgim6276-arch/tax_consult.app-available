"""Check that pagination preserves asset rows and every other editable page."""
from pathlib import Path
from zipfile import ZipFile
import json
import posixpath
import sys
import xml.etree.ElementTree as ET

before, after = map(Path, sys.argv[1:3])
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}

def canonical(node):
    return node.tag, sorted(node.attrib.items()), node.text, node.tail, [canonical(c) for c in node]

def read(path):
    pages, rows, styles = [], [], []
    with ZipFile(path) as archive:
        links = {r.get('Id'): r.get('Target') for r in ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(archive.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + links[page.get('{' + ns['r'] + '}id')])
            tree = ET.fromstring(archive.read(part))
            shapes = tree.find('p:cSld/p:spTree', ns)
            for picture in shapes.findall('p:pic', ns):
                shapes.remove(picture)  # independent runs preserve random palettes
            detail = None
            for table in tree.findall('.//a:tbl', ns):
                header = [''.join(c.itertext()) for c in table.findall('a:tr', ns)[0].findall('a:tc', ns)]
                if header[0] == '资产项目' and header[-1] == '主要税务风险':
                    detail = table
            if detail is None:
                pages.append(canonical(tree))
                continue
            for row in detail.findall('a:tr', ns)[1:]:
                rows.append([''.join(cell.find('a:txBody', ns).itertext()) for cell in row.findall('a:tc', ns)])
                row.attrib.pop('h')  # page layout may refresh frame/row extents
                for properties in row.findall('.//a:pPr', ns):
                    properties.attrib.pop('hangingPunct', None)
                styles.append(canonical(row))
                detail.remove(row)
            # Template header, column widths, title and decorations stay identical.
            for frame in shapes.findall('p:graphicFrame', ns):
                frame.find('p:xfrm/a:ext', ns).set('cy', '0')
            signature = canonical(tree)
            assert not hasattr(read, 'signature') or read.signature == signature, (path, 'asset detail template changed')
            read.signature = signature
    return pages, rows, styles

reports = rows = 0
if len(sys.argv) == 4 and sys.argv[3] == '--models':
    for path in sorted(after.glob('case-*.json')):
        old = json.loads((before / path.name).read_text(encoding='utf8'))
        new = json.loads(path.read_text(encoding='utf8'))
        def normalize(model):
            details = [row for table in model['tables'] if table['slide'] in (62, 63, 64) for row in table['rows']]
            details += [row for page in model['continuations'] if page['source'] == 64 for row in page['rows']]
            return (details, [table for table in model['tables'] if table['slide'] not in (62, 63, 64)],
                    [page for page in model['continuations'] if page['source'] != 64], model['replacements'],
                    model['cells'], model['rowHeights'], sorted(page for page in model['deleted'] if page not in (62, 63, 64)))
        a, b = normalize(old), normalize(new)
        assert a == b, (path.name, 'asset row, overview, risk, unit or amount changed')
        rows += len(a[0])
        reports += 1
    assert reports == 1280, reports
    print(f'PASS {reports} before/after models: {rows} complete asset detail rows preserved')
    sys.exit(0)
for case in sorted(after.glob('case-*')):
    if not (case / 'manifest.json').exists():
        continue
    if hasattr(read, 'signature'):
        del read.signature
    a, b = read(before / case.name / 'native.pptx'), read(case / 'native.pptx')
    assert a == b, (case.name, 'content, ordering or style changed')
    reports += 1
    rows += len(a[1])
assert reports == 20, reports
print(f'PASS {reports} full reports: {rows} asset detail rows unchanged; all other editable pages unchanged')
