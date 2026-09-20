"""#24 cumulative-column and complete-24-field synthetic fixtures."""
from pathlib import Path
import json
import sys
import openpyxl

source,out=map(Path,sys.argv[1:])
out.mkdir(parents=True,exist_ok=True)
book=openpyxl.load_workbook(source/'B.xlsx')
sheet=book['利润表']
sheet['D3']='本年累计金额'
for row in sheet.iter_rows(min_row=4): row[3].value=row[2].value+row[3].value
book.save(out/'income-cumulative.xlsx')
book=openpyxl.load_workbook(source/'A.xlsx')
sheet=book['利润表']
manifest=json.loads((source/'fixtures.json').read_text(encoding='utf-8'))[0]
missing=manifest['omitted_income_fields']
sheet.insert_rows(11,len(missing))
for i,label in enumerate(missing,11):
    sheet.cell(i,1,label); sheet.cell(i,2,i); sheet.cell(i,3,0); sheet.cell(i,4,0)
book.save(out/'income-complete.xlsx')
(out/'damaged.xlsx').write_bytes(b'invalid synthetic workbook')
