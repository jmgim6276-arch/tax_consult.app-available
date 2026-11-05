"""Independent XLSX reader verifies portrait template and page totals."""
import sys,tempfile,unittest
from pathlib import Path
from decimal import Decimal
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from invoicebatch_reimbursement import export_cover_excel
from openpyxl import load_workbook

class PortraitTest(unittest.TestCase):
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
