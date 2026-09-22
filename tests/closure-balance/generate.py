"""Synthetic importer fixtures only; openpyxl is not an application dependency."""
from pathlib import Path
from openpyxl import Workbook

out = Path(__file__).parent
for annual, unit in [(True, 1), (False, 10000)]:
    wb = Workbook()
    ws = wb.active
    ws.title = "资产负债表"
    ws.append([f"合成企业 / {'2025年报' if annual else '2026年二季度'} / 单位：{'元' if unit == 1 else '万元'}"])
    ws.append(["资产", "期初余额", "年末数" if annual else "期末余额", "负债与权益", "期初余额", "期末余额"])
    ws.append(["存货", 900 / unit, 0])
    ws.append(["货币资金", 99999 / unit, 12345.67 / unit, "未分配利润", 500 / unit, -20000 / unit])
    ws.append(["应收账款", 700 / unit, "-"])
    ws.append(["资产总计", 0, 100000 / unit, "负债合计", 0, 30000 / unit])
    wb.create_sheet("利润表").append(["利润表：不是注销期末余额，不应自动回填"])
    wb.save(out / ("annual-yuan.xlsx" if annual else "quarter-wan.xlsx"))

# Optional fixture generation only; neither Python nor this package ships with the app.
if "--encrypted" in __import__("sys").argv:
    from msoffcrypto.format.ooxml import OOXMLFile
    with (out / "annual-yuan.xlsx").open("rb") as source:
        with (out / "encrypted.xlsx").open("wb") as target:
            OOXMLFile(source).encrypt("synthetic-test-only", target)
