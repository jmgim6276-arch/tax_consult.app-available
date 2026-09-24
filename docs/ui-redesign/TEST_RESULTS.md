# U0–U2 实测记录

环境：Windows、Qt 5.9.0、MinGW GCC 5.3.0 i686；源码起点 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。测试截图使用 Qt `MainWindow::grab()`，合成输入，不含客户资料。

| 阶段/验收 | 实际命令或步骤 | 状态 | 证据与限制 |
| --- | --- | --- | --- |
| U0 / A01 工程与工具链 | `qmake -query QT_VERSION QT_INSTALL_PREFIX`；`g++ -dumpversion -dumpmachine`；读取 `.pro` | Pass | Qt 5.9.0、GCC 5.3.0、i686、C++11；见 `BASELINE.md` |
| U0 / A02 UI 壳基线构建 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | 退出 0；`logs/u0-baseline-shell.log`；仅 UI 壳 |
| U0 / D01 算税引擎与原版对照 | `tests/run-smart-tax-test.ps1 -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | `logs/u0-baseline-verified.log`：21 Pass、0 Fail、2 Skip；54 场景合约、金额单位、历史计算样本。Skip 为无 Excel worker 的独立导入测试及无资料包的文库测试 |
| U0 / A03 用户改动保护 | `git status --short` 对比主工作树和当前工作树 | Pass | 主工作树的大量未提交改动未修改；本任务在独立工作树 |
| U0 / A06 旧录屏与当前工程 | 执行包旧帧、当前 Qt 截图和代码清单分别登记 | Pass | `EVIDENCE.md`（执行包）及 `baseline/`（当前 Qt） |
| U1 / B01–B05 主框架和首页 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy ...`；`tests/run-smart-tax-test.ps1 ...`；查看 Qt `MainWindow::grab()` 截图 | Pass | `logs/u1-shell-build.log` 退出 0；`logs/u1-smart-tax-test.log` 22 Pass、0 Fail、2 Skip；`screenshots/u1-*.png`；24 卡对应 54 场景。普通 UI 壳课程和账号服务明确显示不可用，实际账号构建仍接原页面 |
| U2 / C01–C03、C05–C08、C10、D01、D03–D08、D10–D11 两个样板 | `tests/run-smart-tax-test.ps1 -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | `logs/u2-smart-tax-test.log`：23 Pass、0 Fail、2 Skip；`samplePagesAndCapture` 从 `baseline/sample-contracts.json` 填入两个真实 ID/字段值，核对原引擎 `detailHtml` SHA256、UI 完整结果、复制、HTML 保存、清结果、重置确认、元/万元、条件显隐、字段错误和旧请求丢弃。补充 `logs/u2-sample-error-field-test.log` 验证引擎 `errorField` 映射到内联错误。输出见 `evidence/u2-*.html` |
| U2 / A02 UI 壳 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | `logs/u2-shell-build.log`，退出 0；Qt release i686 EXE |
| U2 / A02 业务版源码编译 | `scripts/build-ui-shell.ps1 -Configuration release -EnableBusinessEngine -Deploy -QtRoot ... -MingwRoot ... -ExcelParserPath <当前已验整包 worker> -PdfParserPath <当前已验整包 worker> -PdfiumDllPath <当前已验整包 PDFium> -LibraryPath <当前已验整包 library>` | Pass | `logs/u2-business-build.log`，退出 0；实际构建业务版并部署 workers 与资料。没有据此宣称与已验完整包相同，原 PPT 运行环境和包级四报告验收未在此构建复跑 |
| U2 / A05 账号条件编译 | `scripts/build-account-client.ps1 -ApiOrigin http://127.0.0.1 -LocalRehearsal -QtRoot ... -MingwRoot ...` | Pass | `logs/u2-account-build.log`，退出 0；只证明账号版代码编译，未连接真实账号服务或验证授权运行行为 |

首次原算税测试有 19 Pass、2 Fail、2 Skip，日志 `logs/u0-baseline-smart-tax.log`。旧测试使用导航行号而非 `moduleId`，并把股权专用对话框入口误当通用详情。修正测试假设后完整重跑为上述 21 Pass；原始失败记录保留。此测试通过是计算兼容性证据，不是政策正确性背书。

