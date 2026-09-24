"""Generate an anonymous two-statement workbook for the U4 native smoke test."""

from pathlib import Path
import sys

from openpyxl import Workbook


def main():
    output = Path(sys.argv[1])
    output.parent.mkdir(parents=True, exist_ok=True)
    book = Workbook()
    balance = book.active
    balance.title = "资产负债表"
    balance.append(["资产负债表"])
    balance.append(["编制单位：匿名测试企业"])
    balance.append(["2025年12月31日", "单位：元"])
    balance.append(["资产", "期初余额", "期末余额", "负债和所有者权益", "期初余额", "期末余额"])
    rows = [
        ["流动资产", None, None, "流动负债", None, None],
        ["货币资金", 30000, 35000, "短期借款", 10000, 9000],
        ["应收账款", 15000, 18000, "应付账款", 5000, 6000],
        ["存货", 10000, 11000, "流动负债合计", 15000, 15000],
        ["流动资产合计", 55000, 64000, "非流动负债", None, None],
        ["非流动资产", None, None, "长期借款", 10000, 10000],
        ["固定资产", 45000, 46000, "非流动负债合计", 10000, 10000],
        ["非流动资产合计", 45000, 46000, "负债合计", 25000, 25000],
        ["资产总计", 100000, 110000, "所有者权益", None, None],
        [None, None, None, "实收资本", 50000, 50000],
        [None, None, None, "未分配利润", 25000, 35000],
        [None, None, None, "所有者权益合计", 75000, 85000],
        [None, None, None, "负债和所有者权益总计", 100000, 110000],
    ]
    for row in rows:
        balance.append(row)

    income = book.create_sheet("利润表")
    income.append(["利润表"])
    income.append(["编制单位：匿名测试企业"])
    income.append(["2025年12月31日", "单位：元"])
    income.append(["项目", "本期金额", "上期金额"])
    for row in [
        ["主营业务收入", 90000, 80000],
        ["主营业务成本", 50000, 45000],
        ["税金及附加", 1800, 1600],
        ["销售费用", 8000, 7000],
        ["管理费用", 9000, 8500],
        ["研发费用", 2000, 1500],
        ["财务费用", 800, 700],
        ["营业利润", 18400, 16600],
        ["利润总额", 18400, 16600],
        ["所得税费用", 4600, 4150],
        ["净利润", 13800, 12450],
    ]:
        income.append(row)
    book.save(output)
    income["A3"] = "2024年12月31日"
    book.save(output.with_name(output.stem + "-mismatched-period.xlsx"))


if __name__ == "__main__":
    main()
