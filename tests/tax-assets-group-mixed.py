"""Image replacement must preserve grouped rows and unrelated risk continuations."""
from pathlib import Path
from zipfile import ZipFile
import copy,json,os,posixpath,runpy,sys,textwrap
import xml.etree.ElementTree as ET
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
from PIL import UnidentifiedImageError
root,templates=map(Path,sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(node):return node.tag,sorted(node.attrib.items()),node.text,node.tail,[canonical(c) for c in node]
def package(path):
    pages=[]
    with ZipFile(path) as z:
        names=set(z.namelist());assert len(names)==len(z.namelist()) and z.testzip() is None
        for name in names:
            if name.endswith('.rels'):
                owner='' if name=='_rels/.rels' else name.replace('/_rels/','/')[:-5]
                for r in ET.fromstring(z.read(name)):
                    if r.get('TargetMode')=='External':continue
                    target=r.get('Target');target=target.lstrip('/') if target.startswith('/') else posixpath.normpath(posixpath.join(posixpath.dirname(owner),target))
                    assert target in names,(path,name,target)
        links={r.get('Id'):r.get('Target') for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns):
            part=posixpath.normpath('ppt/'+links[page.get('{'+ns['r']+'}id')]);tree=ET.fromstring(z.read(part));pictures=[]
            relations={r.get('Id'):r.get('Target') for r in ET.fromstring(z.read(posixpath.dirname(part)+'/_rels/'+posixpath.basename(part)+'.rels'))}
            shapes=tree.find('p:cSld/p:spTree',ns)
            for picture in shapes.findall('p:pic',ns):
                rid=picture.find('p:blipFill/a:blip',ns).get('{'+ns['r']+'}embed')
                media=posixpath.normpath(posixpath.dirname(part)+'/'+relations[rid])
                pictures.append((canonical(picture.find('p:spPr/a:xfrm',ns)),z.read(media)));shapes.remove(picture)
            pages.append((canonical(tree),pictures))
    return pages
count=0
for case in sorted(root.glob('case-*')):
    model=json.loads((case/'model.json').read_text(encoding='utf8'))
    theme=('commercial','dark','red','green','white')[model['theme']-6];template=templates/('sw_'+theme+'.pptx')
    prs=Presentation(str(template));scope=dict(helper,prs=prs,input_ppt=str(template),os=os,copy=copy,Pt=Pt,Cm=Cm,Inches=Inches,RGBColor=RGBColor,parse_xml=parse_xml)
    exec((root/'table-helper.py').read_text(encoding='utf8'),scope);exec(textwrap.dedent('\n'.join(model['lines'])),scope)
    deleted=set(model['deleted'])|{i for i in range(1,107) if not 5<=i<=13 and not 61<=i<=74}
    for i in sorted(deleted,reverse=True):
        entry=prs.slides._sldIdLst[i];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
    reference=case/'original.pptx';helper['save_tax_presentation'](prs,str(reference))
    assert package(case/'native.pptx')==package(reference),(case,'XML/image/geometry mismatch')
    images=[(case/'report/pic'/('zc.png' if i==0 else 'zc-%d.png'%(i+1))).read_bytes() for i in range(3)]
    assert len(set(images))==3
    for kind in ('native','original'):
        saved=Presentation(str(case/(kind+'.pptx')))
        text='\n'.join(s.text for p in saved.slides for s in p.shapes if s.has_text_frame)
        assert all(text.count(r)==1 for r in model['risks']) and text.count(model['advice'])==3
        assert [text.index(r) for r in model['risks']]==sorted(text.index(r) for r in model['risks'])
        seen=[];rows=[]
        for index,page in enumerate(saved.slides):
            for picture in (s for s in page.shapes if s.shape_type==13 and s.image.blob in images):
                group=images.index(picture.image.blob);seen.append(group)
                detail=saved.slides[index+1] if model['wide'] else page
                tables=[s.table for s in detail.shapes if s.has_table and s.table.cell(0,3).text=='变动金额']
                assert len(tables)==1
                actual=[[c.text for c in row.cells] for row in list(tables[0].rows)[1:]]
                assert actual==model['rows'][group*5:group*5+5],(case,kind,group,'chart/table group mismatch',actual,model['rows'][group*5:group*5+5])
                if model['wide']:assert not any(s.shape_type==13 for s in detail.shapes)
                rows+=actual
        assert seen==[0,1,2] and rows==model['rows'],(case,'group order')
    for failure in ('first','last','invalid'):
        trial=Presentation(str(template));trial.slides[61].shapes.add_picture(str(case/'report/pic/zc.png'),500000,1800000,height=4000000)
        original_xml=trial.slides[61]._element.xml
        paths=[case/'report/pic'/('zc.png' if i==0 else 'zc-%d.png'%(i+1)) for i in range(3)]
        if failure=='invalid':
            broken=case/'invalid.png';broken.write_bytes(b'not a PNG');paths[-1]=broken
        else:paths[0 if failure=='first' else -1]=case/'missing-group.png'
        try:helper['queue_tax_asset_pages'](trial,model['rows'],lambda *args: True,paths)
        except Exception as error:
            if failure=='invalid':assert isinstance(error,UnidentifiedImageError),(case,'unexpected image failure',error)
            else:assert isinstance(error,ValueError) and str(error)=='missing asset group chart',(case,'unexpected missing-resource failure',error)
        else:raise AssertionError((case,'invalid group image accepted'))
        assert trial.slides[61]._element.xml==original_xml and not getattr(trial,'_risk_queue',[]),(case,'failed grouping changed source slide')
    count+=1
assert count==20,count
print('PASS 20 mixed native/reference pairs: ZIP relationships, images, risk order and chart/table correspondence; 60 legacy image failures preserve the source slide')
