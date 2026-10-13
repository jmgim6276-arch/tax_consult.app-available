"""Validate actual generated money cards and materialize before/after templates."""
from pathlib import Path
import json
import os
import sys
import textwrap
from pptx import Presentation
from pptx.util import Pt,Cm

before,after,templates,output=(Path(p).resolve() for p in sys.argv[1:]);output.mkdir(parents=True,exist_ok=True)
samples={'case-0-1-0-0','case-3-1-0-0','case-0-0-0-0','case-0-1-1-0','case-0-1-0-1','case-5-1-0-1'}
cases=cards=changed=files=0
for path in sorted(after.glob('case-*.json')):
    current=json.loads(path.read_text(encoding='utf8'));old=json.loads((before/path.name).read_text(encoding='utf8'))
    assert current['visible']==old['visible']
    values=current['values'];previous=old['values'];assert set(values)==set(previous)
    if current['visible']:
        assert len(values)==16
        for card in range(1,5):
            raw=current['current'] if card==1 or not current['cumulative'] else current['previous']
            ten_thousand=not current['yuan'] or abs(raw)>=100 or raw==0
            amount=raw/10000 if current['yuan'] and ten_thousand else raw
            expected='￥'+format(amount,',.2f')+('万' if ten_thousand else '元')
            assert values[str(card)+'-2']==expected,(path,card,'signed amount/unit')
            cards+=1
        for key in values:
            if values[key]==previous[key]:continue
            assert key.endswith('-2') and values[key].startswith('￥-')
            assert values[key].replace('￥-','￥',1)==previous[key],(path,key,'unexpected change beyond lost sign')
            changed+=1
    else:assert not values
    cases+=1
    if path.stem not in samples:continue
    for theme in ('commercial','dark','red','green','white'):
        for stage,data in (('before',old),('after',current)):
            prs=Presentation(str(templates/('sw_'+theme+'.pptx')))
            exec(textwrap.dedent('\n'.join(data['lines'])),{'prs':prs,'os':os,'Pt':Pt,'Cm':Cm})
            for index in range(len(prs.slides)-1,-1,-1):
                if index==75:continue
                page=prs.slides._sldIdLst[index];prs.part.drop_rel(page.rId);prs.slides._sldIdLst.remove(page)
            # Inspect the real edited runs, not just the generated dictionaries.
            texts=[run.text for shape in prs.slides[0].shapes if shape.has_text_frame for paragraph in shape.text_frame.paragraphs for run in paragraph.runs]
            for card in range(1,5):assert data['values'][str(card)+'-2'] in texts
            prs.save(str(output/(path.stem+'-'+theme+'-'+stage+'.pptx')));files+=1
assert (cases,cards,changed,files)==(132,512,50,60),(cases,cards,changed,files)
print('PASS 132 branches, 512 signed amounts/units, exactly 50 corrected signs and 60 actual before/after decks')
