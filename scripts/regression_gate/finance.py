"""Rebuild the current Qt smart-tax tests; run the independent amount and period checks."""
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import time

# The numerical optimization routines changed by the large-amount fix.
OPTIMIZERS = ("historicalsmarttaxdialogs.cpp","historicalsmarttaxflows.cpp",
              "historicalsmarttaxpayroll.cpp","historicalsmarttaxworkers.cpp",
              "historicaltaxcalculations.cpp","smarttaxengine.cpp","taxcalculators.cpp","taxsearchgrid.h")
HISTORICAL_MIN = re.compile(r"(?<![.\w])(?:100000000(?:\.0*)?|1(?:\.0*)?[eE]\+?0?8)[fFlL]?\b")


def run(ctx):
    rows = {}
    def record(key, status, details, data):
        name = key + ".json"
        (ctx.out/name).write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
        rows[key] = {"status":status,"detail":details,"evidence":[name]}

    locations = []
    for fname in OPTIMIZERS:
        for line_no,line in enumerate((ctx.repo/"app"/fname).read_text(encoding="utf-8-sig").splitlines(), 1):
            if HISTORICAL_MIN.search(line.split("//",1)[0]):
                locations.append([fname,line_no])
    record("tax-sentinels","failed" if locations else "passed","Static check of the calculation scope",
           {"files":list(OPTIMIZERS),"matches":locations})
    for key, tests in (("report-period",["report-period-regression"]),
                       ("input-pipeline",["input-pipeline-regression","report-output-path-regression","excel-parser-build-regression"])):
        codes = {}
        for case in tests:
            codes[case] = subprocess.run(["pwsh","-NoProfile","-NonInteractive","-File",ctx.repo/"tests"/(case+".ps1")],
                                         cwd=ctx.repo,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=60).returncode
        record(key,"failed" if any(codes.values()) else "passed","Source guards",codes)
    cfg = ctx.config["finance"]
    qt = Path(cfg["qt"])
    compiler = Path(cfg["mingw"])
    build = Path(cfg["build"]).resolve()
    if build.drive.upper() != "D:" or build.is_relative_to(ctx.repo):
        raise ValueError("External D-drive qmake build required")
    build.mkdir(parents=True,exist_ok=True)
    env = dict(os.environ, PATH=os.pathsep.join(map(str,(Path(sys.executable).parent,compiler/"bin",qt/"bin",
                    os.environ["PATH"]))), QT_QPA_PLATFORM="offscreen",QT_PLUGIN_PATH=str(qt/"plugins"))
    try:
        for phase, command in (("qmake",[qt/"bin/qmake.exe",ctx.repo/"tests/smart-tax-test.pro","CONFIG+=release"]),
                               ("compile",[compiler/"bin/mingw32-make.exe","-j4"])):
            with (build/("gate-"+phase+".log")).open("wb") as stream:
                subprocess.run(command,cwd=build,env=env,stdout=stream,stderr=subprocess.STDOUT,check=True,timeout=1800)
        program = build/"release/smart-tax-test.exe"
        start = time.monotonic()
        result = subprocess.run([program,"highIncomePlanning","multiSourceLatticeOracle"],cwd=build,
                                env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=90)
        output = result.stdout.decode("utf-8",errors="replace")
        names = re.findall(r"PASS\s*:\s*SmartTaxTest::(\w+)\(",output)
        times = [float(v) for v in re.findall(r"mean ms\s+([0-9.eE+-]+)",output)]
        # Independent exhaustive low-range oracle + 10 high-range scenarios + timed high-range sweep.
        # Allow timer noise, reject amount-proportional search across 200x input growth.
        good = (result.returncode == 0 and {"highIncomePlanning","multiSourceLatticeOracle"}.issubset(names)
                and len(times)==3 and min(times)>0 and max(times)<max(15,10*min(times)))
        record("tax-upper-bounds","passed" if good else "failed","Qt amount and complexity regressions",
               {"tests":names,"timeMs":times,"exit":result.returncode,"seconds":round(time.monotonic()-start,2)})
    except (OSError, subprocess.SubprocessError) as exc:
        record("tax-upper-bounds","blocked","Qt build or test could not complete",{"reason":type(exc).__name__})
    _check_invoice_volume(ctx, qt, compiler, build, env, rows)
    _check_turnover(ctx, qt, compiler, build, env, rows)
    from . import input_feedback
    input_feedback.run(ctx, qt, compiler, build, env, rows)
    return rows


