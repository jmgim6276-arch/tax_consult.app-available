# Tax HTML source and chart parity

Issue: [#13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13).

The 16 retained fixtures are synthetic. Their reference options were captured by executing the supplied archived `cwtjdcsw.cpp` chart notation through **pyecharts 2.0.8**, including its JavaScript serialization. The candidate C++ chart compiler is never used to construct the reference options. No Python runtime is used by the product.

## Routine chart regression

The focused enum/state baseline is in [tests/report-oracle/tax](../report-oracle/tax/README.md): 96 controlled cases and 21 hash-pinned captures. Both matrices now generate candidate HTML through the real `HistoricalTaxRenderer::Build` public interface; the test-only source hook observes its DSL/template without an extra generator invocation. The default 240-case matrix remains unchanged.

Build `tests/historical-chart-compiler.pro` with the repository Qt toolchain. Put the Qt runtime DLL directory on `PATH`, then run from the repository root:

```powershell
npm.cmd ci --prefix tests/tax-report-oracle
node tests/tax-report-oracle/check.mjs build/chart-compiler/release/historical-chart-compiler.exe
```

This checks the fixture hashes and compares every option, datum, axis, legend, theme, dimension, mark area, graphic item and callback. Callback JavaScript is compared as syntax trees; only whitespace, quote spelling and source positions are ignored. There is no numeric tolerance or ignored numeric path. A missing fixture or chart type is a failure. The retained cases contain 78 ECharts instances and cover bar, line, pie and 3D bar series.

## Full source and browser characterization

Use an ASCII worktree with Qt 5.9 / MinGW 5.3 available on `PATH`, and retain the original supplied source archive outside Git. Extract `cwtjdcsw.cpp` and `cwtjdcsw.h`; `prepare.mjs` verifies their pinned SHA-256 before making test copies.

```powershell
node tests/tax-report-oracle/prepare.mjs C:/path/to/original-sources
Push-Location build/tax-paired
qmake.exe tax-paired.pro CONFIG+=release
mingw32-make.exe -j2
Pop-Location
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
./build/tax-paired/release/tax-paired.exe "$PWD/build/tax-paired/cases-240"

python -m venv build/oracle-python
./build/oracle-python/Scripts/python.exe -m pip install pyecharts==2.0.8
./build/oracle-python/Scripts/python.exe tests/tax-report-oracle/capture.py build/tax-paired/cases-240
node tests/tax-report-oracle/check.mjs build/chart-compiler/release/historical-chart-compiler.exe build/tax-paired/cases-240
node tests/tax-report-oracle/browser.mjs build/tax-paired/cases-240 build/tax-browser-evidence
```

Use a fresh output directory for each capture. The full matrix has **240** cases: 5 scenarios × 8 random seeds × 6 themes. Scenarios are positive income, negative income, zero revenue, annual statements with negative balances, and the positive case expressed in ten-thousand yuan. The seeds also vary taxpayer type, enterprise size, region, and availability of the city-maintenance-tax input. This is a renderer parity corpus, not a complete rule-boundary or parser corpus.

The harness creates a fresh `SWFX_RESULT` for every case and checks rule evaluation success. It controls random integer functions and the time-seeded section shuffle in **test copies only**. It selects the original ordinary-account shuffle and omits the archived account identifier. Product randomness and current unit normalization remain unchanged. `check.mjs` checks score invariance in each of the 40 six-theme groups and equivalence between yuan and ten-thousand-yuan scoring.

`capture.py` executes the **archived** chart notation and Python f-string template. It emits independent offline reference HTML. The browser test compares final text, tables, archived inline scripts, Chart.js constructor configurations (including callback syntax), ECharts sizes/types and displayed scores, and rejects script errors, external requests and missing resources. ECharts options are compared separately before browser defaults are added. Gradients are additionally covered by the unchanged inline scripts, rather than treating serialized `CanvasGradient` objects as proof of color equality.

The browser defaults to installed Windows Edge; `BROWSER_EXECUTABLE` may select another installed Chromium executable. For a resumed batch, `TAX_CASE_PREFIX` can filter case names and `TAX_EXPECTED_CASES` must state the exact batch count. A subset is evidence only for that subset. The September 7 run used 144 initial cases and 96 additional cases; the first 144 source templates and chart specifications were verified byte-identical after extending the harness.

Generated Python, reference HTML, screenshots, binaries and real-workbook evidence stay under ignored `build/`. Do not place customer workbooks, company names, identifiers or reports in fixtures. The oracle establishes covered historical behavior, not independent accounting correctness or original PPTX parity.

## Literal narrative regression

After generating a fresh synthetic package with `tests/native-report-smoke.pro`, run `node tests/tax-report-oracle/text.mjs OUTPUT_ROOT [SCREENSHOT_DIRECTORY]`. This separate browser test requires the script-like narrative to remain visible text, rejects execution/network/JavaScript failures, and checks that the score and radar charts still initialize. Its intentional escaping correction is distinct from the ordinary 96-case historical-template comparison.