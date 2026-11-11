"""Synthetic text geometry: split header glyphs must retain every item column."""
import sys, unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'app'))
from invoicebatch_model import parse_document

class FragmentTest(unittest.TestCase):
    def test_split_negative_quantity_keeps_its_sign(self):
        cells=[]
        for x,y,text,w in [(40,200,'项目名称',40),(295,200,'数量',10),(320,200,'单价',10),(400,200,'金额',20),(550,200,'税额',20),(40,180,'Syntheticitem',139),(180,180,'-',4),(185,180,'1',6),(320,180,'12.00',25),(400,180,'-12.00',30),(550,180,'0.00',25),(40,160,'合计',30)]:cells.append(dict(left=x,right=x+w,bottom=y,text=text))
        item=parse_document(dict(pages=[dict(number=1,width=595,segments=cells)]))['items'][0]
        self.assertEqual(item['name'],'Syntheticitem');self.assertEqual(item['quantity'],'-1')

    def test_adjacent_numbers_never_merge_across_columns(self):
        cells=[]
        for x,y,text,w in [(40,200,'项目名称',40),(295,200,'数量',10),(320,200,'单价',10),(400,200,'金额',20),(550,200,'税额',20),(40,180,'合成商品',40),(306,180,'1',6),(313,180,'12.00',25),(400,180,'12.00',25),(550,180,'0.00',25),(40,160,'合计',30)]:cells.append(dict(left=x,right=x+w,bottom=y,text=text))
        item=parse_document(dict(pages=[dict(number=1,width=595,segments=cells)]))['items'][0]
        self.assertEqual(item['quantity'],'1');self.assertEqual(item['price'],'12.00')

    def test_remark_body_label_glyph_is_not_a_margin_label(self):
        cells=[]
        for x,y,text,w in [(40,108,'价税合计（大写）',120),(400,108,'（小写）¥10.00',100),(17,76,'备',8),(17,59,'注',8),(55,18,'开票人：合成丙',100)]:cells.append(dict(left=x,right=x+w,bottom=y,text=text))
        for i,text in enumerate('请注意保存'):cells.append(dict(left=45+i*9,right=53+i*9,bottom=80,text=text))
        f=parse_document(dict(pages=[dict(number=1,width=595,segments=cells)]))['fields']
        self.assertEqual(f['remarks'].replace(' ',''),'请注意保存')

    def test_vertical_remarks_and_signatory_alias(self):
        cells=[]
        for x,y,text in [(40,108,'价税合计（大写）'),(400,108,'（小写）¥10.00'),(33,90,'收款人:合成甲;'),(114,90,'复核人:合成乙;'),(17,76,'备'),(17,59,'注'),(55,18,'开票人：合成丙')]:
            cells.append(dict(left=x,right=x+len(text)*8,bottom=y,text=text))
        f=parse_document(dict(pages=[dict(number=1,width=595,segments=cells)]))['fields']
        self.assertEqual(f['payee'],'合成甲')
        self.assertEqual(f['reviewer'],'合成乙')
        self.assertEqual(f['remarks'],'收款人:合成甲; 复核人:合成乙;')

    def test_fragmented_header_and_wrapped_item(self):
        cells=[]
        def cell(x,y,text,width=9):
            cells.append(dict(left=x,right=x+width,bottom=y,text=text))
        for x,text,w in [(48,'项目名称',35),(127,'规格型号',35),(190,'单',8),(207,'位',8),(264,'数',8),(282,'量',8),(335,'单',8),(353,'价',8),(408,'金',8),(426,'额',8),(446,'税率/征收率',49),(553,'税',8),(571,'额',8)]:cell(x,236,text,w)
        for x,text,w in [(16,'合成商品',89),(105.6,'_',4.5),(127,'500g',18),(199,'袋',8),(287,'1',3),(344,'8.85',17),(418,'8.85',17),(465,'13%',13),(563,'1.15',17)]:cell(x,227,text,w)
        cell(16,214,'续行',24);cell(53,125,'合计',58)
        result=parse_document(dict(pages=[dict(number=1,width=595,segments=cells)]))
        self.assertEqual(len(result['items']),1)
        item=result['items'][0]
        for key,value in dict(name='合成商品_续行',spec='500g',unit='袋',quantity='1',price='8.85',amount='8.85',rate='13%',tax='1.15').items():self.assertEqual(item[key],value,key)

if __name__=='__main__':unittest.main()
