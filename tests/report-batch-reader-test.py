"""Batch classifications through the production Excel worker, anonymous inputs."""
import importlib.util
import json
import os
from pathlib import Path
import tempfile
import unittest
import json,subprocess,hashlib,datetime
from openpyxl import Workbook

spec=importlib.util.spec_from_file_location('batch',Path(__file__).resolve().parents[1]/'app/report-center-batch.py')
batch=importlib.util.module_from_spec(spec);spec.loader.exec_module(batch)
batch.configure_invoice_policy(json.loads((Path(__file__).parent/'fixtures/invoice-header-policy.json').read_text(encoding='utf-8')))

class ReaderTest(unittest.TestCase):
    def test_large_invoice_reader_skips_empty_summary_but_obeys_selected_copy(self):
        runtime = Path(os.environ['SYY_REPORT_RUNTIME_ROOT'])
        python = runtime/'runtime'/'python'/'python.exe'
        if not python.is_file():
            self.skipTest('Packaged streaming runtime required')
        policy=json.loads((Path(__file__).parent/'fixtures/invoice-header-policy.json').read_text(encoding='utf8'))
        def read(path):
            request=dict(action='invoiceRows',requestId='selected',path=str(path),invoicePolicy=policy)
            result=subprocess.run([python,'-I','-S','-B',batch.__file__],input=json.dumps(request).encode()+b'\n',
                                  capture_output=True, timeout=60, creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
            self.assertEqual(result.returncode,0)
            data=[json.loads(line) for line in result.stdout.splitlines()]
            self.assertEqual(data[-1]['complete'],1)
            self.assertEqual(len(data),3)
            return data[1][data[0]['columns'].index('invoiceNumber')]
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);path=root/'anonymous.xlsx'
            book=self.invoice()
            left=book.copy_worksheet(book.active);left.title='明细一'
            right=book.copy_worksheet(book.active);right.title='明细二'
            book.active.delete_rows(2)
            left.insert_rows(2,40)
            right.cell(2,1,'000002')
            for col,value in enumerate(('seller','Seller','buyer','Buyer'),4):right.cell(2,col,value)
            book.save(path)
            self.assertEqual(read(path),'000001')
            files=batch.inspect_staged(batch.stage([str(path)],root),str(runtime))['files']
            plan=batch.selection_plan(files,{'invoiceDirections':{'0:0':'purchase','0:1':'purchase','0:2':'sales'}})
            self.assertTrue(plan['ready'])
            self.assertEqual(plan['invoiceTableNotices'],[])
            batch.analysis_copies(files,plan,str(runtime),root)
            self.assertEqual(read(plan['analysisPaths']['purchase'][0]),'000001')
            self.assertEqual(read(plan['analysisPaths']['sales'][0]),'000002')

    def test_empty_company_and_neighboring_form_codes_remain_unknown(self):
        book=Workbook();book.remove(book.active)
        for i,metadata in enumerate(('会小企01表','会小企02表','2026年9月30日','单位：元')):
            sheet=book.create_sheet('附件'+str(i));sheet.append(['科目余额表']);sheet.append(['编制单位：','','','','',metadata])
        file=self.inspect(book);self.assertEqual(file['inspection']['companies'],[])
        plan=batch.selection_plan([file],analysis_roles=[]);self.assertTrue(plan['ready']);self.assertEqual(plan['sourceCompanies'],[])

    def test_complete_and_basic_invoice_sheets_adopt_108_and_18_records(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);paths=[]
            book=Workbook();book.remove(book.active)
            for i,title in enumerate(('资产负债表','利润表','现金流量表'),1):
                sheet=book.create_sheet(title);sheet.append([title]);sheet.append(['编制单位：匿名本方','','','会小企0'+str(i)+'表'])
            path=root/'financial.xlsx';book.save(path);paths.append(str(path))
            for side,count in [('sales',108),('purchase',18)]:
                book=Workbook();full=book.active;full.title='信息汇总表'
                headers=['发票号码','开票日期','金额','购方识别号','购买方名称','销方识别号','销方名称']
                full.append(headers+['货物或应税劳务名称'])
                basic=book.create_sheet('发票基础信息');basic.append(headers)
                for i in range(count):
                    own=('own-private-id','匿名本方');other=('other-'+str(i),'匿名对方')
                    buyer,seller=(own,other) if side=='purchase' else (other,own)
                    row=[str(i+1).zfill(8),'2026-09-01','10',*buyer,*seller]
                    full.append(row+['匿名商品']);basic.append(row)
                path=root/(side+'.xlsx');book.save(path);paths.append(str(path))
            catalog=batch.inspect_staged(batch.stage(paths,root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            plan=batch.selection_plan(catalog['files'])
            self.assertTrue(plan['ready']);self.assertEqual(plan['appendix'],[0,1,2])
            self.assertEqual(plan['selectedSheets']['sales'],{'1':0});self.assertEqual(plan['selectedSheets']['purchase'],{'2':0})
            self.assertEqual([catalog['files'][i]['inspection']['invoice']['rowCount'] for i in (1,2)],[108,18])
            self.assertEqual(sum(len(f['inspection']['sheets']) for f in catalog['files']),7)
            self.assertNotIn('own-private-id',json.dumps(catalog));self.assertNotIn('_records',json.dumps(catalog))

    def test_changed_duplicate_origin_invalidates_frozen_identity(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);first=root/'first.xlsx';second=root/'copy.xlsx';self.invoice().save(first);second.write_bytes(first.read_bytes())
            catalog=batch.inspect_staged(batch.stage([str(first),str(second)],root),os.environ['SYY_REPORT_RUNTIME_ROOT']);self.assertEqual(len(catalog['files']),1)
            batch.validate_catalog_sources(catalog['files'],[],catalog['sourceFingerprints']);second.write_bytes(second.read_bytes()+b'changed')
            with self.assertRaises(batch.ImportFailure):batch.validate_catalog_sources(catalog['files'],[],catalog['sourceFingerprints'])
    def test_identity_hint_does_not_guess_when_both_sides_match(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);paths=[]
            for i in range(2):
                book=self.invoice();book.active.cell(2,4,'own-A');book.active.cell(2,5,'SameName')
                if i:book.active.cell(2,6,'own-A');book.active.cell(2,7,'SameName')
                path=root/('part'+str(i)+'.xlsx');book.save(path);paths.append(str(path))
            catalog=batch.inspect_staged(batch.stage(paths,root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            plan=batch.selection_plan(catalog['files'],{'invoiceDirections':{'0:0':'purchase'}},[])
            self.assertFalse(plan['ready']);self.assertTrue(any('方向' in p['reason'] for p in plan['problems']))

    def test_cross_file_known_conflict_survives_an_unknown_third_file(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);paths=[]
            for i,identity in enumerate(('own-A','own-B','')):
                book=self.invoice();book.active.cell(2,4,identity);book.active.cell(2,5,'SameName');path=root/('part'+str(i)+'.xlsx');book.save(path);paths.append(str(path))
            catalog=batch.inspect_staged(batch.stage(paths,root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            plan=batch.selection_plan(catalog['files'],{'purchase':[0,1,2]},[]);self.assertFalse(plan['ready']);self.assertTrue(plan['identityWarnings']);self.assertTrue(any('税号' in p['reason'] for p in plan['problems']))
    def test_known_taxpayer_conflicts_cannot_hide_behind_same_or_empty_names(self):
        for side,id_col,name_col in [('purchase',4,5),('sales',6,7)]:
            for name in ('SameName',''):
                for second_id,expected in [('own-B',False),('',True)]:
                    book=self.invoice();book.active.cell(2,id_col,'own-A');book.active.cell(2,name_col,name)
                    second=book.copy_worksheet(book.active);second.title='第二张';second.cell(2,id_col,second_id)
                    file=self.inspect(book);directions={'0:0':side,'0:1':side}
                    plan=batch.selection_plan([file],{'invoiceDirections':directions},analysis_roles=[])
                    self.assertEqual(plan['ready'],expected,(side,name,second_id,plan))
                    if expected:self.assertTrue(plan['identityWarnings']);self.assertTrue(any(x['unknown'] for x in plan['sourceIdentities']))
                    else:self.assertTrue(any('税号' in p['reason'] for p in plan['problems']))
                    encoded=json.dumps(file,ensure_ascii=False);self.assertNotIn('own-A',encoded);self.assertNotIn('own-B',encoded)

    def test_complete_append_catalog_rebuilds_identity_scope_and_exclusion(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);paths=[]
            for i,identity in enumerate(('own-A','own-B')):
                book=self.invoice();book.active.cell(2,4,identity);book.active.cell(2,5,'SameName');path=root/('part'+str(i)+'.xlsx');book.save(path);paths.append(str(path))
            first=batch.inspect_staged(batch.stage(paths[:1],root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            second=batch.inspect_staged(batch.stage(paths[1:],root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            self.assertFalse(batch.selection_plan(first['files']+second['files'],{'purchase':[0,1]},[])['ready'])
            combined=batch.inspect_staged(batch.stage(paths,root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            files=combined['files'];self.assertFalse(batch.selection_plan(files,{'purchase':[0,1]},[])['ready'])
            previous={'hashes':[first['files'][0]['sha256']],'choices':{'invoiceDirections':{'0:0':'purchase'},'invoiceAnalysis':['0:0'],'invoiceAnalysisFiles':[0]}}
            preserved=batch.remap_choices(files,previous);self.assertFalse(batch.selection_plan(files,preserved,[])['ready'])
            self.assertTrue(batch.selection_plan(files,{'purchase':[0],'excluded':[1]},[])['ready'])
            sales=batch.selection_plan(files,{'sales':[0,1]},[]);self.assertTrue(sales['ready']);self.assertEqual(len(sales['sourceIdentities']),2)

    def test_append_same_subject_uses_current_scope_and_adopts_new_file(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);paths=[]
            for i in range(2):
                book=self.invoice();book.active.cell(2,1,'00000'+str(i+1));book.active.cell(2,4,'own-A');book.active.cell(2,5,'SameName');path=root/('part'+str(i)+'.xlsx');book.save(path);paths.append(str(path))
            old=batch.inspect_staged(batch.stage(paths[:1],root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            previous={'hashes':[old['files'][0]['sha256']],'choices':{'invoiceDirections':{'0:0':'purchase'},'invoiceAnalysis':['0:0'],'invoiceAnalysisFiles':[0]}}
            full=batch.inspect_staged(batch.stage(paths,root),os.environ['SYY_REPORT_RUNTIME_ROOT']);choices=batch.remap_choices(full['files'],previous)
            plan=batch.selection_plan(full['files'],choices);self.assertTrue(plan['ready']);self.assertEqual(plan['selected']['purchase'],[0,1]);self.assertEqual(plan['selectedSheets']['purchase'],{'0':0,'1':0})
            scopes={identity['scope'] for identity in plan['sourceIdentities']};self.assertEqual(len(scopes),1)

    def test_known_conflict_with_partial_missing_id_still_blocks(self):
        for side,id_col,name_col in [('purchase',3,4),('sales',5,6)]:
            for ids,expected in [(['own-A','own-B',''],False),(['own-A','own-A',''],True),(['','',''],True),(['()','()','()'],True)]:
                book=self.invoice();base=[cell.value for cell in book.active[2]]
                for i,identity in enumerate(ids):
                    row=list(base);row[0]='00000'+str(i+1);row[id_col]=identity;row[name_col]='SameName'
                    for col,value in enumerate(row,1):book.active.cell(i+2,col,value)
                file=self.inspect(book);plan=batch.selection_plan([file],{'invoiceDirections':{'0:0':side}},[])
                self.assertEqual(plan['ready'],expected);self.assertTrue(plan['identityWarnings'])

    def test_changed_original_invalidates_cached_identity_even_for_appendix_only(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);path=root/'anonymous.xlsx';self.invoice().save(path)
            catalog=batch.inspect_staged(batch.stage([str(path)],root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            batch.validate_catalog_sources(catalog['files'],[],catalog['sourceFingerprints'])
            path.write_bytes(b'changed')
            with self.assertRaises(batch.ImportFailure):batch.validate_catalog_sources(catalog['files'],[],catalog['sourceFingerprints'])
            batch.validate_catalog_sources(catalog['files'],[0],catalog['sourceFingerprints'])
    def test_real_xls_reader_values_survive_private_analysis_conversion(self):
        path=Path(__file__).parent/'smart-tax-restoration/fixtures/payroll-reordered.xls'
        original=self.read(path)
        with tempfile.TemporaryDirectory() as folder:
            target=Path(folder)/'selected.xlsx';batch.write_value_workbook(target,original['sheets'])
            converted=self.read(target)
            self.assertEqual([(s['name'],s['cells']) for s in converted['sheets']],[(s['name'],s['cells']) for s in original['sheets']])
    def read(self,path):
        request={'schemaVersion':1,'requestId':'sheet-check','path':str(path),'includePresentation':True}
        result=subprocess.run([str(Path(os.environ['SYY_REPORT_RUNTIME_ROOT'])/'excel-parser.exe')],input=(json.dumps(request)+'\n').encode(),stdout=subprocess.PIPE,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
        value=json.loads(result.stdout);self.assertEqual(value['status'],'ok');return value['workbook']

    def test_sheet_choice_preserves_production_reader_cells_and_original(self):
        book=Workbook();book.active.title='版本甲';book.active.append(['资产负债表','编制单位：匿名企业']);book.active.append(['年度','2025-12-31']);book.active.append(['项目','期末余额','年初余额'])
        book.active.append(['货币资金',0,-10]);other=book.copy_worksheet(book.active);other.title='版本乙';other.cell(4,2,12345.678901234)
        other['D5']='0000123';other['F5']=datetime.datetime(2026,1,2);other.merge_cells('A6:C6');other['A6']=' 单位：万元 '
        book.create_sheet('利润').append(['利润表','编制单位：匿名企业'])
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);path=root/'anonymous.xlsx';book.save(path);original=path.read_bytes()
            catalog=batch.inspect_staged(batch.stage([str(path)],root),os.environ['SYY_REPORT_RUNTIME_ROOT'])
            plan=batch.selection_plan(catalog['files'],{'balance':[0],'profit':[0],'sheets':{'balance':{'0':1}}},['balance','profit'])
            self.assertTrue(plan['ready']);batch.analysis_copies(catalog['files'],plan,os.environ['SYY_REPORT_RUNTIME_ROOT'],root)
            mapping=plan['analysisSources'][0];self.assertEqual(mapping['sheets'],[1,2]);self.assertEqual(mapping['mode'],'original-xlsx-parts')
            before=self.read(path)['sheets'];after=self.read(mapping['path'])['sheets']
            self.assertEqual([s['name'] for s in after],['版本乙','利润'])
            self.assertEqual([s['cells'] for s in after],[before[i]['cells'] for i in (1,2)])
            self.assertEqual(after[0].get('presentation'),before[1].get('presentation'))
            self.assertEqual(path.read_bytes(),original);self.assertEqual(plan['appendix'],[0])
            Path(catalog['files'][0]['path']).write_bytes(b'changed')
            with self.assertRaises(batch.ImportFailure):batch.analysis_copies(catalog['files'],plan,os.environ['SYY_REPORT_RUNTIME_ROOT'],root)

    def test_one_workbook_purchase_and_sales_get_separate_analysis_copies(self):
        book=self.invoice();book.active.cell(2,4,'own');book.active.cell(2,5,'Anonymous')
        second=book.copy_worksheet(book.active);second.title='销项';second.cell(2,1,'000002');second.cell(2,4,'customer');second.cell(2,5,'Customer');second.cell(2,6,'own');second.cell(2,7,'Anonymous')
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);path=root/'anonymous.xlsx';book.save(path)
            catalog=batch.inspect_staged(batch.stage([str(path)],root),os.environ['SYY_REPORT_RUNTIME_ROOT']);plan=batch.selection_plan(catalog['files'])
            self.assertTrue(plan['ready']);self.assertEqual(plan['sourceCompanies'],['Anonymous'])
            batch.analysis_copies(catalog['files'],plan,os.environ['SYY_REPORT_RUNTIME_ROOT'],root)
            self.assertEqual(len(self.read(plan['analysisPaths']['purchase'][0])['sheets']),1)
            self.assertEqual(self.read(plan['analysisPaths']['sales'][0])['sheets'][0]['name'],'销项')
            self.assertEqual(plan['appendix'],[0]);self.assertEqual(len(catalog['files'][0]['inspection']['sheets']),2)

    def test_cached_scalar_writer_is_read_by_production_component(self):
        cells=[{'row':1,'column':1,'type':'text','text':' 0000123 '},{'row':2,'column':4,'type':'number','number':-12345.678901234},{'row':3,'column':2,'type':'number','number':0},{'row':4,'column':1,'type':'boolean','boolean':True}]
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'anonymous.xlsx';batch.write_value_workbook(path,[{'name':'选定表','cells':cells}])
            self.assertEqual(self.read(path)['sheets'][0]['cells'],cells)

    def test_every_invoice_sheet_identity_is_checked_even_without_body(self):
        for side in ('buyer','seller'):
            for blank_id in (False,True):
                book=self.invoice();second=book.copy_worksheet(book.active);second.title='另一张'
                second.cell(2,5 if side=='buyer' else 7,'OtherCompany')
                second.cell(2,4 if side=='buyer' else 6,'' if blank_id else 'other-id')
                file=self.inspect(book);invoice=file['inspection']['invoice']
                names=invoice['buyerNames' if side=='buyer' else 'sellerNames']
                self.assertIn('OtherCompany',names);self.assertEqual(len(names),2)
                self.assertNotIn('rows',invoice);self.assertNotIn('identityRows',invoice)
                result=batch.selection_plan([file],{'purchase' if side=='buyer' else 'sales':[0]},analysis_roles=[])
                self.assertFalse(result['ready']);self.assertTrue(any('企业' in x['reason'] for x in result['problems']))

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
        sheet.append(['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额'])
        sheet.append(['000001','2026-09-01',10,'buyer','Buyer','seller','Seller',0])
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
