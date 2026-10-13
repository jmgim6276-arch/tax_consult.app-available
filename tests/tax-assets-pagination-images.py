"""Exercise copied image relationships and mixed asset/risk deferred queues."""
from pathlib import Path
import copy,json,os,runpy,sys,textwrap
from zipfile import ZipFile
import posixpath
from lxml import etree as ET
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=map(Path,sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
data=json.loads((root/'case-15-0-0-0.json').read_text(encoding='utf8'))
marker=(root/'continuation-marker.png').read_bytes()
def validate(path):
    with ZipFile(path) as z:
        assert z.testzip() is None
        names=set(z.namelist());assert len(names)==len(z.namelist())
        for name in names:
            if not name.endswith('.rels'):continue
            owner='' if name=='_rels/.rels' else name.replace('/_rels/','/')[:-5]
            for relation in ET.fromstring(z.read(name)):
                if relation.get('TargetMode')=='External':continue
                target=relation.get('Target')
                resolved=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                assert resolved in names,(path,name,resolved)
    prs=Presentation(str(path))
    images=[shape for slide in prs.slides for shape in slide.shapes if shape.shape_type==13 and shape.image.blob==marker]
    assert len(images)==3,(path,len(images))
    assert all((s.left,s.top,s.width,s.height)==(500000,1800000,500000,500000) for s in images)
    return prs
files=0
for theme in ('commercial','dark','red','green','white'):
    template=templates/('sw_'+theme+'.pptx')
    for order in ('only','risk-before','risk-after'):
        prs=Presentation(str(template));prs.slides[61].shapes.add_picture(str(root/'continuation-marker.png'),500000,1800000,500000,500000)
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,Pt=Pt,Cm=Cm,Inches=Inches,copy=copy,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
        risks=['synthetic-risk-%d'%i for i in range(9)];advice='synthetic-advice'
        def risk():helper['queue_tax_risk_pages'](prs,str(template),5,1,False,risks+[advice])
        if order=='risk-before':risk()
        exec(textwrap.dedent('\n'.join(data['lines'])),scope)
        if order=='risk-after':risk()
        deleted=set(data['originalDeleted'])|set(range(1,61))|set(range(75,107))
        if order!='only':deleted.discard(9)
        for index in sorted(deleted,reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        path=root/('image-'+theme+'-'+order+'.pptx');helper['save_tax_presentation'](prs,str(path))
        result=validate(path);files+=1
        if order!='only':
            texts=[s.text for slide in result.slides for s in slide.shapes if s.has_text_frame]
            joined='\n'.join(texts)
            assert all(joined.count(item)==1 for item in risks)
            assert joined.count(advice)==3
    validate(root/('image-'+theme+'-native.pptx'));files+=1
assert files==20
print('PASS 20 image-bearing native/reference/mixed-queue decks; all image bytes, geometry and package relationships retained')
