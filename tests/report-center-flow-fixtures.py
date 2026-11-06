"""Anonymous UI fixtures; dev-only openpyxl, no product dependency."""
from pathlib import Path
import shutil
import sys
from openpyxl import Workbook, load_workbook

source, output = map(Path, sys.argv[1:3])
output.mkdir(parents=True, exist_ok=True)
for name in ('财报.xlsx', '财报.pdf', '进项.xlsx', '销项.xlsx'):
    shutil.copyfile(source / name, output / name)
book = load_workbook(output / '财报.xlsx')
for title in ('现金流量表', '科目余额表'):
    sheet = book.create_sheet(title)
    sheet.append([title])
    sheet.append(['编制单位：匿名综合测试企业'])
    sheet.append(['项目', '本期金额', '上期金额'])
    sheet.append(['匿名测试项目', 100, 90])
book.save(output / '四表.xlsx')
book = load_workbook(output / '财报.xlsx')
book.copy_worksheet(book.worksheets[0]).title = '资产负债表副本'
book.save(output / '重复财报.xlsx')
headers = ['发票号码', '开票日期', '金额', '购方识别号', '购方名称', '销方识别号', '销方名称', '税额']
for index in (0, 1):
    book = Workbook()
    book.active.title = '信息汇总表'
    book.active.append(headers)
    book.active.append(['0001', '2026-09-01', 10, 'own-' + str(index), 'Company A', 'supplier', 'Supplier', 1])
    book.save(output / ('part' + str(index) + '.xlsx'))
book = Workbook()
book.active.title = '进项明细'
book.active.append(headers)
book.active.append(['first', '2025-12-05', 10, 'SYNTHETIC-OWN', '匿名综合测试企业', 'SYNTHETIC-OTHER', '匿名供应商', 1])
sheet = book.create_sheet('进项信息汇总')
sheet.append(headers)
sheet.append(['summary', '2025-12-05', 20, 'SYNTHETIC-OWN', '匿名综合测试企业', 'SYNTHETIC-OTHER', '匿名供应商', 2])
sheet = book.create_sheet('备注')
sheet.append(['原始备注仍在附件'])
book.save(output / '进项多Sheet.xlsx')
