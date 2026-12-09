"""Run with the staged native64 Python and anonymous fixtures only."""
import argparse
import ctypes
from ctypes import wintypes
import hashlib
import json
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]


def main(args):
    program = args.program.resolve()
    previous = args.previous.resolve()
    native = program / "runtime/native64"
    out = args.work.resolve()
    out.mkdir(parents=True, exist_ok=False)
    assert Path(sys.executable).resolve() == program / "runtime/python/python.exe"
    assert struct.calcsize("P") == 8
    sys.path[:0] = [str(ROOT / "app"), str(program / "invoicebatch-deps"), str(program / "payslip-deps")]
    import contourpy, kiwisolver, matplotlib._path, numpy, pptx, lxml.etree
    from PIL import Image
    from invoicebatch_images import export_images
    from invoicebatch_ofd import export_ofd
    from invoicebatch_worker import pdf_reader
    from payslip_worker import read_book

    kernel = ctypes.windll.kernel32
    kernel.GetModuleHandleW.argtypes = [wintypes.LPCWSTR]
    kernel.GetModuleHandleW.restype = wintypes.HMODULE
    kernel.GetModuleFileNameW.argtypes = [wintypes.HMODULE, wintypes.LPWSTR, wintypes.DWORD]
    for name in ("msvcp140.dll", "vcruntime140.dll"):
        handle = kernel.GetModuleHandleW(name)
        buf = ctypes.create_unicode_buffer(32768)
        assert handle and kernel.GetModuleFileNameW(handle, buf, len(buf))
        assert Path(buf.value).resolve() == program / "runtime/python" / name

    synthetic = out / "样本 123.pdf"
    runpy.run_path(str(ROOT / "tests/invoice-processing-pdf-test.py"))["pdf"](synthetic, ["Invoice A 12345.67", "Invoice B -12.30"])
    q = {"schemaVersion": 1, "requestId": "sample", "path": str(synthetic)}
    old = subprocess.run([previous / "pdf-parser.exe"], input=json.dumps(q).encode(), check=True,
                         timeout=20, capture_output=True)
    oracle = json.loads(old.stdout)
    assert oracle["status"] == "ok"
    request = {"parser": str(native / "pdf-parser.exe"), "batchParser": str(native / "pdf-parser.exe"),
               "pdfWorker": str(native / "invoice-processing-pdf-worker.exe"), "runtimeDirectory": str(program)}
    start = time.monotonic()
    with pdf_reader(request) as parse:
        for i in range(100):
            call = dict(q, requestId=str(i))
            result = parse(call)
            assert result == dict(oracle, requestId=str(i))
    elapsed = round(time.monotonic() - start, 3)
    img = out / "images"
    img.mkdir()
    imgs = export_images([{"path": str(synthetic)}], img, {"large": False, "crop": False}, request, lambda *_: None)
    assert imgs["pageCount"] == 2
    for name in imgs["outputs"]:
        with Image.open(img / name) as image:
            image.load()
            assert image.width == 1191 and image.convert("L").getextrema()[0] < 100

    converted = out / "ofd"
    converted.mkdir()
    result = export_ofd([{"path": str(f)} for f in args.ofd], converted, request, lambda *_: None)
    with pdf_reader(request) as parse:
        for name in result["outputs"]:
            if name.endswith(".pdf"):
                r = parse(dict(q, path=str(converted / name)))
                assert r["status"] == "ok"
                assert "SYNTHETIC-INVOICE" in json.dumps(r["document"], ensure_ascii=False).replace(" ", "")
    assert result["pageCount"] == len(args.ofd)

    payroll = []
    for sample in args.xlsx:
        try:
            actual = {"result": read_book(sample, program / "excel-parser.exe")}
        except ValueError as error:
            actual = {"error": str(error)}
        # Keep the output of the authenticated x86 Python in its isolated process.
        worker = """import json,sys
from pathlib import Path
sys.path[:0]=sys.argv[1:3]
from payslip_worker import read_book
try:
    result = {"result":read_book(Path(sys.argv[3]),Path(sys.argv[4]))}
except ValueError as error:
    result = {"error":str(error)}
print(json.dumps(result,sort_keys=True,ensure_ascii=True))
"""
        old = subprocess.run([previous / "runtime/python/python.exe", "-B", "-c", worker,
                              str(ROOT / "app"), str(previous / "payslip-deps"), str(sample),
                              str(previous / "excel-parser.exe")], check=True, capture_output=True, timeout=45)
        assert json.loads(json.dumps(actual)) == json.loads(old.stdout)
        if sample.stem == "merged":
            assert "合并单元格" in actual["error"]
        payroll.append(hashlib.sha256(json.dumps(actual, sort_keys=True).encode()).hexdigest())
    report = dict(python=sys.version.split()[0], pointerBits=64, msvcLocal=True, oldNewPdfEqual=100,
                  batchSeconds=elapsed, images=len(imgs["outputs"]), ofdPages=result["pageCount"],
                  payrollParity=payroll)
    (out / "receipt.json").write_text(json.dumps(report, indent=2), encoding="utf8")
    print(json.dumps(report))


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    for opt in ("program", "previous", "work"):
        cli.add_argument("--" + opt, type=Path, required=True)
    cli.add_argument("--xlsx", type=Path, nargs="+", required=True)
    cli.add_argument("--ofd", type=Path, nargs="+", required=True)
    main(cli.parse_args())
