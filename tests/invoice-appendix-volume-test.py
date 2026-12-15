"""Anonymous large attachment tests using the shipped isolated interpreter."""
from pathlib import Path
from openpyxl import Workbook, load_workbook
import argparse
import hashlib
import json
import subprocess
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]


def run(program, folder, rows):
    python = program / "runtime/python/python.exe"
    assert (program / "report-center-batch.py").read_bytes() == (ROOT / "app/report-center-batch.py").read_bytes()
    script = ROOT / "app/report-center-appendix.py"
    original = folder / "input.xlsx"
    wb = Workbook(write_only=True)
    ws = wb.create_sheet("匿名测试企业")
    ws.append(["发票号码", "全面数字化电子发票号码", "购方名称", "发票日期", "不含税金额", "税额",
               "含税金额", "风险等级", "购方识别号", "发票代码", "备注", "商品名称"])
    for i in range(rows):
        ws.append([f"00{i:07}", f"{i:020}", "匿名 测试企业", "2026-02-01", -1 if i == 4 else 1,
                   0, 1, "低", "TEST-ID", "007", "NO-EXTRA-COLUMNS", "合成商品"])
    side = wb.create_sheet("补充明细")
    side.append(["发票号码", "开票日期", "金额", "购方名称"])
    side.append(["00017", "2026-02-02", 9, ""])
    # Literal text must never become executable Excel formulas.
    import openpyxl.cell
    text = openpyxl.cell.WriteOnlyCell(side, value="=1+1")
    text.data_type = "s"
    side.append(["00021", "2026-02-03", 8, text])
    # Keep only the literal example here; the formula case has its own fixture.
    wb.save(original)
    def attempt(path, native, mode, output):
        req = dict(requestId="volume", parser=str(program / "excel-parser.exe"), path=str(path),
                   company="匿名测试企业", hideCompany=True, invoiceProjection=True,
                   includeNative=native, largeInvoice=mode, detailPath=str(output))
        p = subprocess.run([python, "-I", "-B", "-S", script], cwd=folder,
                           input=json.dumps(req).encode()+b"\n", capture_output=True, timeout=350,
                           creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        d = json.loads(p.stdout)
        assert d["requestId"] == "volume"
        return d
    checks = {}
    for native in (False, True):
        tag = "word" if native else "html"
        out = folder / (tag+".xlsx")
        result = attempt(original, native, True, out)
        assert result.get("status") == "ok", (tag, result.get("message"))
        assert result.get("detailRows") == rows+2 and out.is_file()
        assert result["detailSha256"] == hashlib.sha256(out.read_bytes()).hexdigest()
        assert len(result["html"]) < 60000 and "匿名" not in result["html"] and "NO-EXTRA" not in result["html"]
        assert str(rows) in result['html'] and "预览" in result["html"]
        if native:
            blocks = result["nativeBlocks"]
            assert any(b["kind"]=="table" for b in blocks)
            assert "匿名" not in json.dumps(blocks, ensure_ascii=False)
        with zipfile.ZipFile(out) as z:
            assert z.testzip() is None
        book = load_workbook(out, read_only=True, data_only=False)
        assert len(book.worksheets)==2
        seen = 0
        for seen, row in enumerate(book.worksheets[0].iter_rows(min_row=2, values_only=True), 1):
            i = seen - 1
            assert row[1:4] == ("007", f"00{i:07}", f"{i:020}")
            assert "匿名" not in str(row) and "NO-EXTRA" not in str(row)
            assert row[6]=="2026-02-01" and float(row[7])==(-1 if i==4 else 1)
            assert float(row[8])==0 and float(row[9])==1 and row[10]=="低"
        assert seen==rows
        extra = list(book.worksheets[1].iter_rows(min_row=2))
        assert len(extra)==2 and extra[1][5].data_type=="s" and extra[1][5].value=="=1+1"
        book.close()
        checks[tag]=seen+2
    mini = folder/"mini.xlsx"
    wb = Workbook()
    ws = wb.active
    ws.append(["发票号码", "发票日期", "不含税金额", "含税金额", "风险等级"])
    ws.append(["003", "2026-02-01", 35, 39, "风险测试"])
    wb.save(mini)
    tiny = attempt(mini,True,False,folder/"unused.xlsx")
    values = tiny["nativeBlocks"][1]["rows"][1]
    assert [values[k]["text"] for k in (2,6,7,9,10)] == ["003","2026-02-01","35","39","风险测试"]
    assert not (folder/"unused.xlsx").exists()
    ws.append(["005", "2026-02-01", "=1+1", 3, ""])
    wb.save(mini)
    bad = folder/"bad.xlsx"
    assert attempt(mini,False,True,bad)["status"]=="error" and not bad.exists()
    existing = folder/"existing.xlsx"
    existing.write_bytes(b"keep")
    assert attempt(mini,False,True,existing)["status"]=="error" and existing.read_bytes()==b"keep"
    return dict(checkedRows=checks, aliases=True, formulaProtection=True, noOverwrite=True)


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--program", type=Path, required=True)
    ap.add_argument("--rows", type=int, default=50000)
    ap.add_argument("--qt-fixture", type=Path)
    args=ap.parse_args()
    if args.qt_fixture:
        assert not args.qt_fixture.exists()
        workbook = Workbook(write_only=True)
        ws = workbook.create_sheet("信息汇总表")
        ws.append(["发票号码", "开票日期", "购方识别号", "销方识别号", "商品名称", "规格型号",
                   "单位", "单价", "数量", "金额", "价税合计"])
        for i in range(args.rows):
            ws.append([f"B{i:08d}", "2026-01-01", "TESTBUYER", "TESTSELLER", "模拟品类"+str(i%500),
                       "S", "个", 10, 2, 20, 23])
        workbook.save(args.qt_fixture)
    with tempfile.TemporaryDirectory(prefix="appendix-") as tmp:
        print(json.dumps(run(args.program.resolve(), Path(tmp), args.rows)))
