"""Generate anonymous invoice workbooks for the native U4 import check."""

from pathlib import Path
import sys

from openpyxl import Workbook


HEADERS = [
    "发票号码", "销方识别号", "销方名称", "购方识别号", "购方名称",
    "开票日期", "商品名称", "金额", "税额", "价税合计", "发票状态", "税率",
]


def write_book(path: Path, row: list, headers=HEADERS):
    book = Workbook()
    sheet = book.active
    sheet.title = "发票信息汇总"
    sheet.append(headers)
    sheet.append(row)
    book.save(path)


def main():
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    purchase = ["P-001", "TEST-SUPPLIER", "匿名供应商", "TEST-COMPANY", "匿名测试企业",
                "2026-08-01", "测试商品", 10000, 600, 10600, "正常", 0.06]
    sales = ["S-001", "TEST-COMPANY", "匿名测试企业", "TEST-CUSTOMER", "匿名客户",
             "2026-08-03", "测试商品", 20000, 1200, 21200, "正常", 0.06]
    write_book(output / "purchase.xlsx", purchase)
    write_book(output / "sales.xlsx", sales)
    write_book(output / "missing-header.xlsx", sales, HEADERS[:7] + HEADERS[8:])
    mismatched = sales.copy()
    mismatched[1] = "DIFFERENT-COMPANY"
    write_book(output / "mismatch-sales.xlsx", mismatched)
    (output / "corrupt.xlsx").write_bytes(b"not an xlsx workbook")
    raw = Workbook(); sheet = raw.active
    sheet.append(HEADERS + ["数量", "单价"])
    for index, rate in enumerate(["免税", "不征税", "3%"]):
        row = purchase.copy(); row[0] = f"RAW-{index}"; row[-1] = rate
        sheet.append(row + ([None, None] if index == 0 else [0, 0]))
    raw.save(output / "raw-fields.xlsx")


if __name__ == "__main__":
    main()
