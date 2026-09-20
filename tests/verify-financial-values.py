"""Assert #22 source/value semantics and the pre-change characterization oracle."""
import json
from pathlib import Path
import sys


def verify(capture, fixtures):
    actual = json.loads(capture.read_text(encoding='utf-8'))
    baseline = json.loads(Path(__file__).with_name('financial-values-baseline.json').read_text(encoding='utf-8'))
    assert actual.keys() == baseline.keys()
    for name, expected in baseline.items():
        for key, value in expected.items():
            assert actual[name][key] == value, (name, key, 'legacy behavior changed')
    manifest = json.loads((fixtures/'fixtures.json').read_text(encoding='utf-8'))
    for sample in manifest:
        for suffix in ['.xlsx','.pdf']:
            result = actual[sample['case']+suffix]
            income, balance = result['income'], result['balance']
            assert income['unit'] == sample['income_unit']
            assert balance['unit'] == sample['balance_unit']
            assert income['unitState'] == balance['unitState'] == 'known'
            assert income['currentColumn'] == ('本年累计金额' if sample['case']=='A' else '本期金额')
            assert income['comparisonColumn'] == ('上年金额' if sample['case']=='A' else '上年同期金额')
            assert balance['currentColumn'] == '期末余额' and balance['comparisonColumn'] == '年初余额'
            assert len(income['rows']) == 24 and len(balance['rows']) == 22
            assert all(r['group'] for r in balance['rows'])
            for row in income['rows']:
                source = next((s for s in sample['income'] if row['label'] in s['label']), None)
                if source:
                    assert row['label'] in row['originalItem']
                    for column, field in [('current','current'),('comparison','previous')]:
                        assert row[column]['state'] == 'present'
                        assert abs(row[column]['value']-source[field]) < 1e-8
                else:
                    assert row['label'] in sample['omitted_income_fields']
                    assert row['current']['state'] == row['comparison']['state'] == 'missing-row'
                    assert not row['itemLocation'] and not row['current']['location']
            for label, opening, closing in sample['balance_assets']+sample['balance_liabilities_equity']:
                row = next(r for r in balance['rows'] if r['label'] == label)
                scale = 10000 if sample['balance_unit']=='万元' else 1
                assert row['current']['state'] == row['comparison']['state'] == 'present'
                assert row['current']['value'] == closing/scale and row['comparison']['value'] == opening/scale
            for statement in [income,balance]:
                assert statement['period'] and statement['file'] and statement['sheet'] and statement['unitLocation']
                for row in statement['rows']:
                    for column in ['current','comparison']:
                        if row[column]['state'] == 'present':
                            assert row[column]['location'] and row['originalItem'] and row['itemLocation']
                            if suffix == '.pdf': assert 'PDF 第' in row[column]['location']
            metrics = {m['label']:m for m in result['metrics']}
            assert metrics['净利率']['value'] == ('10.00' if sample['case']=='A' else '-5.00')
            for label in ['营业收入','营业成本','销售费用','管理费用','研发费用','财务费用','税金及附加','净利润']:
                expected = next(s['current'] for s in sample['income'] if label in s['label'])
                assert metrics[label]['value'] == f'{expected:.2f}' and not metrics[label]['reason']
                assert income['period'] in metrics[label]['source']
    for suffix in ['.xlsx','.pdf']:
        for case, state in [('zero','present'),('blank','blank'),('missing','missing-row'),('invalid','invalid'),('dash','invalid')]:
            result=actual[case+suffix]
            row=next(r for r in result['income']['rows'] if r['key']=='dcwfy')
            metric=next(m for m in result['metrics'] if m['label']=='财务费用')
            assert row['current']['state']==state, (case,suffix,row)
            if case=='zero': assert metric['value']=='0.00' and not metric['reason']
            else: assert not metric['value'] and metric['reason']
            if case=='missing': assert not row['current']['location'] and not row['itemLocation']
            elif suffix=='.xlsx': assert row['current']['location']=='C10'
            elif case=='blank': assert not row['current']['location'] and 'PDF 第 2 页' in row['itemLocation']
        assert actual['profit-zero'+suffix]['metrics'][-1]['value']=='0.00'
        assert actual['revenue-zero'+suffix]['metrics'][-1]['reason']=='营业收入为零，净利率不可计算'
        for case,state in [('unknown-unit','unknown'),('absent-unit','missing')]:
            result=actual[case+suffix]
            assert result['income']['unitState']==state and result['balance']['unitState']=='known'
            assert all(not m['value'] and m['reason'] for m in result['metrics'])
        reordered=actual['reordered'+suffix]
        assert [m['value'] for m in reordered['metrics']] == [m['value'] for m in actual['A'+suffix]['metrics']]
    print('PASS: 34 Excel/PDF cases; unchanged legacy amounts/scores/risks; 24 income fields, 22 balance rows; source locations, independent units and zero/missing states')


if __name__ == '__main__':
    verify(Path(sys.argv[1]),Path(sys.argv[2]))
