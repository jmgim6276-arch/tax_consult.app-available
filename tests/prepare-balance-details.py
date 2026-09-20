"""Derive synthetic #23 rows without changing legacy input or fixtures."""
from pathlib import Path
import sys
import openpyxl

source,out=map(Path,sys.argv[1:])
out.mkdir(parents=True,exist_ok=True)
for case in ['balance-zero','balance-missing','balance-long']:
    book=openpyxl.load_workbook(source)
    sheet=book['资产负债表']
    if case=='balance-zero': sheet['C5']=0; sheet['D5']=0
    elif case=='balance-missing':
        for col in range(1,5): sheet.cell(5,col).value=None
    else:
        sheet.insert_rows(9,100)
        for i in range(100):
            sheet.cell(i+9,1,f'合成待核对长项目 {i:03d}：用于验证完整名称和原表来源 <合成>')
            sheet.cell(i+9,2,i+100)
            sheet.cell(i+9,3,-i)
            sheet.cell(i+9,4,0)
    book.save(out/(case+'.xlsx'))
# The runtime harness also checks that a subsequent bad request cannot replace
# these summaries. Keep the synthetic invalid workbook alongside the fixtures.
(out/'damaged.xlsx').write_bytes(b'invalid synthetic workbook')
