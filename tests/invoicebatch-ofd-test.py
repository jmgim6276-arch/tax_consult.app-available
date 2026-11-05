"""Hand-authored OFD fixture -> independent OFDRW/PDFBox -> pypdf/PDFium checks."""
import hashlib,importlib.util,io,sys,unittest,zipfile
from pathlib import Path
spec=importlib.util.spec_from_file_location('data_tests',Path(__file__).with_name('invoicebatch-data-test.py'));module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
from invoicebatch_ofd import inspect_ofd

def synthetic_ofd(path,pages=2,extra=None):
    from PIL import Image,ImageDraw
    stamp=Image.new('RGB',(200,100),'white');draw=ImageDraw.Draw(stamp);draw.ellipse((5,5,195,95),outline='red',width=8);draw.text((60,40),'TEST',fill='red');png=io.BytesIO();stamp.save(png,format='PNG')
    ns='http://www.ofdspec.org/2016'
    entries={'OFD.xml':f'<ofd:OFD xmlns:ofd="{ns}" Version="1.0" DocType="OFD"><ofd:DocBody><ofd:DocInfo><ofd:DocID>0123456789abcdef0123456789abcdef</ofd:DocID><ofd:Title>Synthetic test</ofd:Title><ofd:Creator>Independent fixture</ofd:Creator></ofd:DocInfo><ofd:DocRoot>Doc_0/Document.xml</ofd:DocRoot></ofd:DocBody></ofd:OFD>',
      'Doc_0/Document.xml':f'<ofd:Document xmlns:ofd="{ns}"><ofd:CommonData><ofd:MaxUnitID>1000</ofd:MaxUnitID><ofd:PageArea><ofd:PhysicalBox>0 0 210 100</ofd:PhysicalBox></ofd:PageArea><ofd:PublicRes>PublicRes.xml</ofd:PublicRes></ofd:CommonData><ofd:Pages>'+''.join(f'<ofd:Page ID="{10+i}" BaseLoc="Pages/Page_{i}/Content.xml"/>' for i in range(pages))+'</ofd:Pages></ofd:Document>',
      'Doc_0/PublicRes.xml':f'<ofd:Res xmlns:ofd="{ns}" BaseLoc="Res"><ofd:Fonts><ofd:Font ID="1" FontName="SimSun" FamilyName="宋体"/></ofd:Fonts><ofd:MultiMedias><ofd:MultiMedia ID="2" Type="Image" Format="PNG"><ofd:MediaFile>stamp.png</ofd:MediaFile></ofd:MultiMedia></ofd:MultiMedias></ofd:Res>',
      'Doc_0/Res/stamp.png':png.getvalue()}
    for i in range(pages):
        entries[f'Doc_0/Pages/Page_{i}/Content.xml']=f'<ofd:Page xmlns:ofd="{ns}"><ofd:Area><ofd:PhysicalBox>0 0 210 100</ofd:PhysicalBox></ofd:Area><ofd:Content><ofd:Layer ID="{100+i}" Type="Body"><ofd:TextObject ID="{200+i}" Boundary="15 10 180 12" Font="1" Size="4"><ofd:TextCode X="0" Y="5" DeltaX="2.4">SYNTHETIC-INVOICE-000{i+1}</ofd:TextCode></ofd:TextObject><ofd:TextObject ID="{300+i}" Boundary="15 30 180 12" Font="1" Size="4"><ofd:TextCode X="0" Y="5" DeltaX="4">合成票据 12,000.00</ofd:TextCode></ofd:TextObject><ofd:ImageObject ID="{400+i}" ResourceID="2" Boundary="150 60 35 17.5" CTM="35 0 0 17.5 0 0"/></ofd:Layer></ofd:Content></ofd:Page>'
    if extra:entries.update(extra)
    with zipfile.ZipFile(path,'w',zipfile.ZIP_DEFLATED) as z:
        for name,value in entries.items():z.writestr(name,value.encode('utf8') if isinstance(value,str) else value)
    return path

class OfdTest(module.DataTest):
    def test_archive_boundaries(self):
        for extra in [{'../outside.xml':'<x/>'},{'evil.xml':'<!DOCTYPE x [<!ENTITY e SYSTEM "file:///C:/Windows/win.ini">]><x>&e;</x>'},{'evil.xml':'<x BaseLoc="https://example.invalid/secret"/>'},{'evil.xml':'<x BaseLoc="../../outside.xml"/>'},{'evil.xml':'<x><FontFile>missing.ttf</FontFile></x>'},{'Encryptions.xml':'<x/>'},{'evil.xml':'<x><script>alert(1)</script></x>'},{'evil.svg':'<svg><style>@import url(https://example.invalid)</style></svg>'}]:
            path=synthetic_ofd(self.root/'invalid.ofd',extra=extra)
            with self.assertRaises(ValueError):inspect_ofd(path)
        path=self.root/'broken.ofd';path.write_bytes(b'not zip')
        with self.assertRaises(ValueError):inspect_ofd(path)
        path=synthetic_ofd(self.root/'too-many.ofd',pages=201)
        with self.assertRaises(ValueError):inspect_ofd(path)
    def test_real_conversion_chinese_pages_and_stamp(self):
        from pypdf import PdfReader
        import pdfplumber
        from PIL import Image
        path=synthetic_ofd(self.root/'synthetic.ofd');entry=self.entry(path);self.assertEqual(inspect_ofd(path),2)
        result=self.call('ofd',[entry]);self.assertTrue(result['ok'],result);pdf_path=self.root/result['outputs'][0];reader=PdfReader(pdf_path);self.assertEqual(len(reader.pages),2)
        for i,page in enumerate(reader.pages):
            text=''.join(page.extract_text().split());self.assertIn('SYNTHETIC-INVOICE-000'+str(i+1),text);self.assertIn('12,000.00',text);self.assertIn('合成票据',text);self.assertAlmostEqual(float(page.mediabox.width),210*72/25.4,places=1)
        # Text extraction alone does not detect overprinted glyphs. Compare
        # actual PDF glyph origins with the fixture's explicit OFD advances.
        with pdfplumber.open(pdf_path) as geometry:
            for page in geometry.pages:
                for offset,length,advance in [(0,22,2.4),(22,14,4.0)]:
                    for index,char in enumerate(page.chars[offset:offset+length]):
                        self.assertAlmostEqual(char['x0'],(15+index*advance)*72/25.4,places=2)
        images=self.call('images',[self.entry(pdf_path)],options={'large':False,'format':'PNG','crop':False});self.assertTrue(images['ok'],images)
        with Image.open(self.root/images['outputs'][0]) as image:
            red=sum(1 for r,g,b in image.convert('RGB').getdata() if r>170 and g<100 and b<100);self.assertGreater(red,200)
        self.assertEqual(self.entry(path),entry)
if __name__=='__main__':
    suite=unittest.TestSuite(OfdTest(name) for name in ['test_archive_boundaries','test_real_conversion_chinese_pages_and_stamp']);result=unittest.TextTestRunner(stream=sys.stdout,verbosity=2).run(suite);sys.exit(not result.wasSuccessful())
