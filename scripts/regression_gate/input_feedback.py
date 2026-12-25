"""Exercise actual import prompts without accessing customer files or accounts."""
import json
from pathlib import Path
import re
import subprocess
import sys
import time


REQUIRED = {
    "promptTextAndButtonsFit", "sharedPromptPresentation", "wrongFileKeepsSelection", "multipleDropsDoNotUseFirstFile",
    "financialFailureUsesOnlyPlainGuidance", "financialValidationOnlyCurrent", "separateStatementsKeepFirstFile", "preciseGuidanceDoesNotQuoteInput", "invoiceImportOnlyCurrent",
    "payrollParserMissing", "customerDiagnosticBoundary", "reportCancelAndFailure", "noPayrollOrWrongFile",
    "payrollCalculateWithoutInput", "pdfQueueGuard", "pdfDropRejectsMixedFormats",
}


def run(ctx, qt, compiler, build, env, rows):
    row = rows["input-pipeline"]
    work = build / "input-feedback"
    result = {"required": sorted(REQUIRED)}
    status = "blocked"
    started = time.monotonic()
    try:
        work.mkdir(parents=True, exist_ok=True)
        copy_env = dict(env, SYY_COPY_TEST_PROGRAM=str(ctx.config["visual"]["program"]))
        with (work / "customer-copy.log").open("wb") as log:
            copy_check = subprocess.run([sys.executable, "-B", ctx.repo / "tests/customer-copy-test.py"],
                                        cwd=ctx.repo, env=copy_env, stdout=log, stderr=subprocess.STDOUT, timeout=90)
        result["customerCopyExit"] = copy_check.returncode
        for phase, cmd in (
                ("qmake", [qt / "bin/qmake.exe", ctx.repo / "tests/input-feedback-test.pro", "CONFIG+=release"]),
                ("compile", [compiler / "bin/mingw32-make.exe", "-j3"])):
            with (work / (phase + ".log")).open("wb") as log:
                subprocess.run(cmd, cwd=work, env=env, stdout=log, stderr=subprocess.STDOUT,
                               timeout=1200, check=True)
        # QtTest messages stay local. Only emit the anonymous checks and their results.
        tested = subprocess.run([work / "release/input-feedback-test.exe"], cwd=work, env=env,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90)
        passed = set(re.findall(r"PASS\s*:\s*InputFeedbackTest::(\w+)\(",
                                tested.stdout.decode("utf-8", errors="replace")))
        result.update(exit=tested.returncode, passed=sorted(passed & REQUIRED))
        status = "failed"
        contract = build / "contract-feedback"
        contract.mkdir(parents=True, exist_ok=True)
        library = Path(ctx.config["visual"]["program"]) / "library"
        contract_env = dict(env, SYY_LIBRARY_PATH=str(library))
        for phase, cmd in (
                ("qmake", [qt / "bin/qmake.exe", ctx.repo / "tests/business-contract-feedback-test.pro", "CONFIG+=release"]),
                ("compile", [compiler / "bin/mingw32-make.exe", "-j3"])):
            with (contract / (phase + ".log")).open("wb") as log:
                subprocess.run(cmd, cwd=contract, env=contract_env, stdout=log, stderr=subprocess.STDOUT,
                               timeout=600, check=True)
        run_contracts = subprocess.run([contract / "release/business-contract-feedback-test.exe"], cwd=contract,
                                       env=contract_env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90)
        contract_required = {"conditionalPropertyFee", "identifiersAndSave", "trialDates", "invalidTemplateAndFallback"}
        contract_passed = set(re.findall(rb"PASS\s*:\s*BusinessContractFeedbackTest::(\w+)\(", run_contracts.stdout))
        result["contractExit"] = run_contracts.returncode
        result["contracts"] = sorted(contract_required.intersection(n.decode("ascii") for n in contract_passed))
        downloads = build / "downloads"
        downloads.mkdir(parents=True, exist_ok=True)
        for phase, cmd in (
                ("qmake", [qt / "bin/qmake.exe", ctx.repo / "tests/library-test.pro", "CONFIG+=release"]),
                ("compile", [compiler / "bin/mingw32-make.exe", "-j3"])):
            with (downloads / (phase + ".log")).open("wb") as log:
                subprocess.run(cmd, cwd=downloads, env=contract_env, stdout=log, stderr=subprocess.STDOUT,
                               timeout=600, check=True)
        checks = ["syncedTemplatesStayInternal", "safePathsAndCopy", "deferredListingLoadsOnFirstShow"]
        tested_library = subprocess.run([downloads / "release/library-test.exe", *checks], cwd=downloads,
                                        env=contract_env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90)
        library_passed = set(re.findall(rb"PASS\s*:\s*LibraryTest::(\w+)\(", tested_library.stdout))
        result["downloadExit"] = tested_library.returncode
        result["downloads"] = [name for name in checks if name.encode("ascii") in library_passed]
        if (copy_check.returncode == 0 and tested.returncode == 0 and REQUIRED <= passed and run_contracts.returncode == 0
                and tested_library.returncode == 0 and result["downloads"] == checks
                and len(result["contracts"]) == len(contract_required)):
            status = "passed"
    except (OSError, subprocess.SubprocessError) as exc:
        result.update(reason=type(exc).__name__)
    result.update(status=status, seconds=round(time.monotonic() - started, 2))
    name = "input-feedback.json"
    (ctx.out / name).write_text(json.dumps(result, indent=2), encoding="utf-8")
    row["evidence"].append(name)
    row["detail"] += " / Qt input feedback: " + status
    if status == "failed" or row["status"] == "passed":
        row["status"] = status