## 2026-09-23 用户录屏视觉纠偏

用户指出浅色首页的筛选／最近使用等可见内容多余，且两个样板与原应用录屏不符。本次参照原录屏 1248×828 原始帧，保留 Qt 和原计算引擎。截图由真实 Qt `MainWindow::grab()` 在测试运行时取得；合成输入不含客户数据。

| 核对 | 实际结果 | 证据 |
| --- | --- | --- |
| 首页 | 24 卡按原录屏顺序为四列；隐藏新增分组、最近、收藏、介绍及专项工具的可见入口；窄宽可滚动 | `screenshots/replica-catalog-1248.png`；`shellNavigationAndHomeFeatures` |
| 开票加点 | 录屏初始选择小微企业／小规模纳税人、县城镇、毛利率 15%、供应商加点 5%，收入留空；红色必填和帮助图标、按钮及全宽结果框对齐原页 | `screenshots/replica-u2-invoice-uplift-empty-1248.png`、`screenshots/replica-u2-invoice-uplift-success-1248.png` |
| 年薪规划 | 原页首个页签、录屏初始 912.9／172.8／3000、收入留空；社保联动选项、单列输入和下方结果框 | `screenshots/replica-u2-annual-planning-empty-1248.png`、`screenshots/replica-u2-annual-planning-success-1248.png` |
| 真实计算及交互 | 从 `baseline/sample-contracts.json` 填入两个场景的测试值；引擎 `detailHtml` SHA256 与基线一致；核对导出字节、复制、元／万元、错误提示、清空／重置、条件字段及失效请求 | `logs/replica-full-smart-tax-test.log`：23 Pass、0 Fail、2 Skip（资料目录和 Excel worker 环境未设）；错误截图 `screenshots/replica-u2-*-error-1360.png` |
| release UI 壳 | 实际编译并部署，退出 0 | `logs/replica-shell-build.log` |
| release 业务版源码 | 使用本工作树已有 worker／PDFium／library 构建并部署，退出 0；未复跑四报告或账号运行验收 | `logs/replica-business-build.log` |

该次截图仍缺原卡片图和年薪页内框；随后在原安装程序中找到了卡片资源并做了下节校正。文章链接目标仍未找到可靠映射。最新缺口见 `docs/ui-redesign/GAPS.md`；U2 仍待用户确认，不进入 U3。

## 2026-09-24 原始录屏作为唯一视觉基准

用户明确选择 4 分 41 秒原应用录屏，不以执行包 HTML 稿判断外观。本轮从已提交的 U2 录屏纠偏检查点继续，仍只处理首页、开票加点、年薪规划。`bsyycw.exe` 中找到 41 张原首页卡片 PNG，覆盖 24 类及部分状态变体；普通态不足的卡片使用执行包留存的录屏首页原帧相应区域。原 Qt 卡片按钮、24 类与 54 个引擎场景的映射保持。样板结果仍来自未改动的 `SmartTaxEngine`。

| 核对 | 实际结果 | 证据与限制 |
| --- | --- | --- |
| 首页、开票页、年薪页 | 原卡片图、白色外边距、年薪页深蓝内框和左侧页签已进入真实 Qt 截图；两样板开页字段与录屏可见状态对照 | `screenshots/replica-catalog-1248.png`、`screenshots/replica-u2-*-empty-1248.png`；卡片在其他尺寸缩放 |
| 两页真实计算 | 合成输入调用两个原 ID 的引擎，输出 HTML 与保存文件、原引擎基线哈希一致；错误、清空、重置、金额单位和条件字段回归 | `screenshots/replica-u2-*-success-1248.png`、`logs/video-source-full-test.log`：23 Pass、0 Fail、2 Skip；成功截图的输入为回归样本，并非录屏原输入 |
| 剪贴板 | 本机此轮 Windows 原生 `Set-Clipboard` 和 Qt `OleSetClipboard` 均失败；通过显式 `SYY_NO_CLIPBOARD=1` 仅跳过 `parameterLookupUi` 和两样板中的复制断言，日志逐项提示；以前 `logs/replica-full-smart-tax-test.log` 已通过复制断言 | 当前回归不能单独证明剪贴板；两个专项 Skip 仍为未设资料目录与 Excel worker |
| release 构建 | Qt 5.9/MinGW UI 壳部署构建退出 0；业务源码增量编译退出 0 | `logs/video-source-shell-build.log`、`logs/video-source-business-build.log`；未生成新的已验完整业务包 |

