"""Two-page real PDFium regression; low injected limits avoid a resource stress test."""
import json,os,subprocess,sys,tempfile,unittest
from pathlib import Path
from reportlab.pdfgen import canvas
from PIL import Image
REPO=Path(__file__).resolve().parents[1]
PROGRAM=Path(os.environ.get('INVOICE_BATCH_RUNTIME',str(REPO/'build')))
HELPER=r'''
import json,sys
from pathlib import Path
sys.path.insert(0,sys.argv[1])
import invoicebatch_images as images
from PIL import Image
images.MAX_BATCH_PIXELS=int(sys.argv[5])
original=Image.Image.resize
sizes=[]
def resize(self,size,*a,**kw):
 sizes.append(size);return original(self,size,*a,**kw)
Image.Image.resize=resize
try:
 result=images.export_images([{'path':sys.argv[2]}],sys.argv[3],{'large':False,'crop':True,'format':'PNG'},{'pdfWorker':sys.argv[4]},lambda *a:None)
 result.update(ok=True,resizes=sizes)
except ValueError as e:result=dict(ok=False,error=str(e),resizes=sizes)
print(json.dumps(result))
'''
class PixelBudgetTest(unittest.TestCase):
 def test_final_resize_is_counted_before_allocation(self):
  with tempfile.TemporaryDirectory() as folder:
   root=Path(folder);pdf=root/'thin.pdf';c=canvas.Canvas(str(pdf),pagesize=(1000,100))
   for _ in range(2):c.setLineWidth(1);c.line(500,10,500,90);c.showPage()
   c.save();helper=root/'helper.py';helper.write_text(HELPER,encoding='utf8')
   def run(name,budget):
    output=root/name;output.mkdir()
    p=subprocess.run([str(PROGRAM/'runtime/python/python.exe'),'-B',str(helper),str(REPO/'app'),str(pdf),str(output),str(PROGRAM/'invoice-processing-pdf-worker.exe'),str(budget)],capture_output=True,timeout=30)
    self.assertEqual(p.returncode,0,p.stderr);return json.loads(p.stdout),output
   initial,output=run('measure',512_000_000);self.assertTrue(initial['ok'],initial)
   with Image.open(output/initial['outputs'][0]) as image:final_pixels=image.width*image.height
   render_pixels=1191*120;total=2*(render_pixels+final_pixels)
   self.assertGreater(final_pixels,render_pixels*10)
   low,output=run('one-below',total-1)
   self.assertFalse(low['ok'],low);self.assertIn('像素',low['error']);self.assertEqual(len(low['resizes']),1,'Second resize must be rejected before allocation')
   self.assertEqual(len(list(output.glob('*.png'))),1,'Partial files remain private staging only')
   exact,_=run('exact',total);self.assertTrue(exact['ok'],exact);self.assertEqual(len(exact['outputs']),2)
   before_render,_=run('before-render',render_pixels-1);self.assertFalse(before_render['ok']);self.assertEqual(before_render['resizes'],[])
if __name__=='__main__':unittest.main(testRunner=unittest.TextTestRunner(stream=sys.stdout,verbosity=2))
