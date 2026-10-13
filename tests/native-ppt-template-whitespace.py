"""Inject synthetic whitespace runs, edit slides, verify exact text survival."""
from pathlib import Path
import subprocess
import sys
import xml.etree.ElementTree as ET
from zipfile import ZipFile,ZIP_DEFLATED

exe,templates,root=(Path(arg).resolve() for arg in sys.argv[1:])
inputs=root/'inputs';outputs=root/'outputs';inputs.mkdir(parents=True,exist_ok=True)
ns={'a':'http://schemas.openxmlformats.org/drawingml/2006/main','p':'http://schemas.openxmlformats.org/presentationml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
for prefix,uri in ns.items():ET.register_namespace(prefix,uri)
whitespace=[' ','\t','\n',' \t\n ']
for kind in ('cw','sw'):
    for theme in ('commercial','dark','red','green','white'):
        name=f'{kind}_{theme}.pptx'
        with ZipFile(templates/name) as source,ZipFile(inputs/name,'w',ZIP_DEFLATED) as output:
            for part in source.infolist():
                data=source.read(part.filename)
                if part.filename=='ppt/slides/slide1.xml':
                    xml=ET.fromstring(data);para=xml.find('.//a:p',ns)
                    for text in whitespace:
                        run=ET.SubElement(para,'{'+ns['a']+'}r')
                        ET.SubElement(run,'{'+ns['a']+'}t').text=text
                    data=ET.tostring(xml,encoding='utf-8',xml_declaration=True)
                output.writestr(part,data)
subprocess.run([str(exe),str(inputs),str(outputs)],check=True)
for path in sorted(outputs.glob('*-edited.pptx')):
    with ZipFile(path) as package:
        xml=ET.fromstring(package.read('ppt/slides/slide1.xml'))
        para=xml.find('.//a:p',ns)
        values=[t.text for t in para.findall('a:r/a:t',ns)][-4:]
        assert values==whitespace,(path,'lost whitespace-only text runs',values)
assert len(list(outputs.glob('*-edited.pptx')))==10
print('PASS ten modified templates preserve spaces, tabs, line breaks and mixed whitespace text runs')
