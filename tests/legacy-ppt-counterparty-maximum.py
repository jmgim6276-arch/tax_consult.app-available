from pathlib import Path
import json
import os
import sys
import textwrap
from pptx import Presentation
from pptx.util import Pt,Cm
before,after,templates,output=(Path(p).resolve() for p in sys.argv[1:]);output.mkdir(parents=True,exist_ok=True)
samples={'case-5-0-0-0','case-7-3-1-1','case-9-0-0-1','case-5-0-2-0','case-5-4-0-0','case-4-0-0-0'}
cases=changed=files=0
for path in sorted(after.glob('case-*.json')):
    old=json.loads((before/path.name).read_text(encoding='utf8'));new=json.loads(path.read_text(encoding='utf8'))
    count=new['count'];card=count>=5 and count%2
    assert old['count']==count and old['deleted']==new['deleted']
    assert set(old['mapping'])==set(new['mapping'])
    allowed={str(count+1)+'-2',str(count+1)+'-3'} if card else set()
    differences={k for k in old['mapping'] if old['mapping'][k]!=new['mapping'][k]}
    assert differences<=allowed,(path,'amount or unrelated card changed')
    if differences:changed+=1
    assert new['largest']==new['expected']
    cases+=1
    if path.stem not in samples:continue
    page=13+count if count<=4 else 18 if count<=6 else 19 if count<=8 else 20
    for theme in ('commercial','dark','red','green','white'):
        for stage,data in (('before',old),('after',new)):
            lines=[]
            for line in data['lines']:
                if line.strip().startswith('wl_table1_data ='):break
                lines.append(line)
            prs=Presentation(str(templates/('sw_'+theme+'.pptx')))
            exec(textwrap.dedent('\n'.join(lines)),{'prs':prs,'os':os,'Pt':Pt,'Cm':Cm})
            for index in range(len(prs.slides)-1,-1,-1):
                if index==page:continue
                entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
            texts=[run.text for shape in prs.slides[0].shapes if shape.has_text_frame for paragraph in shape.text_frame.paragraphs for run in paragraph.runs]
            for value in data['mapping'].values():assert value in texts,(path,theme,value,'not present in actual runs')
            if stage=='after' and count>=7 and len(data['largest'])>4:
                title=data['mapping'][str(count+1)+'-2']
                runs=[run for shape in prs.slides[0].shapes if shape.has_text_frame for paragraph in shape.text_frame.paragraphs for run in paragraph.runs if run.text==title]
                assert len(runs)==1 and runs[0].font.size.pt==22,(path,theme,'long title must fit')
            prs.save(str(output/(path.stem+'-'+theme+'-'+stage+'.pptx')));files+=1
assert (cases,changed,files)==(276,114,60),(cases,changed,files)
print('PASS 276 branches, exactly 114 corrected highlight cards; amounts, other cards and page selection unchanged; 60 actual decks')
