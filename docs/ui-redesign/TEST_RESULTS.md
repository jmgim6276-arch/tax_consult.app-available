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
