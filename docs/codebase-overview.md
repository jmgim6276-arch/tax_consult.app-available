# Codebase Overview

Report-center Word extension (2026-10-27): `IntegratedReportGenerator::Publish` branches by frozen request format after the existing confirmation/authorization/snapshot checks. Private `integratedwordrenderer.*` discovers installed Edge, collects the already generated inline chapters using `report-center-word.js`, and calls `reportwordwriter.*` for native OOXML; `reportword.pri` owns the build registrations. No financial parser or calculation path is added. See [implementation and validation boundaries](report-center-word-20261027.md).

## Scope

This repository is a recovered C++/Qt product slice, not yet a customer-ready application. The Qt desktop shell, Excel/text-PDF financial-statement paths, purchase/sales Excel invoice path, and independent Smart Tax workflow are buildable together. The independent Django account backend implements phase B's manual account/entitlement operations and device/session API. The separate phase C account build implements desktop activation/login, WinHTTP, DPAPI and five-module authorization; 32 integrated checks include local financial HTML/PPTX exports. See [phase B](backend-phase-b-20260914.md) and [phase C](desktop-account-phase-c-20260914.md) for verified scope. Production deployment, capacity acceptance, full report equivalence, signed release packaging, and clean-Windows validation remain open. The [30,000-account local capacity precheck](backend-capacity-20260914.md) did not meet full-device targets. The local-source auto-update rehearsal was confirmed successful by the user on 2026-09-14; its installed version and evidence remain in [phase A](auto-update-phase-a-20260914.md). This does not establish production or clean-Windows readiness.

## Active financial flow

1. `AnalysisWorkspace` collects one required financial workbook or text PDF and an optional supplemental file.
2. `BusinessAnalysisController` queues validation, brief analysis, and selected export away from the UI thread.
3. `LegacyBusinessAnalysisAdapter` checks explicit analysis context and invokes the legacy core.
4. `BusinessWorkbookReader` selects `CalamineProcessWorkbookReader` for XLS/XLSX or `PdfiumFinancialWorkbookReader` for text PDF. Both invoke isolated workers with versioned JSON requests, timeouts, correlation IDs, and resource limits.
5. `ParseCWTJ` reads the vendor-neutral `FinancialWorkbook` interface and produces one `CWBB` model.
6. `LegacyFinancialAnalysisEngine` runs the recovered `CWTJ_ZB` financial rules, while `SWTJ_ZB::GetZHFXZB` applies tax rules with industry, taxpayer-type, enterprise-size, and region context.
7. Validation returns source-derived dashboard values before review through the Controller. Parameter edits invalidate the completed analysis without clearing or recalculating that preview. `LegacyBusinessAnalysisAdapter::Review` caches the model/context and both source-rule results under an analysis ID; the single financial report entrance opens `AnalysisResultWidget` with complete financial/tax narratives and visual appearance selection. It does not automatically export HTML. `AnalysisReportComposer` supplies company/period metadata and renderer-neutral documents; invoice inline previews retain their separate existing flow.
8. The user selects financial/tax, HTML/PPTX and the relevant appearance. `Export` checks the analysis ID and passes `ReportOutputSelection` to `NativeReportRenderer`, which writes only that selected report. `AnalysisWorkspace` opens its actual file URL through the default Windows application. Legacy package callers retain their four-file default. Financial HTML passes the original data and findings to `HistoricalFinancialRenderer`; tax HTML uses `HistoricalTaxRenderer` with the same immutable business context. Both PPTX files use `LegacyPresentationRenderer` when an explicit `legacy-ppt.ini` configuration is present, and the generic composer otherwise. Financial/tax PPT choices are independent immutable appearance fields. PDF remains an input format, not the requested report output.

The active `InvoiceReportRenderer::RenderOriginal` first creates the generic HTML/PPTX package, then replaces `发票分析报告.html` with the adapted original report. The full-report action opens that HTML; the accompanying PPTX retains generic content, without an original-PPTX parity claim. Same-file parameter edits preserve other choices, while replacing a completed analysis's file clears company context and stale previews.

