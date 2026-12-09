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
    return rows
