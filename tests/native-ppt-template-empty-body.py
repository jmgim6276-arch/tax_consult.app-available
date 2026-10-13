"""Characterize python-pptx text_frame side effects on empty auto-shapes."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import subprocess
import copy
import sys
import xml.etree.ElementTree as ET
from pptx import Presentation

exe, templates, root = (Path(arg).resolve() for arg in sys.argv[1:])
inputs, outputs = root / 'inputs', root / 'outputs'
inputs.mkdir(parents=True, exist_ok=True)
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main'}
def canonical(node):
    return node.tag, sorted(node.attrib.items()), node.text, node.tail, [canonical(c) for c in node]
targets = {}
for kind in ('cw', 'sw'):
    for theme in ('commercial', 'dark', 'red', 'green', 'white'):
        name = kind + '_' + theme
        with ZipFile(templates / (name + '.pptx')) as source, ZipFile(inputs / (name + '.pptx'), 'w', ZIP_DEFLATED) as dest:
            for part in source.infolist():
                data = source.read(part.filename)
                if part.filename == 'ppt/slides/slide1.xml':
                    page = ET.fromstring(data)
                    tree = page.find('p:cSld/p:spTree', ns)
                    shape = copy.deepcopy(tree.find('p:sp', ns))
                    identity = shape.find('p:nvSpPr/p:cNvPr', ns)
                    identity.set('id', str(max(int(n.get('id')) for n in page.findall('.//p:cNvPr', ns)) + 1))
                    identity.set('name', 'Synthetic empty auto-shape')
                    extension = tree.find('p:extLst', ns)
                    tree.insert(list(tree).index(extension) if extension is not None else len(tree), shape)
                    for body in shape.findall('p:txBody', ns):
                        shape.remove(body)
                    extensions = shape.find('p:extLst', ns)
                    if extensions is None:
                        extensions = ET.SubElement(shape, '{' + ns['p'] + '}extLst')
                    ET.SubElement(extensions, '{' + ns['p'] + '}ext', {'uri': 'urn:synthetic-empty-text-body'})
                    targets[name] = shape.find('p:nvSpPr/p:cNvPr', ns).get('id')
                    data = ET.tostring(page, encoding='utf-8', xml_declaration=True)
                dest.writestr(part, data)
subprocess.run([str(exe), str(inputs), str(outputs)], check=True)
for name, shape_id in targets.items():
    original = Presentation(str(inputs / (name + '.pptx')))
    shape = next(s for s in original.slides[0].shapes if str(s.shape_id) == shape_id)
    assert shape.has_text_frame
    _ = shape.text_frame  # exact legacy helper access that creates the empty body
    expected = ET.fromstring(shape._element.xml)
    with ZipFile(outputs / (name + '-edited.pptx')) as archive:
        page = ET.fromstring(archive.read('ppt/slides/slide1.xml'))
    actual = next(s for s in page.findall('p:cSld/p:spTree/p:sp', ns)
                  if s.find('p:nvSpPr/p:cNvPr', ns).get('id') == shape_id)
    # Ignore python-pptx pretty-print indentation, not contents or properties.
    for tree in (actual, expected):
        for node in tree.iter():
            if node.text is not None and not node.text.strip(): node.text = None
            if node.tail is not None and not node.tail.strip(): node.tail = None
    assert canonical(actual) == canonical(expected), (name, 'empty body materialization/order')
    children = list(actual)
    assert children.index(actual.find('p:txBody', ns)) < children.index(actual.find('p:extLst', ns))
print('PASS 10 original/native empty text bodies, including extension order')
