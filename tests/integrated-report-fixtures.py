"""Synthetic single-company fixtures, derived from the existing U4 workbook."""
import importlib.util
import subprocess
import sys
from pathlib import Path
from openpyxl import Workbook, load_workbook

root = Path(__file__).resolve().parents[1]
output = Path(sys.argv[1]).resolve()
output.mkdir(parents=True, exist_ok=True)
finance = output / "财报.xlsx"
subprocess.run([sys.executable, str(root / "tests/u4-financial-fixture.py"), str(finance)], check=True)
book = load_workbook(finance)
for sheet in book:
    sheet["A2"] = "编制单位：匿名综合测试企业"
book.save(finance)
balance_only = load_workbook(finance)
for sheet in balance_only.worksheets[1:]:
    balance_only.remove(sheet)
balance_only.save(output / "资产负债表-单表.xlsx")
balance_only.worksheets[0]["A2"] = ""
balance_only.save(output / "资产负债表-未知企业.xlsx")
mixed = load_workbook(finance)
ignored = mixed.copy_worksheet(mixed.worksheets[0])
ignored.title = "附表"
ignored["A1"] = "资产项目附表"
ignored["A2"] = "编制单位：另一匿名企业"
mixed.save(output / "财报-注销源选择.xlsx")
for sheet in book:
    sheet["B3"] = "单位：万元"
    for row in sheet.iter_rows(min_row=5):
        for cell in row:
            if type(cell.value) in (int, float):
                cell.value /= 10000
book.save(output / "财报-万元.xlsx")
book = load_workbook(finance)
for row in book.worksheets[0]:
    for cell in row:
        if cell.value == "负债合计":
            book.worksheets[0].cell(cell.row, 6, 0)
book.save(output / "财报-零负债.xlsx")

headers = ["发票号码", "开票日期", "购方识别号", "购方名称", "销方识别号", "销方名称", "商品名称",
           "规格型号", "单位", "单价", "数量", "金额", "税率", "税额", "价税合计"]
def invoice(name, purchase, company="匿名综合测试企业", date="2025-12-05"):
    workbook = Workbook()
    sheet = workbook.active
    sheet.title = "发票信息汇总"
    sheet.append(headers)
    for index, (product, quantity, amount) in enumerate([("中文<&>商品", 2, 1200), ("中文<&>商品", -1, -600),
                                                      ("仅进商品" if purchase else "仅销商品", 0, 0)]):
        own_id = "SYNTHETIC-OWN"
        sheet.append([str(index + 1), date, own_id if purchase else "SYNTHETIC-OTHER",
                      company if purchase else "匿名客户", "SYNTHETIC-OTHER" if purchase else own_id,
                      "匿名供应商" if purchase else company, product, "001", "件", "600", quantity,
                      amount, "13%", amount * .13, amount * 1.13])
    workbook.save(output / name)
invoice("进项.xlsx", True)
invoice("销项.xlsx", False)
invoice("进项-跨期.xlsx", True, date="2026-01-05")
invoice("进项-其他企业.xlsx", True, company="另一匿名企业")
timestamp_cases = {
    "month-end": ["2025-12-31 23:59:59", "2025-12-01 00:00:00", "2025-12-15T12:30:45"],
    "cross-year": ["2026-01-01 00:00:00", "2025-12-31 23:59:59", "2025-12-15 12:00:00"],
    "leap-day": ["2024-02-29 23:59:59"] * 3,
    "bad-day": ["2025-02-29 12:00:00"] * 3,
    "bad-hour": ["2025-12-05 24:00:00"] * 3,
    "bad-minute": ["2025-12-05 12:60:00"] * 3,
    "bad-second": ["2025-12-05 12:00:60"] * 3,
    "trailing-junk": ["2025-12-05 12:00:00 garbage"] * 3,
    "timezone": ["2025-12-05T23:30:00-05:00"] * 3,
    "partial": ["2025-12-01 00:00:00", "2025-12-31 23:59:59", "unknown"],
}
for case, dates in timestamp_cases.items():
    name = "invoice-timestamp-" + case + ".xlsx"
    invoice(name, True)
    timestamp_book = load_workbook(output / name)
    for row, date in enumerate(dates, 2):
        timestamp_book.active.cell(row, 2, date)
    timestamp_book.save(output / name)
