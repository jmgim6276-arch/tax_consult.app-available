# Codebase Overview

## Scope

This repository is a recovered C++/Qt product slice, not yet a customer-ready application. The Qt desktop shell, Excel/text-PDF financial-statement paths, purchase/sales Excel invoice path, and independent Smart Tax workflow are buildable together. Account services, full report equivalence, installer packaging, and clean-Windows validation remain separate work.

## Active financial flow

1. `AnalysisWorkspace` collects one required financial workbook or text PDF and an optional supplemental file.
2. `BusinessAnalysisController` queues validation and generation away from the UI thread.
3. `LegacyBusinessAnalysisAdapter` checks explicit analysis context and invokes the legacy core.
4. `BusinessWorkbookReader` selects `CalamineProcessWorkbookReader` for XLS/XLSX or `PdfiumFinancialWorkbookReader` for text PDF. Both invoke isolated workers with versioned JSON requests, timeouts, correlation IDs, and resource limits.
5. `ParseCWTJ` reads the vendor-neutral `FinancialWorkbook` interface and produces one `CWBB` model.
6. `LegacyFinancialAnalysisEngine` runs the recovered `CWTJ_ZB` financial rules, while `SWTJ_ZB::GetZHFXZB` applies tax rules with industry, taxpayer-type, enterprise-size, and region context.
7. `AnalysisReportComposer` creates a renderer-neutral document from balances, income values, `CWZT_RESULT`, and `SWFX_RESULT`.
8. `NativeReportRenderer` writes financial/tax HTML and PPTX packages. Financial HTML passes the original data and findings to `HistoricalFinancialRenderer`; tax HTML uses `HistoricalTaxRenderer` with the same immutable business context. Both PPTX files still use the earlier generic composer. PDF remains an input format, not the requested report output.

The invoice flow intentionally has a narrower model: `InvoiceImportController` consumes one purchase and one sales XLS/XLSX, normalizes tax-platform headers and identities, summarizes invoices/counterparties/products/risks, and hands the result to `InvoiceReportRenderer`. It does not reuse the missing Python-based legacy workbook mutator.

The default build uses `UnavailableBusinessAnalysisAdapter` for file analysis, which returns an explicit unavailable result. Smart Tax calculations and reports run independently in that build.

The independent Smart Tax workflow is also registered in the default build. `SmartTaxWorkspace` owns scenario input, immutable request dispatch, stale-result rejection, and local HTML calculation slips. `SmartTaxEngine` exposes scenario metadata and structured results; `historicaltaxcalculations.*` isolates the recovered numerical functions from legacy dialogs, accounts, and global preferences. The current 52 scenarios and the archive's remaining migration work are recorded in [smart-tax-integration.md](smart-tax-integration.md). Two newly supplied report cores are connected through `SmartTaxReports`: one-level equity design and manual-balance closure analysis, with self-contained offline HTML. The shared report, restoration, and tabular Excel-reader dependencies are declared in `app/smarttaxreports.pri` for both build variants. `SmartTaxRestoration` hosts complete source-derived dialog, table and worker calculations; `SmartTaxTabularIo` handles typed row import and CSV output without changing the financial parser. Current detail coverage and limitations are in [smart-tax-restoration-20260908.md](smart-tax-restoration-20260908.md). This adds executable calculations and reports, not full recovery of all archived dialogs.

## Main modules

| Path | Role |
| --- | --- |
| `app/` | Qt entry point, module catalog, workflows, Adapter/controller boundary, native report renderer |
| `app/librarycatalog.*`, `app/libraryworkspace.*`, `app/library.pri` | External local resource index, document browsing/open/copy, in-app HTML reader and external PDF opening; missing articles remain explicit, and scenario links preserve Smart Tax input |
| `scripts/migrate-original-library.py` | Read-only import of original document folders and library metadata; preserves file hashes, original archives and categories without importing account data |
| `app/smarttaxworkspace.*`, `app/smarttaxengine.*`, `app/historicaltaxcalculations.*` | Scenario inputs, immutable calculation requests, validation and recovered numerical functions |
| `app/smarttaxreports.*`, `app/historicalequitysource.*`, `app/historicalclosuresource.*`, `app/historicalsmarttaxsupport.*` | Equity/closure report validation, supplied original templates and narrow formatting helpers; shared dependencies in `smarttaxreports.pri` |
| `app/financialworkbook.*` | Vendor-neutral workbook model and reader Interface |
| `app/calamineprocessworkbookreader.*` | QProcess Adapter for the isolated parser worker |
| `excel-parser/` | Rust/Calamine XLS/XLSX worker and resource-limit preflight |
| `app/businessworkbookreader.*` | Financial input dispatcher shared by validation and generation |
| `app/pdfiumfinancialworkbookreader.*` | QProcess Adapter that restores spatial PDF text as a workbook |
| `pdf-parser/` | Qt console worker that dynamically loads the PDFium C API |
| `app/invoiceimportcontroller.*` | Native purchase/sales invoice importer, normalizer and summary model |
| `app/invoicereportrenderer.*` | No-Python invoice HTML/PPTX renderer |
| `parsecwtj.*` | Excel financial-statement parsing |
| `cwtjbase.*` | Financial-statement domain model |
| `cwtjzb.*`, `cwtjms.*` | Recovered financial-analysis rules and narrative support |
| `swtjzb.*` | Tax-risk scoring and findings |
| `app/legacyfinancialanalysisengine.*` | Compatibility boundary that converts `CWTJ_ZB` output to `CWZT_RESULT` |
| `app/analysisreportcomposer.*` | Renderer-neutral report rows, indicators, and findings |
| `app/nativereportrenderer.*` | HTML/PPTX package orchestration and generic PPT content |
| `app/historicalfinancialsource.*` | Archived financial template, chart branches, wording and calculations with an adapted output boundary |
| `app/historicaltaxsource.*`, `app/historicaltaxrenderer.*` | Original tax template, chart branches and score presentation with explicit business context |
| `app/historicalfinancialrenderer.*`, `app/historicalhtmlrenderer.*`, `app/historicalchartcompiler.*` | Restricted native conversion and shared offline HTML resources; tax pages also retain original Chart.js programs |
| `app/nativepresentationwriter.*` | Editable native OOXML tables, text and charts; original PPT templates remain pending |
| `analysishelpers.*` | Minimal date, numeric, and logging helpers for the active financial build |
| `parsecwtjpdf.*` | Legacy Poppler-based financial PDF parser; retained as evidence, not in the active build |
| `cjxxtj.*` | Legacy invoice analysis/report code; retained as evidence and not used by the new native importer |
| `func.*`, `tlsset.h` | Broad legacy utilities and shared structures; not linked into the active financial build |
| Local reference: `财报分析相关代码.zip` | 16 preserved historical/model/report source files, including the original `cwtjdccw.*` and `cwtjdcsw.*` generators; kept locally, excluded from the stage snapshot, and not required by the active build |

