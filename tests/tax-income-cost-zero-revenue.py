"""Execute the real expense-page instructions against all five private templates."""
from pathlib import Path
import copy
import json
import os
import runpy
import sys
import textwrap
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=(Path(p).resolve() for p in sys.argv[1:3])
baseline=Path(sys.argv[3]).resolve() if len(sys.argv)>3 else None
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
bad=[];cases=files=controls=0
themes=('commercial','dark','red','green','white')
for directory in sorted(root.glob('case-*')):
    data=json.loads((directory/'case.json').read_text(encoding='utf8'))
    if baseline:
        old=json.loads((baseline/directory.name/'case.json').read_text(encoding='utf8'))
        assert old['first']==data['first'] and old['findings']==data['findings'],(directory,'income details or findings changed')
        if not data['zero']:
            assert old['second']==data['second'] and old['deleted']==data['deleted'],(directory,'nonzero control changed')
            controls+=1
    for theme in themes if data['decks'] else ('commercial',):
        template=templates/('sw_'+theme+'.pptx');prs=Presentation(str(template))
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,Pt=Pt,Cm=Cm,Inches=Inches,copy=copy,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
        exec(textwrap.dedent('\n'.join(data['lines'])),scope)
        selected=34 if len(data['second'][1])==5 else 35
        slide=prs.slides[selected];table=next(s.table for s in slide.shapes if s.has_table)
        cells=[[c.text for c in row.cells] for row in table.rows]
        wanted=3 if data['cumulative'] else 5
        valid=len(table.columns)==wanted and len(cells)==len(data['second'])
        if valid:
            valid=all(row==expected for row,expected in zip(cells[1:],data['second'][1:]))
        if data['zero']:valid=valid and all(row[-1]=='收入为0' for row in cells[1:])
        if not valid:bad.append([directory.name,theme,cells])
        if data['decks']:
            for index in reversed(range(len(prs.slides))):
                if index!=selected:
                    entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
            # This artifact intentionally contains only the expense page.
            prs.save(str(directory/(theme+'.pptx')));files+=1
            if baseline and not data['zero']:
                control=Presentation(str(baseline/directory.name/(theme+'.pptx')))
                assert str(control.slides[0]._element.xml)==str(prs.slides[0]._element.xml),(directory,theme,'control page XML changed')
    cases+=1
(root/'errors.json').write_text(json.dumps(bad,ensure_ascii=False,indent=2),encoding='utf8')
print('cases=',cases,'saved_pages=',files,'incorrect_expense_pages=',len(bad),flush=True)
assert cases==96 and files==60 and not bad,[item[:2] for item in bad[:8]]
if baseline:
    assert controls==64,controls
    print('PASS 96 unchanged findings/income tables; 64 unchanged expense controls and 40 unchanged control page XMLs')
