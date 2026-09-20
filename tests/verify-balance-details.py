import json
from pathlib import Path
import sys

base=json.loads(Path(sys.argv[1]).read_text(encoding='utf-8'))
extra=json.loads(Path(sys.argv[2]).read_text(encoding='utf-8'))
baseline=json.loads(Path(__file__).with_name('balance-details-baseline.json').read_text(encoding='utf-8'))
for name,item in baseline.items():
    for key,value in item.items(): assert extra[name][key]==value,(name,key)
for name,item in base.items():
    if not item['succeeded']: continue
    rows=[r for s in item['balanceDetails'] for r in s['rows']]
    assert len(rows)==22 and len({r['id'] for r in rows})==22,name
    sources={r['label']:r for r in item['balance']['rows']}
    for row in rows:
        src=sources[row['label']]
        assert row['previous']==f"{src['comparison']['value']:.2f}"
        assert row['current']==f"{src['current']['value']:.2f}"
        assert src['comparison']['location'] in row['previousSource']
        assert src['current']['location'] in row['currentSource']
        expected=(src['current']['value']-src['comparison']['value'])/abs(src['comparison']['value'])*100
        assert row['changeRate']==f'{expected:.2f}%'
for name,item in extra.items():
    if name=='damaged.xlsx': assert not item['succeeded']; continue
    assert item['succeeded']
    rows=[r for s in item['balanceDetails'] for r in s['rows']]
    cash=next(r for r in rows if r['id']=='fin.bs.cash')
    if name=='balance-zero.xlsx':
        assert cash['previous']==cash['current']=='0.00' and not cash['changeRate'] and cash['changeReason']
    elif name=='balance-missing.xlsx':
        assert '未识别' in cash['previous'] and '未识别' in cash['current']
        assert not cash['difference'] and not cash['changeRate']
        assert 'C5' not in cash['currentSource'] and 'D5' not in cash['previousSource']
    else:
        assert len(rows)==122 and len({r['id'] for r in rows})==122
        longrows=[r for r in rows if r['label'].startswith('合成待核对长项目')]
        assert len(longrows)==100
        for i,row in enumerate(longrows):
            assert row['current']==f'{-i:.2f}' and row['previous']=='0.00'
            assert f'C{i+9}' in row['currentSource'] and f'D{i+9}' in row['previousSource']
            assert not row['changeRate'] and row['changeReason']
print('PASS: #23 real-parser details; 22 standard rows plus all 100 long unknown rows; zero/missing/negative/source/changes')