The invoice flow accepts purchase and/or sales XLS/XLSX with an explicitly selected industry. `InvoiceImportController` retains original text alongside numeric values; `HistoricalInvoiceRenderer` adapts the original report through the existing HTML compiler. `InvoiceTurnoverPanel` runs the bundled Python standard-library worker and original XLSX template in an isolated process, rejecting cancelled/stale/unauthorized results. The batch page supports PDF merge/imposition via its PDF worker; full four-group restoration (R10), OFD, electronic invoicing and wage slips remain incomplete. The report center now owns one local input request and composes six full chapters using those existing engines. Its private generator freezes authorization/input identity, validates company/period metadata and publishes a single HTML with embedded assets and isolated original documents. It does not change the public Adapter interface or original analysis algorithms. Video courses have been removed. See [current composite-report stage](report-center-integrated-html-20261025.md); the [earlier navigation stage](REPORT_CENTER_INTEGRATION_20261018.md) remains historical evidence.

The default build uses `UnavailableBusinessAnalysisAdapter` for file analysis, which returns an explicit unavailable result. Smart Tax calculations and reports run independently in that build.

The independent Smart Tax workflow is also registered in the default build. `SmartTaxWorkspace` owns scenario input, immutable request dispatch, stale-result rejection, and local HTML calculation slips. `SmartTaxEngine` exposes scenario metadata and structured results; `historicaltaxcalculations.*` isolates the recovered numerical functions from legacy dialogs, accounts, and global preferences. The source-derived 52 scenarios and the archive's remaining migration work are recorded in [smart-tax-integration.md](smart-tax-integration.md). Two newly supplied report cores are connected through `SmartTaxReports`: one-level equity design and manual-balance closure analysis, with self-contained offline HTML. The shared report, restoration, and tabular Excel-reader dependencies are declared in `app/smarttaxreports.pri` for both build variants. `SmartTaxRestoration` hosts complete source-derived dialog, table and worker calculations; `SmartTaxTabularIo` handles typed row import and CSV output without changing the financial parser. Current detail coverage and limitations are in [smart-tax-restoration-20260908.md](smart-tax-restoration-20260908.md). This adds executable calculations and reports, not full recovery of all archived dialogs. The independently rebuilt monthly-payroll flow adds the 53rd scenario; its rule sources, integer-fen calculation boundary and acceptance are in [monthly-payroll-20260922.md](monthly-payroll-20260922.md).

## Main modules

The batch-payroll panel uses `BatchPlanningTable` for editable inputs, read-only structured outputs and text reveal, and `BatchPlanningWorkbook` for actual OOXML template/result export. The immutable engine result carries each person's five output values; the UI and workbook writer share that result. `SmartTaxTabularIo` retains XLS/XLSX/CSV import and existing CSV helpers. Its batch limit is 200, without increasing other scenarios' historical engine limits. See [batch-planning Qt contract](ui-redesign/BATCH_PLANNING_QT.md).

