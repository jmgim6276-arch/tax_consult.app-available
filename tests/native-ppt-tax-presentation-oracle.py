"""Compare full original assembly using the candidate PNGs (composition only)."""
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

records = []
if len(sys.argv) == 3 and sys.argv[2] == '--writer-only':
    for theme in range(6, 11):
        written = read(root / f'writer-{theme}.pptx')
        expected = read(root / f'case-0-{theme}' / 'native.pptx')
        assert len(written) == len(expected) == 6
        # Repeated generation retains random colors; text and geometry do not change.
        for a, b in zip(written, expected):
            assert a[0] == b[0] and [image[0] for image in a[1]] == [image[0] for image in b[1]], theme
    print('PASS five direct writer packages, correct templates, page content and image geometry')
    sys.exit(0)
for case in sorted(root.glob('case-*')):
    manifest = json.loads((case / 'manifest.json').read_text(encoding='utf8'))
    runpy.run_path(manifest['script'], run_name='__main__')
    reference = Path(manifest['original'])
    a, b = read(case / 'native.pptx'), read(reference)
    assert len(a) == len(b), (case.name, 'page count', len(a), len(b))
    for index, (native, original) in enumerate(zip(a, b)):
        if native != original:
            (case / 'difference.json').write_text(json.dumps({'page': index + 1, 'native': native, 'original': original}, ensure_ascii=False, indent=2), encoding='utf8')
            raise AssertionError((case.name, 'editable page or image mismatch', index + 1))
    expected = 107 - len(set(manifest['deleted'])) + len(manifest['continuations'])
    assert len(a) == expected, (case.name, 'native page plan', expected, len(a))
    records.append({'case': case.name, 'pages': len(a), 'images': sum(len(page[1]) for page in a),
                    'continuations': len(manifest['continuations']), 'reference': str(reference)})
    print('PASS full composition:', case.name, len(a), 'pages', flush=True)
assert len(records) == 20, len(records)
(root / 'composition.json').write_text(json.dumps(records, indent=2), encoding='utf8')
print('PASS 20 full reports:', sum(r['pages'] for r in records), 'page pairs; all editable XML, same-PNG placement and package relationships')
