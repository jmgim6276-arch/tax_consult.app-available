"""Run real C++ legacy instructions and compare full saved continuation decks."""
from pathlib import Path
import json
import posixpath
import runpy
import sys
import textwrap
import xml.etree.ElementTree as ET
from zipfile import ZipFile
from pptx import Presentation
from pptx.util import Pt

root,templates,native=(Path(p).resolve() for p in sys.argv[1:])
helper=runpy.run_path(str(root/'riskcontinuations.py'))
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):return(n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n])
def load(path):
    with ZipFile(path) as z:
        assert z.testzip() is None
        names=set(z.namelist());assert len(names)==len(z.namelist())
        presentation=ET.fromstring(z.read('ppt/presentation.xml'))
        entries=presentation.findall('p:sldIdLst/p:sldId',ns)
        assert len({s.attrib['id'] for s in entries})==len(entries)
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        parts=[posixpath.normpath('ppt/'+rels[p.attrib['{'+ns['r']+'}id']]) for p in entries]
        for name in names:
            if not name.endswith('.rels'):continue
            owner='' if name=='_rels/.rels' else name.replace('/_rels/','/')[:-5]
            links=ET.fromstring(z.read(name));assert len({r.attrib['Id'] for r in links})==len(links)
            for link in links:
                if link.attrib.get('TargetMode')=='External':continue
                target=link.attrib['Target'];resolved=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                assert resolved in names,(path,name,resolved)
        return [ET.fromstring(z.read(p)) for p in parts]

count=0
for manifest in sorted(root.glob('case-*.json')):
    data=json.loads(manifest.read_text(encoding='utf-8'))
    for theme in ('commercial','dark','red','green','white'):
        template=templates/('sw_'+theme+'.pptx');prs=Presentation(str(template))
        scope=dict(helper,prs=prs,input_ppt=str(template),Pt=Pt)
        before=[str(s.part.partname) for s in prs.slides]
        exec(textwrap.dedent('\n'.join(data['legacyLines'])),scope)
        assert [str(s.part.partname) for s in prs.slides]==before,'premature slide insertion'
        assert not set(data['legacyDeleted']) & set(data['kept'])
        for i in range(len(prs.slides)-1,-1,-1):
            if i in data['kept']:continue
            entry=prs.slides._sldIdLst[i];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        output=root/(manifest.stem+'-'+theme+'.pptx')
        helper['save_tax_presentation'](prs,str(output))
        actual=load(output);expected=load(native/output.name)
        assert [canonical(s) for s in actual]==[canonical(s) for s in expected],(output,'legacy/native content or order')
        text=[t.text for page in actual[1:-1] for t in page.findall('.//a:t',ns)]
        assert all(text.count(risk)==1 for risk in data['risks']),(output,'risk lost/duplicated')
        assert text.count(data['advice']+'。')==len(data['chunks'])
        count+=1
    print('PASS actual legacy continuation:',manifest.stem,flush=True)
assert count==125,count

# Delete a captured anchor after queueing; saving must retain the previous file.
fixture=json.loads((root/'case-5-2-9.json').read_text(encoding='utf-8'))
template=templates/'sw_commercial.pptx';prs=Presentation(str(template))
scope=dict(helper,prs=prs,input_ppt=str(template),Pt=Pt)
exec(textwrap.dedent('\n'.join(fixture['legacyLines'])),scope)
entry=prs.slides._sldIdLst[13];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
prior=root/'preserved.bin';prior.write_bytes(b'previous')
try:helper['save_tax_presentation'](prs,str(prior))
except ValueError:pass
else:raise AssertionError('deleted anchor accepted')
assert prior.read_bytes()==b'previous'
assert not list(root.glob('.tax-risk-*.pptx')),'temporary artifacts left after failure'
print('PASS 125 saved legacy/native reports; indices, full risk content and package relations; failed save preserves prior output')
