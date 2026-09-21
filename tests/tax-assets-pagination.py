"""Check every old overview cell survives pagination, including short final pages."""
from pathlib import Path
import json,sys
from pptx import Presentation
before,after=map(Path,sys.argv[1:])
cases=files=pages=0
for path in sorted(after.glob('case-*.json')):
    old=json.loads((before/path.name).read_text(encoding='utf8'))
    new=json.loads(path.read_text(encoding='utf8'))
    expected=next((t['rows'] for t in old['tables'] if t['slide']==61),[])
    actual=next((t['rows'] for t in new['tables'] if t['slide']==61),[])
    extra=[c for c in new['continuations'] if c['source']==61]
    actual=actual+sum((c['rows'] for c in extra),[])
    assert actual==expected,(path,'overview cell lost, reordered or changed')
    for key in ('replacements','deleted','cells'):
        assert new[key]==old[key],(path,key)
    assert [t for t in new['tables'] if t['slide']!=61]==[t for t in old['tables'] if t['slide']!=61]
    assert [c for c in new['continuations'] if c['source']!=61]==old['continuations']
    cases+=1
    if not new['decks']:continue
    for theme in ('commercial','dark','red','green','white'):
        for kind in ('native','reference'):
            prs=Presentation(str(after/(path.stem+'-'+theme+'-'+kind+'.pptx')))
            combined=[]
            for index in range((len(expected)+4)//5):
                slide=prs.slides[index+1]
                shape=next(s for s in slide.shapes if s.has_table)
                table=shape.table
                assert 2<=len(table.rows)<=6
                assert shape.height==sum(r.height for r in table.rows)
                assert shape.top>=0 and shape.top+shape.height<=prs.slide_height
                assert shape.left>=0 and shape.left+shape.width<=prs.slide_width
                assert table.cell(0,0).text=='资产项目'
                combined.extend([[c.text for c in row.cells] for row in list(table.rows)[1:]])
                pages+=1
            assert combined==expected,(path,theme,kind,'saved rows')
            files+=1
assert cases==1280 and files==160,(cases,files)
print('PASS',cases,'unchanged content cases;',files,'saved decks;',pages,'bounded overview pages')
