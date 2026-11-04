"""Presentation selection must preserve exact values and every source sheet."""
import copy
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location('appendix', Path(__file__).resolve().parents[1] / 'app/report-center-appendix.py')
appendix = importlib.util.module_from_spec(spec)
spec.loader.exec_module(appendix)


class ProjectionTest(unittest.TestCase):
    def test_business_labels_preserve_original_header_and_data_coordinates(self):
        values=[['余额表','','',''],['科目编码','科目名称','期初余额',''],['','','借方金额','贷方金额'],['1001','现金','-0.10','']]
        cells=[dict(row=r,column=c,text=v) for r,row in enumerate(values,1) for c,v in enumerate(row,1)]
        workbook=dict(sheets=[dict(name='余额表',lastRow=4,lastColumn=4,cells=cells)])
        blocks=[];html,_=appendix.render(workbook,{'余额表':dict(merges=['C2:D2'])},native=blocks)
        rows=next(b['rows'] for b in blocks if b['kind']=='table')
        self.assertEqual(rows[0][3]['text'],'C\n期初余额\n借方金额')
        self.assertEqual(rows[0][4]['text'],'D\n期初余额\n贷方金额')
        for r,values in enumerate(values,1):
            self.assertEqual([c['text'] for c in rows[r][1:]],values)
        self.assertIn("data-cell='C4'>-0.10",html)

    def test_no_merge_evidence_repeats_original_headers_without_guessing(self):
        values=[['科目编码','科目名称','期初余额',''],['','','借方金额','贷方金额']]
        cells={(r,c):dict(text=v) for r,row in enumerate(values,1) for c,v in enumerate(row,1)}
        self.assertEqual(appendix.business_headers(cells,4),[['序号','A','B','C','D'],['']+values[0],['']+values[1]])

    def test_derived_header_obeys_company_mask(self):
        workbook=dict(sheets=[dict(name='财务表',lastRow=1,lastColumn=3,cells=[dict(row=1,column=c,text=v) for c,v in enumerate(['项目','本月金额','匿名企业'],1)])])
        blocks=[];html,_=appendix.render(workbook,{},company='匿名企业',hide=True,native=blocks)
        self.assertNotIn('匿名企业',html)
        self.assertFalse(any('匿名企业' in c['text'] for b in blocks if b['kind']=='table' for row in b['rows'] for c in row))

    def test_multiple_merge_levels_do_not_fill_unmerged_blank_column(self):
        values=[['科目编码','期初余额','','','期末余额','',''],
                ['科目名称','本期金额','','','本期金额','',''],
                ['','借方金额','贷方金额','','借方金额','贷方金额','']]
        cells={(r,c):dict(text=v) for r,row in enumerate(values,1) for c,v in enumerate(row,1)}
        headers=appendix.business_headers(cells,7,['B1:C1','E1:F1','B2:C2','E2:F2'])
        self.assertEqual(len(headers),1)
        self.assertEqual(headers[0][3],'C\n期初余额\n本期金额\n贷方金额')
        self.assertEqual(headers[0][6],'F\n期末余额\n本期金额\n贷方金额')
        self.assertEqual(headers[0][4],'D');self.assertEqual(headers[0][7],'G')
        for merges in (['B1:C1','E1:F1'], []):
            self.assertEqual(appendix.business_headers(cells,7,merges),
                             [['序号','A','B','C','D','E','F','G']]+[['']+row for row in values])
        # A conflicting nonempty source cell invalidates propagation.
        cells[(1,3)]['text']='独立列'
        self.assertNotIn('期初余额',appendix.business_headers(cells,7,['B1:C1'])[0][3])

    def test_invoice_workbook_non_invoice_sheet_preserves_all_data(self):
        workbook=dict(sheets=[dict(name='说明',lastRow=2,lastColumn=2,cells=[
            dict(row=1,column=1,text='ORIGINAL-NOTE'),dict(row=2,column=2,text='-7.50')])])
        blocks=[]
        html,_=appendix.render(workbook,{},native=blocks,invoice=True)
        self.assertIn('ORIGINAL-NOTE',html)
        rows=next(b['rows'] for b in blocks if b['kind']=='table')
        self.assertEqual([c['text'] for c in rows[1]],['1','ORIGINAL-NOTE',''])
        self.assertEqual([c['text'] for c in rows[2]],['2','','-7.50'])

    def test_reordered_alias_missing_columns_and_source_unchanged(self):
        labels = ['金额', '销方名称', '发票号码', '购方名称', '开票日期', '序号']
        data = ['-12.50', '分析保留的销方', '000123', '匿名客户', '2026-09-01', '7']
        cells = [dict(row=r, column=c, text=v) for r, values in enumerate([labels, data], 1) for c, v in enumerate(values, 1)]
        workbook = dict(sheets=[dict(name='信息汇总表', lastRow=2, lastColumn=6, cells=cells), dict(name='空工作表', lastRow=0, lastColumn=0, cells=[])])
        before = copy.deepcopy(workbook)
        blocks = []
        html, _ = appendix.render(workbook, {}, native=blocks, invoice=True)
        tables = [b['rows'] for b in blocks if b['kind'] == 'table']
        self.assertEqual(len(tables), 2)
        self.assertEqual([c['text'] for c in tables[0][0]], list(appendix.INVOICE_COLUMNS))
        self.assertEqual([c['text'] for c in tables[0][1]], ['7', '', '000123', '', '', '匿名客户', '2026-09-01', '-12.50', '', '', ''])
        self.assertEqual(workbook, before)
        self.assertNotIn('分析保留的销方', html)
        self.assertNotIn('原行列范围', html)
        self.assertFalse(any(b['kind'] == 'paragraph' for b in blocks))

    def test_non_invoice_grid_keeps_blanks_hidden_rows_and_merged_positions(self):
        workbook = dict(sheets=[dict(name='余额表', lastRow=3, lastColumn=3, cells=[dict(row=1,column=1,text='合并标题'),dict(row=3,column=3,text='-0.10')])])
        metadata = {'余额表': dict(state='hidden', hiddenRows={3}, hiddenColumns=[(3,3)], merges=['A1:C1'])}
        blocks = []
        html, _ = appendix.render(workbook, metadata, native=blocks)
        rows = next(b['rows'] for b in blocks if b['kind'] == 'table')
        self.assertEqual([c['text'] for c in rows[1]], ['1', '合并标题', '', ''])
        self.assertEqual([c['text'] for c in rows[3]], ['3', '', '', '-0.10'])
        for note in ['隐藏', '原合并区域', '非空单元格', '公式不重新计算']:
            self.assertNotIn(note, html)


if __name__ == '__main__':
    unittest.main(verbosity=2)
