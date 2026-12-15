"""Synthetic XLSX round trip for turnover exports. Use a fresh --out for each run."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time

from openpyxl import Workbook, load_workbook


ROOT = Path(__file__).resolve().parents[1]
HEADERS = ["发票号码", "开票日期", "购方识别号", "销方识别号", "购方名称", "销方名称",
           "商品名称", "规格型号", "单位", "单价", "数量", "金额", "价税合计"]


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def quantity(i):
    return (1 + i % 7) * (-1 if i % 13 == 0 else 1)


def generate(path, side, count):
    book = Workbook(write_only=True)
    sheet = book.create_sheet("信息汇总")
    sheet.append(HEADERS)
    parties = ["SELF", "OTHER"] if side == "A" else ["OTHER", "SELF"]
    totals = [0, 0, 0]
    for i in range(1, count + 1):
        # Every tenth invoice adds a second detail line to the shared first group.
        prefix = [f"{side}{i:019d}", "2026-01-01", *parties, *parties]
        items = [(f"{side}{i:07d}", quantity(i))]
        if i % 10 == 0:
            items.append(("A0000001", 1 if side == "A" else 2))
        for name, q in items:
            values = [q, 100 * q, 113 * q]
            sheet.append([*prefix, name, "系列<&>", "件", 100, *values])
            for k, value in enumerate(values):
                totals[k] += value
    book.save(path)
    return totals


def expected(group, count):
    incoming = group <= count
    i = group if incoming else group - count
    name = f"{'A' if incoming else 'B'}{i:07d}"
    q_in = quantity(i) if incoming else None
    q_out = None if incoming else quantity(i)
    if group == 1:
        q_in += count // 10
        q_out = 2 * (count // 10)

    def measures(q):
        return (None,) * 3 if q is None else (str(q), str(q * 100), str(q * 113))

    return (name, "系列<&>", "件", "100", None, None, None, *measures(q_in),
            *measures(q_out), None, None, None)


def check(path, count, stats):
    book = load_workbook(path, read_only=True)
    actual = [0] * 6
    errors = {}
    groups = 0
    try:
        sheet = book.active
        if sheet.max_row != 4 + 2 * count or sheet.max_column != 16:
            raise AssertionError("Incorrect workbook dimensions")
        for groups, row in enumerate(sheet.iter_rows(min_row=5, values_only=True), 1):
            reference = expected(groups, count)
            if row != reference:
                for k, (cell, value) in enumerate(zip(row, reference)):
                    if cell != value:
                        errors.setdefault(chr(65 + k), groups)
            for k, value in enumerate(row[7:13]):
                if value is not None:
                    actual[k] += int(value)
    finally:
        book.close()
    stats.update(groups_checked=groups, output_totals=actual, first_wrong_group_by_column=errors)
    if groups != 2 * count or errors or actual != stats["input_totals"]:
        raise AssertionError("Incorrect group, missing side, or aggregate")


def run(args, stats):
    count = args.rows
    inputs = [args.out / name for name in ("purchase.xlsx", "sales.xlsx")]
    if args.reuse:
        # Reuse only the anonymous fixtures produced by a prior run of this script.
        prev = json.loads((args.reuse / "result.json").read_text(encoding="utf-8"))
        inputs = [args.reuse / path.name for path in inputs]
        if prev["invoices_per_side"] != count or prev["inputs_sha256"] != [digest(x) for x in inputs]:
            raise AssertionError("Fixture identity mismatch")
        stats["input_totals"] = prev["input_totals"]
    else:
        stats["input_totals"] = generate(inputs[0], "A", count) + generate(inputs[1], "B", count)
    stats["inputs_sha256"] = [digest(path) for path in inputs]
    output = args.out / "result.xlsx"
    request = dict(files=list(map(str, inputs)), parser=str(args.parser),
                   template=str(args.template), output=str(output), progress=True,
                   requestId="anonymous-volume", dimensions=[True] * 4, purchaseOnly=True, salesOnly=True)
    start = time.monotonic()
    proc = subprocess.run([args.python, "-I", "-B", "-S", args.worker],
                          input=json.dumps(request).encode() + b"\n", capture_output=True,
                          cwd=args.out, timeout=1200, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    stats.update(worker_seconds=round(time.monotonic() - start, 3), exit_code=proc.returncode)
    messages = [json.loads(line) for line in proc.stdout.splitlines() if line.strip()]
    if not messages or any(m.get("requestId") != request["requestId"] for m in messages):
        raise AssertionError("Worker did not identify this request")
    if any(m.get("status") != "progress" for m in messages[:-1]):
        raise AssertionError("Unexpected intermediate output")
    result = messages[-1]
    stats.update(progress_count=len(messages) - 1, status=result["status"], groups=result.get("rows"))
    if proc.returncode or result["status"] != "ok":
        stats["worker_error"] = result.get("message")
        raise AssertionError("Worker rejected the synthetic input")
    if result["rows"] != count * 2:
        raise AssertionError("Wrong worker group count")
    check(output, count, stats)


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--python", required=True, type=Path)
    cli.add_argument("--parser", required=True, type=Path)
    cli.add_argument("--worker", type=Path, default=ROOT / "app/invoice-turnover-worker.py")
    cli.add_argument("--template", type=Path, default=ROOT / "app/assets/invoice/spzsbg.xlsx")
    cli.add_argument("--out", required=True, type=Path, help="New test directory")
    cli.add_argument("--reuse", type=Path, help="Prior synthetic run directory with the same count")
    size = cli.add_mutually_exclusive_group()
    size.add_argument("--rows", type=int, default=50000, help="Distinct invoices per side")
    size.add_argument("--small", action="store_true", help="Exercise table expansion at groups 905 and 906")
    args = cli.parse_args()
    if args.small:
        args.rows = 905
    if not 905 <= args.rows <= (1048576 - 4) // 2:
        cli.error("Choose at least 905 invoices per side and keep the result within one worksheet.")
    for key in ("out", "python", "parser", "worker", "template"):
        setattr(args, key, getattr(args, key).resolve())
    args.out.mkdir(parents=True)
    temp = args.out / "tmp"
    temp.mkdir()
    tempfile.tempdir = str(temp)
    os.environ.update(TEMP=str(temp), TMP=str(temp), TMPDIR=str(temp))
    stats = dict(passed=False, invoices_per_side=args.rows,
                 details_per_side=args.rows + args.rows // 10, worker_sha256=digest(args.worker),
                 template_sha256=digest(args.template))
    try:
        run(args, stats)
        stats["passed"] = True
    except AssertionError as error:
        stats["failure"] = str(error)
    finally:
        text = json.dumps(stats, ensure_ascii=False, indent=2)
        (args.out / "result.json").write_text(text, encoding="utf-8")
        print(text)
    return 0 if stats["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