def _check_invoice_volume(ctx, qt, compiler, build, env, rows):
    """Exercise both invoice paths against copied components of the candidate."""
    import shutil
    import tempfile
    row = rows["input-pipeline"]
    receipt = "invoice-volume.json"
    detail = {"status": "blocked"}
    try:
        program = Path(ctx.config["visual"]["program"]).resolve()
        if build.resolve().drive.upper() != "D:" or build.resolve().is_relative_to(program):
            raise ValueError("Independent D-drive scratch required")
        with tempfile.TemporaryDirectory(dir=build, prefix="invoice-") as folder:
            work = Path(folder)
            worker_env = dict(env, TMP=str(work), TEMP=str(work), TMPDIR=str(work), PYTHONDONTWRITEBYTECODE="1")
            worker_env.pop("SYY_EXCEL_PARSER_PATH", None)
            with (ctx.out/"invoice-build.log").open("wb") as stream:
                for cmd in ([qt/"bin/qmake.exe", ctx.repo/"tests/invoice-sheet-policy-probe.pro", "CONFIG+=release"],
                            [compiler/"bin/mingw32-make.exe", "-j3"]):
                    subprocess.run(cmd, cwd=work, env=worker_env, stdout=stream, stderr=subprocess.STDOUT,
                                   timeout=300, check=True)
                # Import totals alone did not catch the historical plot builder
                # copying every previously seen invoice number for each line.
                render = work/"charts"
                render.mkdir()
                for cmd in ([qt/"bin/qmake.exe", ctx.repo/"tests/invoice-render-volume.pro", "CONFIG+=release"],
                            [compiler/"bin/mingw32-make.exe", "-j3"]):
                    subprocess.run(cmd, cwd=render, env=worker_env, stdout=stream, stderr=subprocess.STDOUT,
                                   timeout=300, check=True)
                detail["chartMilliseconds"] = int(subprocess.check_output(
                    [render/"release/invoice-render-volume.exe"], cwd=render, env=worker_env, timeout=30))
            stage = work/"release"
            for item in ("payslip-deps", "runtime/python"):
                shutil.copytree(program/item, stage/item)
            for item in ("excel-parser.exe", "Qt5Core.dll", "libgcc_s_dw2-1.dll", "libstdc++-6.dll", "libwinpthread-1.dll"):
                shutil.copy2(program/item, stage/item)
            result = subprocess.run([stage/"runtime/python/python.exe", "-I", "-B", "-S",
                                     ctx.repo/"tests/invoice-volume-test.py", stage/"invoice-sheet-policy-probe.exe"],
                                    cwd=work, env=worker_env, capture_output=True, timeout=400)
            detail.update(status="failed", exit=result.returncode)
            if result.stdout:
                detail["counts"] = json.loads(result.stdout)
            if not result.returncode and detail.get("counts", {}).get("batchStatus") == "recognized":
                detail["status"] = "passed"
    except subprocess.TimeoutExpired:
        detail.update(status="failed", reason="Volume validation exceeded its deadline")
    except (OSError, subprocess.SubprocessError, ValueError) as exc:
        detail.update(status="failed" if isinstance(exc, subprocess.CalledProcessError) else "blocked",
                      reason=type(exc).__name__)
    (ctx.out / receipt).write_text(json.dumps(detail, indent=2), encoding="utf8")
    row["evidence"].append(receipt)
    row["detail"] += "; 50,001 invoices, matching totals, 200,001 lines and cross-file overlap: " + detail["status"]
    if detail["status"] != "passed" and row["status"] != "failed":
        row["status"] = detail["status"]


