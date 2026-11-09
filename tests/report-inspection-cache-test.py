"""Real-reader cache tests: reuse never reuses batch identity conclusions."""
import importlib.util
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from types import SimpleNamespace
from openpyxl import Workbook

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('batch', ROOT / 'app/report-center-batch.py')
batch = importlib.util.module_from_spec(spec); spec.loader.exec_module(batch)
batch.configure_invoice_policy(json.loads((ROOT/'tests/fixtures/invoice-header-policy.json').read_text(encoding='utf8')))


class InspectionCacheTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(); self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.runtime = os.environ['SYY_REPORT_RUNTIME_ROOT']

    def invoice(self, name, buyer):
        book = Workbook(); sheet = book.active; sheet.title = '信息汇总表'
        sheet.append(['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额'])
        sheet.append(['00001','2026-09-01',100,buyer,'匿名企业','supplier','匿名供应商',6])
        path = self.root/name; book.save(path); return str(path)

    def inspect(self, paths, cache=None, scope=''):
        return batch.inspect_staged(batch.stage(paths,self.root),self.runtime,scope,cache)

    def test_append_reads_only_new_file_but_rebuilds_identity_for_all(self):
        one=self.invoice('one.xlsx','buyer-one'); two=self.invoice('two.xlsx','buyer-two')
        first=self.inspect([one]); oldscope=first['files'][0]['inspection']['invoice']['tables'][0]['identityScope']
        with patch.object(batch.subprocess,'run',wraps=batch.subprocess.run) as reader:
            combined=self.inspect([one,two],first['inspectionCache'])
            self.assertEqual(reader.call_count,1)
        self.assertEqual(combined['inspectionMetrics']['reused'],1)
        tables=[f['inspection']['invoice']['tables'][0] for f in combined['files']]
        self.assertEqual(tables[0]['identityScope'],tables[1]['identityScope'])
        self.assertNotEqual(tables[0]['identityScope'],oldscope)
        self.assertNotEqual(tables[0]['buyerIdentityGroup'],tables[1]['buyerIdentityGroup'])
        selected=batch.selection_plan(combined['files'],{'purchase':[0,1]})
        self.assertFalse(selected['ready']);self.assertTrue(any('税号' in p['reason'] for p in selected['problems']))
        # Raw tax IDs must not leak into the UI response, even on a cache hit.
        self.assertNotIn('buyer-one',json.dumps(combined));self.assertNotIn('buyer-two',json.dumps(combined))

    def test_changed_source_and_tampered_cache_are_misses(self):
        path=self.invoice('one.xlsx','one');first=self.inspect([path])
        self.invoice('one.xlsx','changed')
        changed=self.inspect([path],first['inspectionCache']);self.assertEqual(changed['inspectionMetrics']['reused'],0)
        Path(changed['inspectionCache']['path']).write_text('{}',encoding='utf8')
        with patch.object(batch.subprocess,'run',wraps=batch.subprocess.run) as reader:
            again=self.inspect([path],changed['inspectionCache']);self.assertEqual(reader.call_count,1)
        self.assertEqual(again['inspectionMetrics']['reused'],0)

    def test_scope_change_cannot_reuse_a_more_privileged_inspection(self):
        path=self.invoice('one.xlsx','one');first=self.inspect([path])
        denied=self.inspect([path],first['inspectionCache'],'financial-statements')
        self.assertEqual(denied['inspectionMetrics']['reused'],0)
        self.assertEqual(denied['files'][0]['status'],'error')
        self.assertNotIn('invoice',denied['files'][0]['inspection'])

    def test_exact_repeat_has_no_parser_launch_and_new_identity_scope(self):
        path=self.invoice('one.xlsx','one');first=self.inspect([path])
        with patch.object(batch.subprocess,'run',side_effect=AssertionError('unnecessary parser launch')):
            again=self.inspect([path],first['inspectionCache'])
        self.assertEqual(again['inspectionMetrics']['reused'],1)
        a=first['files'][0]['inspection'];b=again['files'][0]['inspection']
        for info in (a,b):
            for table in info['invoice']['tables']:table.pop('identityScope')
        self.assertEqual(a,b)

    def test_inadequate_invoice_keeps_appendix_without_blocking_other_chapters(self):
        book=Workbook();sheet=book.active;sheet.title='普通明细'
        sheet.append(['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称'])
        sheet.append(['1','2026-09-01',100,'own','匿名本方','supplier','匿名供应商'])
        path=self.root/'weak.xlsx';book.save(path)
        result=self.inspect([str(path)])
        plan=batch.selection_plan(result['files'],{'purchase':[0]})
        self.assertTrue(plan['ready']);self.assertEqual(plan['appendix'],[0])
        self.assertEqual(plan['selected']['purchase'],[]);self.assertEqual(len(plan['availabilityProblems']),1)
        # Weak records still participate in identity checks, even appendix-only.
        other=self.invoice('other.xlsx','different-own')
        combined=self.inspect([str(path),other],result['inspectionCache'])
        self.assertFalse(batch.selection_plan(combined['files'],{'purchase':[0,1]})['ready'])

    def test_reader_failure_messages_are_actionable(self):
        path=self.invoice('one.xlsx','one')
        for error,expected in [('password required','解密'),('invalid workbook','另存')]:
            payload={'requestId':'batch-inspect','status':'error','error':{'message':error}}
            with patch.object(batch.subprocess,'run',return_value=SimpleNamespace(returncode=1,stdout=json.dumps(payload).encode())):
                result=self.inspect([path])
            self.assertEqual(result['files'][0]['status'],'error');self.assertIn(expected,result['files'][0]['message'])
        pdf=self.root/'scan.pdf';pdf.write_bytes(b'%PDF-1.7\n')
        payload={'requestId':'batch-inspect','status':'ok','document':{'pages':[{'segments':[]}]}}
        with patch.object(batch.subprocess,'run',return_value=SimpleNamespace(returncode=0,stdout=json.dumps(payload).encode())):
            result=self.inspect([str(pdf)])
        self.assertEqual(result['files'][0]['status'],'error');self.assertIn('扫描件',result['files'][0]['message'])

    def test_manual_type_is_limited_to_unclassified_sheets_and_remaps(self):
        book=Workbook();book.active.title='Sheet1';book.active.append(['项目','本期数']);book.active.append(['匿名项目',1])
        path=self.root/'unknown.xlsx';book.save(path);result=self.inspect([str(path)])
        self.assertEqual(result['files'][0]['status'],'attachment')
        choices={'sheetRoles':{'0:0':'balance'}}
        batch.apply_sheet_roles(result['files'],choices)
        plan=batch.selection_plan(result['files'],choices)
        self.assertEqual(plan['selected']['balance'],[0]);self.assertEqual(plan['appendix'],[0])
        self.assertEqual(result['files'][0]['inspection']['sheets'][0]['detectedRoles'],[])
        with self.assertRaises(batch.ImportFailure):batch.apply_sheet_roles(result['files'],choices,'purchase-sales-invoices')
        digest=result['files'][0]['sha256']
        remapped=batch.remap_choices([{'sha256':'new'},{'sha256':digest}],{'hashes':[digest],'choices':choices})
        self.assertEqual(remapped['sheetRoles'],{'1:0':'balance'})
        known=self.inspect([self.invoice('known.xlsx','own')])
        with self.assertRaises(batch.ImportFailure):batch.apply_sheet_roles(known['files'],choices)


if __name__=='__main__':unittest.main(verbosity=2)
