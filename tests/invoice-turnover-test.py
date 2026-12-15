"""Independent workbook/type checks; customer paths only accepted via local CLI."""
import argparse
import importlib.util
import json
import subprocess
import tempfile
import zipfile
from pathlib import Path

from openpyxl import load_workbook, Workbook

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("turnover", ROOT / "app/invoice-turnover-worker.py")
worker = importlib.util.module_from_spec(spec)
spec.loader.exec_module(worker)


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--python", required=True)
    cli.add_argument("--parser", required=True)
    cli.add_argument("--purchase")
    cli.add_argument("--sales")
    cli.add_argument("--reference")
    args = cli.parse_args()
    template = ROOT / "app/assets/invoice/spzsbg.xlsx"
    results = {}
    with tempfile.TemporaryDirectory(prefix="invoice-turnover-test-") as folder:
        folder = Path(folder)
        def invoke(files, output, **options):
            request = dict(files=files, parser=args.parser, template=str(template), output=str(output),
                           requestId="anonymous-test", dimensions=[True]*4, purchaseOnly=True, salesOnly=True)
            request.update(options)
            proc = subprocess.run([args.python, "-I", "-B", "-S", str(ROOT / "app/invoice-turnover-worker.py")],
                                  input=json.dumps(request).encode(), capture_output=True, timeout=45)
            result = json.loads(proc.stdout)
            assert result["requestId"] == request["requestId"]
            return result
        def compare_members(path):
            with zipfile.ZipFile(template) as a, zipfile.ZipFile(path) as b:
                changed = [name for name in a.namelist() if a.read(name) != b.read(name)]
                assert changed == ["xl/worksheets/sheet1.xml"]
            original, actual = load_workbook(template).active, load_workbook(path).active
            assert str(original.merged_cells) == str(actual.merged_cells)
            for row in actual:
                for cell in row:
                    expected = original.cell(cell.row if cell.row <= original.max_row else 5, cell.column)
                    assert cell.style_id == expected.style_id
        headers = ["发票号码", "开票日期", "购方识别号", "销方识别号", "商品名称", "规格型号", "单位", "单价", "数量", "金额", "价税合计"]
        def book(path, rows, purchase=True):
            wb = Workbook(); ws = wb.active
            ws.append(headers)
            for index, row in enumerate(rows):
                ws.append([str(index), "2026-01-01", "TEST" if purchase else "OTHER", "OTHER" if purchase else "TEST"] + row)
            wb.save(path)
        purchase, sales = folder / "p.xlsx", folder / "s.xlsx"
        book(purchase, [["中文<&>商品", "001", "件", "0", 0, 12.345, 13], ["中文<&>商品", "001", "件", "0", -2, -1, -1], ["仅进", "", "", "", 1, 1, 1]])
        book(sales, [["中文<&>商品", "001", "件", "0", 1, 15, 16], ["仅销", "", "", "", 1, 2, 2]], False)
        output = folder / "result.xlsx"
        result = invoke([str(purchase), str(sales)], output)
        assert result["status"] == "ok" and result["rows"] == 3
        ws = load_workbook(output).active
        assert [ws.cell(5, i).value for i in (1, 2, 4, 8, 9, 11)] == ["中文<&>商品", "001", "0", "-2", "11.35", "1"]
        assert all(ws.cell(5, i).data_type == "s" for i in (1, 2, 4, 8, 9, 11))
        assert ws["E5"].value is None and ws["N5"].value is None
        compare_members(output); results["matched_groups_types_special_characters"] = True
        before = output.read_bytes()
        assert invoke([str(purchase), str(sales)], output)["status"] == "error"
        assert output.read_bytes() == before; results["no_overwrite"] = True
        result = invoke([str(purchase), str(sales)], folder / "filtered.xlsx", purchaseOnly=False, salesOnly=False)
        assert result["rows"] == 1; results["single_side_filters"] = True
        assert invoke([str(purchase), ""], folder / "single.xlsx")["rows"] == 2
        assert invoke(["", ""], folder / "empty.xlsx")["status"] == "error"
        assert not (folder / "empty.xlsx").exists(); results["one_side_and_empty"] = True
        (folder / "bad.xlsx").write_bytes(b"invalid")
        assert invoke([str(purchase), str(folder / "bad.xlsx")], folder / "failed.xlsx")["status"] == "error"
        assert not (folder / "failed.xlsx").exists(); results["failure_no_partial"] = True
        rows = worker.grouped_rows([dict(name="A", price="001", quantity="0"), dict(name="A", price="1", quantity="2")], [], [True, True, True, False], True, True)
        assert len(rows) == 1 and rows[0][3] == "" and rows[0][7] == "2"
        results["dimension_selection"] = True
        book(purchase, [["产品%04d" % i, "", "件", "0", i, i, i] for i in range(1000)])
        large = folder / "large.xlsx"
        assert invoke([str(purchase), ""], large)["rows"] == 1000
        assert load_workbook(large).active["A1004"].value == "产品0999"
        compare_members(large); results["extended_1000_rows"] = True
        def rejected(inputs, tag, expected, **options):
            target = folder / (tag + ".xlsx")
            outcome = invoke(inputs, target, **options)
            assert outcome["status"] == "error" and expected in outcome["message"], (tag, outcome)
            assert not target.exists()
            assert str(folder) not in outcome["message"]
            results[tag] = True
        rejected([str(purchase), ""], "no_empty_export", "没有可展示", purchaseOnly=False)
        bad_amount = folder / "nonnumeric.xlsx"
        book(bad_amount, [["产品A", "", "件", 5, 1, "invalid-amount", 5]])
        rejected([str(bad_amount), ""], "no_silent_zero", "数量或金额")
        rejected([str(purchase), str(purchase)], "mismatch", "企业不一致")
        try:
            worker.fill_template(template, folder/"oversize.xlsx", iter(()), worker.MAX_GROUPS+1)
        except worker.ExportError as exc:
            assert "单表容量" in str(exc) and not (folder/"oversize.xlsx").exists()
            results["worksheet_capacity"] = True
        else:
            raise AssertionError("Excel capacity not enforced")
        def pages(tag, contents):
            xlsx = folder / (tag + "-input.xlsx")
            batches = Workbook(write_only=True)
            for title, items in contents:
                page = batches.create_sheet(title)
                page.append(headers + ["购方名称"])
                for fields in items:
                    page.append(fields)
            batches.save(xlsx)
            return str(xlsx)
        def detail(index, buyer="SELF", name="A", amount="1,000.50"):
            return [str(index), "2026-01-01", buyer, "OTHER", "item", "S", "件", 10, 2, amount, 25, name]
        split = pages("months", [("一月", [detail(1)]), ("二月", [detail(2)])])
        rejected([split, ""], "no_skipped_sheets", "多张")
        usable = pages("emptycover", [("信息汇总", []), ("明细", [detail(1), detail(2, name="Alias")])])
        ok = folder / "found.xlsx"
        assert invoke([usable, ""], ok)["rows"] == 1 and load_workbook(ok).active["I5"].value == "2001"
        results["only_nonempty_detail"] = True
        mixed = pages("mixed", [("明细", [detail(1), detail(2), detail(3, buyer="SECOND")])])
        rejected([mixed, ""], "minority_subject", "企业")
        no_id = pages("noid", [("明细", [detail(1), detail(2, buyer="", name="Other")])])
        rejected([no_id, ""], "unmatched_name", "企业")
        for tag, value in (("misplaced_separator", "1,0"), ("percentage", "25%"), ("empty_amount", "")):
            raw = pages(tag, [("明细", [detail(1, amount=value)])])
            rejected([raw, ""], tag, "金额")
        orphan = [""] * 8 + [-1, -10, -11.3]
        continuation = pages("continuation", [("明细", [detail(1), orphan])])
        rejected([continuation, ""], "no_lost_continuation", "第 3 行")
        summary = pages("summary", [("明细", [
            detail(1, amount="-10"), [], ["合 计："] + orphan[1:],
            [""] * 4 + ["小 计："] + orphan[5:],
        ])])
        summary_out = folder / "summary.xlsx"
        assert invoke([summary, ""], summary_out)["rows"] == 1
        assert load_workbook(summary_out).active["I5"].value == "-10"
        results["skip_summary_not_details"] = True
        stripped = Workbook()
        stripped.active.append(headers[:-1])
        stripped.active.append(detail(1, amount=10)[:-2])
        stripped.save(folder / "no-total-column.xlsx")
        blank = folder / "blank-total.xlsx"
        assert invoke([str(folder / "no-total-column.xlsx"), ""], blank)["rows"] == 1
        assert load_workbook(blank).active["J5"].value is None
        results["missing_total_column"] = True
        def item(product, total):
            return [product, "S", "件", 10, 1, 10, total]
        book(purchase, [item("A", 11.3), item("A", None), item("A", 11.3)])
        rejected([str(purchase), ""], "partial_purchase_total", "进项明细第 3 行")
        book(sales, [item("B", None), item("B", 0)], False)
        rejected(["", str(sales)], "partial_sales_total", "销项明细第 2 行")
        book(purchase, [item("A", None), item("A", None), item("B", 11.3), item("C", 0)])
        book(sales, [item("A", 11.3), item("A", 11.3), item("B", None)], False)
        both = folder / "optional-total.xlsx"
        assert invoke([str(purchase), str(sales)], both)["rows"] == 3
        ws = load_workbook(both).active
        assert list(ws.iter_rows(min_row=5, max_row=7, min_col=8, max_col=13, values_only=True)) == [
            ("2", "20", None, "2", "20", "22.6"),
            ("1", "10", "11.3", "1", "10", None),
            ("1", "10", "0", None, None, None),
        ]
        results["optional_totals_by_product_and_side"] = True
        if args.reference:
            local = folder / "private-result.xlsx"
            result = invoke([args.purchase, args.sales], local)
            assert result["status"] == "ok"
            a, b = load_workbook(args.reference).active, load_workbook(local).active
            assert a.max_row == b.max_row and a.max_column == b.max_column
            assert all((x.value, x.data_type) == (y.value, y.data_type)
                       for ra, rb in zip(a, b) for x, y in zip(ra, rb))
            compare_members(local)
            results["local_reference_all_cell_values_and_types"] = True
            results["local_reference_rows"] = result["rows"]
    print(json.dumps(results, ensure_ascii=True))


if __name__ == "__main__":
    main()
