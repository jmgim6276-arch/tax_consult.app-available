"""Real worker geometry with an independent PDF text/box reader."""
import hashlib,json,os,subprocess,tempfile,unittest,sys
from pathlib import Path
from reportlab.pdfgen import canvas
from pypdf import PdfReader,PdfWriter
import pdfplumber
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from invoicebatch_reimbursement import export_reimbursement

class FourUpTest(unittest.TestCase):
    def test_portrait_rotation_crop_and_mixed_pages(self):
        worker=os.environ['INVOICE_TEST_WORKER']
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);sources=[]
            for i,(size,rotation) in enumerate([((600,300),0),((300,600),0),((600,300),90),((700,400),0)]):
                raw=root/('raw%d.pdf'%i);c=canvas.Canvas(str(raw),pagesize=size);c.drawString(60,100,'INVOICE%d'%i);c.rect(40,40,size[0]-80,size[1]-80);c.save()
                p=PdfReader(raw).pages[0]
                if rotation:p.rotate(rotation)
                if i==3:p.cropbox.lower_left=(20,20);p.cropbox.upper_right=(680,380)
                writer=PdfWriter();writer.add_page(p);path=root/('source%d.pdf'%i);writer.write(path);sources.append(path)
            hashes=[hashlib.sha256(p.read_bytes()).hexdigest() for p in sources]
            for nup,landscape in [(4,False),(4,True),(2,False),(1,False)]:
                out=root/('%d-%s.pdf'%(nup,landscape))
                request=dict(schemaVersion=1,requestId='geometry',operation='merge',inputs=[str(p) for p in sources],expectedHashes=hashes,output=str(out),pagesPerSheet=nup,landscape=landscape,smartCrop=False)
                proc=subprocess.run([worker],input=json.dumps(request).encode(),capture_output=True,timeout=30);answer=json.loads(proc.stdout);self.assertTrue(answer['ok'],answer)
                with pdfplumber.open(out) as pdf:
                    self.assertEqual(len(pdf.pages),(4+nup-1)//nup)
                    chars=[ch for page in pdf.pages for ch in page.chars]
                    self.assertEqual(len(chars),32)
                    if nup==4 and not landscape:
                        self.assertAlmostEqual(pdf.pages[0].width,595,delta=1);self.assertAlmostEqual(pdf.pages[0].height,842,delta=1)
                        # Source 0/3 are landscape: their text must be vertical.
                        self.assertTrue(all(not ch['upright'] for ch in chars[:8]))
                        self.assertTrue(all(ch['matrix'][1]>0 for ch in chars[:8]+chars[24:]))
                        self.assertTrue(all(ch['upright'] for ch in chars[8:16]))
                        self.assertTrue(all(not ch['upright'] for ch in chars[16:]))
                        for ch in chars:self.assertTrue(0<=ch['x0']<ch['x1']<=595 and 0<=ch['top']<ch['bottom']<=842)
                    else:
                        self.assertTrue(all(ch['upright'] for ch in chars[:16]))
                        self.assertTrue(all(not ch['upright'] for ch in chars[16:24]))
                        self.assertTrue(all(ch['upright'] for ch in chars[24:]))
            records=[dict(path=str(p),sha256=h,fields=dict(number=str(10000000+i),total='1.00',amount='1.00',tax='0.00'),items=[],notes=[]) for i,(p,h) in enumerate(zip(sources,hashes))]
            export_reimbursement(records,root,dict(format='pdf',landscape=False,smartCrop=True),dict(pdfWorker=worker,requestId='attachments'))
            with pdfplumber.open(root/'费用报销单.pdf') as pdf:
                self.assertEqual(len(pdf.pages),2);chars=pdf.pages[1].chars
                self.assertEqual(len(chars),32);self.assertTrue(all(not ch['upright'] for ch in chars[:8]))
                self.assertTrue(all(ch['matrix'][1]>0 for ch in chars[:8]+chars[24:]))
                self.assertTrue(all(ch['upright'] for ch in chars[8:16]))
            self.assertEqual(hashes,[hashlib.sha256(p.read_bytes()).hexdigest() for p in sources])

if __name__=='__main__':unittest.main()