与录屏的余下差异：顶部搜索仅查算税场景，故文案不同；侧栏图标形状、两页文章链接、年薪页部分页签名称与原画面仍不同。文章目标缺少可靠映射，不以不可点击装饰冒充链接。两样板的真实计算和画面仍待用户验收；U3–U7 未启动。

## 2026-09-24 用户选择 B「稳重品牌蓝」

用户在四列颜色对比图中选 B，并明确原紫色选中态、黄绿标题、金色清空按钮等均只换色、不移除控件。录屏的结构和字段继续沿用。原录屏卡片图案在 Qt 中绘制时裁掉旧深灰边缘；悬停／焦点改蓝，不使用紫色状态图。两个样板的引擎结果、导出 HTML 和数字不变，仅 Qt 结果预览做颜色映射。

| 核对 | 实际结果 | 证据与限制 |
| --- | --- | --- |
| 首页与两样板 | 真实 Qt `MainWindow::grab()` 截图，1248×828；首页 24 卡，样板空白与合成计算成功页，另保留错误页 | `screenshots/blue-b-catalog-1248.png`、`screenshots/blue-b-invoice-uplift-{empty,success}-1248.png`、`screenshots/blue-b-annual-planning-{empty,success}-1248.png`、两张 `blue-b-*-error-1360.png`。截图中顶栏像素 `#164B82`、工作区 `#EDF4FB`、结果区 `#103D6B` |
| 算税回归 | 23 Pass、0 Fail、2 Skip；两个样板的 `detailHtml` SHA256 与固定原引擎基准一致，导出内容等于 `ResultHtml()`；新断言核对 Qt 预览含 B 结果底色且不含旧底色／黄色高亮 | `logs/blue-b-smart-tax-test.log`；两个 Skip 为未设资料目录和 Excel worker 的专项测试。本机剪贴板不可用，`SYY_NO_CLIPBOARD=1` 显式跳过复制断言，原有通过证据沿用前次日志 |
| Qt 5.9 release UI 壳 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy`，退出 0 | `logs/blue-b-shell-build.log` |
| Qt 5.9 release 业务源码 | `scripts/build-ui-shell.ps1 -Configuration release -EnableBusinessEngine -Deploy`，使用已验完整包的 Excel/PDF workers、PDFium 和 library，退出 0 | `logs/blue-b-business-build.log`；未重做完整包四报告、原 PPT 环境和账号运行验收 |

此配色变更只覆盖统一主框架、首页和 `invoice-uplift`／`annual-planning` 两个 U2 样板；其余场景未批量迁移。完整财务／税务 HTML、PPTX 报告的原版等价状态仍按 `docs/report-parity.md` 分别沿用，未因本次 Qt 样板回归扩大验收结论。U2 画面待用户确认，U3–U7 未启动。

## 2026-09-24 结果空状态与独立深蓝结果框

用户指出未测算时深蓝底色覆盖大块白色区域，像渲染失败。本次只改 `invoice-uplift`、`annual-planning` 两页的 Qt 结果呈现：无结果时在白底顶部显示 64px 浅蓝边框提示，成功计算后才显示有边框的深蓝结果框；清空、参数失效及错误提示分别呈现。提示不参与 QTextBrowser 文档排版，避免年薪页结果栏被推到视窗下方。`SmartTaxEngine`、公式、税率、授权、字段语义和导出 HTML 均未改。

| 核对 | 实际结果 | 证据与限制 |
| --- | --- | --- |
| 真实 Qt 截图 | 两页 1360×860 和 1248×828 的空状态／真实计算成功画面，另存两页错误、参数失效的 1360×860 画面；均由 `MainWindow::grab()` 取得，使用 `baseline/sample-contracts.json` 合成输入 | `screenshots/blue-b-result-state-invoice-uplift-{empty,success}-{1248,1360}.png`、`screenshots/blue-b-result-state-annual-planning-{empty,success}-{1248,1360}.png`、`screenshots/blue-b-result-state-*-{error,stale}-1360.png` |
| 算税与状态回归 | 23 Pass、0 Fail、2 Skip；新增断言核对未测算提示可见、空／错误／清空／失效状态不显示深蓝、成功结果完整处于面板与 1360 视窗内；两样板原引擎 `detailHtml` SHA256 和保存 HTML 与既有基准一致 | `logs/blue-b-result-state-smart-tax-test.log`；Skip 为未配置资料目录与 Excel worker 专项。此桌面会话剪贴板不可用，显式 `SYY_NO_CLIPBOARD=1` 跳过复制断言，前次通过证据见 `logs/replica-full-smart-tax-test.log` |
| Qt 5.9 release UI 壳 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy`，退出 0 | `logs/blue-b-result-state-shell-build.log` |
| Qt 5.9 release 业务源码 | 同脚本加 `-EnableBusinessEngine`，使用已验 `_2` 包的 Excel/PDF workers、PDFium 和 library，退出 0 | `logs/blue-b-result-state-business-build.log`；未重做完整包的四报告、PPT 运行环境及账号运行验收 |

