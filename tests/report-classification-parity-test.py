"""Frozen pre-optimization classifications; synthetic data only."""
import importlib.util
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('batch', ROOT / 'app/report-center-batch.py')
batch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(batch)
batch.configure_invoice_policy(json.loads((ROOT / 'tests/fixtures/invoice-header-policy.json').read_text(encoding='utf8')))


def cases():
    def sheet(name, rows, start=1):
        cells = [{'row': r, 'column': c, 'text': v}
                 for r, row in enumerate(rows, start) for c, v in enumerate(row, 1)]
        return {'name': name, 'cells': list(reversed(cells)), 'lastRow': start + len(rows) - 1}
    financial = sheet('资产负债表', [['资产负债表'], ['编制单位：', '', '匿名甲企业', '', '会小企01表'],
        ['2026年9月30日', '单位：万元'], ['资产', '期末余额', '年初余额'], ['货币资金', '-1.25', '0']])
    headers = ['发票号码', '开票日期', '金额', '购方识别号', '购方名称', '销方识别号', '销方名称', '税额', '金额']
    rows = [headers, ['000001', '2026-09-01', '-100', 'own', '匿名甲企业', 'other', '匿名乙企业', '-6', '999']]
    invoice = sheet('信息汇总表', rows, 30)
    invoice['presentation'] = {'dates': [{'row': 31, 'column': 2, 'display': '2026-09-30'}],
                               'formulas': [{'cached': False}]}
    sparse = sheet('附件', [['现金流量表'], ['编制单位：', '单位：元']], 100)
    return {
        'financial-reversed-cells': {'sheets': [financial]},
        'invoice-boundary-dates-formulas': {'sheets': [invoice]},
        'header-after-boundary': {'sheets': [sheet('信息汇总表', rows, 31)]},
        'sparse-physical-rows': {'sheets': [sparse]},
        'multi-sheet-company-conflict': {'sheets': [financial, sheet('利润表', [['利润表'], ['编制单位：匿名乙企业']]), invoice]},
        'empty': {'sheets': [sheet('空表', [])]},
        'annual-quarterly': {'sheets': [sheet('利润表', [['利润表'], ['2025年1月1日 至 2025年12月31日'], ['单位：元']]),
            sheet('科目余额表', [['科目余额表'], ['2026年7月1日 至 2026年9月30日']])]}}


class ClassificationParity(unittest.TestCase):
    def test_frozen_outputs(self):
        expected = json.loads((ROOT / 'tests/fixtures/report-classification-before.json').read_text(encoding='utf8'))
        for name, workbook in cases().items():
            with self.subTest(name=name):
                self.assertEqual(batch.describe_workbook(workbook), expected[name])


if __name__ == '__main__':
    unittest.main()
