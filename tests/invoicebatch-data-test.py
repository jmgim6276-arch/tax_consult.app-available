"""Independent synthetic invoice values, real parser/worker and XLSX roundtrip."""
import hashlib,json,os,subprocess,sys,tempfile,unittest,zipfile
from pathlib import Path
from xml.etree import ElementTree as ET
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from invoicebatch_model import parse_document,validate_records,decimal

REPO=Path(__file__).resolve().parents[1]
PROGRAM=Path(os.environ.get('INVOICE_BATCH_RUNTIME','C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_04/program'))
class DataTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup);self.root=Path(self.temp.name)
    def pdf(self,name='source.pdf'):
        from reportlab.pdfgen import canvas
        from reportlab.pdfbase import pdfmetrics
        from reportlab.pdfbase.cidfonts import UnicodeCIDFont
        pdfmetrics.registerFont(UnicodeCIDFont('STSong-Light'));path=self.root/name
        c=canvas.Canvas(str(path),pagesize=(595,842));c.setFont('STSong-Light',10)
        for x,y,t in [(300,800,'发票号码:12345678901234567890'),(300,780,'开票日期:2026年11月04日'),(30,740,'名称:合成购买方'),(320,740,'名称:合成销售方'),(30,710,'纳税人识别号:TEST12345678901234'),(320,710,'纳税人识别号:TEST98765432109876'),(40,680,'项目名称'),(200,680,'单价'),(290,680,'数量'),(390,680,'金额'),(460,680,'税率'),(540,680,'税额'),(20,650,'合成服务'),(200,650,'10.00'),(290,650,'2'),(390,650,'20.00'),(460,650,'3%'),(540,650,'0.60'),(20,630,'折扣'),(390,630,'-5.00'),(460,630,'3%'),(540,630,'-0.15'),(40,590,'合计'),(390,590,'¥15.00'),(540,590,'¥0.45'),(30,550,'价税合计（大写）'),(380,550,'（小写）¥15.45'),(30,500,'开票人:合成人')]:c.drawString(x,y,t)
        c.save();return path
    def call(self,operation,inputs,**kwargs):
        request=dict(schemaVersion=1,requestId='synthetic',operation=operation,inputs=inputs,parser=str(PROGRAM/'pdf-parser.exe'),pdfWorker=str(PROGRAM/'invoice-processing-pdf-worker.exe'),runtimeDirectory=str(PROGRAM),outputDirectory=str(self.root),**kwargs)
        env=dict(os.environ,PATH=str(PROGRAM)+';'+os.environ['PATH'])
        result=subprocess.run([str(PROGRAM/'runtime/python/python.exe'),'-B',str(REPO/'app/invoicebatch_worker.py')],input=json.dumps(request,ensure_ascii=False).encode('utf8'),capture_output=True,env=env,timeout=60)
        return json.loads(result.stdout)
    def entry(self,path):return dict(path=str(path),sha256=hashlib.sha256(path.read_bytes()).hexdigest())
    def test_real_pdf_numbers_columns_and_discount(self):
        path=self.pdf();entry=self.entry(path);r=self.call('recognize',[entry]);self.assertTrue(r['ok'],r)
        record=r['records'][0];f=record['fields']
        for key,value in dict(number='12345678901234567890',date='2026-11-04',buyer='合成购买方',seller='合成销售方',amount='15.00',tax='0.45',total='15.45').items():self.assertEqual(f[key],value,key)
        self.assertEqual(len(record['items']),2);self.assertEqual(record['items'][1]['quantity'],'');self.assertEqual(record['items'][1]['price'],'');self.assertEqual(record['items'][1]['amount'],'-5.00');self.assertNotIn('红字发票',record['warnings']);self.assertEqual(self.entry(path),entry)
    def test_unknown_not_zero_and_buyer_duplicate_policy(self):
        records=[dict(fields=dict(number='10000001',buyer='A',total='1.20',amount='1.00',tax='0.20'),notes=[],items=[]),dict(fields=dict(number='10000001',buyer='B',total='',amount='',tax=''),notes=[],items=[])]
        validate_records(records);self.assertIsNone(decimal(records[1]['fields']['total']));self.assertTrue(any('默认计入' in w for w in records[1]['warnings']));self.assertTrue(any('购方' in w for w in records[0]['warnings']))
    def test_changed_source_rejected(self):
        path=self.pdf();entry=self.entry(path);path.write_bytes(path.read_bytes()+b'changed');self.assertFalse(self.call('recognize',[entry])['ok'])
    def test_xlsx_types_dynamic_items_and_custom_literal(self):
        path=self.pdf();entry=self.entry(path);record=self.call('recognize',[entry])['records'][0];record['items']*=5
        result=self.call('excel',[entry],records=[record],options={'custom':[{'name':'部门','width':'14','value':'=1+1'}],'allItems':True});self.assertTrue(result['ok'],result)
        with zipfile.ZipFile(self.root/'发票明细.xlsx') as z:
            strings=[''.join(n.itertext()) for n in ET.fromstring(z.read('xl/sharedStrings.xml'))]
            root=ET.fromstring(z.read('xl/worksheets/sheet1.xml'));ns={'s':'http://schemas.openxmlformats.org/spreadsheetml/2006/main'}
            cells=root.findall('.//s:c',ns);values={c.attrib['r']:strings[int(c.find('s:v',ns).text)] if c.get('t')=='s' else c.find('s:v',ns).text for c in cells if c.find('s:v',ns) is not None}
            self.assertIn('12345678901234567890',values.values());self.assertIn('项目名称_10',values.values());self.assertIn('=1+1',values.values());self.assertFalse(root.findall('.//s:f',ns));self.assertIn('15.45',values.values())
    def test_custom_limits_and_invalid_width(self):
        path=self.pdf();entry=self.entry(path);record=self.call('recognize',[entry])['records'][0]
        for custom in [[{'name':str(i)} for i in range(6)],[{'name':'','width':'10'}],[{'name':'A','width':'nan'}]]:
            self.assertFalse(self.call('excel',[entry],records=[record],options={'custom':custom})['ok'])
    def test_one_cent_error_is_reported(self):
        records=[dict(fields={'number':'10000001','buyer':'B','seller':'S','date':'2026-11-04','amount':'15.00','tax':'0.45','total':'15.46'},notes=[],items=[])]
        validate_records(records);self.assertIn('金额加税额不等于价税合计',records[0]['warnings'])
    def test_reimbursement_duplicates_count_once_per_record_and_exclusion(self):
        from pypdf import PdfReader
        from openpyxl import load_workbook
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry,entry])['records']
        result=self.call('reimbursement',[entry,entry],records=records,options={'format':'pdf','excelCover':True,'company':'合成公司','date':'2026-11-04'})
        self.assertTrue(result['ok'],result);self.assertEqual(result['total'],'30.90');self.assertEqual(result['recordCount'],2);self.assertEqual(result['uniqueInvoices'],1)
        pdf=PdfReader(self.root/'费用报销单.pdf');self.assertEqual(len(pdf.pages),2);self.assertIn('30.90',pdf.pages[0].extract_text());self.assertIn('领导审批',pdf.pages[0].extract_text())
        book=load_workbook(self.root/'报销封面.xlsx');sheet=book.active;self.assertEqual(sheet['F7'].value,'12345678901234567890');self.assertEqual(sheet['I7'].value,15.45);self.assertEqual(sheet['P12'].value,30.90);book.close()
        records[1]['included']=False
        # Worker writes into a fresh private staging directory per invocation.
        (self.root/'费用报销单.pdf').unlink();(self.root/'报销封面.xlsx').unlink()
        result=self.call('reimbursement',[entry,entry],records=records,options={'format':'pdf'});self.assertTrue(result['ok'],result);self.assertEqual(result['total'],'15.45');self.assertEqual(result['attachmentPages'],1)
    def test_default_reimbursement_is_excel_template_with_all_records(self):
        from openpyxl import load_workbook
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry]*11)['records']
        records[-1]['fields'].update(total='-15.45',buyer='另一个合成主体')
        result=self.call('reimbursement',[entry]*11,records=records,options={'company':'选定合成主体','account':'0012345678901234567890'})
        self.assertTrue(result['ok'],result);self.assertEqual(result['total'],'139.05');self.assertEqual(result['recordCount'],11)
        self.assertEqual(result['outputs'],['费用报销单.xlsx']);self.assertFalse((self.root/'费用报销单.pdf').exists())
        book=load_workbook(self.root/'费用报销单.xlsx');sheet=book.active
        self.assertEqual(sheet.title,'报销单');self.assertEqual(sheet['B1'].value,'选定合成主体')
        self.assertEqual(sheet['I4'].value,'0012345678901234567890');self.assertEqual(sheet['I4'].data_type,'s')
        self.assertEqual(sheet['F7'].value,'12345678901234567890');self.assertEqual(sheet['P7'].value,'12345678901234567890')
        self.assertEqual(sheet['I7'].value,15.45);self.assertEqual(sheet['I7'].data_type,'n')
        self.assertEqual(sheet['P3'].value,139.05);self.assertEqual(sheet['P12'].value,154.5)
        self.assertEqual(sheet['I22'].value,-15.45);self.assertEqual(sheet['P27'].value,-15.45)
        self.assertIn('B1:U1',str(sheet.merged_cells));self.assertIn('B14:U14',str(sheet.merged_cells))
        self.assertEqual(sheet.page_setup.orientation,'landscape');self.assertEqual([b.id for b in sheet.row_breaks.brk],[15])
        self.assertTrue(sheet['I7'].comment);self.assertFalse(any(c.data_type=='f' for row in sheet for c in row));book.close()

    def test_reimbursement_missing_total_refused(self):
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry])['records'];records[0]['fields']['total']=''
        result=self.call('reimbursement',[entry],records=records,options={});self.assertFalse(result['ok']);self.assertFalse((self.root/'费用报销单.pdf').exists())
    def test_excel_wrapping_repaginates_without_dropping_records(self):
        from openpyxl import load_workbook
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry]*10)['records']
        for index,r in enumerate(records):
            r['fields']['number']='123456789012345678%02d'%index;r['items']=[dict(name='用于验证完整换行的较长报销项目名称')]
        result=self.call('reimbursement',[entry]*10,records=records,options={});self.assertTrue(result['ok'],result)
        book=load_workbook(self.root/'费用报销单.xlsx');sheet=book.active
        self.assertEqual(len(sheet.row_breaks.brk),1);self.assertGreater(sheet.row_dimensions[7].height,33)
        numbers=[c.value for row in sheet for c in row if isinstance(c.value,str) and c.value.startswith('123456789012345678')]
        self.assertEqual(sorted(numbers),sorted(r['fields']['number'] for r in records));book.close()
        (self.root/'费用报销单.xlsx').unlink()
        records[0]['items']=[dict(name='过长概要'*100)]
        result=self.call('reimbursement',[entry]*10,records=records,options={});self.assertFalse(result['ok']);self.assertFalse((self.root/'费用报销单.xlsx').exists())
        result=self.call('reimbursement',[entry]*10,records=records,options={'summaries':False});self.assertTrue(result['ok'],result);self.assertEqual(result['recordCount'],10)
    def test_reimbursement_pagination_and_red_record(self):
        from pypdf import PdfReader
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry]*11)['records']
        records[-1]['fields'].update(amount='-15.00',tax='-0.45',total='-15.45')
        result=self.call('reimbursement',[entry]*11,records=records,options={'format':'pdf','reason':'合成中文事由，验证分页和负数金额','summaries':False})
        self.assertTrue(result['ok'],result);self.assertEqual(result['total'],'139.05');pdf=PdfReader(self.root/'费用报销单.pdf');self.assertEqual(len(pdf.pages),5)
        self.assertIn('154.50',pdf.pages[0].extract_text());self.assertIn('-15.45',pdf.pages[1].extract_text())
    def test_xlsx_independent_reader_cell_contract(self):
        from openpyxl import load_workbook
        path=self.pdf();entry=self.entry(path);records=self.call('recognize',[entry])['records'];records[0]['fields']['buyer']='人工核对购买方'
        result=self.call('excel',[entry],records=records,options={'custom':[{'name':'部门','value':'+1+2'}]});self.assertTrue(result['ok'],result)
        book=load_workbook(self.root/'发票明细.xlsx');sheet=book.active;headers={c.value:c.column for c in sheet[1]}
        expected={'序号':1,'发票号码':'12345678901234567890','开票日期':'2026-11-04','购买方名称':'人工核对购买方','销售方名称':'合成销售方','合计金额':15,'合计税额':.45,'价税合计':15.45,'项目名称_1':'合成服务','单价_1':10,'数量_1':2,'金额_1':20,'税率_1':'3%','税额_1':.6,'项目名称_2':'折扣','数量_2':'','单价_2':'','金额_2':-5,'税额_2':-.15,'部门':'+1+2','人工核对':'未人工核对'}
        for label,value in expected.items():self.assertEqual(sheet.cell(2,headers[label]).value,value,label)
        self.assertEqual(sheet.cell(2,headers['发票号码']).data_type,'s');self.assertEqual(sheet.cell(2,headers['价税合计']).data_type,'n');self.assertEqual(sheet.cell(2,headers['部门']).data_type,'s');book.close()
    def test_pdf_images_sizes_crop_and_duplicate_names(self):
        from PIL import Image
        path=self.pdf();entry=self.entry(path)
        result=self.call('images',[entry,entry],options={'large':True,'format':'PNG','crop':True});self.assertTrue(result['ok'],result);self.assertEqual(len(result['outputs']),2);self.assertEqual(len(set(result['outputs'])),2)
        with Image.open(self.root/result['outputs'][0]) as image:self.assertEqual(image.width,2382);self.assertLess(image.height,3000);self.assertEqual(image.format,'PNG')
        for name in result['outputs']:(self.root/name).unlink()
        result=self.call('images',[entry],options={'large':False,'format':'JPEG','crop':False});self.assertTrue(result['ok'],result)
        with Image.open(self.root/result['outputs'][0]) as image:self.assertEqual(image.width,1191);self.assertEqual(image.height,1686);self.assertEqual(image.format,'JPEG')
        self.assertEqual(self.entry(path),entry)

if __name__=='__main__':unittest.main(testRunner=unittest.TextTestRunner(stream=sys.stdout,verbosity=2))
