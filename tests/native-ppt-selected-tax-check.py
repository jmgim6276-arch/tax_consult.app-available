"""Verify five selected native tax outputs without interpreting renderer code."""
from pathlib import Path
from zipfile import ZipFile
import sys
import xml.etree.ElementTree as ET

root, templates = map(Path, sys.argv[1:])
ns = {'a': 'http://schemas.openxmlformats.org/drawingml/2006/main'}
baseline = None
for theme in ('commercial', 'dark', 'red', 'green', 'white'):
    reports = [p for p in (root / theme).rglob('*.pptx') if 'resources' not in p.parts]
    assert len(reports) == 1, (theme, reports)
    report = reports[0]
    name = f'sw_{theme}.pptx'
    assert (report.parent / 'resources' / name).read_bytes() == (templates / name).read_bytes()
    with ZipFile(report) as candidate, ZipFile(templates / name) as source:
        assert candidate.testzip() is None
        for part in source.namelist():
            if not part.endswith('/') and part.startswith(('ppt/slideMasters/', 'ppt/slideLayouts/', 'ppt/theme/')):
                assert candidate.read(part) == source.read(part), (theme, part)
        statements = []
        for part in ('ppt/slides/slide105.xml', 'ppt/slides/slide106.xml'):
            # Templates may split a title into differently styled runs; compare paragraphs. 
            texts = [''.join(t.text or '' for t in paragraph.findall('.//a:t', ns))
                     for paragraph in ET.fromstring(candidate.read(part)).findall('.//a:p', ns)]
            statements.append(texts)
        assert '1,200,000.00' in statements[0] and '720,000.00' in statements[0]
        assert '800,000.00' in statements[1]
        if baseline is None:
            baseline = statements
        assert statements == baseline, theme
    print(f'PASS {theme}: selected resource bytes, original masters/layouts/theme, identical statement values')
