---
version: 1
slug: "app-analysisresultwidget-cpp"
primary_target: "app/analysisresultwidget.cpp"
related_targets: ["app/readingview.h","app/readingview.cpp","app/analysisresultwidget.h","app/analysisworkspace.cpp","app/businessanalysiscontroller.cpp","app/styles.qss","tests/reading-view-test.cpp"]
---

# Financial analysis result and export

Mode: Read for the complete financial/tax narrative, Operate for return, privacy, modes, thumbnails and exports. The user approved the 2026-10-10 reference redesign with “确认这套方案”. The earlier reading-plan approval “好的我确认” remains historical evidence.

Authority: [financial-review-20261010.md](financial-review-20261010.md) is the scoped financial override of this earlier brief and the root anti-dashboard rules. Preserve other modules and the historical records below. Current work is linked to [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45): remove stale brief/auto-export descriptions and record the shipped reference flow, without changing report values, rules or original templates.

## Direction contract

THESIS: Read continuous, complete original financial and tax findings above fixed report selection, preserving every source value and conclusion.
OWN-WORLD: The user's pinned white native reference: red rounded return, deep-blue company/period text, white full-width reader, six genuine thumbnails, green financial/orange tax exports. Keep Microsoft YaHei UI and native reading/keyboard behavior; darkened text and action backgrounds meet the confirmed normal-text contrast floor (4.5:1).
STORY: Import validation automatically fills source metrics on the homepage. Its single “出具财税分析报告” action analyzes and goes directly here, without automatic export or an old brief button. Read original narrative; select 图文模式 (HTML) or PPT 模式 (PPTX) and a real thumbnail; export financial or tax independently. Return preserves parsed data and reading position for unchanged analysis.
FIRST VIEWPORT: Company/period/back/default-checked privacy header, full-width independently scrollable financial+tax narrative, fixed mode/six-thumbnail/export controls. This instance sets `ReadingView.fullWidth=true`; the shared default elsewhere remains about 840px. Current native main window supports 1248×828 minimum and 1360×860; no new mobile or smaller-size contract.
FORM: Code-led reproduction of user references, not a new concept, seed, comp or global visual world. Existing HTML/PPT templates and full finding descriptions remain the evidence.
FINISH: Native capture batches used 2/2. Round 1 disposition: fix, six issues. Round 2 VERDICT disposition: ship, only for those six resolved fixes; not production/product, pixel-parity or report-parity acceptance. No new captures/renders or web detector in this documentation pass.

Evidence: `app/analysisresultwidget.cpp`, `app/analysisworkspace.cpp`, `app/readingview.cpp`, `app/styles.qss` and `app/assets/report-previews/provenance.json`. CWTJ_ZB/CWZT_RESULT and SWTJ_ZB/SWFX_RESULT still supply original conclusions and details. Earlier Issue #13/#15 evidence remains below; no tax rule changes.

## Current implementation · 2026-10-10

- Header privacy is checked by default and synchronized with the homepage. Only display/export copies are masked; parsed company data and the immutable analysis snapshot remain unchanged.
- Continuous text includes financial advantages, risks/challenges, advice and comprehensive analysis, followed by tax score, conclusion and complete risk/advantage descriptions; no title-only replacement.
- Six exclusive genuine preview tiles are fixed beneath the reader. Mode switching uses the existing HTML and PPT theme options. PPT “多彩绚丽” cycles commercial/dark/red/green/white templates by page, not a sixth new template; HTML random is one illustrative outcome only.
- Green “生成财务状况分析报告” and orange “生成税务风险评估报告” invoke separate single-report exports, then open the file with the default program; repeated exports and “再次打开报告” remain. Busy state locks choices and actions. Share is explicitly disabled and unimplemented.
- Native reading tools, literal find, copy, scoped shortcuts, zoom and same-document continuity remain; the financial instance is full-width. Parameter changes invalidate analysis/export only, retaining parsed preview and animation; replacement input restores presets and clears prior data.
- Twelve anonymized non-AI report rasters retain source hashes/render provenance. They illustrate existing themes, not all report pages or compatibility acceptance.

## Current evidence limits · 2026-10-10

Final existing native captures: `.impeccable/review/financial-review/desktop-empty-1248.png`, `desktop-imported-1248.png`, `desktop-results-html-1248.png`, `desktop-results-ppt-1248.png`, `wide-imported-1360.png` and `wide-results-ppt-1360.png`. Two batches consumed 2/2; round-one fix (six issues), round-two VERDICT ship scoped to all six resolved fixes. The earlier 2026-09 reading-stage pending acceptance below is preserved as dated evidence, not a veto on the current scoped verdict or a retroactively passed stage.