原录屏首页和两个样板的其余可见差异继续列于 `GAPS.md`；本次按用户反馈仅调整结果空状态。U2 继续等待验收，不进入 U3。

## 2026-09-24 U3 场景迁移检查点（逐页视觉待验）

用户随后明确授权启动 U3 及后续阶段；本节接续 U2 历史记录。原始 4 分 41 秒录屏继续作可见结构参照，用户选定的 B 蓝白色用于当前 Qt 界面。通用 52 页已换为紧凑行式参数、下方独立结果区；未计算／参数失效／错误使用白底提示，成功显示真实引擎内容，保存仍使用原 HTML。场景切换在本次工作区会话内恢复字段真值、金额单位、记录表／名称和股东表；股权设计表格增加同状态只读预览。`SmartTaxEngine`、Restoration、税率、授权和业务报告生成代码未修改。

| 核对 | 实际结果 | 证据与限制 |
| --- | --- | --- |
| Qt 全场景与原引擎 | `tests/run-smart-tax-test.ps1`，实际设置 `_2` 包的 `SYY_LIBRARY_PATH`、`SYY_EXCEL_PARSER_PATH` 与 `SYY_NO_CLIPBOARD=1`；26 Pass、0 Fail、0 Skip；`scenarioContracts` 54 场景请求和结果、`uiLifecycleAndCapture` 54 场景真实 Qt 表单计算／保存，新增 `sessionDraftsAcrossTemplates` 验证金额单位、记录表、Choice 和股东表切换恢复 | `logs/u3-full-with-resources-test.log`。本桌面会话剪贴板不可用，复制断言显式跳过并有 QWARN；既有 U2 通过记录见 `logs/replica-full-smart-tax-test.log`。本测试不能证明税法时效或每页与录屏一致 |
| 真实 Qt 画面 | `MainWindow::grab()`，1120×720，测试合成值；工资、借款、居间费、逐月工资、股权设计及房屋租赁 | `screenshots/u3-*-1120.png`；构建目录另有 54 场景 `adaptive-<scenarioId>-1120.png`。可见通用表单已收紧；字段多时仍需滚动；居间费原录屏六结果框、独立股权对话框及其余页面逐页外观待核对 |
| UI 壳 release 构建 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy`，Qt 5.9 / MinGW 5.3 i686 | `logs/u3-final-shell-build.log`，退出 0；只证明可独立运行的 UI 壳 |
| 业务版源码 release 构建 | 同脚本加 `-EnableBusinessEngine`，传入 `_2` 包实际 Excel/PDF workers、PDFium 和 library | `logs/u3-final-business-build.log`；本分支未形成带原 PPT 环境的已验完整业务包，也未重做四报告同输入包级验收 |

`U3_LEDGER.md` 逐项记录真实 54 个场景、五个迁移批次、自动结果通过和逐页视觉缺口。自动计算与 Qt 页面可运行是本检查点的验证范围；U3 视觉验收仍待继续，不标记为完整完成。

## 2026-09-24 U4 财税体检与票据能力检查点

关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)。依赖 U3 源码 `2611918a47bb21cfce348f8e49e74e072ca12c3b`。UI 更改仅在 `AnalysisWorkspace`、`StepIndicator` 与 QSS；进销项导入、报表规则、报告渲染器和授权文件未改。生成文件仅用匿名合成数据，留于忽略的 `build/u4-*`，不作为客户交付包。

| 核对 | 实际结果 | 日志／图片及限制 |
| --- | --- | --- |
| 财税体检真实输入/输出 | `python tests/u4-financial-fixture.py build/u4-financial-fixture.xlsx`；`tests/run-financial-business-smoke.ps1 -WorkbookPath <该文件> -ParserPath <已验包 Excel worker> -OutputRoot build/u4-financial-output -QtRoot <Qt5.9> -MingwRoot <MinGW5.3>`，退出 0。经 Calamine、原财务/税务规则生成财务与税务 HTML/PPTX 四份文件 | `logs/u4-financial-smoke.log`；是合成双报表有效路径，不是四格式原版同输入 parity 或完整包验收 |
| 期间冲突 | 合成利润表日期改为 2024-12-31、资产负债表仍 2025-12-31；直接运行已编译 smoke 可执行文件，预期退出 3，明确拒绝同文件期间不匹配 | `logs/u4-financial-mismatch.log`；不保存具体客户信息 |
| 进销项真实输入/输出 | `python tests/u4-invoice-fixtures.py build/u4-invoice-fixtures`；Qt 5.9 编译运行 `tests/u4-invoice-integration.pro`，设置 `SYY_EXCEL_PARSER_PATH` 为已验 worker，退出 0。金额 10000/20000 与来源一致，实际写出发票 HTML/PPTX；缺表头、企业识别号冲突、损坏/缺文件、不可写目录均拒绝 | `logs/u4-invoice-integration.log`、`logs/u4-invoice-build.log`。测试不验证正式发票开具、PDF/OFD 或发送服务 |
| 工作区状态 | `tests/run-analysis-workspace-state-test.ps1`，退出 0。验证财务四阶段、票据四页签、禁用页无假按钮、文件表真值、重复选择不重复请求、失败与无输出不冒充成功；原有异步快照、过期请求及换企业参数回归继续通过 | `logs/u4-analysis-state.log`；测试对无输出采用合成路径，UI 拒绝误报成功 |
| 主窗口与 Qt 图像 | 设置 `_2` 包 library、Excel worker、`SYY_NO_CLIPBOARD=1` 后重跑 `tests/run-smart-tax-test.ps1`，26 Pass、0 Fail、0 Skip；`MainWindow::grab()` 取得财税体检、进销项分析及缺接口页三张 1120×720 全窗口图。另以 `QScrollArea::grab()` 捕获文件校验失败，1120×720；实际财务 HTML 在原生 `InlinePreviewWidget` 加载并 `grab()`，为 1120×429 组件图 | `logs/u4-mainwindow-full-test.log`、`screenshots/u4-main-*.png`、`u4-invoice-validation-error-1120.png`、`u4-report-preview-component-1120.png`。组件图未冒充端到端应用操作；剪贴板断言因桌面会话不可用显式跳过，QWARN 仍在日志 |
| release 编译 | `scripts/build-ui-shell.ps1 -Configuration release` 与加 `-EnableBusinessEngine`、已验 Excel/PDF workers、PDFium、library 的源码构建均退出 0 | `logs/u4-final-shell-build.log`、`logs/u4-final-business-build.log`；不是带原 PPT 环境、授权及完整资料的已验新安装包 |

取消文件对话框、无权限启动、取消导出、默认程序打开报告、任务中关闭页面、目标 DPI、财务 PDF 正例及四报告同输入内容 oracle 本轮未执行。完整能力与缺口逐项见 `U4_LEDGER.md`；无源的三个票据页签保持不可用，U3 逐页视觉仍待继续。

## 2026-09-24 U5 资料、账号与原版说明

关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)。当前工作树基于 U4 `9fd99b27f3deb912afa25f445f1735be90e4780c`；原始 `_2` 完整包 manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f` 实际重核与记录一致，包内 `sourceCommit=a9c58625d78dbdd47d92f61505bf9f3fe60418d3`。本轮开发工具链为 Qt 5.9.0 / MinGW 5.3 i686；截图来自 Qt `grab()`，不是网页拼接。