| Path | Role |
| --- | --- |
| `app/` | Qt entry point, module catalog, workflows, Adapter/controller boundary, native report renderer |
| `app/analysisreview.h`, `app/analysisresultwidget.*` | Source-derived in-app brief and report type/format selection; values cross the worker boundary without UI-owned tax calculations |
| `app/librarycatalog.*`, `app/libraryworkspace.*`, `app/library.pri` | External local resource index, title/category search, document browsing/open/copy, in-app HTML reader, optional in-app PDFium PDF reader, and external PDF opening; there is no full-text body index. Missing articles and authorization denial have distinct states; scenario links preserve Smart Tax input |
| `app/dialogs/sourceinfodialog.*`, `app/assets/smart-tax/source-info.json` | Read-only original source tooltips for two of five historical help entrances and explicit missing-resource states for three animation-only entrances; never used by calculations |
| `scripts/migrate-original-library.py` | Read-only import of original document folders and library metadata; preserves file hashes, original archives and categories without importing account data |
| `app/smarttaxworkspace.*`, `app/smarttaxengine.*`, `app/historicaltaxcalculations.*` | Scenario inputs, immutable calculation requests, validation and recovered numerical functions |
| `app/batchplanningtable.*`, `app/batchplanningworkbook.*` | Batch payroll ten-column Qt table, output text animation, and native OOXML template/result writer; no separate tax calculations |
| `app/smarttaxreports.*`, `app/historicalequitysource.*`, `app/historicalclosuresource.*`, `app/historicalsmarttaxsupport.*` | Equity/closure report validation, supplied original templates and narrow formatting helpers; shared dependencies in `smarttaxreports.pri` |
| `app/financialworkbook.*` | Vendor-neutral workbook model and reader Interface |
| `app/calamineprocessworkbookreader.*` | QProcess Adapter for the isolated parser worker |
| `excel-parser/` | Rust/Calamine XLS/XLSX worker and resource-limit preflight |
| `updater/` | Issue #10 standalone Windows x64 launcher/updater, signed per-file releases, HTTPS transport, activation locks and startup recovery; offline publisher stays off customer machines |
| `backend/` | Issue #10 independent Django account/entitlement service, internal operations admin, four-device transaction boundary and session lifecycle; stores no customer financial files, and is not bundled into the Windows app |
| `app/updateclient.*` | Background update status UI, direct-app shared lock and Qt/PPT startup self-test; activation is delegated to the launcher on the next start |
| `app/accountclient.*`, `app/accounttransport.*`, `app/accountstore.*`, `app/accountwidget.*` | Optional account build: session lifecycle, background WinHTTP, current-user DPAPI and account/device UI; account requests never receive financial inputs |
| `app/workauthorization.h` | Shared thread-safe, monotonic authorization deadline and module grants; controllers/workers and local resource entry points check before starting work |
| `app/businessworkbookreader.*` | Financial input dispatcher shared by validation and generation |
| `app/pdfiumfinancialworkbookreader.*` | QProcess Adapter that restores spatial PDF text as a workbook |
| `pdf-parser/` | Qt console worker that dynamically loads the PDFium C API |
| `app/invoiceimportcontroller.*` | Native purchase/sales invoice importer, normalizer and summary model |
| `app/invoicereportrenderer.*`, `app/historicalinvoicerenderer.*`, `app/historicalinvoicesource.*` | Original-invoice wrapper creates generic HTML/PPTX, then replaces HTML with the adapted original; PPTX remains generic |
| `app/reportcenterpage.h`, `app/integratedreportpage.h` | One native input form, manual shareholders and background generation/confirmation/publishing; no navigation to other workspaces |
| `app/integratedreportgenerator.h`, `app/integratedreportdocument.h` | Private request/draft/publish seam, original engine orchestration, eight-section outline/statuses and single-file HTML with isolated styles/scripts; phase-two cover/TOC and source-data appendix |
| `app/integratedreportblocks.h`, `app/historicalreportblocks.h` | Opt-in scoped markers and private summary/score extraction; default independent exports unchanged |
| `app/report-center-appendix.py`, `app/report-center-outline.js`, `app/report-center-document.css` | All-sheet source display through optional worker presentation, actual-heading numbering/TOC, approved A4 cover |
| `app/report-center-turnover.py`, `app/reportcenter.qrc` | Private HTML presenter calls unchanged shipped turnover grouping; does not invent opening/closing inventory or turnover days |
| `app/invoiceturnoverpanel.h`, `app/invoice-turnover-worker.py` | Isolated Python worker and original XLSX template for turnover export; stale/cancelled/unauthorized outputs are rejected |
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
| `app/nativepresentationwriter.*` | Editable native OOXML tables, text and charts for generic output |
| `app/historicaltaxpresentation.*`, `app/nativepresentationtemplate.*`, `app/historicaltax*chapter.*`, `app/historicaltax*chart.*` | Independent whole-tax-PPT candidate, assembling the original five templates with native charts and editable chapter content; not yet the product default. Evidence: [whole report](native-tax-presentation-20260922.md) |
| `app/assetdetailpagination.h` | Display-only asset-risk table pagination shared by the legacy and native renderers; preserves domain rows and uses a fixed-template layout profile, with actual WPS bounds checks |
| `app/legacypresentationrenderer.*`, `app/legacy-ppt/`, `app/legacy-ppt.pri` | Opt-in original financial/tax PPT generation through an isolated external Python process; five fixed styles and user-defined page-wise mixed color |
| `analysishelpers.*` | Minimal date, numeric, and logging helpers for the active financial build |
| `parsecwtjpdf.*` | Legacy Poppler-based financial PDF parser; retained as evidence, not in the active build |
| `cjxxtj.*` | Broad archived invoice implementation retained as evidence; active original HTML uses the adapted `app/historicalinvoicesource.*` through the native importer |
| `func.*`, `tlsset.h` | Broad legacy utilities and shared structures; not linked into the active financial build |
| Local reference: `财报分析相关代码.zip` | 16 preserved historical/model/report source files, including the original `cwtjdccw.*` and `cwtjdcsw.*` generators; kept locally, excluded from the stage snapshot, and not required by the active build |

