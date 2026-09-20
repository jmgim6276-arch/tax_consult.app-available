"""Exercise overview values through the real parser/adapter using a synthetic fixture.

Requires development-only openpyxl. No changes to the supplied workbook.
"""
import argparse
import json
import subprocess
import uuid
from pathlib import Path

import openpyxl


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--fixture', type=Path, required=True, help='Synthetic financial XLSX only')
    parser.add_argument('--test-exe', type=Path, required=True)
    parser.add_argument('--parser', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    root = args.output.resolve() / uuid.uuid4().hex[:12]
    root.mkdir(parents=True)
    cases = [('yuan', '元', 1240000, -62000, False),
             ('wan', '万元', 124, -6.2, False),
             ('zero', '元', 0, 0, False),
             ('missing-expense', '元', 1240000, -62000, True)]
    for name, unit, revenue, profit, omit_expense in cases:
        workbook = openpyxl.load_workbook(args.fixture)
        sheet = workbook['利润表']
        found = set()
        for row in sheet:
            label = str(row[0].value or '')
            for key, value in [('营业收入', revenue), ('净利润', profit), ('财务费用', 0)]:
                if key in label:
                    found.add(key)
                    row[2].value = value
                    if key == '财务费用' and omit_expense:
                        row[0].value = '合成未识别项目'
            for cell in row:
                if isinstance(cell.value, str) and cell.value.startswith('单位：'):
                    cell.value = '单位：' + unit
        assert found == {'营业收入', '净利润', '财务费用'}, 'Unsupported synthetic fixture layout'
        path = root / (name + '.xlsx')
        evidence = root / (name + '.json')
        workbook.save(path)
        run = subprocess.run([str(args.test_exe.resolve()), str(path), str(args.parser.resolve()),
                              str(evidence), '--metrics-only'], capture_output=True, timeout=90)
        assert run.returncode == 0, f'{name}: adapter exited {run.returncode}'
        summary = json.loads(evidence.read_text(encoding='utf-8'))
        metrics = {m['label']: m for m in summary['metrics']}
        if name == 'zero':
            for label in ['营业收入', '净利润']:
                assert metrics[label]['value'] == '0.00' and not metrics[label]['unavailableReason']
            assert not metrics['净利率']['value'] and metrics['净利率']['unavailableReason']
        else:
            assert metrics['营业收入']['value'] == f'{revenue:.2f}'
            assert metrics['净利润']['value'] == f'{profit:.2f}'
            assert metrics['营业收入']['unit'] == unit
            assert metrics['净利润']['unit'] == unit
            assert metrics['净利率']['value'] == '-5.00'
            assert metrics['净利率']['unit'] == '%'
        if omit_expense:
            assert not metrics['财务费用']['value'] and metrics['财务费用']['unavailableReason']
        else:
            assert metrics['财务费用']['value'] == '0.00' and not metrics['财务费用']['unavailableReason']
        assert all(m['basis'] and m['source'] for m in metrics.values())
        print(f'PASS: overview {name}')


if __name__ == '__main__':
    main()
