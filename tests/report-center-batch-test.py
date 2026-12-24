import io
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import zipfile

spec = importlib.util.spec_from_file_location('batch', Path(__file__).parents[1] / 'app/report-center-batch.py')
batch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(batch)
batch.configure_invoice_policy(json.loads((Path(__file__).parent/'fixtures/invoice-header-policy.json').read_text(encoding='utf-8')))


class BatchStagingTest(unittest.TestCase):
    def test_empty_summary_cannot_mask_populated_sheet_or_trigger_false_notice(self):
        headers = ['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额']
        def sheet(name, number=None):
            rows = [headers]
            if number:
                rows.append([number,'2026-09-01','10','a','A','b','B','1'])
            return {'name':name,'cells':[dict(row=r,column=c,text=v)
                    for r,row in enumerate(rows,1) for c,v in enumerate(row,1)]}
        def plan(sheets, roles=('purchase',)):
            info = batch.describe_workbook({'sheets':sheets})
            return batch.selection_plan([{'status':'recognized','inspection':info}], {'purchase':[0]}, roles)
        sheets = [sheet('信息汇总表'), sheet('甲', '01'), sheet('复制', '01')]
        chosen = plan(sheets)
        self.assertEqual(chosen['selectedSheets']['purchase'], {'0':1})
        self.assertEqual(chosen['invoiceTableNotices'], [])
        self.assertEqual(plan(sheets[:1])['selected']['purchase'], [])
        sheets.append(sheet('乙', '02'))
        self.assertEqual(plan(sheets, [])['invoiceTableNotices'], [])
        choice = plan(sheets)
        self.assertTrue(choice['ready'])
        self.assertEqual(choice['appendix'], [0])
        self.assertEqual(len(choice['invoiceTableNotices']), 1)
        notice = choice['invoiceTableNotices'][0]
        self.assertEqual((notice['file'], notice['direction'], notice['selectedSheet'], notice['omittedSheets']),
                         (0, 'purchase', 1, [3]))
        self.assertIn('第 2 张', notice['reason'])
        self.assertIn('第 4 张', notice['reason'])
        self.assertNotIn('甲', notice['reason'])

    def test_pdf_title_spacing_and_segment_boundaries(self):
        pages = [
            {'text': '资 产 负 债 表', 'segments': [{'text': '资 产 负 债 表'}]},
            {'text': '利　润　表', 'segments': [{'text': '利　润　表'}]},
            {'text': '损 益 表', 'segments': [{'text': '损'}, {'text': '益'}, {'text': '表'}]},
            {'text': '利\n润\n表', 'segments': [{'text': '利'}, {'text': '润'}, {'text': '表'}]},
        ]
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root/'pdf-parser.exe').write_bytes(b'synthetic-worker')
            result = {'directory': folder, 'files': [
                {'extension': '.pdf', 'path': 'fixture.pdf', 'sha256': 'fixture', 'sources': ['fixture']}]}
            response = {'requestId': 'batch-inspect', 'status': 'ok', 'document': {'pages': pages}}
            with patch.object(batch.subprocess, 'run') as runner:
                runner.return_value.returncode = 0
                runner.return_value.stdout = json.dumps(response).encode()
                batch.inspect_staged(result, root)
            labels = [s['roles'] for s in result['files'][0]['inspection']['sheets']]
            self.assertEqual(labels, [['balance'], ['profit'], ['profit'], []])
            selected = batch.selection_plan(result['files'])['selected']
            self.assertEqual((selected['balance'], selected['profit']), ([0], [0]))

    def test_compact_pdf_issuer_and_period_exclude_footer(self):
        def page(title, stamp, label='核算单位：', name='合成甲商行'):
            segments = [title, stamp, '纳税人识别号：TEST', label + name, '单位：元',
                        '项目', '行次', '打印日期：', '2031-04-03']
            return {'segments': [{'text': text} for text in segments]}
        def inspect(pages):
            with tempfile.TemporaryDirectory() as work:
                base = Path(work)
                (base/'pdf-parser.exe').write_bytes(b'fixture')
                item = {'extension':'.pdf', 'path':'fixture.pdf', 'sha256':'fixture', 'sources':['fixture']}
                payload = {'requestId':'batch-inspect', 'status':'ok', 'document':{'pages':pages}}
                with patch.object(batch.subprocess, 'run') as run:
                    run.return_value.returncode = 0
                    run.return_value.stdout = json.dumps(payload).encode()
                    return batch.inspect_staged({'directory':work,'files':[item]},base)['files']
        income = page('利润表','2031-03')
        balance = page('资产负债表','2031-03-31','核算单位:')
        for pages in ([income,balance], [balance,income]):
            files = inspect(pages)
            info = files[0]['inspection']
            self.assertEqual(info['companies'], ['合成甲商行'])
            self.assertEqual(info['period'], '2031-03-31')
            self.assertEqual(len(info['companySources']), 2)
            self.assertTrue(batch.selection_plan(files, analysis_roles=['balance','profit'])['ready'])
        conflict = inspect([balance, page('利润表','2031-03',name='合成乙商行')])
        self.assertFalse(batch.selection_plan(conflict, analysis_roles=['balance','profit'])['ready'])
        blank = inspect([page('利润表','',name='')])[0]['inspection']
        self.assertFalse(blank['companies'])
        self.assertFalse(blank.get('period'))

    def test_progress_file_only_contains_counters_and_phase(self):
        from types import SimpleNamespace
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root/'pdf-parser.exe').write_bytes(b'synthetic-worker')
            source = root/'CONFIDENTIAL_SYNTHETIC_NAME.pdf'
            source.write_bytes(b'%PDF-fake')
            progress = root/'progress.json'
            request = {'requestId': 'test-request', 'stagingParent': folder, 'progressPath': str(progress),
                       'runtimeRoot': folder, 'sources': [str(source)], 'invoicePolicy': batch._invoice_policy}
            snapshots = []
            replace = batch.os.replace
            def observe(before, after):
                replace(before, after)
                if Path(after) == progress:
                    snapshots.append(json.loads(progress.read_bytes()))
            result = {'status':'ok', 'requestId':'batch-inspect', 'document':{'pages':[
                {'segments':[{'text':'合成说明'}], 'text':'合成说明'}]}}
            with patch.object(batch.os, 'replace', side_effect=observe), patch.object(batch.subprocess, 'run') as runner, \
                    patch.object(batch.sys, 'stdin', SimpleNamespace(buffer=io.BytesIO(json.dumps(request).encode()))), \
                    patch.object(batch.sys, 'stdout', SimpleNamespace(buffer=io.BytesIO())):
                runner.return_value.returncode = 0
                runner.return_value.stdout = json.dumps(result).encode()
                self.assertEqual(batch.main(), 0)
            self.assertIn('recognize', [row['phase'] for row in snapshots])
            self.assertTrue(all(set(row) == {'phase','completed','total','requestId'} for row in snapshots))
            self.assertNotIn('CONFIDENTIAL', json.dumps(snapshots))

    def test_empty_company_does_not_take_neighboring_metadata_as_its_name(self):
        metadata=('会小企01表','会小企02表','2026年9月30日','2026-09','单位：元','元','万元','币种：人民币','编制日期：2026-09-30')
        sheets=[{'name':'附件'+str(i),'cells':[{'row':1,'column':1,'text':'科目余额表'},
            {'row':2,'column':1,'text':'编制单位：'},{'row':2,'column':6,'text':value}]} for i,value in enumerate(metadata)]
        info=batch.describe_workbook({'sheets':sheets})
        self.assertEqual(info['companies'],[])
        self.assertTrue(batch.selection_plan([{'status':'recognized','inspection':info}],analysis_roles=[])['ready'])
        valid='匿名会小企01表研究有限公司'
        info=batch.describe_workbook({'sheets':[{'name':'余额表','cells':[{'row':1,'column':1,'text':'编制单位：'+valid}]}]})
        self.assertEqual(info['companies'],[valid])

    def test_account_set_and_printed_metadata_are_not_additional_companies(self):
        name = '匿名甲商行'
        for value in ('编制单位：'+name+'金额单位：元', '账套名称：001-'+name, '编制单位：项目',
                      '购买方企业名称：匿名乙商行', '销售方单位名称：匿名丙商行'):
            sheets = [{'name':'资产负债表','cells':[{'row':1,'column':1,'text':'编制单位：'+name}]},
                      {'name':'利润表','cells':[{'row':1,'column':1,'text':value}]}]
            self.assertEqual(batch.describe_workbook({'sheets':sheets})['companies'], [name])

    def test_invoice_choice_is_scoped_to_one_direction_and_remapped_by_hash(self):
        sheets=[]
        for i in range(4):
            purchase=i<2;buyer,seller=('own','other') if purchase else ('other','own')
            rows=[['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额'],
                ['000001','2026-09-01',str(10+i),buyer,buyer,seller,seller]]
            sheets.append({'name':'表'+str(i),'cells':[{'row':r,'column':c,'text':v} for r,row in enumerate(rows,1) for c,v in enumerate(row,1)]})
        files=[{'sha256':'same','status':'recognized','inspection':batch.describe_workbook({'sheets':sheets})}]
        choices={'invoiceDirections':{'0:'+str(i):('purchase' if i<2 else 'sales') for i in range(4)},
            'invoiceAnalysis':['0:0'],'invoiceAnalysisGroups':['0:purchase']}
        plan=batch.selection_plan(files,choices,['purchase','sales'])
        self.assertTrue(plan['ready']);self.assertEqual(plan['selectedSheets']['purchase'],{'0':0});self.assertEqual(plan['selectedSheets']['sales'],{'0':2})
        self.assertEqual([(n['direction'], n['selectedSheet'], n['omittedSheets']) for n in plan['invoiceTableNotices']],
                         [('purchase', 0, [1]), ('sales', 2, [3])])
        choices['invoiceAnalysis']+=['0:2'];choices['invoiceAnalysisGroups']+=['0:sales']
        self.assertTrue(batch.selection_plan(files,choices,['purchase','sales'])['ready'])
        remapped=batch.remap_choices([{'sha256':'new'},files[0]],{'hashes':['same'],'choices':choices})
        self.assertEqual(remapped['invoiceAnalysisGroups'],['1:purchase','1:sales'])

    def test_invoice_richer_sheet_is_automatic_for_different_records(self):
        headers=['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额']
        base=[['000001','2026-09-01','10','own','匿名本方','other','匿名对方'],['000002','2026-09-02','20','own','匿名本方','other','匿名对方']]
        def sheet(name,rows,extra=False):
            data=[headers+(['商品名称'] if extra else [])]+[row+(['匿名商品'] if extra else []) for row in rows]
            return {'name':name,'cells':[{'row':r,'column':c,'text':v} for r,row in enumerate(data,1) for c,v in enumerate(row,1)]}
        variations=[]
        for col,value in ((1,'2026-09-03'),(2,'11'),(0,'000009')):
            changed=[row[:] for row in base];changed[0][col]=value;variations.append(changed)
        variations.extend([list(reversed(base)),base+[base[0]],[[*base[0][:2],'',*base[0][3:]],base[1]]])
        for rows in variations:
            info=batch.describe_workbook({'sheets':[sheet('完整表',base,True),sheet('另一表',rows)]})
            plan=batch.selection_plan([{'status':'recognized','inspection':info}],{'purchase':[0]},['purchase'])
            self.assertTrue(plan['ready']);self.assertEqual(plan['selectedSheets']['purchase'],{'0':0})

    def test_company_label_can_be_separate_without_erasing_valid_name_text(self):
        name='匿名会小企研究有限公司'
        info=batch.describe_workbook({'sheets':[{'name':'资产负债表','cells':[
            {'row':1,'column':1,'text':'资产负债表'},{'row':2,'column':1,'text':'编制单位：'},
            {'row':2,'column':2,'text':name},{'row':2,'column':5,'text':'会小企01表'}]}]})
        self.assertEqual(info['companies'],[name])

    def test_invoice_richest_auto_adopts_independently_of_other_records(self):
        def sheet(name,extra,amount='10'):
            headers=['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额']
            values=['000001','2026-09-01',amount,'own','匿名本方','other','匿名对方']
            if extra:headers+=['货物或应税劳务名称'];values+=['匿名商品']
            return {'name':name,'cells':[{'row':r,'column':c,'text':v} for r,row in enumerate([headers,values],1) for c,v in enumerate(row,1)]}
        for amount,expected in [('10',True),('11',True)]:
            info=batch.describe_workbook({'sheets':[sheet('完整表',True),sheet('基础表',False,amount)]})
            files=[{'status':'recognized','inspection':info}]
            plan=batch.selection_plan(files,{'purchase':[0]},['purchase'])
            self.assertEqual(plan['ready'],expected)
            if expected:self.assertEqual(plan['selectedSheets']['purchase'],{'0':0})
            self.assertEqual(plan['appendix'],[0]);self.assertEqual(len(info['sheets']),2)

    def test_company_cell_does_not_absorb_neighboring_form_code(self):
        sheets=[]
        for i,title in enumerate(('资产负债表','利润表','现金流量表'),1):
            sheets.append({'name':title,'cells':[{'row':1,'column':1,'text':title},
                {'row':2,'column':1,'text':'编制单位：匿名测试企业'},
                {'row':2,'column':4,'text':'会小企0'+str(i)+'表'}]})
        info=batch.describe_workbook({'sheets':sheets})
        self.assertEqual(info['companies'],['匿名测试企业'])
        plan=batch.selection_plan([{'status':'recognized','inspection':info}],analysis_roles=['balance','profit'])
        self.assertTrue(plan['ready']);self.assertEqual(plan['appendix'],[0])

    def test_company_conflict_names_each_related_file_and_sheet(self):
        files=[]
        for i,name in enumerate(('匿名甲企业','匿名乙企业')):
            info=batch.describe_workbook({'sheets':[{'name':'资产负债表','cells':[
                {'row':1,'column':1,'text':'资产负债表'},{'row':2,'column':1,'text':'编制单位：'+name}]}]})
            files.append({'status':'recognized','inspection':info})
        plan=batch.selection_plan(files,analysis_roles=[])
        issue=next(p for p in plan['problems'] if '企业名称' in p['reason'])
        self.assertEqual(issue['candidates'],[0,1])
        self.assertEqual({(s['file'],s['sheet']) for s in issue['sources']},{(0,0),(1,0)})
        remaining=batch.selection_plan(files,{'excluded':[1]},[])
        self.assertTrue(remaining['ready']);self.assertEqual(remaining['sourceCompanies'],['匿名甲企业'])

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

    def test_multiple_invoice_sheets_use_first_tie_but_keep_identity_guard(self):
        def sheet(name,buyer,number):
            rows=[['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额'],[number,'2026-09-01','10',buyer,buyer,'s','Seller']]
            return {'name':name,'cells':[{'row':r,'column':c,'text':v} for r,row in enumerate(rows,1) for c,v in enumerate(row,1)]}
        for buyer,number,duplicate in [('a','0001',True),('a','0002',False),('b','0002',False)]:
            info=batch.describe_workbook({'sheets':[sheet('一','a','0001'),sheet('二',buyer,number)]})
            file={'status':'recognized','inspection':info};result=batch.selection_plan([file],{'purchase':[0]})
            self.assertEqual(result['ready'],buyer=='a')
            self.assertEqual({r['buyerName'] for r in info['invoice']['identityRows']},{'a',buyer})
            batch.resolve_invoice_directions([file]);self.assertEqual(file['needsConfirmation'],buyer=='a')
            if not duplicate and buyer=='a':self.assertTrue(batch.selection_plan([file],{'purchase':[0]},analysis_roles=[])['ready'])
            if not duplicate and buyer=='a':
                chosen=batch.selection_plan([file],{'purchase':[0],'invoiceAnalysis':['0:1']})
                self.assertTrue(chosen['ready']);self.assertEqual(chosen['selectedSheets']['purchase'],{'0':0})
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
                  'inspection': {'roles': ['invoice'], 'invoice': {'rowCount': 1, 'score':8, 'sheetIndex':0}}}]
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