| 核对 | 实际命令/结果 | 证据与限制 |
| --- | --- | --- |
| 资料目录、原文与权限 | 已验 `_2` 包 `program/library` 作为 `SYY_LIBRARY_PATH`；`tests/library-test.pro` 经 qmake、mingw32-make release 构建，`library-test.exe` 退出 0：16 Pass、0 Fail、0 Skip | `logs/u5-library-build.log`、`logs/u5-library-test.log`；149 篇文章、1506 合同索引及文件哈希、分类与标题搜索、HTML 正文、PDF 默认程序 URL 路由、字节复制、缺文件/无权限状态。正文全文检索不存在，不记通过 |
| 算税与说明入口 | `_2` 资料与 Excel worker、`SYY_NO_CLIPBOARD=1`；`tests/run-smart-tax-test.ps1 -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32`，退出 0：27 Pass、0 Fail、0 Skip | `logs/u5-verified-smart-tax-test.log`；54 场景、原报告 oracle、说明正文、搜索/关闭和五入口可达。剪贴板在当前桌面会话不可用，断言显式跳过并记 QWARN；已有早期通过记录。独立大尺寸测试窗口有系统几何 QWARN，不是主窗口截图 |
| UI 壳 release | `scripts/build-ui-shell.ps1 -Configuration release`，Qt/MinGW 路径同上，退出 0 | `logs/u5-verified-shell-build.log`；普通开发壳，不是完整业务包 |
| 业务版源码 release | 同脚本加 `-EnableBusinessEngine`，`-ExcelParserPath`、`-PdfParserPath`、`-PdfiumDllPath`、`-LibraryPath` 指向上述 `_2` 包，退出 0 | `logs/u5-verified-business-build.log`；源构建不含新完整包的原 PPT 环境/生产账号/四报告包级复验 |
| 账号版本地演练编译 | `scripts/build-account-client.ps1 -ApiOrigin http://127.0.0.1 -LocalRehearsal -QtRoot ... -MingwRoot ...`，退出 0 | `logs/u5-verified-account-build.log`；只证明既有账号组件可条件编译，不代表生产服务连接或授权验收 |
| 原生 Qt 画面 | `MainWindow::grab()` 合同主窗、课程空态、普通壳“我的”；`LibraryWorkspace::grab()` 选中合同；`SourceInfoDialog::grab()` 原文说明 | `screenshots/u5-library-main-1360.png`、`u5-contract-selected-1120.png`、`u5-course-empty-1360.png`、`u5-account-shell-1360.png`、`u5-source-info-cost-760.png`。组件图按组件标注；实际分辨率 1360×860、1112×860/872×720 与 760×600，系统 DPI 比例未测，不冒充 100/125/150% 验收 |