## Dependency boundary

The active business build requires Qt Core/Gui/Widgets/PrintSupport, the separately built Calamine worker, and an adjacent PDFium DLL for the PDF worker. Financial PDF parsing retains its isolated worker and JSON process boundary. The document UI optionally loads the same adjacent PDFium DLL at runtime to render local library articles; this adds no link-time dependency, and a missing DLL preserves external PDF opening. The UI executable does not link Rust or Calamine. The active build has no LibXL or in-process CPython ABI dependency. Original PPT and turnover XLSX generation invoke isolated Python processes; turnover uses the standard-library worker plus the original workbook template. The ordinary build does not bundle that environment; dedicated customer/rehearsal packaging includes Python, its dependencies and the original templates under relative paths in each complete version directory. Financial/tax HTML, original-invoice HTML and Smart Tax keep their native runtime boundaries; turnover is the explicit Python exception. HTML-only export bypasses PPT configuration entirely. See [PPT reuse configuration](legacy-ppt-reuse-20260911.md) and [brief/export flow](analysis-result-flow-20260911.md). The recovered `cwtjzb.cpp` was adapted to the narrow `analysishelpers.*` dependency and does not pull the broad `func.*` cluster into the product.

The inactive legacy paths still refer to Poppler Qt5, CPython/openpyxl/pyecharts, `md5.h`, `aes256.h`, `base64.h`, `countctrl.h`, and possibly an internal `ForQTNew.dll` interface. They remain evidence only; do not replace missing security or licensing components with stubs.

The account variant adds Windows system libraries WinHTTP, Crypt32 and BCrypt, not a Qt TLS dependency. `CONFIG+=account_client` requires a fixed service origin; production requires HTTPS. Only the explicit local rehearsal accepts loopback HTTP. Default shell/business builds remain unauthenticated development builds. Authorization gates task entry without changing parsing or tax decisions; already exported files remain local and are not deleted on logout. The account verification main is a separate test executable, not a runtime bypass in the customer app.

## Report fidelity boundary

Financial HTML stage 1 is active as of 2026-09-07: the original financial generator's template, text, tables, chart branches and six themes are preserved through a restricted C++ chart compiler. The source no longer writes or executes Python. Its original random choices remain in the product. Public ECharts/theme/font assets are embedded as Qt resources and written beside the HTML for offline rendering; provenance and licenses are included in app/report-assets.

The local oracle compared 48 synthetic combinations with identical input, business context, theme and controlled random choices. Archived/adapted chart notation and HTML templates matched; chart options matched actual pyecharts 2.0.8 serialization, with only bounded word-cloud RGB randomness normalized. Nine representative chart fixtures are retained in tests/report-oracle. Six real-sample theme outputs initialized all 11 charts offline without JavaScript errors, and their tax scores remained 72. See [stage 1 evidence and known original quirks](original-financial-html-20260907.md).

