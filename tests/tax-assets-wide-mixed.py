"""Wide tables and risk continuations must coexist without losing media or rows."""
from pathlib import Path
import copy,json,os,posixpath,runpy,sys,textwrap
from zipfile import ZipFile
from lxml import etree as ET
from PIL import Image
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=map(Path,sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
model=json.loads((root/'positive/model.json').read_text(encoding='utf8'))
marker=root/'mixed-marker.png';Image.new('RGB',(20,20),'blue').save(str(marker));blob=marker.read_bytes();files=0
for theme in ('commercial','dark','red','green','white'):
    template=templates/('sw_'+theme+'.pptx')
    for order in ('before','after'):
        prs=Presentation(str(template));prs.slides[61].shapes.add_picture(str(marker),500000,1800000,500000,500000)
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,copy=copy,Pt=Pt,Cm=Cm,Inches=Inches,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
        risks=['wide-risk-%d'%i for i in range(9)];advice='wide-advice'
        def risk():helper['queue_tax_risk_pages'](prs,str(template),5,1,False,risks+[advice])
        if order=='before':risk()
        exec(textwrap.dedent('\n'.join(model['lines'])),scope)
        if order=='after':risk()
        deleted=(set(model['deleted'])|set(range(1,61))|set(range(75,107)))-{9}
        for index in sorted(deleted,reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        path=root/('mixed-'+theme+'-'+order+'.pptx');helper['save_tax_presentation'](prs,str(path))
        with ZipFile(path) as archive:
            assert archive.testzip() is None
            names=set(archive.namelist());assert len(names)==len(archive.namelist())
            for name in names:
                if not name.endswith('.rels'):continue
                owner='' if name=='_rels/.rels' else name.replace('/_rels/','/')[:-5]
                for relation in ET.fromstring(archive.read(name)):
                    if relation.get('TargetMode')=='External':continue
                    target=relation.get('Target');target=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                    assert target in names,(path,name,target)
        saved=Presentation(str(path));text='\n'.join(s.text for p in saved.slides for s in p.shapes if s.has_text_frame)
        assert all(text.count(r)==1 for r in risks) and text.count(advice)==3
        assert [text.index(r) for r in risks]==sorted(text.index(r) for r in risks)
        pictures=[s for p in saved.slides for s in p.shapes if s.shape_type==13 and s.image.blob==blob]
        assert len(pictures)==1 and pictures[0].left==(saved.slide_width-pictures[0].width)//2
        rows=[]
        for page in saved.slides:
            for shape in page.shapes:
                if shape.has_table and shape.table.cell(0,3).text=='变动金额':
                    rows.extend([[c.text for c in row.cells] for row in list(shape.table.rows)[1:]])
                    assert not any(s.shape_type==13 for s in page.shapes)
        assert rows==model['rows'];files+=1
assert files==10
print('PASS 10 wide/mixed-risk packages: full rows, risk order/count and one centered chart image; all relationships resolved')
