"""Exercise actual import prompts without accessing customer files or accounts."""
import json
import re
import subprocess
import time


REQUIRED = {
    "wrongFileKeepsSelection", "multipleDropsDoNotUseFirstFile",
    "financialValidationOnlyCurrent", "invoiceImportOnlyCurrent",
    "reportCancelAndFailure", "noPayrollOrWrongFile",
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
        status = "passed" if tested.returncode == 0 and REQUIRED <= passed else "failed"
    except (OSError, subprocess.SubprocessError) as exc:
        result.update(reason=type(exc).__name__)
    result.update(status=status, seconds=round(time.monotonic() - started, 2))
    name = "input-feedback.json"
    (ctx.out / name).write_text(json.dumps(result, indent=2), encoding="utf-8")
    row["evidence"].append(name)
    row["detail"] += " / Qt input feedback: " + status
    if status == "failed" or row["status"] == "passed":
        row["status"] = status
