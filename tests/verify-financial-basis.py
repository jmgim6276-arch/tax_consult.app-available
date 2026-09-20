"""Check real Adapter evidence links against the same immutable result's facts."""
import json
from pathlib import Path
import sys

captures = json.loads(Path(sys.argv[1]).read_text(encoding='utf-8'))
count = 0
for name, item in captures.items():
    if not item['succeeded']:
        continue
    findings = item['findings']
    ids = [f['id'] for f in findings]
    assert len(ids) == len(set(ids)), name
    sections = item['balanceDetails'] + item['incomeDetails']
    rows = {r['id']: (s, r) for s in sections for r in s['rows']}
    assert len(rows) == sum(len(s['rows']) for s in sections), name
    anchors = set(rows) | {s['id'] for s in sections} | {'financial', 'balance', 'income'}
    for kind, field in [('advantage', 'advantages'), ('risk', 'risks'), ('action', 'actions')]:
        assert [f['title'] for f in findings if f['kind'] == kind] == item[field], (name, kind)
    conclusion = next(f for f in findings if f['kind'] == 'conclusion')
    assert conclusion['explanation'] == item['conclusion']
    risks = [f for f in findings if f['kind'] == 'risk']
    actions = [f for f in findings if f['kind'] == 'action']
    assert [f['rule'] for f in risks] == [f['rule'] for f in actions]
    for risk, action in zip(risks, actions):
        assert risk['evidence'] == action['evidence']
    for finding in findings:
        count += 1
        assert finding['period'] and finding['context'] and finding['explanation'], (name, finding)
        assert finding['calculation'] and finding['source'] and finding['gap']
        if finding['kind'] != 'metric':
            assert finding['status'] == '待核准'
            for category in ['会计定义', '行业基准', '政策依据', '生效日期', '适用范围']:
                assert category in finding['gap']
        assert finding['evidence'], (name, finding['id'])
        for link in finding['evidence']:
            assert link['target'] in anchors, (name, link)
            if link['target'] in rows:
                section, row = rows[link['target']]
                expected = (f"{section['previousColumn']}：{row['previous']}；"
                            f"{section['currentColumn']}：{row['current']}；单位：{section['unit'] or '待核对'}")
                assert link['values'] == expected, (name, finding['id'], link)
    margin = next(f for f in findings if f['id'] == 'basis-net-margin')
    assert [e['target'] for e in margin['evidence']] == ['fin.is.djlr', 'fin.is.dyysr']
    metric = next(m for m in item['metrics'] if m['id'] == 'metric-net-margin')
    assert margin['explanation'] == (metric['reason'] or metric['value'] + metric['unit'])
    if name in ['A.xlsx', 'A.pdf']:
        assert margin['explanation'] == '10.00%'
        assert '120000.00' in margin['evidence'][0]['values']
        assert '1200000.00' in margin['evidence'][1]['values']
        assert '不据此新增' in margin['gap']
print(f'PASS: #25 {count} findings; stable rule IDs, original titles, actual targets/amounts/units and pending approval')