This does not certify every accounting rule or full-product equivalence. Tax HTML stage 2 now preserves the original tax layout and six themes. Its 240 synthetic cases cover 1,116 ECharts instances with zero option differences, independent Python f-string/Chart.js browser comparisons, zero/negative values, annual periods and yuan/wan-yuan inputs. The real-workbook six-theme outputs all score 72. See [stage 2 evidence](original-tax-html-20260907.md); the user accepted this scope on 2026-09-08. The user accepted the local original-PPT reuse version on 2026-09-11, including five fixed templates per report and mixed color across pages. Commercial and mixed-color samples were opened in PowerPoint and all 40 pages of each pair were inspected; all five fixed styles passed generation/package checks. Strict HTML/PPTX content parity and full per-page inspection of every fixed style remain pending. The known quick-ratio difference applies to the unconfigured generic PPT table; the configured original generator uses its original formula. Do not describe the package as fully restored or its formats as fully equivalent. Follow [the staged restoration plan](original-report-restoration-plan.md).

## Design constraints

- Parsing produces period-qualified financial data; it does not decide risk.
- Tax rules receive explicit business context; missing context is an error.
- Report rendering consumes structured findings and includes a non-determinative disclaimer.
- UI state communicates only through the Adapter interface and rejects stale request IDs.
- Credentials, local SDK paths, and customer data stay outside Git.

## Evidence boundary

On 2026-09-04 the validation host compiled the Rust/Calamine worker from source and exercised a supplied anonymized single-workbook sample containing four financial sheets through `Calamine -> ParseCWTJ -> CWTJ_ZB/SWTJ_ZB -> AnalysisReportComposer -> HTML/PDF`. The same source data was emitted as a text PDF and read back through `PDFium -> FinancialWorkbook -> ParseCWTJ`; a supplied purchase/sales pair also passed the native invoice import and report path. Report unit labels such as `元至角分` are normalized before legacy rules run, preventing 10,000-fold narrative amount errors. Generated PDFs were rendered and inspected for Chinese text, spacing, tables, charts, findings, and disclaimers.

This is not proof that arbitrary customer workbooks parse correctly or that full historical report parity is complete. At least 10 additional anonymized Kingdee, Yunzhangfang, and legacy XLS samples still need accounting-approved expected manifests; the real-workbook accounting baseline still needs a reviewed fact/rule-ID oracle in addition to the completed synthetic financial-chart oracle; and the signed installer still needs clean-Windows testing. See `docs/excel-parser-migration-gate.md`, `docs/report-parity.md`, and `docs/build-windows.md`.

The customer feedback repair adds a presentation-only app/equityreportsection.h helper shared by financial HTML/PPT. It reads existing equity groups, supports the shareholder-equity label, and provides a missing-detail section with recognized totals. Parser models and tax rules remain unchanged. Installer PPT paths are now relative to the configuration file; see [repair evidence](customer-feedback-fix1-20260914.md).

2026-09-22 routing update: `ReportAppearance.pptTheme` is the shared fixed PPT preference (`reports/pptTheme`), separate from HTML. With adjacent `resources/ppt`, a tax-only explicit-theme export uses HistoricalTaxPresentation and the template overload of NativePresentationWriter. Financial and combined exports retain the configured legacy assembler until financial native chapters are complete. The current UI exposes five fixed styles and no mixed color, per the latest request. See [implementation and evidence](native-ppt-template-selection-20260922.md).

2026-09-22 `historicalfinancialassetschapter.*` adds an independently built financial key-assets chapter candidate (original pages 2–6): native editable content and Qt PNGs, with original data/wording comparisons. It is not wired into the financial product export; independent raster parity and dense-case layout remain pending. See [chapter evidence](native-financial-assets-chapter-20260922.md).


2026-09-22 QGZCHDlg: the Smart Tax home exposes a ModuleCatalog-registered annual planning dialog managed by MainWindow. Its reconstructed Designer form and request controller live in app/dialogs/ and reuse the existing annual-planning engine and taxcalculators. See [scope, missing auxiliary dialogs and verification](qgzch-dialog-migration-20260922.md).
