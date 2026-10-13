"""Issue #13: validate real PPTX output, including the missing-equity slide."""
import json
import posixpath
from pathlib import Path
import sys
import zipfile
import xml.etree.ElementTree as ET

root = Path(sys.argv[1])
ns = {'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
expected_notes = {'summary-only', 'zero', 'absent'}
results = []
for name in ('normal', 'summary-only', 'zero', 'alias', 'negative', 'absent'):
    with zipfile.ZipFile(root / (name + '.pptx')) as package:
        assert package.testzip() is None, name
        slides, notes = 0, []
        relationships = {rel.attrib['Id']: rel.attrib['Target'] for rel in
                         ET.fromstring(package.read('ppt/_rels/presentation.xml.rels'))}
        presentation = ET.fromstring(package.read('ppt/presentation.xml'))
        active = set()
        for slide in presentation.findall('p:sldIdLst/p:sldId', ns):
            target = relationships[slide.attrib['{' + ns['r'] + '}id']]
            active.add(posixpath.normpath('ppt/' + target) if not target.startswith('/') else target.lstrip('/'))
        for path in package.namelist():
            if not path.endswith(('.xml', '.rels')):
                continue
            xml = ET.fromstring(package.read(path))
            if path in active:
                slides += 1
                text = [node.text or '' for node in xml.findall('.//a:t', ns)]
                if any('权益明细说明' in item for item in text):
                    notes.append(path)
                    assert not {'1-1', '1-2', '1-3', '1-4', '1-5', '1-6', '1-7', '1-8'}.intersection(text), name
        assert len(notes) == (1 if name in expected_notes else 0), name
        assert slides >= 10, name
        results.append({'case': name, 'slides': slides, 'noticeSlides': notes})
print(json.dumps(results, ensure_ascii=False, indent=2))
