"""Create a no-PNG template, run the native writer, then inspect its package."""
import io
import pathlib
import subprocess
import sys
import zipfile
from xml.etree import ElementTree as ET

from PIL import Image
from pptx import Presentation

exe, root = pathlib.Path(sys.argv[1]).resolve(), pathlib.Path(sys.argv[2]).resolve()
root.mkdir(parents=True, exist_ok=True)
deck = Presentation()
deck.slides.add_slide(deck.slide_layouts[6])
memory = io.BytesIO()
deck.save(memory)
with zipfile.ZipFile(memory) as source:
    parts = {name: source.read(name) for name in source.namelist()}
types = ET.fromstring(parts['[Content_Types].xml'])
ns = '{http://schemas.openxmlformats.org/package/2006/content-types}'
ET.register_namespace('', ns[1:-1])
for item in list(types):
    if item.get('Extension', '').lower() == 'png':
        types.remove(item)
assert not any(name.lower().endswith('.png') for name in parts)
for name, conflict in [('blank', False), ('conflict', True)]:
    if conflict:
        ET.SubElement(types, ns + 'Default', Extension='png', ContentType='image/jpeg')
    parts['[Content_Types].xml'] = ET.tostring(types, encoding='utf-8', xml_declaration=True)
    with zipfile.ZipFile(root / (name + '.pptx'), 'w') as output:
        for member, data in parts.items():
            output.writestr(member, data)
subprocess.run([str(exe), str(root)], check=True)
with zipfile.ZipFile(root / 'result.pptx') as package:
    types = ET.fromstring(package.read('[Content_Types].xml'))
    png = [item.get('ContentType') for item in types.findall(ns + 'Default')
           if item.get('Extension', '').lower() == 'png']
    assert png == ['image/png'], ('missing or conflicting PNG registration', png)
result = Presentation(str(root / 'result.pptx'))
assert len(result.slides) == 3 and len(result.slides[0].shapes) == 0
for slide, rgb in zip(list(result.slides)[1:], [(255, 0, 0), (0, 0, 255)]):
    assert len(slide.shapes) == 1
    image = slide.shapes[0]
    assert (image.left, image.top, image.width, image.height) == (914400,) * 4
    assert Image.open(io.BytesIO(image.image.blob)).convert('RGB').getpixel((0, 0)) == rgb
assert (root / 'retained.pptx').read_bytes() == b'previous'
print('PASS no-PNG template: two distinct continuation images, content type, geometry and failure preservation')
