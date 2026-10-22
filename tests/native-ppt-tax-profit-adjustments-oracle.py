"""Compare actual legacy instructions, detail rows and saved chapter XML."""
from pathlib import Path
_label_oracle = __import__('runpy').run_path(str(Path(__file__).with_name('report-label-oracle-support.py')))
from types import SimpleNamespace
from zipfile import ZipFile
import copy
import json
import os
import posixpath
import runpy
import sys
import textwrap
import xml.etree.ElementTree as ET
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=(Path(p).resolve() for p in sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
keys=[str(i) for i in range(1,5)]+['suggest']+['%d-%d'%(i,j) for i in range(1,11) for j in range(1,5)]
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
        names=set(z.namelist());assert len(names)==len(z.namelist())
        for name in names:
            if not name.endswith('.rels'):continue
            owner='' if name=='_rels/.rels' else name.replace('/_rels/','/')[:-5]
            for rel in ET.fromstring(z.read(name)):
                if rel.get('TargetMode')=='External':continue
                target=rel.attrib['Target']
                resolved=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                assert resolved in names,(path,name,target)
        entries=ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns)
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        return [canonical(ET.fromstring(z.read(posixpath.normpath('ppt/'+rels[p.attrib['{'+ns['r']+'}id']])))) for p in entries]
cases=files=rows=continued=failures=0
for path in sorted(root.glob('case-*.json')):
    data=_label_oracle['body_only'](json.loads(path.read_text(encoding='utf8')))
    assert data['success'],path
    code=textwrap.dedent('\n'.join(data['lines']))
    slides=Slides();tables=[];continuations=[];cells=[];heights=[]
    def table(prs,page,values,contain_punctuation=False):tables.append({'slide':page,'rows':values,'containPunctuation':contain_punctuation})
    def cell(prs,slide,table,row,column,text,color):
        cells.append({'slide':slide,'table':table,'row':row,'column':column,'text':text,'color':str(color)})
    def height(prs,page_index,new_height_inches):
        heights.append({'slide':page_index,'height':int(Inches(new_height_inches))})
    def queue(prs,template,first,level,two,paragraphs):
        assert first==92 and not two and level in (1,2)
        risks,advice=paragraphs[:-1],paragraphs[-1];anchor=first+1+(4 if level==2 else 0)+3
        for start in range(0,len(risks),4):
            group=risks[start:start+4];page=first+1+(4 if level==2 else 0)+len(group)-1
            values={str(i+1):text for i,text in enumerate(group)};values['suggest']=advice+'。'
            small=len(group)==1 and len(advice.encode('utf-16-le'))//2>150
            result={k:{'text':v,'fontSize':(1100 if k=='suggest' else 1200) if small else 0} for k,v in values.items()}
            if start:continuations.append({'source':page,'after':anchor,'values':result})
            else:
                for run in slides[page].runs:
                    if run.key in result:run.text=result[run.key]['text'];run.font.size=Pt(result[run.key]['fontSize']/100) if small else None
    scope={'prs':SimpleNamespace(slides=slides),'os':os,'Pt':Pt,'Cm':Cm,'RGBColor':RGBColor,'insert_table_data':table,
           'replace_table_cell_text':cell,'adjust_table_row_heights':height,'queue_tax_risk_pages':queue,'input_ppt':''}
    _label_oracle['execute'](code,scope)
    actual={index:{r.key:{'text':r.text,'fontSize':int(r.font.size.pt*100) if r.font.size else 0} for r in page.runs if r.changed} for index,page in slides.pages.items() if any(r.changed for r in page.runs)}
    expected={r['slide']:r['values'] for r in data['replacements']}
    assert actual==expected,(path,'text, placeholder or font mismatch')
    if tables!=data['tables']:
        for old,new in zip(tables,data['tables']):
            for i,(a,b) in enumerate(zip(old['rows'],new['rows'])):
                for j,(x,y) in enumerate(zip(a,b)):
                    if x!=y:raise AssertionError((path,old['slide'],i,j,x,y))
        raise AssertionError((path,'table structure',tables,data['tables']))
    assert cells==data['cells'],(path,'table header cells')
    assert heights==data['rowHeights'],(path,'table row heights')
    assert continuations==data['continuations'],(path,'continuation')
    assert sorted(data['originalDeleted'])==sorted(data['deleted']),(path,'page selection')
    rows+=sum(len(t['rows']) for t in tables)+sum(len(c.get('rows',[])) for c in continuations);continued+=len(continuations);cases+=1
    if not data['decks']:continue
    for theme in ('commercial','dark','red','green','white'):
        template=templates/('sw_'+theme+'.pptx');prs=Presentation(str(template))
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,Pt=Pt,Cm=Cm,Inches=Inches,copy=copy,RGBColor=RGBColor,parse_xml=parse_xml)
        _label_oracle['execute']((root/'table-helper.py').read_text(encoding='utf8'),scope)
        _label_oracle['execute'](code,scope)
        deleted=set(data['originalDeleted'])|set(range(1,88))|set(range(101,107))
        for index in sorted(deleted,reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        reference=root/(path.stem+'-'+theme+'-reference.pptx');helper['save_tax_presentation'](prs,str(reference))
        candidate=root/(path.stem+'-'+theme+'-native.pptx')
        assert read(candidate)==read(reference),(candidate,'whole chapter XML mismatch')
        files+=1
    print('PASS saved profit adjustment chapter:',path.stem,flush=True)
coverage=json.loads((root/'coverage.json').read_text())
assert cases==coverage['cases']==2048 and files==coverage['files']==80 and failures==0,(cases,files,failures)
print('PASS',cases,'actual instruction cases;',rows,'detail rows;',continued,'continuations;',files,'whole chapter XML pairs')
