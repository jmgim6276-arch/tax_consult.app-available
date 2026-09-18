# APP 分析简报与按需导出

阶段记录：本页保留 2026-09-11 简报/导出实现和当时的交付证据。当前安装入口与自动更新验收统一见[A 阶段记录](auto-update-phase-a-20260914.md)；更新成功不扩张本页原有业务验收范围。

2026-09-11，关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。用户要求上传并分析后先在 APP 看简报，再选择财务／税务、HTML／PPTX，生成后直接打开文件。

## 当前流程

1. 在财务报表分析中选择本轮四项业务参数，上传资产负债表和利润表，校验通过后点击“生成报告”。
2. APP 进入“分析简报”，显示企业、期间、参数、财务优势／问题／建议／结论，以及税务评分和需关注事项。此时不生成详细报告文件，也不启动 PPT 环境。
3. 在页面下方选择报告类型、文件格式和对应主题，点击“生成并打开”。一次只生成所选的一份 HTML 或 PPTX；HTML 的本地 `assets` 同时保存。
4. HTML 调用 Windows 默认浏览器，PPTX 调用默认演示文稿程序。完成后可“再次打开报告”，也可在同一简报上继续生成其他类型、格式或主题。

“返回文件”保留当前分析；文件和业务参数变化使旧分析失效，下一家企业须重新确认参数。主题是独立保存的外观偏好，分析后换主题不重新运行财税规则。生成期间选择和重复生成被锁定；失败后保留简报供重试。系统未能打开文件时显示关联程序检查提示，并提供再次打开入口。

## 源码复用与边界

提供的财报源码归档包含 16 个历史模型／规则／报告文件，没有完整独立的简报页面 UI 类。新页面复用原 `CWTJ_ZB` 的 `GetAdvJJMS`、`GetWeakJJMS`、`GetWeakYDJJMS`、`GetEnding` 输出，由既有 `CWZT_RESULT` 承接；税务简报直接使用 `SWTJ_ZB::GetZHFXZB` 的 `SWFX_RESULT`。没有新写评分或改动原规则措辞。

`LegacyBusinessAnalysisAdapter::Review` 缓存财务模型、两类规则结果及业务上下文，返回带分析标识的 `AnalysisSummary`。`Export` 校验标识和选择后使用同一份结果；单独保存的财务模型和上下文不会被发票模块的校验覆盖。`AnalysisResultWidget` 负责简报与选项，`AnalysisWorkspace` 管理页面、请求状态和 `QDesktopServices` 文件打开。`ReportOutputSelection` 控制报告器只生成所选文件；旧整包调用的默认四份输出仍保留。

原 HTML 六主题、PPT 五套固定模板及跨页“彩色（混合）”沿用已接入实现。仅生成 HTML 时不读取 PPT 配置，失效的 PPT 环境不影响简报或 HTML。PPT 运行依赖与原版保留范围见[复用说明](legacy-ppt-reuse-20260911.md)。进销项发票保持既有独立报告流程。

## 2026-09-11 阶段入口

- 桌面“财税分析工具（原版PPT复用）”已更新到本次简报版，目录内另有“启动分析简报版”快捷方式。
- 该阶段程序：`build/analysis-result-20260911/program/caishui-ui-shell.exe`。
- SHA-256：`13c5cbb438523ef3d7b4679360208848468d30a5f726801ef82725fa07d6f1d8`。
- 本机沿用旧外置 Python 和原模板，交付配置默认两类“彩色（混合）”；已有外观偏好优先。不要单独移动 EXE，运行依赖仍需保留。
- `build/legacy-ppt-20260911/program-with-color/` 保留前一轮已验收版本；其哈希与验收记录不代表本次简报版。

本次为本地可运行业务版，改动未提交、未推送；完整跨格式会计核准、全部固定模板逐页矩阵、签名安装器与干净 Windows 验收仍按[报告等价恢复](report-parity.md)跟踪。新的简报流程尚待用户验收。

## 验证与复跑

已实际完成：

- 完整业务 release 编译；现有工作区状态测试与新 `analysis-result-flow-test` 编译运行通过。
- 首次点击只分析，四种导出请求、选项冻结、防重复点击、过期分析／导出丢弃、失败重试、缺失文件拒绝、中文及空格文件 URL 自动打开调用通过。
- 实际 Calamine worker 解析合成财务工作簿，生成原规则简报，税务评分 96；在 PPT 配置无效时财务／税务 HTML 单独导出成功。失效分析标识及无效类型／格式被拒绝。新增“财报简报 → 不同行业的发票校验 → 返回导出”集成用例：修正前退出码 4，缓存隔离后通过，并核对输出仍含原合成企业。
- 报告器四种组合均只生成对应的一份报告；两份原版彩色 PPTX 实际生成通过。未配置原版模式的默认四份整包回归仍通过。
- 实际 APP 上传同一合成工作簿后进入简报，选择税务 PPTX 自动启动本机默认 WPS，文件内容显示合成企业；随后生成税务 HTML，默认 360 浏览器自动打开对应本地文件并显示同一合成企业及期间。界面证据保留在 `.impeccable/review/analysis-result-20260911/`。
- 结果页 1362×892 完成两轮界面复核；第 1 轮发现选择框无下拉指示，第 2 轮三个选择框箭头、文字及成功态按钮通过 M1 修正复核，审查 disposition 为 ship，结论限该修正及可见回归。后续纯后端缓存隔离重新编译和运行集成测试，未改变已复核的 UI／资源。
- 业务 Adapter、UI 壳结构、构建就绪静态检查通过。静态检查不作为上述编译或运行结果的替代。

测试工程：

| 工程 | 运行参数与验证目的 |
| --- | --- |
| `tests/analysis-result-flow-test.pro` | 无参数；Qt 工作区、选择、状态与默认打开调用 |
| `tests/analysis-review-integration.pro` | `<脱敏工作簿.xlsx> <excel-parser.exe> <简报JSON输出路径>`；实际解析与缓存、按需 HTML、失效拒绝。将 `SYY_LEGACY_PPT_CONFIG` 指向不存在的文件可复查 HTML 独立性 |
| `tests/native-report-smoke.pro` | `<输出目录> <财务PPT主题> <税务PPT主题> <financial或tax> <html或pptx>`；仅生成所选报告。省略最后两项验证旧整包默认行为 |

在各自 `build/<测试名>/` 下用 Qt 5.9 的 `qmake ../../tests/<测试名>.pro CONFIG+=release` 和匹配 MinGW 的 `mingw32-make -j2` 编译，再执行 `release/<测试名>.exe`；Qt／MinGW 的 `bin` 需在本进程 `PATH`。状态测试的现成脚本及完整业务构建命令见[Windows 构建说明](build-windows.md)。本地合成工作簿与日志位于 `build/analysis-result-20260911/`，不包含客户数据，也不替代更多客户格式的会计核准基准。