Read existing `build/financial-controller-flow.log` (real anonymous workbook through the actual queued controller: 3 PASS), `build/financial-reading-tests.log` (10 PASS) and `build/financial-source-test.log` (source preview, final parameters, full findings, changed-source protection and invoice regression PASS). Parent confirms four real financial/tax HTML/PPTX exports, including mixed PPT, and final candidate package verification with packaged EXE health/integration checks passed. Detailed verification documents are owned by the parent; this does not imply production acceptance. This documenter did not compile, rerun, capture or render. Native Qt is not subject to the web detector; HTML/CSS sidecar snippets are not native evidence. No complete-product, production, exact-pixel, all-input or cross-format equivalence claim.

## Historical reading implementation · 2026-09-18

关联 [Issue #15](https://github.com/jmgim6276-arch/caishui-suiyue/issues/15)，沿用 Issue #13 的简报与导出基础。用户已确认[内置阅读方案](../../docs/in-app-reading-plan-20260918.md)。首批只接入财务分析简报；智能算税和文库保持原状，待财务样板试读确定密度后依方案推进。

- 原生 `ReadingView` 包装既有 `QTextBrowser`。正文 12pt、主章节 16.5pt、子标题 13.5pt，块行高 150%；主章节前后 26px／14px，子标题 20px／10px，段后 12px。正文控件在宽区按约 840px 居中，控件内边距 4px、文档边距 18px，最小高度 160px。保留白灰蓝、Microsoft YaHei UI、细边框和原文转义，无新增动画或栅格资产。
- 两个真实章节使用 financial／tax 锚点；跳转同时转移正文焦点与键盘光标。阅读区的 Ctrl+F 或“查找正文”打开查找行，普通文字查找支持 Enter／Shift+Enter、上一处／下一处、两端循环和无匹配提示；单个临时高亮不修改正文，复制保留原内容。Esc 关闭、清空查询并将焦点还给正文；阅读区外快捷键不被接管。
- 字号按 10% 步进在 80%–200% 间变化，百分比按钮恢复 100%；标题、正文与段落间距一同缩放，尽量保持所在段落。只有 `reading/zoomPercent` 本机偏好落盘，正文、查询词和分析标识不持久化。
- 同一非空分析标识且原始 HTML 完全相同不重建文档，保持阅读位置与当前查找；标识或内容改变则回顶部、关闭查找并清除高亮。业务工作区仍拥有结果失效与导出授权。
- 结果页外层布局只测量活动页，隐藏上传页的最小尺寸及 height-for-width 不再撑高简报。正文是主要滚动区，工具与导出独立布局；没有推广为其他模块滚动重构。财务／税务导出渲染器、类型、格式、主题与打开行为保持原链路。

## Historical functional evidence and pending acceptance · 2026-09-18

证据目录：`build/brief-reading-20260918/`。`reading-view-test/test.log`、`test-1.25.log`、`test-1.5.log` 各为 10 PASS，包含初始化／清理；测试采用主程序的 Fusion 风格和 HighDpiPixmaps，覆盖原文与数值保留、查找与复制、快捷键作用域、字号边界与恢复、同文档保位／新标识重置、章节跳转、空短文、1000 段合成长文，以及 1120×720／1360×860 和最小窗口超长合成企业名的几何。打开查找并缩放至 200% 时，测试确认外层不出现额外纵向滚动、导出按钮可见。1.25／1.5 为 `QT_SCALE_FACTOR` 测试配置，不能代替 Windows 显示设置或 DPI 的视觉验收。此前一次 1.25 快捷键测试因窗口显示事件尚未处理而失败；调整测试事件顺序后，同版本三种配置全部复跑通过，产品代码未因此改动。

同目录 `analysis-result-flow-test/test.log` 与 `analysis-workspace-state-test/test.log` 保留既有流程回归的 PASS 输出；父代理记录原生进程均退出 0，PowerShell 将 qInfo 的 stderr 包装为 `NativeCommandError`，不应据此将成功输出误报为测试失败。本 documenter 读取证据，未重跑。完整 `business_engine + account_client + account_local_rehearsal` 业务／账号版 0.3.2.918 编译退出 0；5519 个依赖文件已逐文件核验复制，独立程序健康检查退出 0，旧入口保留。具体路径与清单见[首批实施记录](../../docs/brief-reading-20260918.md)。这不代表已运行新的完整分析／导出流程，也不替代财税输出等价验收。

当前尚待用户试读确定阅读密度，以及获得额外两轮视觉复核授权。结果页在[2026-09-11 流程记录](../../docs/analysis-result-flow-20260911.md)已使用两轮自动视觉检查，预算不因阅读视图抽取或本次文档交接重置；追加两轮已询问但尚未收到答复。本轮未捕获新截图、未运行 detector，不能声明新阅读界面视觉通过或交付完成。Windows Qt 不适用 web/iOS/Android 平台归类；HTML/CSS sidecar 只作外观预览，不作为 Qt 原生渲染证据。
