"""Place before/after Matplotlib charts on the same native chapter page for visual QA."""
from pathlib import Path
import json
import re
import runpy
import sys
import posixpath
import xml.etree.ElementTree as ET
from zipfile import ZipFile, ZIP_DEFLATED
from PIL import Image
import matplotlib
matplotlib.use('Agg')
before,after=(Path(p).resolve() for p in sys.argv[1:])
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main',
    'a':'http://schemas.openxmlformats.org/drawingml/2006/main',
    'r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
for prefix,uri in ns.items():ET.register_namespace(prefix,uri)
def replace_chart(source,destination,image):
    with ZipFile(source) as z:
        assert len(z.namelist())==len(set(z.namelist()))
        entries={name:z.read(name) for name in z.namelist()}
    def target(part,rid):
        rel=posixpath.dirname(part)+'/_rels/'+posixpath.basename(part)+'.rels'
        links={n.get('Id'):n.get('Target') for n in ET.fromstring(entries[rel])}
        return posixpath.normpath(posixpath.dirname(part)+'/'+links[rid])
    page=ET.fromstring(entries['ppt/presentation.xml']).findall('p:sldIdLst/p:sldId',ns)[1]
    part=target('ppt/presentation.xml',page.get('{'+ns['r']+'}id'))
    tree=ET.fromstring(entries[part]);picture=tree.find('p:cSld/p:spTree',ns)[-1]
    assert picture.tag=='{'+ns['p']+'}pic'
    media=target(part,picture.find('p:blipFill/a:blip',ns).get('{'+ns['r']+'}embed'))
    size=picture.find('p:spPr/a:xfrm/a:ext',ns)
    with Image.open(image) as png:size.set('cx',str(int(int(size.get('cy'))*png.width/png.height+.5)))
    entries[media]=Path(image).read_bytes();entries[part]=ET.tostring(tree,encoding='utf-8',xml_declaration=True)
    with ZipFile(destination,'w',ZIP_DEFLATED) as z:
        for name,data in entries.items():z.writestr(name,data)
    with ZipFile(destination) as z:assert z.testzip() is None and len(z.namelist())==len(set(z.namelist()))
count=0
for theme in range(6,11):
    name=f'case-3-0-1-{theme}';case=after/name
    old=json.loads((before/name/'model.json').read_text(encoding='utf8'))
    new=json.loads((case/'model.json').read_text(encoding='utf8'))
    old_program=Path(old['script']).read_text(encoding='utf8')
    new_program=Path(new['script']).read_text(encoding='utf8')
    pattern=r'ax\.plot\([^\n]+color="([^"]+)"'
    old_colors=re.findall(pattern,old_program);new_colors=re.findall(pattern,new_program)
    assert len(old_colors)==len(new_colors)==2
    for i,color in enumerate(old_colors):old_program=old_program.replace('"'+color+'"',f'"ORACLE_COLOR_{i}"')
    for i,color in enumerate(new_colors):old_program=old_program.replace(f'"ORACLE_COLOR_{i}"','"'+color+'"')
    png=case/'before-same-colors.png'
    old_program=re.sub(r'plt.savefig\([^\n]+',lambda _: 'plt.savefig('+repr(str(png))+", dpi=100, bbox_inches='tight', transparent=True)",old_program)
    controlled=case/'before-same-colors.py';controlled.write_text(old_program,encoding='utf8')
    runpy.run_path(str(controlled),run_name='__main__')
    for kind,image in [('before',png),('after',Path(new['script']).parent/'report/pic/syz.png')]:
        replace_chart(case/'native.pptx',case/(kind+'.pptx'),image);count+=1
assert count==10
print('PASS 10 common-page before/after graph decks with controlled colors; not an original PPT writer parity test')
