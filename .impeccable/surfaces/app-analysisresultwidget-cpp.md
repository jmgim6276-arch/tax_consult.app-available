---
version: 1
slug: "app-analysisresultwidget-cpp"
primary_target: "app/analysisresultwidget.cpp"
related_targets: ["app/readingview.h","app/readingview.cpp","app/analysisresultwidget.h","app/analysisdetailhtml.h","app/analysisbasishtml.h","app/analysisworkspace.cpp","app/businessanalysiscontroller.cpp","app/styles.qss","tests/reading-view-test.cpp"]
---

# Financial analysis result and export

Mode: Read. The financial brief is the reading surface; surrounding return, report selection and export controls retain their Operate role. The user approved the reading plan with “好的我确认”. This record merges the implemented local extension into the incumbent Qt system; the unrelated account-page review remains unchanged.

## Direction contract

THESIS: Let the user read, locate and copy existing values and financial/tax findings before exporting; preserve every source-derived value and conclusion.
OWN-WORLD: Preserve the application's white/gray/blue Qt Widgets system, native fields, typography and focus states.
STORY: Upload and analyze; read and inspect values and findings; select report type, format and its existing theme; generate and automatically open that file. Repeat exports from the same analysis.
FIRST VIEWPORT: Title, company/period and request context at top; six section links, reading back, find and font-size tools above one primary scrolling brief, centered near 840px in wide workspaces. Compact export follows: title and secondary file actions; type/format and primary Generate and Open; relevant theme; status. Return to files remains visible. Tools wrap to two rows when space is limited. The minimum balance view must expose a complete first item/amount row; this remains an unresolved finish finding.
FORM: Code-led local extension, fixed by the user workflow and existing source summaries. Seed, approved comp, raster assets and pixel-diff comparison are not required for this specified extension. No new brand or report artwork.
FINISH: Record the native review verdict and its limits; unresolved findings remain unfinished. Any future shipping raster requires provenance; none was added here.

Original evidence: CWTJ_ZB GetAdvJJMS/GetWeakJJMS/GetWeakYDJJMS and CWZT_RESULT; SWTJ_ZB GetZHFXZB and SWFX_RESULT. The supplied archive does not contain a complete standalone result-page UI class. Foundation: [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13). No tax rule changes.

## Implemented extension · 2026-09-20

