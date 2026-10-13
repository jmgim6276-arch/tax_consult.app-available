"""Reject text outside cell inner bounds; optionally compare against the failing baseline."""
import json
from pathlib import Path
import sys

def read(path):
    data=json.loads((Path(path)/'table-layout.json').read_text(encoding='utf-8-sig'))
    assert data['screens']==300 and data['cells']==3970
    assert data['cells']==len(data['records'])
    return data

after=read(sys.argv[1])
failures=[r for r in after['records'] if r['height']>r['availableHeight']+.5 or r['width']>r['availableWidth']+.5]
assert len(failures)==after['failures']
if len(sys.argv)>2:
    before=read(sys.argv[2]);assert before['failures']==280
    key=lambda r:(r['file'],r['page'],r['row'],r['column'])
    old={key(r):r for r in before['records']};new={key(r):r for r in after['records']}
    assert old.keys()==new.keys()
    for k,r in new.items():
        for field in ('text','availableHeight','availableWidth'):
            assert r[field]==old[k][field],(k,field,'content or cell dimensions changed')
print(f'cells={after["cells"]}, overflow_findings={len(failures)}')
assert not failures,'profit text exceeds cell inner bounds'
