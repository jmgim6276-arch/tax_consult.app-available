import importlib.util
from pathlib import Path
import tempfile
import unittest
import zipfile

spec = importlib.util.spec_from_file_location('batch', Path(__file__).parents[1] / 'app/report-center-batch.py')
batch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(batch)


class BatchStagingTest(unittest.TestCase):
    def test_append_remaps_decisions_by_hash_without_reusing_identity_groups(self):
        previous={'hashes':['old-content'],'available':{'balance':False,'profit':False},'choices':{'balance':[],'profit':[],'purchase':[0],'sales':[],'invoiceDirections':{'0:0':'purchase'},'invoiceAnalysis':['0:0'],'invoiceAnalysisFiles':[0]}}
        mapped=batch.remap_choices([{'sha256':'new-content'},{'sha256':'old-content'}],previous)
        self.assertEqual(mapped['invoiceDirections'],{'1:0':'purchase'});self.assertEqual(mapped['invoiceAnalysisFiles'],[1]);self.assertEqual(mapped['invoiceAnalysis'],['1:0'])
        self.assertNotIn('purchase',mapped);self.assertNotIn('balance',mapped);self.assertNotIn('identityScope',mapped)
    def test_same_workbook_duplicate_financial_sheet_cannot_select_itself(self):
        info=batch.describe_workbook({'sheets':[{'name':name,'cells':[{'row':1,'column':1,'text':'资产负债表'}]} for name in ('本期','上期')]})
        files=[{'status':'recognized','inspection':info}]
        for choices in (None,{'balance':[0]}):
            result=batch.selection_plan(files,choices,analysis_roles=['balance']);self.assertFalse(result['ready'])
            self.assertTrue(any('工作表' in x['reason'] for x in result['problems']))
        self.assertTrue(batch.selection_plan(files,analysis_roles=[])['ready'])
        chosen=batch.selection_plan(files,{'balance':[0],'sheets':{'balance':{'0':1}}},analysis_roles=['balance'])
        self.assertTrue(chosen['ready']);self.assertEqual(chosen['selectedSheets']['balance'],{'0':1})
        other={'status':'recognized','inspection':{'roles':['balance']}}
        self.assertTrue(batch.selection_plan(files+[other],{'balance':[1]},analysis_roles=['balance'])['ready'])

    def test_multiple_invoice_sheets_require_proven_identical_records(self):
        def sheet(name,buyer,number):
            rows=[['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称'],[number,'2026-09-01','10',buyer,buyer,'s','Seller']]
            return {'name':name,'cells':[{'row':r,'column':c,'text':v} for r,row in enumerate(rows,1) for c,v in enumerate(row,1)]}
        for buyer,number,duplicate in [('a','0001',True),('a','0002',False),('b','0002',False)]:
            info=batch.describe_workbook({'sheets':[sheet('一','a','0001'),sheet('二',buyer,number)]})
            file={'status':'recognized','inspection':info};result=batch.selection_plan([file],{'purchase':[0]})
            self.assertEqual(result['ready'],duplicate)
            self.assertEqual({r['buyerName'] for r in info['invoice']['identityRows']},{'a',buyer})
            batch.resolve_invoice_directions([file]);self.assertEqual(file['needsConfirmation'],buyer=='a')
            if not duplicate and buyer=='a':self.assertTrue(batch.selection_plan([file],{'purchase':[0]},analysis_roles=[])['ready'])
            if not duplicate and buyer=='a':
                chosen=batch.selection_plan([file],{'purchase':[0],'invoiceAnalysis':['0:1']})
                self.assertTrue(chosen['ready']);self.assertEqual(chosen['selectedSheets']['purchase'],{'0':1})
            if buyer=='b':self.assertFalse(batch.selection_plan([file],{'purchase':[0]},analysis_roles=[])['ready'])

    def test_attachment_only_versions_do_not_block_generation(self):
        files=[{'status':'recognized','inspection':{'roles':roles}} for roles in
               (['balance','profit','cashflow'],['balance','profit','cashflow'],['ledger'],['ledger'])]
        result=batch.selection_plan(files,analysis_roles=[])
        self.assertTrue(result['ready']);self.assertEqual(result['financial'],[])
        self.assertEqual(result['appendix'],[0,1,2,3])
        self.assertFalse(batch.selection_plan(files,analysis_roles=['balance'])['ready'])
        chosen=batch.selection_plan(files,{'balance':[0]},analysis_roles=['balance'])
        self.assertTrue(chosen['ready']);self.assertEqual(chosen['financial'],[0])

    def test_all_four_sheets_are_classified_even_from_financial_scope(self):
        workbook={'sheets':[{'name':'Sheet'+str(i),'cells':[{'row':1,'column':1,'text':name}]}
                  for i,name in enumerate(['资产负债表','利润表','现金流量表','科目余额表'])]}
        result=batch.describe_workbook(workbook,'financial-statements')
        self.assertEqual(result['roles'],['balance','profit','cashflow','ledger'])
        self.assertEqual(len(result['sheets']),4)
    def test_missing_formula_cache_requires_reimport_but_cached_zero_does_not(self):
        for cached in (True,False):
            result=batch.describe_workbook({'sheets':[{'name':'资产负债表','cells':[],
                'presentation':{'formulas':[{'row':2,'column':2,'cached':cached}]}}]})
            self.assertEqual(bool(result['issues']),not cached)

    def test_duplicate_financial_versions_require_choice(self):
        files = [{'status': 'recognized', 'inspection': {'roles': roles}}
                 for roles in (['balance', 'profit', 'cashflow'], ['balance'], ['profit'])]
        initial = batch.selection_plan(files)
        self.assertFalse(initial['ready'])
        picked = batch.selection_plan(files, {'balance': [0], 'profit': [0]})
        self.assertTrue(picked['ready'])
        self.assertEqual(picked['financial'], [0])
        self.assertEqual(picked['appendix'], [0, 1, 2])

    def test_combined_and_separate_workbook_cannot_duplicate_profit(self):
        files = [{'status': 'recognized', 'inspection': {'roles': roles}}
                 for roles in (['balance', 'profit'], ['profit'])]
        result = batch.selection_plan(files, {'balance': [0], 'profit': [1]})
        self.assertFalse(result['ready'])
        self.assertTrue(any('综合工作簿' in p['reason'] for p in result['problems']))

    def test_unresolved_invoice_can_be_assigned_but_not_to_both_sides(self):
        files = [{'status': 'recognized', 'direction': 'unresolved',
                  'inspection': {'roles': ['invoice'], 'invoice': {'rowCount': 1}}}]
        self.assertFalse(batch.selection_plan(files)['ready'])
        selected=batch.selection_plan(files, {'purchase': [0]})
        self.assertTrue(selected['ready'])
        self.assertEqual(selected['candidates']['purchase'],[0])
        with self.assertRaises(batch.ImportFailure):
            batch.selection_plan(files, {'purchase': [0], 'sales': [0]})

    def test_direction_is_cross_checked_not_filename(self):
        def item(rows):
            return {'inspection': {'invoice': {'rows': rows}}}
        def row(buyer, seller):
            return {'buyerId': buyer, 'sellerId': seller, 'buyerName': buyer, 'sellerName': seller}
        items = [item([row('client1', 'company'), row('client2', 'company')]),
                 item([row('company', 'supplier1'), row('company', 'supplier2')])]
        batch.resolve_invoice_directions(items)
        self.assertEqual([x['direction'] for x in items], ['sales', 'purchase'])

    def test_single_ambiguous_invoice_requires_confirmation(self):
        items = [{'inspection': {'invoice': {'rows': [dict(buyerId='a', sellerId='b', buyerName='a', sellerName='b')]}}}]
        batch.resolve_invoice_directions(items)
        self.assertEqual(items[0]['direction'], 'unresolved')

    def test_mixed_company_is_not_silently_swapped(self):
        items = [{'inspection': {'invoice': {'rows': [dict(buyerId='a', sellerId='x', buyerName='a', sellerName='x'),
                                                       dict(buyerId='b', sellerId='y', buyerName='b', sellerName='y')]}}}]
        batch.resolve_invoice_directions(items)
        self.assertTrue(items[0]['needsConfirmation'])

    def test_all_financial_sheets_are_discovered(self):
        result = batch.describe_workbook({'sheets': [
            {'name': name, 'lastRow': 1, 'lastColumn': 1, 'cells': [{'row': 1, 'column': 1, 'text': name}]}
            for name in ('资产负债表', '利润表', '现金流量表')]})
        self.assertEqual(result['roles'], ['balance', 'profit', 'cashflow'])

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.inputs = self.root / 'inputs'
        self.inputs.mkdir()
        self.outputs = self.root / 'outputs'
        self.outputs.mkdir()

    def tearDown(self):
        self.temp.cleanup()

    def test_folder_snapshot_deduplicates_and_preserves_originals(self):
        (self.inputs / 'one.xlsx').write_bytes(b'fixture-one')
        (self.inputs / 'copy.xlsx').write_bytes(b'fixture-one')
        (self.inputs / '~$one.xlsx').write_bytes(b'lock')
        (self.inputs / 'readme.txt').write_text('note')
        result = batch.stage([str(self.inputs)], self.outputs)
        self.assertEqual(len(result['files']), 1)
        self.assertEqual(len(result['skipped']), 3)
        self.assertEqual(Path(result['files'][0]['path']).read_bytes(), b'fixture-one')
        self.assertEqual((self.inputs / 'one.xlsx').read_bytes(), b'fixture-one')

    def test_zip_matches_folder(self):
        (self.inputs / '财报.xls').write_bytes(b'financial')
        archive = self.root / 'input.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('子目录/财报.xls', b'financial')
        a = batch.stage([str(self.inputs)], self.outputs)
        b = batch.stage([str(archive)], self.outputs)
        self.assertEqual(a['files'][0]['sha256'], b['files'][0]['sha256'])

    def test_zip_traversal_fails_atomically(self):
        archive = self.root / 'bad.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('valid.xls', b'valid')
            z.writestr('../escape.xls', b'bad')
        with self.assertRaises(batch.ImportFailure):
            batch.stage([str(archive)], self.outputs)
        self.assertEqual(list(self.outputs.iterdir()), [])
        self.assertFalse((self.root / 'escape.xls').exists())

    def test_cancel_cleans_partial_snapshot(self):
        (self.inputs / 'one.xlsx').write_bytes(b'x' * 2048)
        calls = [0]
        def cancelled():
            calls[0] += 1
            return calls[0] >= 5
        with self.assertRaises(batch.ImportFailure):
            batch.stage([str(self.inputs)], self.outputs, cancelled)
        self.assertEqual(list(self.outputs.iterdir()), [])
        self.assertEqual((self.inputs / 'one.xlsx').stat().st_size, 2048)

    def test_over_limit_is_not_partial_success(self):
        (self.inputs / 'one.xlsx').write_bytes(b'12345')
        previous = batch.MAX_BYTES
        try:
            batch.MAX_BYTES = 4
            with self.assertRaises(batch.ImportFailure):
                batch.stage([str(self.inputs)], self.outputs)
        finally:
            batch.MAX_BYTES = previous
        self.assertEqual(list(self.outputs.iterdir()), [])


if __name__ == '__main__':
    unittest.main()