未执行：全库逐份默认程序实际打开、真实保存对话框取消及目标不可写桌面路径、生产账号连接/授权、正文全文搜索、课程播放、三份缺失动画以及 10 个无内容弹窗。具体来源、源码 SHA256 和状态见 `U5_LEDGER.md`。U3 视觉和 U4 缺接口仍是现有缺口，当前源码构建不是新完整业务交付包。

## 2026-09-24 U6 内部候选及逐项验收

关联 [Issue #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47)。U6 执行包 `ACCEPTANCE.md` 的 A01–F08 共 55 项已逐项登记：44 Pass、0 Fail、8 Blocked、2 NotApplicable、1 NotRun；具体步骤/证据/原因见 `U6_ACCEPTANCE.md`，阶段结论为部分完成。源代码从 U5 `074b117969d80b6091c74a8ed62ac4d90838ba6f` 出发；本轮无计算、税率、授权或报告正文代码更改，受保护路径差异见 `logs/u6-protected-diff.log`。

| 本轮检查 | 实际命令/结果 | 证据与限定 |
| --- | --- | --- |
| 与已验包同参数业务编译 | Qt 5.9.0 / MinGW 5.3 i686 下，`qmake app/caishui-ui-shell.pro "CONFIG+=release business_engine" "QMAKE_CXXFLAGS+=-ffloat-store"`、`mingw32-make`，退出 0 | `logs/u6-floatstore-build.log`；原历史文件有未使用变量 warning，未改业务公式 |
| 候选清单整理 | 从未改 `_2` 完整包复制 manifest 所列 5518 程序/资源文件及 `START.cmd`，不复制 `syylog`；`scripts/finalize-ui-redesign-candidate.py` 校验未变文件、替换 U5 源码的 `-ffloat-store` EXE，退出 0 | `logs/u6-finalize-package.log`；manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，EXE SHA256 `a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6` |
| 包级 Windows 自检与四报告 | `python tests/verify-smart-tax-internal.py --package build/u6-internal-candidate --evidence build/u6-internal-acceptance --workbook build/u4-financial-fixture.xlsx --platform windows`，退出 0；清除开发工具 PATH/环境覆盖，5518 哈希、Windows Qt 插件、149 文库/1506 合同通过，财务/税务 HTML/PPTX 四实物生成 | `logs/u6-bundled-windows.log`、`evidence/u6-internal-report-summary.json`。包级 Pass 不代表干净 Windows、原版严格报告等价、生产账号或客户发布 |
| 中文路径测试与最终入口 | 将同一候选复制至文档下 `U6_内部候选_20260924_蓝白界面` 并在该中文路径以同一包级脚本、另一全新 evidence 目录复跑，退出 0；随后按 manifest 5518 条逐件校验复制至 `U6_蓝白界面_内部候选_2`，清单 SHA256 相同且无运行日志；最终入口为保持无日志未再次启动 | `logs/u6-documents-bundled-windows.log`、`logs/u6-final-handoff.log`、`evidence/u6-documents-result.json`；原测试副本因启动产生单个日志而保留，不作为交付入口。最终入口路径见 `RUNBOOK.md` |
| 54 场景及原版基准 | 已验 `_2` 资料与 Excel worker、`SYY_NO_CLIPBOARD=1`，`tests/run-smart-tax-test.ps1`，退出 0：28 Pass、0 Fail、0 Skip | `logs/u6-smart-tax-test.log`；新增真实 Qt 三尺寸/DPI 槽，剪贴板断言因当前桌面会话不可用显式跳过 |
| 财税请求/票据回归 | `tests/run-analysis-workspace-state-test.ps1` 退出 0；合成双表 `tests/run-financial-business-smoke.ps1` 退出 0；U4 发票测试可执行文件用匿名 XLSX 重跑退出 0 | `logs/u6-analysis-state.log`、`logs/u6-financial-smoke.log`、`logs/u6-invoice-integration.log`；进销项缺字段/企业识别号冲突/损坏/不存在/不可写目标拒绝，三票据页签仍缺接口 |
| Windows 原生画面 | Qt `MainWindow::grab()` 在系统屏幕 2560×1440、逻辑 96 DPI、DPR 1 下，实际窗口和截图分别 1248×828、1366×768、1920×1080；三张真实 PNG 已检查 | `screenshots/u6-native-*.png`、`logs/u6-smart-tax-test.log`；首页未见裁切，1920 留白较多。125%/150% 系统缩放未实测，不能借窗口尺寸替代 DPI |

当前内部候选入口、原包身份、重建及整目录回退见 `RUNBOOK.md`。已有报告 parity 范围见 `docs/report-parity.md`；U3 逐页视觉、U4 缺接口和 U5 缺资源仍在 `GAPS.md`，不因 U6 内部包验证通过而转为完整交付。
