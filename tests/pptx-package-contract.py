"""Read-only check of generated Office packages and HTML/PPTX data coverage.

Usage: python tests/pptx-package-contract.py <report-directory>
       python tests/pptx-package-contract.py <report-directory> --package-only
The explicit package-only mode does not certify HTML/PPTX content parity.
Uses Python standard library for verification only, not in product runtime.
"""
import io
import pathlib
import posixpath
import re
import sys
import zipfile
import xml.etree.ElementTree as ET
from html.parser import HTMLParser

A = '{http://schemas.openxmlformats.org/drawingml/2006/main}'
C = '{http://schemas.openxmlformats.org/drawingml/2006/chart}'

class Visible(HTMLParser):
    def __init__(self):
        super().__init__()
        self.hidden = 0
        self.parts = []
        self.charts = 0
    def handle_starttag(self, tag, attrs):
        if tag in ('head', 'script', 'style'): self.hidden += 1
        if tag == 'img': self.charts += 1
    def handle_endtag(self, tag):
        if tag in ('head', 'script', 'style'): self.hidden -= 1
    def handle_data(self, value):
        if not self.hidden and value.strip(): self.parts.append(value.strip())

def check_zip(data):
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        assert z.testzip() is None
        names = set(z.namelist())
        xml = {}
        for name in names:
            if name.endswith(('.xml', '.rels')):
                xml[name] = ET.fromstring(z.read(name))
            if name.endswith('.xlsx'): check_zip(z.read(name))
        for name, tree in xml.items():
            if name.endswith('.rels'):
                source = name.replace('_rels/', '')[:-5]
                directory = posixpath.dirname(source)
                for relationship in tree:
                    assert relationship.get('TargetMode') != 'External', name
                    target = posixpath.normpath(posixpath.join(directory, relationship.get('Target'))).lstrip('/')
                    assert target in names, (name, target)
        return xml

def check(path, package_only=False):
    xml = check_zip(path.read_bytes())
    slides = [(name, tree) for name, tree in xml.items() if re.fullmatch(r'ppt/slides/slide\d+\.xml', name)]
    assert slides
    texts = []
    table_count = 0
    for name, tree in slides:
        texts.extend(node.text or '' for node in tree.iter(A+'t'))
        table_count += len(list(tree.iter(A+'tbl')))
        for off in tree.iter(A+'off'):
            x, y = int(off.get('x')), int(off.get('y'))
            # Original templates include intentional bleed decorations. This is
            # a visual/layout concern, not an invalid OOXML package coordinate.
            if not package_only:
                assert x >= 0 and y >= 0, name
        for node in tree.iter(A+'graphicData'):
            assert node.get('uri') in ('http://schemas.openxmlformats.org/drawingml/2006/table',
                                      'http://schemas.openxmlformats.org/drawingml/2006/chart'), name
    charts = [(name, tree) for name, tree in xml.items() if re.fullmatch(r'ppt/charts/chart\d+\.xml', name)]
    for name, tree in charts:
        for series in tree.iter(C+'ser'):
            categories = list(series.find(C+'cat').iter(C+'pt'))
            values = list(series.find(C+'val').iter(C+'pt'))
            assert len(categories) == len(values) > 0, name
    if not package_only:
        source = Visible()
        source.feed(path.with_suffix('.html').read_text(encoding='utf-8'))
        corpus = re.sub(r'\s+', '', ''.join(texts))
        missing = []
        for part in source.parts:
            value = re.sub(r'\s+', '', part)
            # Page titles may repeat, but no HTML value or conclusion may disappear.
            if value and value not in corpus: missing.append(value[:80])
        assert not missing, ('HTML content omitted from PPTX', missing)
        assert len(charts) == source.charts, (len(charts), source.charts)
    assert table_count > 0
    assert not path.with_suffix('.pdf').exists(), 'PDF output is no longer requested'
    scope = 'package structure only; HTML/PPTX parity NOT checked' if package_only else 'HTML text covered'
    print('PASS:', path.name, len(slides), 'slide XML parts,', table_count, 'editable tables,', len(charts), 'editable charts;', scope)

paths = list(pathlib.Path(sys.argv[1]).rglob('*.pptx'))
assert paths, 'No PPTX output'
for path in paths: check(path, '--package-only' in sys.argv[2:])