(output / "损坏.xlsx").write_bytes(b"invalid synthetic workbook")

def text_pdf(path, workbook):
    # A standard Unicode CID text PDF. Keeping text in ordinary Tj runs avoids
    # the known character-per-run export of the Qt test painter on wide tables.
    objects = []
    def add(value=b""):
        objects.append(value)
        return len(objects)
    def stream(value):
        return b"<< /Length " + str(len(value)).encode() + b" >>\nstream\n" + value + b"\nendstream"
    catalog, pages = add(), add()
    font = add(b"<< /Type /Font /Subtype /Type0 /BaseFont /STSong-Light /Encoding /UniGB-UCS2-H /DescendantFonts [4 0 R] /ToUnicode 6 0 R >>")
    add(b"<< /Type /Font /Subtype /CIDFontType0 /BaseFont /STSong-Light /CIDSystemInfo << /Registry (Adobe) /Ordering (GB1) /Supplement 4 >> /FontDescriptor 5 0 R /DW 1000 >>")
    add(b"<< /Type /FontDescriptor /FontName /STSong-Light /Flags 6 /FontBBox [-25 -254 1000 880] /ItalicAngle 0 /Ascent 752 /Descent -271 /CapHeight 737 /StemV 58 >>")
    add(stream(b"/CIDInit /ProcSet findresource begin 12 dict begin begincmap /CIDSystemInfo << /Registry (Adobe) /Ordering (UCS) /Supplement 0 >> def /CMapName /IdentityUnicode def /CMapType 2 def 1 begincodespacerange <0000> <FFFF> endcodespacerange 1 beginbfrange <0000> <FFFF> <0000> endbfrange endcmap CMapName currentdict /CMap defineresource pop end end"))
    children = []
    for sheet in workbook:
        commands = []
        positions = [30, 190, 280, 365, 560, 650]
        for row_index, row in enumerate(sheet.iter_rows()):
            for col, cell in enumerate(row):
                if cell.value is not None:
                    text = str(cell.value).encode("utf-16-be").hex().upper()
                    commands.append(f"BT /F0 10 Tf 1 0 0 1 {positions[col]} {560-row_index*21} Tm <{text}> Tj ET")
        content = add(stream("\n".join(commands).encode("ascii")))
        page = add(f"<< /Type /Page /Parent {pages} 0 R /MediaBox [0 0 842 595] /Resources << /Font << /F0 {font} 0 R >> >> /Contents {content} 0 R >>".encode())
        children.append(page)
    objects[catalog-1] = f"<< /Type /Catalog /Pages {pages} 0 R >>".encode()
    objects[pages-1] = (f"<< /Type /Pages /Count {len(children)} /Kids [" + " ".join(f"{page} 0 R" for page in children) + "] >>").encode()
    result = bytearray(b"%PDF-1.4\n% synthetic text fixture\n")
    offsets = [0]
    for index, value in enumerate(objects, 1):
        offsets.append(len(result))
        result.extend(f"{index} 0 obj\n".encode() + value + b"\nendobj\n")
    xref = len(result)
    result.extend(f"xref\n0 {len(objects)+1}\n0000000000 65535 f \n".encode())
    for offset in offsets[1:]:
        result.extend(f"{offset:010d} 00000 n \n".encode())
    result.extend(f"trailer\n<< /Size {len(objects)+1} /Root {catalog} 0 R >>\nstartxref\n{xref}\n%%EOF\n".encode())
    path.write_bytes(result)

text_pdf(output / "财报.pdf", load_workbook(finance))
print("Synthetic financial Excel/yuan/wan-yuan/text-PDF, invoice, mismatch and corrupt fixtures created")
