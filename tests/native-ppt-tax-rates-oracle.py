"""Execute actual original GenSFL instructions; compare native maps and real decks."""
from pathlib import Path
_label_oracle = __import__('runpy').run_path(str(Path(__file__).with_name('report-label-oracle-support.py')))
from types import SimpleNamespace
from zipfile import ZipFile
import json
import os
import posixpath
import sys
import textwrap
import xml.etree.ElementTree as ET
from pptx import Presentation
from pptx.util import Pt, Cm

root,templates=(Path(p).resolve() for p in sys.argv[1:])
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
keys=[str(i) for i in range(1,5)]+['suggest']+['%d-%d'%(i,j) for i in range(1,5) for j in range(1,5)]
class Run:
    def __init__(self,key):self.key=key;self._text=key;self.changed=False;self.font=SimpleNamespace(size=None)
    @property
    def text(self):return self._text
    @text.setter
    def text(self,value):self._text=value;self.changed=True
class Slides:
    def __init__(self):self.pages={}
    def __getitem__(self,index):
        if index not in self.pages:
            runs=[Run(k) for k in keys]
            self.pages[index]=SimpleNamespace(runs=runs,shapes=[SimpleNamespace(has_text_frame=True,text_frame=SimpleNamespace(paragraphs=[SimpleNamespace(runs=runs)]))])
        return self.pages[index]

def canonical(n):return(n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n])
def read(path):
    with ZipFile(path) as z:
        assert z.testzip() is None
        entries=ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns)
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        return [canonical(ET.fromstring(z.read(posixpath.normpath('ppt/'+rels[p.attrib['{'+ns['r']+'}id']])))) for p in entries]

cases=files=0
for path in sorted(root.glob('case-*.json')):
    data=_label_oracle['body_only'](json.loads(path.read_text(encoding='utf8')))
    code=textwrap.dedent('\n'.join(data['lines']))
    slides=Slides();scope={'prs':SimpleNamespace(slides=slides),'os':os,'Pt':Pt,'Cm':Cm}
    _label_oracle['execute'](code,scope)
    actual={index:{r.key:{'text':r.text,'fontSize':int(r.font.size.pt*100) if r.font.size else 0} for r in page.runs if r.changed}
            for index,page in slides.pages.items()}
    expected={r['slide']:r['values'] for r in data['replacements']}
    assert actual==expected,(path,'section text, placeholders or font mismatch',actual,expected)
    assert sorted(data['originalDeleted'])==sorted(data['deleted']),(path,'conditional page selection')
    assert len(actual)==(3 if data['visible'] else 0),(path,'section count')
    cases+=1
    if not data['decks']:continue
    for theme in ('commercial','dark','red','green','white'):
        prs=Presentation(str(templates/('sw_'+theme+'.pptx')))
        _label_oracle['execute'](code,{'prs':prs,'os':os,'Pt':Pt,'Cm':Cm})
        deleted=set(data['originalDeleted'])|set(range(14,107))
        for index in sorted(deleted,reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        reference=root/(path.stem+'-'+theme+'-reference.pptx');prs.save(str(reference))
        candidate=root/(path.stem+'-'+theme+'-native.pptx')
        assert read(candidate)==read(reference),(candidate,'whole chapter XML mismatch')
        files+=1
    print('PASS original/native chapter:',path.stem,flush=True)
assert cases==864 and files==60,(cases,files)
print('PASS 864 actual original text/layout comparisons; 60 whole chapter XML pairs across five templates')
