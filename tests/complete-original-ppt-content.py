"""Whole original financial PPT acceptance inventory, not a rule-correctness oracle."""
from pathlib import Path
import argparse
import runpy
import xml.etree.ElementTree as ET
from zipfile import ZipFile

parser=argparse.ArgumentParser()
parser.add_argument('root',type=Path)
parser.add_argument('--dense',action='store_true')
args=parser.parse_args()
read=runpy.run_path(str(Path(__file__).with_name('legacy-ppt-package.py')))['read_deck']
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main'}
# Original regular/dense fixture selects these template pages, including all sections.
expected=[1,2,7,8,9,13,16,19,20,31,32,33,35,36,38,39,40]
chart_pages={2,7,8,9,13,16,19,20,31,33}
for theme in range(6,11):
 path=args.root/f'theme-{theme}'/'financial.pptx'
 _,slides,_,_=read(path)
 actual=[int(Path(name).stem[5:]) for _,name,_ in slides]
 assert actual==expected,(path,actual)
 text=''.join(t for _,_,texts in slides for t in texts)
 for value in ['匿名测试企业','2026年二季度','1,200,000.00','720,000.00','163,000.00','资产','负债','权益','收入','成本','利润','财务指标']:
  assert value in text,(path,value)
 with ZipFile(path) as z:
  for _,part,_ in slides:
   page=int(Path(part).stem[5:]);xml=ET.fromstring(z.read(part))
   if page in chart_pages:assert xml.findall('.//p:pic',ns),(path,page,'missing chart')
  if args.dense:
   xml=ET.fromstring(z.read('ppt/slides/slide7.xml'))
   rows=xml.findall('.//a:tbl/a:tr',ns)
   assert len(rows)==10,(path,'nine assets plus header',len(rows))
   for name in ['其他应收款','长期待摊费用','长期股权投资','债权投资']:
    assert name in ''.join(xml.itertext()),(path,name)
 print(f'PASS theme-{theme}: all 17 visible pages, 10 chart pages, editable amounts'+(', nine asset rows' if args.dense else ''))
