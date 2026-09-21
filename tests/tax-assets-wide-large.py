from pathlib import Path
import copy,json,os,runpy,sys,textwrap
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=map(Path,sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
def canonical(n):return n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n]
count=0
for sign in ('positive','negative'):
    directory=root/sign;model=json.loads((directory/'model.json').read_text(encoding='utf8'))
    for theme in ('commercial','dark','red','green','white'):
        template=templates/('sw_'+theme+'.pptx');prs=Presentation(str(template))
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,copy=copy,Pt=Pt,Cm=Cm,Inches=Inches,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
        exec(textwrap.dedent('\n'.join(model['lines'])),scope)
        for index in sorted(set(model['deleted'])|set(range(1,61))|set(range(75,107)),reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        path=directory/(theme+'-original.pptx');helper['save_tax_presentation'](prs,str(path))
        a,b=Presentation(str(directory/(theme+'-native.pptx'))),Presentation(str(path))
        assert [canonical(s._element) for s in a.slides]==[canonical(s._element) for s in b.slides]
        for deck in (a,b):
            rows=[]
            for slide in deck.slides:
                for shape in slide.shapes:
                    if shape.has_table and shape.table.cell(0,0).text=='资产项目' and shape.table.cell(0,3).text=='变动金额':
                        assert shape.left>=0 and shape.left+shape.width<=deck.slide_width
                        assert shape.top+shape.height<=deck.slide_height
                        rows.extend([[c.text for c in row.cells] for row in list(shape.table.rows)[1:]])
            assert rows==model['rows']
        count+=1
assert count==10
print('PASS 10 actual-original/native large-amount text chapter pairs; every digit and sign retained')