def _check_turnover(ctx, qt, compiler, build, env, rows):
    """Use the shipped worker and template, not just the import preview."""
    import hashlib
    import tempfile
    row = rows["input-pipeline"]
    name = "turnover-volume.json"
    detail = {"status": "blocked"}
    try:
        program = Path(ctx.config["visual"]["program"]).resolve()
        if build.resolve().drive.upper() != "D:" or build.resolve().is_relative_to(program):
            raise ValueError("Independent D-drive scratch required")
        hashes = {}
        for relative, shipped in (("invoice-turnover-worker.py", "invoice-turnover-worker.py"),
                                  ("report-center-batch.py", "report-center-batch.py"),
                                  ("assets/invoice/spzsbg.xlsx", "invoice-turnover-template.xlsx")):
            hashes[shipped] = hashlib.sha256((program/shipped).read_bytes()).hexdigest()
            if hashes[shipped] != hashlib.sha256((ctx.repo/"app"/relative).read_bytes()).hexdigest():
                raise ValueError("Turnover component mismatch")
        detail.update(status="failed", components=hashes)
        with tempfile.TemporaryDirectory(dir=build, prefix="turnover-") as folder:
            work = Path(folder)
            test_env = dict(env, TMP=str(work), TEMP=str(work), TMPDIR=str(work),
                            PYTHONDONTWRITEBYTECODE="1", INVOICE_TURNOVER_RUNTIME=str(program),
                            INVOICE_TURNOVER_SCRIPT=str(program/"invoice-turnover-worker.py"),
                            INVOICE_TEST_FIXTURES=str(work/"volume"))
            tools = ["--python", program/"runtime/python/python.exe", "--parser", program/"excel-parser.exe"]
            with (ctx.out/"turnover-build.log").open("wb") as log:
                for cmd in ([sys.executable, "-B", ctx.repo/"tests/invoice-turnover-test.py", *tools],
                            [sys.executable, "-B", ctx.repo/"tests/integrated-turnover-test.py"],
                            [sys.executable, "-B", ctx.repo/"tests/invoice-turnover-volume-test.py", *tools,
                             "--worker", program/"invoice-turnover-worker.py",
                             "--template", program/"invoice-turnover-template.xlsx", "--out", work/"volume"],
                            [qt/"bin/qmake.exe", ctx.repo/"tests/invoice-turnover-panel-test.pro", "CONFIG+=release"],
                            [compiler/"bin/mingw32-make.exe", "-j3"]):
                    subprocess.run(cmd, cwd=work, env=test_env, stdout=log, stderr=subprocess.STDOUT,
                                   timeout=900, check=True)
                checked = json.loads((work/"volume/result.json").read_bytes())
                detail["counts"] = checked
                if not (checked["passed"] and checked["groups_checked"] == 100000 and
                        checked["progress_count"] > 0 and checked["input_totals"] == checked["output_totals"]):
                    raise ValueError("Incomplete turnover evidence")
                # The panel exercises real publication and cancellation on small
                # fixtures. The separate volume run verifies every large-table cell.
                fixtures = work/"panel-inputs"
                fixtures.mkdir()
                test_env["INVOICE_TEST_FIXTURES"] = str(fixtures)
                from openpyxl import Workbook
                for side in ("purchase", "sales"):
                    book = Workbook()
                    book.active.append(["发票号码", "开票日期", "购方识别号", "销方识别号", "商品名称",
                                        "规格型号", "单位", "单价", "数量", "金额", "价税合计"])
                    parties = ["SELF", "OTHER"] if side == "purchase" else ["OTHER", "SELF"]
                    book.active.append(["001", "2026-01-01", *parties, "A", "S", "件", 10, 1, 10, 11])
                    book.save(fixtures/(side+".xlsx"))
                subprocess.run([work/"release/invoice-turnover-panel-test.exe"], cwd=work, env=test_env,
                               stdout=log, stderr=subprocess.STDOUT, check=True, timeout=180)
        detail["status"] = "passed"
    except (OSError, subprocess.SubprocessError, ValueError, ImportError, KeyError) as exc:
        detail["reason"] = type(exc).__name__
    (ctx.out/name).write_text(json.dumps(detail, indent=2), encoding="utf8")
    row["evidence"].append(name)
    row["detail"] += " / turnover Excel, 50,000 invoices each side and 100,000 groups: " + detail["status"]
    if detail["status"] == "failed" or row["status"] == "passed":
        row["status"] = detail["status"]
