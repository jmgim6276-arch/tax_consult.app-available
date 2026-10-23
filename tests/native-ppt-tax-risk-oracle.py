"""Execute original FXCL instructions against synthetic and real templates."""
import json
from pathlib import Path
_label_oracle = __import__('runpy').run_path(str(Path(__file__).with_name('report-label-oracle-support.py')))
import sys
import textwrap
from types import SimpleNamespace
from pptx import Presentation
from pptx.util import Pt

root=Path(sys.argv[1]).resolve();templates=Path(sys.argv[2]).resolve()
cases=files=0
for path in sorted(root.glob('case-*.json')):
    data=_label_oracle['body_only'](json.loads(path.read_text(encoding='utf-8')))
    code=textwrap.dedent('\n'.join(data['lines']))
    namespace={'prs':SimpleNamespace(slides=[SimpleNamespace(shapes=[],index=i) for i in range(107)]),'Pt':Pt}
    _label_oracle['execute'](code,namespace)
    selected=[value.index for key,value in namespace.items() if key.startswith('slide')]
    assert selected==[data['slide']],(path,'selected page',selected)
    assert sorted(data['originalDeleted'])==sorted(data['deleted']),(path,'deleted pages')
    values={key:{'text':value,'fontSize':0} if isinstance(value,str) else {'text':value['text'],'fontSize':value['font_size']*100}
            for key,value in namespace['risk_map'].items()}
    assert values==data['values'],(path,'text/font sizes',values,data['values'])
    cases+=1
    for candidate in root.glob(path.stem+'-*-native.pptx'):
        theme=candidate.stem.split('-')[-2]
        prs=Presentation(str(templates/('sw_'+theme+'.pptx')))
        _label_oracle['execute'](code,{'prs':prs,'Pt':Pt})
        for index in range(len(prs.slides)-1,-1,-1):
            if index==selected[0]:continue
            slide=prs.slides._sldIdLst[index];prs.part.drop_rel(slide.rId);prs.slides._sldIdLst.remove(slide)
        prs.save(str(candidate.with_name(candidate.name.replace('-native.pptx','-original.pptx'))));files+=1
    print('PASS original risk plan:',path.stem,flush=True)
assert cases==133,cases
assert files==245,files
print('PASS 133 original risk plans; wrote 245 reference decks for independent XML/visual checks')
