"""Financial report regression gates. Import run(ctx) from the common command."""
import hashlib
import json
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET
from zipfile import ZipFile

from .report_tools import MissingTool, Runner
from .report_pdf_fixture import physical_cases


KEYS = ("pdf-layout", "pdf-selection", "word-process", "word-paths",
        "word-originals", "word-errors", "word-privacy", "word-readback")


def _packet(path, markers):
    with ZipFile(path) as archive:
        if archive.testzip() is not None:
            raise AssertionError("Corrupt DOCX member")
        root = ET.fromstring(archive.read("word/document.xml"))
        ns = "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}"
        tables = [[node.text or "" for node in table.iter(ns + "t")] for table in root.iter(ns + "tbl")]
        for sheet in markers:
            if sum(all(marker in cells for marker in sheet) for cells in tables) != 1:
                raise AssertionError("An original sheet was lost, split, duplicated or changed")
        if not any(node.text == "报告正文合成标记" for node in root.iter(ns + "t")):
            raise AssertionError("The HTML body did not survive Word export")
        images = [name for name in archive.namelist() if name.startswith("word/media/")]
        if not images:
            raise AssertionError("The fixture's rendered chart is missing")
        return {"tables": len(tables), "imageCount": len(images), "originals": len(markers)}


def run(ctx):
    t = Runner(ctx)
    out = {}
    deps = {}
    memo = {}
    folder = Path(tempfile.mkdtemp(prefix="field-", dir=t.work))
    fixture = folder / "fixture"
    py = t.config.get("python") or sys.executable
    sources = t.repo / "scripts/regression_gate"

    def stage(key, action):
        try:
            result = action()
            deps[key] = result
        except MissingTool as error:
            deps[key] = ("blocked", str(error))
        except Exception as error:
            deps[key] = ("failed", str(error))
        return deps[key]

    def require(key):
        result = deps[key]
        if isinstance(result, tuple):
            if result[0] == "blocked":
                raise MissingTool(f"{key}: {result[1]}")
            raise RuntimeError(f"{key}: {result[1]}")
        return result

    def gate(key, action):
        result = stage(key, action)
        if isinstance(result, tuple):
            status, note = result
            evidence = t.record(key, {"status": status, "detail": note})
        else:
            status = "passed"
            note = result["detail"]
            evidence = t.record(key, result)
        out[key] = {"status": status, "detail": note, "evidence": [evidence]}

    def build(name, bits=32):
        key = (name, bits)
        if key not in memo:
            memo[key] = t.build(name, bits)
        return memo[key]

    def python_tests(files):
        result = {}
        for f in files:
            output = t.execute([py, "-B", t.repo / "tests" / f], cwd=t.repo)
            count = re.search(r"Ran (\d+) tests? in ", output)
            if not count or not re.search(r"^OK\s*$", output, re.M):
                raise AssertionError(f"{f} did not finish cleanly")
            result[f] = int(count[1])
        return result

    def layout():
        stages = {}
        env = t.environment(32)[0]
        for name, args in (("pdf-financial-layout-test", ["verify"]), ("pdf-segment-parts-test", [])):
            exe = build("tests/" + name + ".pro")
            record = t.execute([exe, *args], env=env)
            if "PASS:" not in record:
                raise AssertionError(f"Missing proof from {name}")
            stages[name] = record.strip()
        stages["physical"] = physical_cases(t, folder, build("tests/pdf-financial-layout-test.pro"),
                                        build("scripts/regression_gate/report-pdf-probe.pro"))
        shell = shutil.which("pwsh")
        if not shell:
            raise MissingTool("PowerShell 7 is required for the report-period gate")
        stages["period"] = t.execute([shell, "-NoProfile", "-NonInteractive", "-File",
                                      t.repo / "tests/report-period-regression.ps1"]).strip()
        return {"detail": "通过 PDF 工作进程边界、坐标及分字、期间、单位、年季报和横向四季附表的合成回归", "cases": stages}

    gate("pdf-layout", layout)

    def selection():
        runtime = t.config.get("runtime")
        if not runtime or not (Path(runtime) / "excel-parser.exe").is_file():
            raise MissingTool("Configure the archived product runtime containing the Excel worker")
        cases = python_tests(["report-center-batch-test.py", "report-batch-reader-test.py",
                              "report-inspection-cache-test.py", "invoicebatch-feedback-test.py"])
        require("pdf-layout")
        # A damaged workbook used to place its absolute path in the payroll dialog.
        salary = t.execute([py, "-B", t.repo / "tests/payslip-worker-test.py",
                            "PayslipTest.test_worker_only_returns_authored_messages"], cwd=t.repo)
        if not re.search(r"^OK\s*$", salary, re.M):
            raise AssertionError("Missing damaged payroll workbook proof")
        cases["payrollWorkerPrivacy"] = True
        # Headings with full-width parentheses must remain labels in both PPT exports.
        runtime = Path(runtime)
        with tempfile.TemporaryDirectory(prefix="headings-", dir=t.work) as dest:
            t.execute([build("tests/legacy-ppt-reuse.pro"), runtime / "runtime/python/python.exe",
                       runtime / "templates/ppt", dest, "8", "unit-headings"], env=t.environment(32)[0])
            for kind in ("financial", "tax"):
                with ZipFile(Path(dest) / (kind + ".pptx")) as archive:
                    if archive.testzip() is not None or "ppt/slides/slide1.xml" not in archive.namelist():
                        raise AssertionError("Incomplete PPT export for unit headings: " + kind)
                    ET.fromstring(archive.read("ppt/presentation.xml"))
                    cases[kind + "PptUnitHeadings"] = True
        # Inspect only visible slides. An unused template slide must never satisfy the check.
        with tempfile.TemporaryDirectory(prefix="counterparty-", dir=t.work) as dest:
            t.execute([build("tests/legacy-ppt-reuse.pro"), runtime / "runtime/python/python.exe",
                       runtime / "templates/ppt", dest, "8", "compact-risk"], env=t.environment(32)[0])
            with ZipFile(Path(dest) / "tax.pptx") as archive:
                if archive.testzip() is not None:
                    raise AssertionError("Damaged counterparty PPT")
                ns = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
                      "a": "http://schemas.openxmlformats.org/drawingml/2006/main"}
                rid = "{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id"
                rels = {r.get("Id"): r.get("Target") for r in
                        ET.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))}
                deck = ET.fromstring(archive.read("ppt/presentation.xml"))
                found = False
                for slide in deck.findall("./p:sldIdLst/p:sldId", ns):
                    target = rels[slide.attrib[rid]]
                    part = target[1:] if target.startswith("/") else "ppt/" + target
                    page = ET.fromstring(archive.read(part))
                    texts = [n.text or "" for n in page.findall(".//a:t", ns)]
                    if any("</p>" in text or "text-gray-600" in text or text.strip() == "suggest" for text in texts):
                        raise AssertionError("Unresolved risk markup on a visible slide")
                    if any("其他应付款" in text and "25%" in text for text in texts):
                        found |= any(text.startswith("企业") and "核查" in text for text in texts)
                if not found:
                    raise AssertionError("Missing payable risk or separate recommendation")
                cases["taxPptCompactRisk"] = True
        return {"detail": "通过逐表分类、批量选择、候选歧义、有效本期利润表、读取缓存和含单位表头的两种 PPT 与多段往来风险 PPT 导出回归", "cases": cases}

    gate("pdf-selection", selection)

    def make_fixture():
        runtime = t.config.get("runtime")
        if not runtime or not (Path(runtime) / "excel-parser.exe").is_file():
            raise MissingTool("The real Excel worker is required to read four synthetic sheets")
        t.execute([py, "-B", sources / "report_fixture.py", "--repo", t.repo, "--output", fixture,
                   "--parser", Path(runtime) / "excel-parser.exe"])
        return fixture

    stage("fixture", make_fixture)

    def qt_test(name):
        exe = build("tests/" + name + ".pro")
        env = t.environment(32)[0]
        require("fixture")
        env["WORD_HTML_REFERENCE"] = str(fixture / "report.html")
        native_log = t.out / ("report-native-" + name + ".xml")
        run_result = subprocess.run([str(exe), "-o", str(native_log) + ",xml"], env=env, cwd=folder,
                                    timeout=420, capture_output=True,
                                    creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        # QTest returns the number of failed assertions, so retain verdicts for unrelated features.
        report = ET.parse(native_log).getroot()
        verdicts = {case.attrib["name"]: [incident.attrib["type"] for incident in case.findall("Incident")]
                    for case in report.findall("TestFunction")}
        if verdicts.get("cleanupTestCase") != ["pass"]:
            raise AssertionError("Native Qt suite ended prematurely: " + name)
        failures = {name: outcomes for name, outcomes in verdicts.items()
                    if not outcomes or any(kind != "pass" for kind in outcomes)}
        if run_result.returncode and not failures:
            raise AssertionError(f"{name} exited abnormally ({run_result.returncode})")
        return {"exe": str(exe), "verdicts": verdicts, "failures": failures, "xml": native_log.name}

    for kind in ("report-word-test", "word-export-worker-test"):
        stage(kind, lambda kind=kind: qt_test(kind))

    def cases(kind, *functions):
        result = require(kind)
        for function in functions:
            outcomes = result["verdicts"].get(function)
            if not outcomes or any(value != "pass" for value in outcomes):
                raise AssertionError(f"{kind}.{function} returned {outcomes}. See {result['xml']}")
        return list(functions)

    def session(label, worker, *options):
        dest = folder / label
        session_env = t.environment(64)[0]
        # Compare the normal cold start on both builds. Explicitly reproduce
        # the Windows compatibility marker on current fresh-profile paths.
        if "--redirected-profile" in options:
            session_env["__COMPAT_LAYER"] = "DetectorsAppHealth"
        elif session_env.get("__COMPAT_LAYER", "").lower() == "detectorsapphealth":
            session_env.pop("__COMPAT_LAYER")
        t.execute([py, "-B", t.repo / "scripts/check-word-session.py", "--worker", worker,
                   "--html", fixture / "report.html", "--appendix", fixture / "native.json",
                   "--empty-root", dest, *options], env=session_env, timeout=450)
        receipt = json.loads((dest / "accepted.json").read_bytes())
        docs = list((dest / "temp").glob("caishui-export-*/ready.docx"))
        if len(docs) != 4:
            raise AssertionError("Success/failure/recovery did not yield exactly four verified documents")
        return receipt, docs

    def desktop_export():
        require("fixture")
        shell = Path(ctx.config["visual"]["program"]) / "caishui-ui-shell.exe"
        return dict(zip(("receipt", "docs"), session("current", shell, "--one-shot")))

    stage("desktop-export", desktop_export)

    def process():
        current = require("desktop-export")["receipt"]
        proof = cases("word-export-worker-test", "streamHandoffPreservesUnicodeRowsAndEmptyArrays",
                      "workerCrashLeavesMainAliveAndDirectoryUnpublished", "cancelledWorkerStopsAndCannotPublish",
                      "stoppedPublisherRecovery", "interruptedDetailCommit", "twoExportsRemainIndependent", "desktopExportUsesOneShotRenderer")
        old = t.config.get("baseline_worker")
        if not old or not Path(old).is_file():
            raise MissingTool("Configure baseline_worker for same-workload Word speed comparison")
        prior, _ = session("comparison", old)
        warm = statistics.median(current["seconds"][1:])
        ref = statistics.median(prior["seconds"][1:])
        if current["tablesCellsImages"] != prior["tablesCellsImages"]:
            raise AssertionError("Old and current same-input document structures differ")
        program = Path(ctx.config["visual"]["program"])
        cold, _ = session("fresh-redirected", program / "caishui-ui-shell.exe", "--one-shot", "--redirected-profile")
        if cold["tablesCellsImages"] != current["tablesCellsImages"]:
            raise AssertionError("First use in a redirected profile changed the report structure")
        native, _ = session("native-compatibility", program / "runtime/native64/word-export-worker.exe",
                            "--redirected-profile")
        if native["tablesCellsImages"] != current["tablesCellsImages"]:
            raise AssertionError("The packaged session helper disagreed with the desktop export")
        return {"detail": "桌面每份报告单独导出，验证首次使用、四份有效文档及坏输入后恢复", "tests": proof,
                "current": current, "firstUseRedirected": cold, "nativeCompatibility": native,
                "sameWorkloadBaseline": prior, "repeatMedianS": warm, "baselineWarmMedianS": ref}

    gate("word-process", process)

    def paths():
        proof = cases("word-export-worker-test", "deepWindowsTempUsesPrivateLocationAndKeepsOtherWindowsIndependent",
                      "windowsLongPathsSupportJobLeasesAndDiagnostics","transientWindowsHandleIsRetriedAfterTheWorkerStops",
                      "windowsSharingRetryIsBoundedAndCancellable","shortReadLockBetweenWorkerAndPublisher",
                      "persistentPrivateHandoffRetriesOnce","unusableShortTempUsesPrivateWorkspace","staleEdgeDoesNotHideSupportedInstall",
                      "changedVerifiedWorkerFileCannotPublish","retryDifferentPrivateRootOnlyBeforeSavingDetails")
        proof += cases("report-word-test", "readerPathKeepsTheSameFileOnLongAndShortDestinations",
                       "shortOrChangingPackageCannotReplaceExistingFile","scratchRetriesOnlySharingWithOneBudget",
                       "packageClassifiesRejectedInputAndPreservesExistingFiles",
                       "cumulativeTablesAccountForEmptyCellsAndExtraHeaders",
                       "displayBreaksPreserveTextWithoutChangingTheSnapshot")
        root = folder / "destinations"
        root.mkdir()
        exe = require("word-export-worker-test")["exe"]
        sizes = [152, 165, 175, 200, 236, 260, 264]
        for length in sizes:
            leaf = "税参谋 合成报告.docx"
            padding = length - len(str(root)) - len(leaf) - 2
            if not 1 <= padding <= 250:
                raise MissingTool("Choose a shorter report work root to create exact Windows test paths")
            path = root / ("d" * padding) / leaf
            extended = "\\\\?\\" + str(path)
            Path(extended).parent.mkdir()
            t.execute([exe, "--test-publish-fixture", path], env=t.environment(32)[0], timeout=60)
            with ZipFile(extended) as z:
                if z.testzip() is not None or not any("PRIVATE-AMOUNT" in (n.text or "") for n in ET.fromstring(
                        z.read("word/document.xml")).iter("{http://schemas.openxmlformats.org/wordprocessingml/2006/main}t")):
                    raise AssertionError(f"Invalid published DOCX at length {length}")
        return {"detail":"七档实际保存目的路径、临时路径长短、固定边界截断及短锁重试均通过",
                "destinationLengths": sizes, "tests": proof}

    gate("word-paths", paths)

    def originals():
        cards = require("desktop-export")
        markers = json.loads((fixture / "expected.json").read_bytes())
        records = [_packet(doc, markers) for doc in cards["docs"]]
        tests = cases("report-word-test", "invoiceAppendixRequiresExplicitChoiceForOversize",
                      "appendixKeepsAllColumnsAndRepeatsHeader",
                      "nativeAppendixBypassesHtmlTables", "nativePackagePreservesSpecialValues")
        image_python = t.config.get("image_python", sys.executable)
        edges = json.loads(t.execute([image_python, "-B", sources / "word_edges.py",
                          "--fixture", fixture, "--scratch", folder / "edge-markers",
                          "--worker", Path(ctx.config["visual"]["program"]) / "caishui-ui-shell.exe"],
                          env=t.environment(32)[0], timeout=190))
        return {"detail":"四张原表核对及 Word 内嵌图片四边、图外长标签像素校验通过", "edges":edges,
                "verifiedDocuments": records, "tests": tests}

    gate("word-originals", originals)

    def errors():
        verified = cases("word-export-worker-test", "initTestCase", "failureRequiresMatchingWorkerReceipt",
                         "malformedTemplateStopsBeforePackaging",
                         "packageErrorsAreBoundToTheWorkerStage",
                         "oversizedControlStopsWorkerAndItsChild", "cancelledWorkerStopsAndCannotPublish",
                         "changedAuthorizationPreventsFinalRename", "existingDestinationIsPreserved")
        more = cases("report-word-test", "rejectsUnsupportedOrInvalidContent", "cancellationStopsActualRenderer")
        ui = build("scripts/regression_gate/report-ui-error.pro")
        runtime = Path(ctx.config["visual"]["program"])
        synthetic = folder / "anonymous.xlsx"
        projection = json.loads(t.execute([t.config.get("image_python", sys.executable), "-I", "-B",
                                       t.repo / "tests/invoice-appendix-volume-test.py", "--program", runtime,
                                       "--qt-fixture", synthetic], timeout=450))
        if projection["checkedRows"] != {"html": 50002, "word": 50002}:
            raise AssertionError("Incomplete large appendix")
        # The production invoice reader searches beside the executable.
        # Use a private runtime. Do not install the probe into a candidate.
        ui_env = t.environment(32)[0]
        ui_env.update(SYY_APPENDIX_QA_INPUT=str(synthetic), SYY_APPENDIX_QA_OUT=str(folder))
        with tempfile.TemporaryDirectory(dir=folder) as stage:
            for sub in ("runtime/python", "payslip-deps"):
                shutil.copytree(runtime/sub, Path(stage)/sub)
            ui_run = t.execute([shutil.copy2(ui, stage)], env=ui_env, timeout=420)
        report = (folder/"checked.html").read_text(encoding="utf8")
        with ZipFile(folder/"checked.docx") as archive:
            xml = ET.fromstring(archive.read("word/document.xml"))
            document = "".join(xml.itertext())
        books = {f.name for f in folder.glob("发票明细_*.xlsx")}
        referenced = []
        for text in (report, document):
            linked = [n for n in books if n in text]
            if len(linked)!=1 or "50000" not in text or "预览" not in text or "ANONYMOUS-SOURCE" in text:
                raise AssertionError("Missing disclosure or wrong file identity")
            referenced += linked
        if len(books)!=2 or set(referenced)!=books:
            raise AssertionError("Reports do not reference two independent detail sheets")
        if "PASS   : ReportErrorUi::cancelledSidecarsRetireOnlyFilesHeldByThisExport()" not in ui_run:
            raise AssertionError("Report detail rollback did not protect the customer's files")
        if "PASS   : ReportErrorUi::equityOnlyWordHasDiagramAndExchangeWithoutUploads()" not in ui_run:
            raise AssertionError("Word export of an equity-only report without attachments failed")
        if "PASS   : ReportErrorUi::wordPreflightShowsOnlyRetry()" not in ui_run or "0 failed, 0 skipped" not in ui_run:
            raise AssertionError("The real Report Center UI did not show the exact retry-only message")
        for kind in ("report-word-test", "word-export-worker-test"):
            suite = require(kind)
            if suite["failures"]:
                raise AssertionError(f"Incomplete native Word suite: {suite['failures']}. See {suite['xml']}")
        return {"detail":"真实 Qt 报告页点击生成 Word 到不可写位置，界面仅提示“请重新尝试”；错误退出/取消均保留原件",
                "tests": verified + more, "reportCenterClick": ui_run.strip(), "largeInvoiceAppendix":projection}

    gate("word-errors", errors)

    def privacy():
        checked = cases("word-export-worker-test", "simultaneousWindowsKeepEveryDiagnosticLine",
                        "workerCrashLeavesMainAliveAndDirectoryUnpublished", "failureRequiresMatchingWorkerReceipt")
        return {"detail":"四个进程共 4800 条记录完整；固定 Word 导出目录的每条记录限阶段、耗时、错误码，敏感标记未出现", "tests":checked}

    gate("word-privacy", privacy)

    def readback():
        require("word-originals")
        shell = shutil.which("pwsh")
        if not shell:
            raise MissingTool("PowerShell 7 is required for Microsoft Word readback")
        receipt = folder / "office.json"
        document = require("desktop-export")["docs"][0]
        t.execute([shell, "-NoProfile", "-NonInteractive", "-File", sources / "report_readback.ps1",
                   "-Document", document, "-Markers", fixture / "expected.json", "-Receipt", receipt], timeout=100)
        result = json.loads(receipt.read_bytes())
        return {"detail":"Microsoft Word 私有实例只读打开并逐张核对原表和图，读前读后 SHA-256 一致",
                "office": result, "documentSha256":hashlib.sha256(document.read_bytes()).hexdigest()}

    gate("word-readback", readback)
    return out
