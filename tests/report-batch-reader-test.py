"""Batch classifications through the production Excel worker, anonymous inputs."""
import importlib.util
import os
from pathlib import Path
import tempfile
import unittest
from openpyxl import Workbook

spec=importlib.util.spec_from_file_location('batch',Path(__file__).resolve().parents[1]/'app/report-center-batch.py')
batch=importlib.util.module_from_spec(spec);spec.loader.exec_module(batch)

class ReaderTest(unittest.TestCase):
    def test_four_real_sheets_classify_by_content(self):
        book=Workbook();book.remove(book.active)
        for i,title in enumerate(['资产负债表','利润表','现金流量表','科目余额表']):
            sheet=book.create_sheet('Sheet'+str(i+1));sheet.append([title]);sheet.append(['编制单位：匿名企业'])
        for scope in ('','financial-statements'):
            file=self.inspect(book,scope);self.assertEqual(file['status'],'recognized')
            self.assertEqual(file['inspection']['roles'],['balance','profit','cashflow','ledger'])
            self.assertEqual(len(file['inspection']['sheets']),4)

    def test_mixed_known_types_rejected_whole_in_single_scope(self):
        book=self.invoice();book.create_sheet('资产负债表').append(['资产负债表'])
        for scope in ('financial-statements','purchase-sales-invoices'):
            file=self.inspect(book,scope);self.assertEqual(file['status'],'error')
            self.assertNotIn('invoice',file['inspection']);self.assertEqual(file['inspection']['sheets'],[])
            self.assertEqual(batch.selection_plan([file])['appendix'],[])
        self.assertEqual(self.inspect(book)['status'],'recognized')
    def inspect(self,book,scope=''):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);path=root/'anonymous.xlsx';book.save(path)
            staged=batch.stage([str(path)],root)
            return batch.inspect_staged(staged,os.environ['SYY_REPORT_RUNTIME_ROOT'],scope)['files'][0]

    def invoice(self):
        book=Workbook();sheet=book.active;sheet.title='信息汇总表'
        sheet.append(['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称'])
        sheet.append(['000001','2026-09-01',10,'buyer','Buyer','seller','Seller'])
        return book

    def test_formula_without_cache_is_not_ready(self):
        book=Workbook();book.active.title='资产负债表';book.active.append(['资产负债表']);book.active['B2']='=1+1'
        file=self.inspect(book)
        self.assertEqual(file['status'],'error');self.assertIn('计算结果',file['message'])
        self.assertFalse(batch.selection_plan([file])['ready'])

    def test_declared_financial_does_not_extract_invoice_records(self):
        file=self.inspect(self.invoice(),'financial-statements')
        self.assertEqual(file['status'],'error');self.assertNotIn('invoice',file['inspection'])

    def test_declared_invoices_rejects_financial_report(self):
        book=Workbook();book.active.title='资产负债表';book.active.append(['资产负债表'])
        file=self.inspect(book,'purchase-sales-invoices')
        self.assertEqual(file['status'],'error');self.assertEqual(file['inspection']['roles'],[])

    def test_selected_invoice_file_is_read_without_other_sources(self):
        file=self.inspect(self.invoice(),'purchase-sales-invoices')
        self.assertEqual(file['status'],'recognized');self.assertEqual(file['inspection']['invoice']['rowCount'],1)

if __name__=='__main__':
    unittest.main(verbosity=2)
