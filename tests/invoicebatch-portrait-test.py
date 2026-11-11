"""Independent XLSX reader verifies portrait template and page totals."""
import sys,tempfile,unittest
from pathlib import Path
from decimal import Decimal
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from invoicebatch_reimbursement import export_cover_excel
from openpyxl import load_workbook

class PortraitTest(unittest.TestCase):
    def test_single_extreme_summary_is_explicitly_rejected_without_partial_file(self):
        record=dict(fields=dict(number='12345678901234567890',total='2.40'),items=[dict(name='合成极长项目'*100)],warnings=[],path='synthetic.pdf')
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/'extreme.xlsx'
            with self.assertRaisesRegex(ValueError,'第1项.*概要过长'):
                export_cover_excel([record],path,dict(landscape=False),Decimal('2.40'))
            self.assertFalse(path.exists())

    def test_wrapped_summaries_use_blank_space_and_paginate(self):
        records=[dict(fields=dict(number=str(12345678901234567890+i),total='-1.20' if i==10 else '2.40'),items=[dict(name='合成运输服务项目及费用明细'*3)],warnings=[],path='synthetic.pdf') for i in range(11)]
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/'wrapped.xlsx';export_cover_excel(records,path,dict(landscape=False,company='合成企业'),Decimal('22.80'))
            book=load_workbook(path);s=book.active;pages=s.max_row//23
            self.assertGreater(pages,1)
            numbers=[];totals=[]
            for page in range(pages):
                start=page*23
                self.assertLessEqual(sum(0 if s.row_dimensions[start+i+1].hidden else s.row_dimensions[start+i+1].height for i in range(23)),800.01)
                self.assertEqual(s.cell(start+22,2).value,'领导审批');self.assertEqual(s.cell(start+23,8).value,'财务部')
                for row in range(start+9,start+19):
                    if s.cell(row,6).value:
                        numbers.append(s.cell(row,6).value)
                        self.assertFalse(s.row_dimensions[row].hidden)
                        self.assertEqual(s.cell(row,2).value,records[0]['items'][0]['name'])
                        self.assertGreater(s.row_dimensions[row].height,33)
                totals.append(Decimal(str(s.cell(start+19,9).value)))
            self.assertEqual(numbers,[r['fields']['number'] for r in records]);self.assertEqual(sum(totals),Decimal('22.80'));book.close()

    def test_single_column_ten_slots_and_second_page(self):
        records=[dict(fields=dict(number=str(12345678901234567890+i),total='-1.20' if i==10 else '2.40'),items=[dict(name='合成服务')],warnings=[],path='synthetic.pdf') for i in range(11)]
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/'portrait.xlsx';export_cover_excel(records,path,dict(landscape=False,company='合成企业',account='001234'),Decimal('22.80'))
            book=load_workbook(path);s=book.active
            self.assertEqual(s.page_setup.orientation,'portrait');self.assertEqual([b.id for b in s.row_breaks.brk],[23])
            self.assertEqual(s['F4'].value,22.8);self.assertEqual(s['I5'].value,'001234')
            self.assertEqual([s.cell(9+i,6).value for i in range(10)],[r['fields']['number'] for r in records[:10]])
            self.assertEqual(s['F32'].value,records[10]['fields']['number']);self.assertEqual(s['I19'].value,24);self.assertEqual(s['I42'].value,-1.2)
            self.assertEqual(s['B22'].value,'领导审批');self.assertEqual(s['H22'].value,'分管领导');self.assertEqual(s['B23'].value,'总经理');self.assertEqual(s['H23'].value,'财务部')
            self.assertTrue(s['I9'].comment);self.assertEqual(s['F9'].data_type,'s');self.assertFalse(any(c.data_type=='f' for row in s for c in row));book.close()

if __name__=='__main__':unittest.main()
