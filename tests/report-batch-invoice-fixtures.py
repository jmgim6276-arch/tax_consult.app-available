"""Anonymous real-reader fixtures for batch subject validation."""
from pathlib import Path
import sys
from openpyxl import Workbook

root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True)
headers=['数电发票号码','销方识别号','销方名称','购方识别号','购方名称','开票日期','金额','税额','价税合计']
def save(name,rows):
    book=Workbook();book.active.title='信息汇总表';book.active.append(headers)
    for row in rows:book.active.append(row)
    book.save(root/name)
a=['synthetic-1','supplier','Supplier','company-a','Company A','2026-09-01',10,1,11]
b=['synthetic-2','supplier','Supplier','','Company B','2026-09-01',20,2,22]
c=['synthetic-3','company-a','Company A','client','Client','2026-09-01',30,3,33]
save('mixed.xlsx',[a,b])
b[4]='Company A';save('same-subject.xlsx',[a,b])
save('sales.xlsx',[c])