## Dependency boundary

The active business build requires Qt Core/Gui/Widgets/PrintSupport, the separately built Calamine worker, and an adjacent PDFium DLL loaded only by the PDF worker. The UI executable never links Rust, Calamine, or PDFium ABI types: the process boundary is the stable Seam, and JSON is its Interface. The active build contains neither LibXL nor an embedded Python runtime. The recovered `cwtjzb.cpp` was adapted to the narrow `analysishelpers.*` dependency and does not pull the broad `func.*` cluster into the product.

The inactive legacy paths still refer to Poppler Qt5, CPython/openpyxl/pyecharts, `md5.h`, `aes256.h`, `base64.h`, `countctrl.h`, and possibly an internal `ForQTNew.dll` interface. They remain evidence only; do not replace missing security or licensing components with stubs.

## Report fidelity boundary

Financial HTML stage 1 is active as of 2026-09-07: the original financial generator's template, text, tables, chart branches and six themes are preserved through a restricted C++ chart compiler. The source no longer writes or executes Python. Its original random choices remain in the product. Public ECharts/theme/font assets are embedded as Qt resources and written beside the HTML for offline rendering; provenance and licenses are included in app/report-assets.

The local oracle compared 48 synthetic combinations with identical input, business context, theme and controlled random choices. Archived/adapted chart notation and HTML templates matched; chart options matched actual pyecharts 2.0.8 serialization, with only bounded word-cloud RGB randomness normalized. Nine representative chart fixtures are retained in tests/report-oracle. Six real-sample theme outputs initialized all 11 charts offline without JavaScript errors, and their tax scores remained 72. See [stage 1 evidence and known original quirks](original-financial-html-20260907.md).

This does not certify every accounting rule or full-product equivalence. Tax HTML stage 2 now preserves the original tax layout and six themes. Its 240 synthetic cases cover 1,116 ECharts instances with zero option differences, independent Python f-string/Chart.js browser comparisons, zero/negative values, annual periods and yuan/wan-yuan inputs. The real-workbook six-theme outputs all score 72. See [stage 2 evidence](original-tax-html-20260907.md); the user accepted this scope on 2026-09-08. Both PPTX outputs still use the earlier generic layout, so original PPT templates and strict HTML/PPTX content parity remain pending. The financial HTML's restored quick-ratio formula also exposes a known difference from the generic PPT table. Do not describe the package as fully restored or its formats as fully equivalent. Follow [the staged restoration plan](original-report-restoration-plan.md).

## Design constraints

- Parsing produces period-qualified financial data; it does not decide risk.
- Tax rules receive explicit business context; missing context is an error.
- Report rendering consumes structured findings and includes a non-determinative disclaimer.
- UI state communicates only through the Adapter interface and rejects stale request IDs.
- Credentials, local SDK paths, and customer data stay outside Git.

## Evidence boundary

On 2026-09-04 the validation host compiled the Rust/Calamine worker from source and exercised a supplied anonymized single-workbook sample containing four financial sheets through `Calamine -> ParseCWTJ -> CWTJ_ZB/SWTJ_ZB -> AnalysisReportComposer -> HTML/PDF`. The same source data was emitted as a text PDF and read back through `PDFium -> FinancialWorkbook -> ParseCWTJ`; a supplied purchase/sales pair also passed the native invoice import and report path. Report unit labels such as `元至角分` are normalized before legacy rules run, preventing 10,000-fold narrative amount errors. Generated PDFs were rendered and inspected for Chinese text, spacing, tables, charts, findings, and disclaimers.

This is not proof that arbitrary customer workbooks parse correctly or that full historical report parity is complete. At least 10 additional anonymized Kingdee, Yunzhangfang, and legacy XLS samples still need accounting-approved expected manifests; the real-workbook accounting baseline still needs a reviewed fact/rule-ID oracle in addition to the completed synthetic financial-chart oracle; and the signed installer still needs clean-Windows testing. See `docs/excel-parser-migration-gate.md`, `docs/report-parity.md`, and `docs/build-windows.md`.
