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
        request=dict(schemaVersion=1,requestId='synthetic',operation=operation,inputs=inputs,parser=str(PROGRAM/'pdf-parser.exe'),outputDirectory=str(self.root),**kwargs)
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

if __name__=='__main__':unittest.main(testRunner=unittest.TextTestRunner(stream=sys.stdout,verbosity=2))
