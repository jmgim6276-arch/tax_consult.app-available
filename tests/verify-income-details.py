import json
from pathlib import Path
import sys

base=json.loads(Path(sys.argv[1]).read_text(encoding='utf-8'))
extra=json.loads(Path(sys.argv[2]).read_text(encoding='utf-8'))
for name,item in {**base,**extra}.items():
    if not item['succeeded']: continue
    source=item['income']; section,=item['incomeDetails']
    assert len(section['rows'])==24 and len({r['id'] for r in section['rows']})==24,name
    assert section['unit']==source['unit'] and section['period']==source['period']
    assert section['previousColumn']=='比较期 / '+source['comparisonColumn']
    assert section['currentColumn']=='本期 / '+source['currentColumn']
    details={r['id']:r for r in section['rows']}
    for src in source['rows']:
        row=details['fin.is.'+src['key']]
        available=source['unitState']=='known'
        for a,b in [('current','current'),('comparison','previous')]:
            if src[a]['state']=='present' and available:
                assert row[b]==f"{src[a]['value']:.2f}",(name,row)
            else: assert row[b] and row[b]!='0.00',(name,row)
            if src[a]['location']: assert src[a]['location'] in row[b+'Source']
        if available and all(src[a]['state']=='present' for a in ['current','comparison']):
            difference=src['current']['value']-src['comparison']['value']
            assert row['difference']==f'{difference:.2f}'
            if src['comparison']['value']:
                expected=difference/abs(src['comparison']['value'])*100
                assert row['changeRate']==f'{expected:.2f}%'
            else: assert not row['changeRate'] and row['changeReason']
        else: assert not row['difference'] and not row['changeRate'] and row['changeReason']
    for metric in item['metrics'][:-1]:
        row=next(r for r in section['rows'] if r['label']==metric['label'])
        assert row['current']==(metric['value'] or metric['reason']),(name,metric,row)
    if name=='income-cumulative.xlsx':
        assert source['comparisonColumn']=='本年累计金额' and '不代表同比或环比' in section['basis']
        assert details['fin.is.dyysr']['previous']=='55.00'
    if name=='income-complete.xlsx':
        assert all(r['current']['state']==r['comparison']['state']=='present' for r in source['rows'])
print('PASS: #24 all 24 income fields; home/detail equality; annual/quarterly/cumulative labels; units, negatives, zero and missing states')