- [Issue #23](https://github.com/jmgim6276-arch/caishui-suiyue/issues/23): asset, liability and equity detail preserves source values, independent units and value states. Three table columns contain item, source-defined comparison amount and current amount; difference/change and both sources occupy a full-width row below each item. See [balance detail](../../docs/financial-balance-details-20260920.md).
- [Issue #24](https://github.com/jmgim6276-arch/caishui-suiyue/issues/24): all 24 existing income fields inherit that grammar, source column semantics and cumulative-comparison caveats. A single income section omits its redundant subsection heading while retaining period, unit, comparison description and column labels. See [income detail](../../docs/financial-income-details-20260920.md).
- [Issue #25](https://github.com/jmgim6276-arch/caishui-suiyue/issues/25): findings, recommendations and metrics link to basis entries, then to internal amount anchors. Basis text distinguishes behavior references, confirmed amount links, approval status and remaining gaps. A source-code reference is not regulatory approval. See [finding basis](../../docs/financial-finding-basis-20260920.md).
- The preceding [recent-analysis extension](../../docs/recent-analysis-20260920.md) adds key metrics and a route back from the immutable recent-success overview. Units, basis, sources and unavailable reasons remain explicit. Export adds folder opening and cancellation while keeping the existing report renderers.

The Adapter owns source/value formatting and arithmetic. Widgets render escaped text; missing amounts are not changed to zero, source units and columns are not reinterpreted, and pending approval stays pending.

## Current reading and export implementation

- Native `ReadingView` wraps `QTextBrowser`: Microsoft YaHei UI, 12pt body, 16.5pt chapter, 13.5pt subsection, 150% line height. Paragraph bottom space is 12px; chapter margins 26px/14px and subsection margins 20px/10px scale with text. The first block loses its top margin. The body control centers near 840px with 4px padding, 18px document margin and minimum height 160px. Long text wraps at words or within words when needed. Minimum height describes implementation, not visual acceptance.
- Six buttons are “关键指标 / 财务分析 / 资产负债明细 / 收入利润明细 / 依据 / 税务分析”, mapped to metrics/financial/balance/income/basis/tax. Chapter and evidence jumps move body focus and keyboard cursor; only relative fragment links are accepted. Up to 32 jump origins retain cursor/selection, top paragraph offset and horizontal position. “返回阅读位置” or reading-scoped Alt+Left restores these; empty history disables the control.
- Reading-scoped Ctrl+F or “查找正文” opens the labeled query row. Literal text/amount search supports Enter/Shift+Enter, previous/next, end wrapping and no-match feedback. A single temporary yellow highlight changes no content; copying keeps the original. Active matches are revealed after zoom and completed rich-text reflow. Explicit navigation or document replacement invalidates queued reveals. Esc clears/closes find and restores body focus; shortcuts do not capture other workspace controls.
- Zoom changes in 10% steps from 80% to 200%, with 100% reset and disabled limit controls. It scales body, headings and spacing, preserving the nearby paragraph without a match and the active match when present. Only `reading/zoomPercent` persists. Identical nonempty analysis identity plus identical original HTML retain document, reading location, query and back history; changed identity/content resets them. Business invalidation and export authorization remain unchanged.
- Result margins are 32px horizontally/18px vertically, with 12px spacing. Only the active outer page contributes layout size. Navigation and tools split into two rows when their combined widths do not fit; query controls and status form a separate group. The body is the primary scrolling region.
- Export padding is 18px horizontally/12px vertically with 8px row spacing. Title and secondary actions share the first row; type/format and Generate/Open share the second; theme and status each follow. Success reveals “再次打开报告” and “打开所在文件夹”. Busy state disables selectors, theme, return and file actions, shows “正在生成…” and enables visible “取消本次导出”. Status, theme preferences and automatic opening retain the existing report chain.

## Combined native review · 2026-09-20

The user explicitly authorized “批准追加两轮，统一复核 #23#25”, covering the combined #23–25 result surface after the historical two rounds. Both additional rounds are now used, four total; this does not authorize account-page review. Authoritative record: [financial visual review](../../docs/financial-visual-review-20260920.md).

Additional round 1 / total round 3 opened 13 valid native Windows captures and returned `fix` in `build/financial-visual/review-round1.md`: lost search destination after zoom, excess export/control height, horizontal overflow in long sources, duplicate income hierarchy and stale design records.

Additional round 2 / total round 4 rechecked 13 corrected native captures. Search visibility, wrapping and duplicate income headings are resolved. Reading-space correction is partial: minimum balance body height increased by 44px and outer scrolling was eliminated, but `minimum-long-balance-native.png` still ends at “流动资产” without a complete first item/amount row. Final disposition remains `fix`. The observed 302px body is not a design-system target or accepted craft limit.

Next proposed correction: compact the balance chapter period/unit/comparison introduction while preserving source semantics and caveats; first add a no-screenshot assertion for a complete first item/amount row in the viewport. Further visual correction review requires additional user authorization because both extra rounds are exhausted. This documentation step runs no captures, rendering, detectors or runtime tests.

Corrected native reading tests report 13 PASS at default, 1.25 and 1.5 Qt scales. Native MainWindow geometry using real Adapter synthetic fixtures covers 13 cases with no outer vertical/body horizontal overflow and fully visible active matches. These functional/geometry checks do not prove the unresolved first-row criterion. Earlier offscreen geometry remains historical evidence, not native visual acceptance.

Original Windows system DPI is 96 and original DPR is 1. Supplemental 1.25/1.5 are `QT_SCALE_FACTOR`, not changed Windows OS display settings. This is combined #23–25 QA, not full-product, installer or Windows OS 125%/150% acceptance. No web detector was used. Sidecar HTML/CSS cannot validate native Qt rendering. User reading-density trial and the separate account-page `fix` remain pending.

## Historical evidence · 2026-09-18

The initial reading implementation followed [Issue #15](https://github.com/jmgim6276-arch/caishui-suiyue/issues/15) and the [approved reading plan](../../docs/in-app-reading-plan-20260918.md). It initially had two financial/tax chapters; the six-chapter implementation above supersedes that navigation. Smart tax and library reading remain outside this first integration. The following checks preserve their original date and scope; they do not establish visual acceptance of the expanded detail surface.

证据目录：`build/brief-reading-20260918/`。`reading-view-test/test.log`、`test-1.25.log`、`test-1.5.log` 各为 10 PASS，包含初始化／清理；测试采用主程序的 Fusion 风格和 HighDpiPixmaps，覆盖原文与数值保留、查找与复制、快捷键作用域、字号边界与恢复、同文档保位／新标识重置、章节跳转、空短文、1000 段合成长文，以及 1120×720／1360×860 和最小窗口超长合成企业名的几何。打开查找并缩放至 200% 时，测试确认外层不出现额外纵向滚动、导出按钮可见。1.25／1.5 为 `QT_SCALE_FACTOR` 测试配置，不能代替 Windows 显示设置或 DPI 的视觉验收。此前一次 1.25 快捷键测试因窗口显示事件尚未处理而失败；调整测试事件顺序后，同版本三种配置全部复跑通过，产品代码未因此改动。

同目录 `analysis-result-flow-test/test.log` 与 `analysis-workspace-state-test/test.log` 保留既有流程回归的 PASS 输出；父代理记录原生进程均退出 0，PowerShell 将 qInfo 的 stderr 包装为 `NativeCommandError`，不应据此将成功输出误报为测试失败。本 documenter 读取证据，未重跑。完整 `business_engine + account_client + account_local_rehearsal` 业务／账号版 0.3.2.918 编译退出 0；5519 个依赖文件已逐文件核验复制，独立程序健康检查退出 0，旧入口保留。具体路径与清单见[首批实施记录](../../docs/brief-reading-20260918.md)。这不代表已运行新的完整分析／导出流程，也不替代财税输出等价验收。
