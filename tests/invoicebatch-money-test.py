import importlib.util,sys,unittest
from pathlib import Path
spec=importlib.util.spec_from_file_location('data_tests',Path(__file__).with_name('invoicebatch-data-test.py'));module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
class MoneyTest(module.DataTest):
    def pdf(self,name='source.pdf'):
        from reportlab.pdfgen import canvas
        from reportlab.pdfbase import pdfmetrics
        from reportlab.pdfbase.cidfonts import UnicodeCIDFont
        pdfmetrics.registerFont(UnicodeCIDFont('STSong-Light'));path=self.root/name;c=canvas.Canvas(str(path),pagesize=(595,842));c.setFont('STSong-Light',10)
        for x,y,t in [(300,800,'发票号码:12345678901234567890'),(30,600,'合计'),(390,600,'¥12,000.00'),(530,600,'¥0.00'),(30,560,'价税合计（大写）'),(360,560,'（小写）¥12,000.00')]:c.drawString(x,y,t)
        c.save();return path
    def test_thousands_full_chain(self):
        from openpyxl import load_workbook
        from pypdf import PdfReader
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry])['records'];self.assertEqual(module.decimal(records[0]['fields']['total']),12000)
        result=self.call('excel',[entry],records=records,options={});self.assertTrue(result['ok'],result);book=load_workbook(self.root/'发票明细.xlsx');sheet=book.active;headers={c.value:c.column for c in sheet[1]};self.assertEqual(sheet.cell(2,headers['价税合计']).value,12000);book.close()
        result=self.call('reimbursement',[entry],records=records,options={});self.assertTrue(result['ok'],result);self.assertEqual(result['total'],'12000.00')
        book=load_workbook(self.root/'费用报销单.xlsx');self.assertEqual(book.active['I7'].value,12000);self.assertEqual(book.active['P3'].value,12000);book.close()
        result=self.call('reimbursement',[entry],records=records,options={'format':'pdf'});self.assertTrue(result['ok'],result);self.assertIn('12000.00',PdfReader(self.root/'费用报销单.pdf').pages[0].extract_text())
    def test_complete_decimal_tokens(self):
        for text,value in [('12,000.00',12000),('¥-12,000.50',-12000.5),('（12,000.50）',-12000.5),('RMB 12,000.00 元',12000),(' 1 2 . 0 0 ',12)]:self.assertEqual(module.decimal(text),module.decimal(str(value)),text)
        for text in ['12,00.00','1,2','12,000.00abc','12.00万元','$12.00','12.00/13.00','(−12.00)','(-12.00)','1.2.3']:self.assertIsNone(module.decimal(text),text)
    def test_item_audit_uses_identity_after_edit_delete_add_reorder(self):
        from openpyxl import load_workbook
        path=module.DataTest.pdf(self);entry=self.entry(path);record=self.call('recognize',[entry])['records'][0]
        original=record['items'][0].copy();deleted=record['items'][1].copy();edited=original.copy();edited['name']='人工改名'
        record['items']=[{'id':'manual-new','name':'新增商品','amount':'0'},edited]
        result=self.call('excel',[entry],records=[record],options={});self.assertTrue(result['ok'],result)
        book=load_workbook(self.root/'发票明细.xlsx');rows=list(book['商品修改追溯'].values)[1:];named={row[2]:row for row in rows if row[6]=='项目名称'}
        self.assertEqual(named[original['id']][7:9],('合成服务','人工改名'));self.assertEqual(named[original['id']][4],str(original['source']['page']));self.assertEqual(named[deleted['id']][3],'删除');self.assertEqual(named['manual-new'][3],'新增');book.close()
if __name__=='__main__':
    result=unittest.TextTestRunner(stream=sys.stdout,verbosity=2).run(unittest.TestSuite(MoneyTest(name) for name in ['test_thousands_full_chain','test_complete_decimal_tokens','test_item_audit_uses_identity_after_edit_delete_add_reorder']))
    sys.exit(not result.wasSuccessful())
