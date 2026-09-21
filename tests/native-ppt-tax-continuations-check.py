"""Compare each continuation to actual original FXCL on its complete chunk.

Unmodified FXCL on the entire input is also executed to characterize its loss.
"""
from io import BytesIO
import json
from pathlib import Path
import posixpath
import sys
import textwrap
from types import SimpleNamespace
from zipfile import ZipFile
import xml.etree.ElementTree as ET
from pptx import Presentation
from pptx.util import Pt

root=Path(sys.argv[1]).resolve();templates=Path(sys.argv[2]).resolve()
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):return(n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n])
def execute(lines,prs):
    scope={'prs':prs,'Pt':Pt};exec(textwrap.dedent('\n'.join(lines)),scope)
    return scope
def selected(lines):
    scope=execute(lines,SimpleNamespace(slides=[SimpleNamespace(index=i,shapes=[]) for i in range(107)]))
    return next(v.index for k,v in scope.items() if k.startswith('slide'))
cache={};files=0;losses=0
for manifest in sorted(root.glob('case-*.json')):
    data=json.loads(manifest.read_text(encoding='utf-8'))
    if 'originalWhole' in data:
        old=execute(data['originalWhole'],SimpleNamespace(slides=[SimpleNamespace(index=i,shapes=[]) for i in range(107)]))['risk_map']
        old_text=[v if isinstance(v,str) else v['text'] for v in old.values()]
        assert data['risks'][4] not in old_text,manifest
        losses+=1
    for theme in ('commercial','dark','red','green','white'):
        name=manifest.stem+'-'+theme
        template_bytes=(templates/('sw_'+theme+'.pptx')).read_bytes()
        expected=[]
        for index,lines in enumerate(data['chunks']):
            source=selected(lines);key=(theme,tuple(lines))
            if key not in cache:
                prs=Presentation(BytesIO(template_bytes));execute(lines,prs)
                cache[key]=canonical(ET.fromstring(prs.slides[source].part.blob))
            expected.append(cache[key])
            if manifest.stem in ('case-5-2-9','case-65-1-5','case-92-2-17','case-multi'):
                prs=Presentation(BytesIO(template_bytes));execute(lines,prs)
                for delete in range(len(prs.slides)-1,-1,-1):
                    if delete==source:continue
                    entry=prs.slides._sldIdLst[delete];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
                prs.save(str(root/(name+f'-reference-{index+1}.pptx')))
        with ZipFile(root/(name+'.pptx')) as z,ZipFile(BytesIO(template_bytes)) as original:
            assert z.testzip() is None
            names=set(z.namelist());assert len(names)==len(z.namelist())
            entries=ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns)
            assert len(entries)==len(expected)+2 and len({s.attrib['id'] for s in entries})==len(entries)
            rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
            parts=[posixpath.normpath('ppt/'+rels[e.attrib['{'+ns['r']+'}id']]) for e in entries]
            assert parts[0]=='ppt/slides/slide1.xml' and parts[-1]=='ppt/slides/slide102.xml',(name,'surrounding pages/order')
            assert z.read(parts[0])==original.read(parts[0]) and z.read(parts[-1])==original.read(parts[-1]),(name,'unrelated content changed')
            actual=[ET.fromstring(z.read(p)) for p in parts[1:-1]]
            assert [canonical(page) for page in actual]==expected,(name,'continuation content/style/order')
            all_text=[t.text for page in actual for t in page.findall('.//a:t',ns)]
            for risk in data['risks']:assert all_text.count(risk)==1,(name,'missing/duplicated risk',risk)
            assert all_text.count(data['advice']+'。')==len(expected),(name,'advice preservation')
            types={n.attrib.get('PartName'):n.attrib.get('ContentType') for n in ET.fromstring(z.read('[Content_Types].xml'))}
            for part in parts[1:-1]:
                assert types['/'+part]=='application/vnd.openxmlformats-officedocument.presentationml.slide+xml'
            for part in names:
                if not part.endswith('.rels'):continue
                owner='' if part=='_rels/.rels' else part.replace('/_rels/','/')[:-5]
                links=ET.fromstring(z.read(part));assert len({r.attrib['Id'] for r in links})==len(links)
                for link in links:
                    if link.attrib.get('TargetMode')=='External':continue
                    target=link.attrib['Target'];resolved=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                    assert resolved in names,(name,part,'missing target',resolved)
        files+=1
    print('PASS continuation case:',manifest.stem,flush=True)
assert files==125 and losses==24,(files,losses)
print('PASS 125 continuation decks: no lost/duplicate risks, original chunk styles, order, media relationships; 24 original truncations reproduced')
