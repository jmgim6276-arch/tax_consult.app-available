---
version: 1
slug: "app-analysisresultwidget-cpp"
primary_target: "app/analysisresultwidget.cpp"
related_targets: ["app/readingview.h","app/readingview.cpp","app/analysisresultwidget.h","app/analysisworkspace.cpp","app/businessanalysiscontroller.cpp","app/styles.qss","tests/reading-view-test.cpp"]
---

# Financial analysis result and export

2026-09-20 / Issue #24: add the income-detail chapter in the same table grammar. Show all 24 existing income fields with source column semantics, independent units and value states; explicitly label cumulative comparisons. No new visual identity or report theme. Runtime and pending visual evidence: `docs/financial-income-details-20260920.md`; budget remains 2/2, no new captures.

2026-09-20 / Issue #23: extend the existing Read surface with one balance-detail chapter, using three amount columns and source/change text below each item. Assets, liabilities and equity inherit the existing typography and reading controls. The Adapter owns source/value formatting and arithmetic; the widget only renders escaped text. Keep the system and report paths unchanged. Functional evidence and pending native visual acceptance: `docs/financial-balance-details-20260920.md`. No additional captures; shared budget remains exhausted at 2/2.

2026-09-20 extension: inherit the same native white/gray/blue surface. Add a key-metrics section before findings, with explicit units/source/missing reasons; preserve the reader when returning through the recent-success overview. Export actions add folder opening and cancellation. The export theme occupies a separate row so file actions remain reachable. Runtime and geometry evidence, limitations and the unchanged exhausted visual budget are recorded in `docs/recent-analysis-20260920.md`. No new screenshots or visual-pass claim.

Mode: Read. The financial brief is the reading surface; surrounding return, report selection and export controls retain their Operate role. The user approved the reading plan with “好的我确认”.

2026-09-20 / Issue #25: inherit this Read surface for rule evidence and internal amount links. Preserve selected finding text and source snapshots; show pending approval separately from behavior references. One new basis section and a bounded reading-back control retain cursor/paragraph position. Adjust only outer vertical margins to 18px to preserve minimum-window geometry with expanded search and long company names. Functional evidence and the separate rule-review candidates are recorded in `docs/financial-finding-basis-20260920.md`. Visual/finish acceptance remains pending at 2/2; no new capture or pass claim.

## Direction contract

THESIS: Let the user read, locate and copy the existing financial and tax findings before generating a chosen detailed report; preserve every source-derived value and conclusion.
OWN-WORLD: Preserve the application's white/gray/blue Qt Widgets system, native fields, typography and focus states.
STORY: Upload and analyze; read financial and tax findings; select report type, format and its existing theme; generate and automatically open that file. Repeat exports from the same analysis.
FIRST VIEWPORT: Title and company/period at top; financial/tax section links, find and font-size tools above one scrollable brief, with a centered body width near 840px in wide workspaces. A compact export area remains below with type/format, relevant theme and primary Generate and Open action. Return to files remains visible. Tools wrap to two rows when space is limited.
FORM: Code-led extension, fixed by the user workflow and existing source summaries; seed not applicable to this specified extension. No new brand or report artwork.
FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

Evidence: CWTJ_ZB GetAdvJJMS/GetWeakJJMS/GetWeakYDJJMS and CWZT_RESULT; SWTJ_ZB GetZHFXZB and SWFX_RESULT. The supplied archive does not contain a complete standalone result-page UI class. Issue #13; no tax rule changes.

## Reading implementation · 2026-09-18

关联 [Issue #15](https://github.com/jmgim6276-arch/caishui-suiyue/issues/15)，沿用 Issue #13 的简报与导出基础。用户已确认[内置阅读方案](../../docs/in-app-reading-plan-20260918.md)。首批只接入财务分析简报；智能算税和文库保持原状，待财务样板试读确定密度后依方案推进。

- 原生 `ReadingView` 包装既有 `QTextBrowser`。正文 12pt、主章节 16.5pt、子标题 13.5pt，块行高 150%；主章节前后 26px／14px，子标题 20px／10px，段后 12px。正文控件在宽区按约 840px 居中，控件内边距 4px、文档边距 18px，最小高度 160px。保留白灰蓝、Microsoft YaHei UI、细边框和原文转义，无新增动画或栅格资产。
- 两个真实章节使用 financial／tax 锚点；跳转同时转移正文焦点与键盘光标。阅读区的 Ctrl+F 或“查找正文”打开查找行，普通文字查找支持 Enter／Shift+Enter、上一处／下一处、两端循环和无匹配提示；单个临时高亮不修改正文，复制保留原内容。Esc 关闭、清空查询并将焦点还给正文；阅读区外快捷键不被接管。
- 字号按 10% 步进在 80%–200% 间变化，百分比按钮恢复 100%；标题、正文与段落间距一同缩放，尽量保持所在段落。只有 `reading/zoomPercent` 本机偏好落盘，正文、查询词和分析标识不持久化。
- 同一非空分析标识且原始 HTML 完全相同不重建文档，保持阅读位置与当前查找；标识或内容改变则回顶部、关闭查找并清除高亮。业务工作区仍拥有结果失效与导出授权。
- 结果页外层布局只测量活动页，隐藏上传页的最小尺寸及 height-for-width 不再撑高简报。正文是主要滚动区，工具与导出独立布局；没有推广为其他模块滚动重构。财务／税务导出渲染器、类型、格式、主题与打开行为保持原链路。

## Functional evidence and pending acceptance

证据目录：`build/brief-reading-20260918/`。`reading-view-test/test.log`、`test-1.25.log`、`test-1.5.log` 各为 10 PASS，包含初始化／清理；测试采用主程序的 Fusion 风格和 HighDpiPixmaps，覆盖原文与数值保留、查找与复制、快捷键作用域、字号边界与恢复、同文档保位／新标识重置、章节跳转、空短文、1000 段合成长文，以及 1120×720／1360×860 和最小窗口超长合成企业名的几何。打开查找并缩放至 200% 时，测试确认外层不出现额外纵向滚动、导出按钮可见。1.25／1.5 为 `QT_SCALE_FACTOR` 测试配置，不能代替 Windows 显示设置或 DPI 的视觉验收。此前一次 1.25 快捷键测试因窗口显示事件尚未处理而失败；调整测试事件顺序后，同版本三种配置全部复跑通过，产品代码未因此改动。

同目录 `analysis-result-flow-test/test.log` 与 `analysis-workspace-state-test/test.log` 保留既有流程回归的 PASS 输出；父代理记录原生进程均退出 0，PowerShell 将 qInfo 的 stderr 包装为 `NativeCommandError`，不应据此将成功输出误报为测试失败。本 documenter 读取证据，未重跑。完整 `business_engine + account_client + account_local_rehearsal` 业务／账号版 0.3.2.918 编译退出 0；5519 个依赖文件已逐文件核验复制，独立程序健康检查退出 0，旧入口保留。具体路径与清单见[首批实施记录](../../docs/brief-reading-20260918.md)。这不代表已运行新的完整分析／导出流程，也不替代财税输出等价验收。

当前尚待用户试读确定阅读密度，以及获得额外两轮视觉复核授权。结果页在[2026-09-11 流程记录](../../docs/analysis-result-flow-20260911.md)已使用两轮自动视觉检查，预算不因阅读视图抽取或本次文档交接重置；追加两轮已询问但尚未收到答复。本轮未捕获新截图、未运行 detector，不能声明新阅读界面视觉通过或交付完成。Windows Qt 不适用 web/iOS/Android 平台归类；HTML/CSS sidecar 只作外观预览，不作为 Qt 原生渲染证据。
