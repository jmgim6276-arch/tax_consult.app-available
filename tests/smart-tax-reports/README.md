# Original equity/closure report contract

Issue [#10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10). All 269 fixtures are synthetic. Normal application and Qt tests require neither the private source files nor Python.

Run `tests/run-smart-tax-test.ps1` with the project's Qt and MinGW roots. It checks the existing 12,309 numerical cases, all 52 scenario contracts, UI request lifecycle, and the original report fingerprints in `oracle.json`. The additional full-output/table cases and Excel-worker setup are documented in the [restoration tests](../smart-tax-restoration/README.md). It emits native reports/options under `build/smart-tax-test/report-oracle-output/` for optional browser verification.

## Regenerate the independent reference

1. Run `prepare-source.py <supplied-source-directory>` using developer Python. Four report files, original `cwtjbase.cpp` and archive `func.cpp` are SHA-256 pinned. It copies the four report files unchanged under ignored `build/smart-tax-reports/oracle/`, and extracts only used base/utility functions. Empty headers satisfy unused includes; they implement no business/account/security behavior. The test-only `GetFilePath` points at the harness directory.
2. Copy `original-harness.cpp` to that folder as `main.cpp`. Build a Qt Core/Gui, console, C++11 qmake application with `main.cpp cwtjgq.cpp cwtjzx.cpp base.cpp helpers.cpp`, UTF-8 compiler flags. Run it with `tests/smart-tax-reports/cases.json` and `build/smart-tax-reports/original-output` as the two arguments. It invokes each unchanged `GenerateReport()` and captures its actual Python script.
3. Run `capture-oracle.py` to fingerprint the original template and chart program. Only six-digit hex palette values in chart notation are normalized; the entire HTML template remains byte-comparable. No numbers, labels, branch outputs or fixed HTML colors are ignored.
4. Run `capture-python.py` in the existing development environment with **pyecharts 2.0.8**. It executes only the captured synthetic chart code and Python f-string, excluding the original file writer, to capture independent expanded HTML and ECharts options.
5. Run the Qt tests, then `node tests/smart-tax-reports/check-browser.cjs`. It uses existing developer Playwright/Acorn dependencies and installed Edge. Every HTML template and every chart option is compared. JavaScript callbacks are compared as syntax trees; random palette values alone are normalized. It opens each valid native report with HTTP(S) blocked and rejects missing charts, JavaScript errors or external requests.

Set `SYY_SKIP_CAPTURE=1` for the same data and browser checks without saving the five representative PNGs; default behavior is unchanged.

For a separate build configuration, `SYY_REPORT_ORACLE_PATH` selects its independently generated Qt fingerprint JSON. `capture-python.py <original-script-directory>` expands that configuration's original scripts, and `SYY_REPORT_REFERENCE_PATH`, `SYY_REPORT_OUTPUT_PATH` and `SYY_REPORT_BROWSER_OUTPUT_PATH` select the matching original, candidate and browser evidence directories. The defaults above remain the regular matrix.

`prepare-source.py --adapt` also reproduces the adapted source files under `app/`; inspect the diff before using it for a future source revision. Do not regenerate expected fingerprints from the adapted source or change originals to make a test pass.

The raw-source matrix includes zero totals to characterize the implementation. The user-facing engine rejects zero asset/liability totals, matching the original caller's supported path. Report parity establishes the covered original behavior, not independent legal/accounting correctness. Other archive functions and Excel/PDF autofill for this new closure form remain outside this test's scope.
