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

可见差异仍包括原卡片专用图标和字体、录屏中的文章链接、年薪页内层装饰框；执行包未提供可核验原资产和链接目标。`docs/ui-redesign/GAPS.md` 继续跟踪。此阶段仍待用户视觉确认，不代表逐像素一致，也不进入 U3。
