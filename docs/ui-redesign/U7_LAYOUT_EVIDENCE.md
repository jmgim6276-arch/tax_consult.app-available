# U7 录屏尺寸与结果展示：内部源码候选

> 本页按检查点保留历次原生截图和差异。当前运行包身份以[当前版本](../current-version.md)为准；年薪后续交互与同屏结果见[年薪台账](ANNUAL_PLANNING_V11_AUDIT.md)。U6 文库原因及其它 U7 板块历史范围见 [U7 阶段状态](U7_STATUS.md)；旧截图不能证明后续源码画面，`_13`—`_15` 的历史 `START.cmd` 路径已证实缺失。

## 2026-10-09 获准的 `_18` 同界面源码原生 Qt 六图

用户允许一轮现役 `_18` 的四形式、居间费及多地收入空态／实算截图。一次运行 `recordingComparisonGeometry recordingViewportAndResultReveal`，[原生 Qt 日志](logs/u7-281-approved-u18-visual.log)为 4 Pass、0 Fail、0 Skip；Qt 5.9/MinGW Release 测试程序 SHA256 `704d2deae09d4d07c04573603a59cb1cb11ead8a956611ece41773335e24b77c`。截图取自同 Qt 界面源码的测试程序，**不是 `_18` 包内 EXE 的直接截图**；从 `_18` 应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362` 到本次测试提交，`app/` 无差异。测试指向 `_18` 资料目录，在 1248×828、`QT_SCALE_FACTOR=1` 下生成一次批次，六张目标图已直接贴入聊天并归档：

| 场景 | 空态 | 实算 | 原录屏帧与对照结论 |
| --- | --- | --- | --- |
| 四形式 | [Qt 图](screenshots/u7-281-approved-u18-income-forms-empty-1248.png) | [Qt 图](screenshots/u7-281-approved-u18-income-forms-result-1248.png) | `build/recording-reference/full-028.png`：四卡两列、操作按钮和底部四条资料同屏；首结果框 `(238,321)`，原帧约 `(236,321)`。修正后的 `20000.00` 可完整显示。录屏和测试的输入值不同，故不是同输入金额对照。 |
| 居间费 | [Qt 图](screenshots/u7-281-approved-u18-intermediary-empty-1248.png) | [Qt 图](screenshots/u7-281-approved-u18-intermediary-result-1248.png) | `build/recording-reference/full-140.png`：六卡、两枚按钮和底部五条资料同屏；首结果框 `(203,243)`，原帧约 `(200,241)`；标题单位及卡头长字段、独立单位可见。测试以 100000 元输入实算，原帧是未测算状态。 |
| 多地收入 | [Qt 图](screenshots/u7-281-approved-u18-multi-source-empty-1248.png) | [Qt 图](screenshots/u7-281-approved-u18-multi-source-result-1248.png) | `build/recording-reference/full-016.png`：输入、按钮、结果同屏且实算可读，测算按钮 `(467,435)` 接近原帧约 `(467,439)`。**仍有明确差异**：原帧左栏八条资料及结果下方五条资料入口均未出现；原帧最低月工资模式使用同排单选项，当前为下拉框。 |

两种测试都检查外层和表单竖向滚动最大值 0；多地收入结果顶部 y=484、底部 y=766；四形式、居间费各结果浏览器的内部滚动最大值也为 0。六张图能证明这些测试状态的可见布局，不能证明 54 页逐页原样、真实 Windows 125%/150% 显示缩放、动画手感、包内 EXE 直接视觉或完整报告的原版等价。多地收入缺失的资料入口和模式控件是后续 UI 修正项；本次仅归档获准的一轮画面，不改运行包。

## 2026-10-09 独立 Qt UI 壳编译与短时运行

共享 `smarttaxreports.pri` 的历史注销报告单文件编译覆盖只在 `business_engine` 生效。按 `app/README.md` 用 Qt 5.9/MinGW Release 构建普通 UI 壳，[编译日志](logs/u7-279-ui-shell-build.log)退出 0；27 条 C++ 编译行无 `-fno-float-store`，输出 EXE SHA256 `d5bb01cb5e2a49e7310672b6dfee84528ade3dc0c5e7223aa1678986a1674c5f`。[启动冒烟](logs/u7-280-ui-shell-smoke.log)在 4 秒时确认 UI 壳进程存活，随后只结束该次 PID。`--update-health-check` 只在 `business_engine` 分支支持，故没有将 UI 壳的该参数误用算作健康通过。此壳不携带完整业务运行资源；`_18` 包身份及界面截图状态不变。

## 2026-10-09 U6／U7 文库原生 Qt 功能回归（无截图）

在现役源码的 `materialLinksAndLibraryNavigation` 增加仅供测试的 `SYY_SKIP_CAPTURE=1` 分支，默认保存图片行为不变；对真实资料目录断言 149 篇文章、1506 份合同，核对资料打开请求的真实文件路径，完成智能算税／合同模块往返，并进入财税文库核对 149 条实际列表。[Qt 构建](logs/u7-275-library-navigation-qt-build.log)退出 0；将 `SYY_LIBRARY_PATH` 分别指向 U7 `_18` [结果](logs/u7-276-library-navigation-qt-test.log)和 U6 `_2` [结果](logs/u7-277-u6-library-navigation-qt-test.log)时均 3 Pass、0 Fail、0 Skip；[输出清点](logs/u7-278-library-no-capture-inventory.log)确认 0 PNG。原测试通过 Qt 文件 URL 处理器截取请求，未实际启动外部 PDF 阅读器。此轮测试 EXE SHA256 `704d2deae09d4d07c04573603a59cb1cb11ead8a956611ece41773335e24b77c`，不是包内 EXE；运行包、资料内容和生产授权逻辑未改。

## 2026-10-09 股权／注销报告完整内部包 `_18`

从源码检查点 `06df256915b9f083640aa9d4ba26a27f3417d362` 和已验 U6 `_2` 资源基线独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_18\START.cmd`；manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，EXE SHA256 `73cfc9e501d3b4085da9e7c9760dc1e0cecfa4e9dbf9130d3f92b96918d6ef4d`。[打包](logs/u7-271-report-seam-package-stage.log)、[包级校验](logs/u7-272-report-seam-package-verify.log)、[结果 JSON](evidence/u7-report-seam-package-result.json)及[真实启动器冒烟](logs/u7-273-report-seam-launcher-smoke.log)分别证明 5519 文件哈希、Windows Qt 健康、149 篇文库、1506 份合同、匿名财务／税务 HTML/PPTX 四实物和 `START.cmd` 启动。其 Qt UI 源码与 `_17` 相同；报告编译参数边界如下一节。未新增 Qt 页面截图，包级四报告生成不能代替其它格式或包内股权／注销的同输入原版对照。

## 2026-10-09 股权／注销原版报告编译参数边界（源码候选）

隔离原版 Qt 5.9 报告源文件并核对固定 SHA256 后，按固定的 269 组合成输入执行原版模板。业务版的全局 `-ffloat-store` 会改变少数注销报告示例数字的字符串，原版默认编译与强制全局参数两种矩阵无法同时作为完整业务版的唯一基准。仅将 `historicalclosuresource.cpp` 用 `-fno-float-store` 编译后，同一 Qt 业务配置通过[269 组原版源指纹](logs/u7-267-seam-report-source-oracle.log)；[展开 HTML、图表与浏览器检查](logs/u7-268-seam-expanded-browser.log)为 269 组输入、116 个 ECharts、267 份有效报告，正文和图表选项差异均 0，Edge 离线打开错误及外部请求均 0。独立原版的系统 native-digit 字形问题只在隔离取证辅助程序的格式化边界按已批准 ASCII 修复处理，原报告源文件未改。源码修改仅限 qmake 编译规则和测试证据路径开关；原引擎、模板、税率与授权未动。

[Qt 测试构建](logs/u7-266-seam-qt-test-build.log)及[完整业务版构建](logs/u7-270-report-seam-business-build.log)退出 0；后一日志中只有历史注销源一条 `-fno-float-store` 命令，其余 130 条 C++ 编译保持 `-ffloat-store`。[同源非截图回归](logs/u7-269-seam-calculation-layout-regression.log) 7 Pass、0 Fail，覆盖 3,564 组通用数值、54 个场景契约、54 场景实算及零滚动、十页结果渐显和按钮位置。未抓新图；这组报告证据不能证明 UI 与录屏视觉一致，或财务／税务 HTML、PPTX 等价。业务 EXE SHA256 `73cfc9e501d3b4085da9e7c9760dc1e0cecfa4e9dbf9130d3f92b96918d6ef4d`，此时仍待独立完整包验证。

## 2026-10-09 多地收入按钮修正完整包 `_17`

从应用源码 `ebd58570b888b1e18c03252f38217aae578cbf95` 和 U6 `_2` 已验资源基线独立打包 `_17`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_17\START.cmd`；manifest SHA256 `e48e3daadbf6b4d12d344e345bdf268a3494d9cf927ed77949b6b0f97719bdc0`、EXE SHA256 `52545f5e71df92f754b73bba05cb3bbb4631ad20652baf708a4e035d8b94a3fb`。[打包](logs/u7-242-multisource-package-stage.log)和[包级验证](logs/u7-243-multisource-package-verify.log)退出 0，[结果](evidence/u7-multisource-package-result.json)为 5519 哈希、149 篇文章、1506 份合同、Windows Qt 健康及匿名财务/税务 HTML/PPTX 四实物；[真实启动器冒烟](logs/u7-244-multisource-launcher-smoke.log)拉起包内 EXE。这证明完整包在本机按上述合成输入可运行，不等于严格原版报告等价或客户环境验收。`_17` 仍没有获准修正后截图，不能把下节非截图几何断言说成与录屏视觉完全相同。

## 2026-10-09 多地收入按钮纵坐标与十页动效回归（源码候选）

十页 `recordingViewportAndResultReveal` 现支持 `SYY_SKIP_CAPTURE=1`，默认行为仍保存截图；此轮只跑无截图模式。[修正前 Qt 1.5 失败日志](logs/u7-235-multisource-before-fix-qt.log)记录多地收入测算按钮 `(467,421)`，原帧约 `(467,439)`，超出 ±10 纵向容差，而结果上沿仍 y=484。将该页字段组最小高度定为 226 后，[Qt 构建](logs/u7-236-multisource-final-qt-build.log)退出 0；[100%](logs/u7-237-multisource-final-100-qt.log)和[Qt 1.5](logs/u7-238-multisource-final-150-qt.log)的十页布局/实算/完整报告入口/结果渐显/参数失效各 3 Pass、0 Fail，按钮 y 分别为 435/432，结果上沿仍 y=484，十页整页和表单均零滚动。[54 场景 Qt 1.5 回归](logs/u7-239-multisource-all54-150-qt.log) 3 Pass、0 Fail，逐项实算并保存 55 个合成 HTML；[清点](logs/u7-241-multisource-no-capture-inventory.log)确认各轮 0 PNG。[业务版编译](logs/u7-240-multisource-business-build.log)退出 0，使用 Qt 5.9/MinGW Release 和 `-ffloat-store`。个人卖房原 100% 坐标断言保留精确值，Qt 1.5 容许 2 像素整数舍入；没有改其 UI。新业务 EXE 尚未进入完整包，且自动断言不能证明录屏视觉或真实 Windows 高 DPI。

## 2026-10-09 四形式与居间费 Qt 缩放定向断言

在上一检查点已构建的原生 Windows Qt 测试 EXE 上，`QT_SCALE_FACTOR=1.25` [日志](logs/u7-233-qt-scale-125-targeted.log)与 `1.5` [日志](logs/u7-234-qt-scale-150-targeted.log)均执行 `recordingComparisonGeometry recordingIncomeFormsSocialOption recordingIntermediaryOriginalDefaults`，各 5 Pass、0 Fail、0 PNG。测试检查四形式/居间费原帧字段文字及单位宽度、`20000.00` 输入完整宽度、两页空态结果卡坐标、所有六/四卡实算、默认值和选项变更、外层及表单零滚动；不设 `SYY_CAPTURE`。这不是自动视觉截图，无法由断言推出真实 Windows 显示缩放、字体观感或与录屏逐页一致。`_16` 业务 EXE 和包未变。

## 2026-10-09 无截图 Qt 缩放探针

`uiLifecycleAndCapture` 现输出屏幕逻辑 DPI、设备像素比例、字体高度和可用几何；[Qt 构建](logs/u7-227-qt-scale-probe-build.log)退出 0。100% / Qt 缩放因子 1.25 / 1.5 的[三份日志](logs/u7-231-qt-scale-no-capture-inventory.log)各为 54 场景、55 个合成 HTML、0 PNG、3 Pass、0 Fail；实际 `devicePixelRatio` 为 1 / 1.25 / 1.5，`logicalDotsPerInch` 均为 96。另设 `QT_FONT_DPI=144` 后测试通过，但探针仍为 96 / 1 / 字体高 19，与 100% 相同，不能把该运行算作有效 150% 字体测试。Qt 覆盖参数没有替换 Windows 系统显示缩放；这些测试只证实计算、结果保存和可见滚动条断言，不能证明文字无裁切、逐页原帧相同或真实高 DPI 已验收。运行包仍为 `_16`。

## 2026-10-09 当前 54 场景无截图同屏回归

现将 `uiLifecycleAndCapture` 的截图保存设为可由 `SYY_SKIP_CAPTURE=1` 跳过，默认截图测试行为不变。本轮在 Windows Qt 5.9、1248×828 / 96 DPI 的当前源码下设此变量运行，[编译](logs/u7-224-current-54-no-capture-qt-build.log)退出 0，[测试](logs/u7-225-current-54-no-capture-qt-test.log) 3 Pass、0 Fail。测试逐一打开 54 个场景，填入合成参数、实算并保存 HTML，断言外层、表单及所有可见滚动区的横纵最大滚动值为 0；[清点](logs/u7-226-current-54-no-capture-inventory.log)是 54 个不同场景、55 个 HTML、0 张 PNG。这证明当前源码在所测尺寸的无滚动和计算路径，不是自动视觉核验，也不能由测试断言推导出与录屏逐页文字/按钮一致；`_16` 包的业务 EXE 未变。

## 2026-10-08 `_15` 居间费原帧文字与单位完整包

`_15` 从应用源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_15\START.cmd`，manifest SHA256 `2af849ad582079d5594829216e750efe4378d95106d9f1210427a2798fdb0c9d`、EXE SHA256 `cc71044542ae3e031be51c494ec4da67fbca01ffd095be1bbfe968e67519372a`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-218-intermediary-units-package-stage.log)、[包级验证](logs/u7-219-intermediary-units-package-verify.log)退出 0，[结果 JSON](evidence/u7-intermediary-units-package-result.json)记录 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动和匿名合成财报四实物。包中已包含下节居间费文字/单位修正及 `_14` 缺省输入修正。**没有 `_15` 获准截图**，`_12` 四图仅可对照旧状态；包级通过不证明录屏逐页视觉一致或原报告严格等价。

## 2026-10-08 居间费原帧文字与单位：非截图修正

对照 `build/recording-reference/full-140.png`，原标题含“（单位：元）”，核定卡写“个税免税额度”，查账及个独/合伙卡写“一年能取得的有效成本费用”，卡头输入框旁另有 `%`、`元/月` 或 `元`；`_12` 画面中的 Qt 文案缩写且无这些单位。源码已恢复标题、原文和六处独立单位，并给长文案留足同排宽度；原输入帮助仍可用，值和计算请求未变。[Qt 编译](logs/u7-215-intermediary-units-qt-build.log)、[业务编译](logs/u7-217-intermediary-units-business-build.log)退出 0，[非截图回归](logs/u7-216-intermediary-units-qt-tests.log) 8 Pass、0 Fail，检查文字和单位、控件边界、零滚动、实算及 54 场景契约。**新源码尚未独立打包，也没有获准新截图**；`_12` 旧图不能用于证明本次视觉效果。

## 2026-10-08 `_14` 居间费缺省输入完整包

`_14` 从应用源码 `5a95f32808a84df854f454294680ba088cd4de79` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_14\START.cmd`，manifest SHA256 `a56f27b673b769ee282223aed346064b8bddfa4d0c3dead144520987fc138925`、EXE SHA256 `c62c9cad84ea7ef45d9f5feef9c524839615f282a48fe03293ba34f7db3df0d9`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-213-intermediary-defaults-package-stage.log)、[包级验证](logs/u7-214-intermediary-defaults-package-verify.log)退出 0，[结果 JSON](evidence/u7-intermediary-defaults-package-result.json)记录 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动和匿名合成财报四实物。包中已包含下节居间费初始值修正及 `_13` 四形式文字宽度修正；**没有 `_14` 获准修正后截图**，`_12` 四图是旧状态。包级通过不证明原录屏逐页一致或完整报告严格等价。

## 2026-10-08 居间费缺省输入：非截图修正

原程序缺省配置与执行规格的居间费收入为空、社保方式为第一项、月免税额为 20000；`_12` 获准空态图中 Qt 显示预填收入 100000、第三项及月免税额 0.00。源码已校正这三个初始值，未改字段含义和计算公式。[Qt 构建](logs/u7-210-intermediary-defaults-qt-build.log)、[业务构建](logs/u7-212-intermediary-defaults-business-build.log)退出 0，[非截图回归](logs/u7-211-intermediary-defaults-qt-tests.log) 8 Pass、0 Fail：空收入不出结果，输入 100000 后真实计算，免税额变更会清除旧结果且重算值变化，离开再返回保留输入，默认 `20000.00` 可完整容纳在输入框；几何与 54 场景契约仍通过。**`_12` 图仍是旧状态，新源码尚未独立打包或获准抓取修正后截图。**

## 2026-10-08 `_13` 月免税额宽度完整包

`_13` 从应用源码 `edc309f9e10f9a36d88a32b075a5fe177704a929` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_13\START.cmd`，manifest SHA256 `c762526e6af853c56bff7d3f1ce4dba212c63126c1a995fb4b1b061d3883c019`、EXE SHA256 `b99b253b3fd3f6781bf75a12d0883dec2a4f4e9a51f8d98e9d8a14cd944e8c96`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-208-exempt-width-package-stage.log)、[包级验证](logs/u7-209-exempt-width-package-verify.log)退出 0，[结果 JSON](evidence/u7-exempt-width-package-result.json)记录 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动和匿名合成财报四实物。包中已包含下节输入宽度修正；**没有 `_13` 获准截图**，`_12` 图仍为裁切前状态。本机包级通过不证明原录屏逐页一致或严格报告等价。

## 2026-10-08 月免税额输入裁切：非截图修正

上一节获准 `_12` 图中，四形式默认 `20000.00` 在狭窄输入框仅露出“000.00”。现把原帮助按钮移到核定个体户卡片标题旁，按钮仍调用原帮助锚点，输入框获更多宽度。[Qt 编译](logs/u7-205-exempt-width-qt-build.log)、[业务编译](logs/u7-207-exempt-width-business-build.log)退出 0；[非截图测试](logs/u7-206-exempt-width-qt-tests.log) 6 Pass、0 Fail，测量默认全文及内边距可容纳、按钮在标题卡片上可见、卡片位置与零滚动保持。**`_12` 包及下节四图仍为裁切前状态**；新源码尚未打独立包或取得修正后视觉许可。

## 2026-10-08 `_12` 获准原生 Qt 四图

用户批准一轮 `_12` 四形式和居间费的空态/实算截图。[一次批量原生日志](logs/u7-204-approved-u12-visual.log) 3 Pass、0 Fail、0 Skip；与 `_12` 包应用源码 `56e5783290e23c812341d6e52c525053a8d20f96` 相同的 Qt 测试程序，在 1248×828 / 96 DPI 下抓取，**不是包内 EXE 直接截图**。四图已直接贴在聊天并归档：

| 场景 | 未测算 | 实算 | 对照结果 |
| --- | --- | --- | --- |
| 四形式 | [原生图](screenshots/u7-204-approved-u12-income-forms-empty-1248.png) | [原生图](screenshots/u7-204-approved-u12-income-forms-result-1248.png) | 七处单位后缀、第一卡复选框和完整四条底部资料可见；首蓝框 `(238,321)`，原帧约 `(236,321)`；两态均零滚动。**月免税额度输入被裁切，仅显“000.00”，实际默认值为 20000.00**，需修复。 |
| 居间费 | [原生图](screenshots/u7-204-approved-u12-intermediary-empty-1248.png) | [原生图](screenshots/u7-204-approved-u12-intermediary-result-1248.png) | 六卡零滚动、实算文字可读；右列 x=`703` 与原帧一致。月免税额度默认显示 0.00，而原 `qjjfdlg.cpp::ReadIni` 在缺省配置时设 20000；原帧部分单位后缀未恢复。 |

`_12` 包级健康、5518 清单及匿名四报告见下一节；上述四图只证明这两个场景和这一源码状态。已批准的 `_12` 自动视觉轮次用完，修正后新图须另获许可。

## 2026-10-08 `_12` 原版单位与报告入口完整包

`_12` 从应用源码 `56e5783290e23c812341d6e52c525053a8d20f96` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_12\START.cmd`，manifest SHA256 `3f1d50929eae4529ff4de46ebd4f54cec0a76e21cf3b37e17411e2444af5cad1`、EXE SHA256 `b6c4d2a498fee9be3e61aee1acd92dfdb2f071925a9ddbb0604d3b32073d0009`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-202-original-units-package-stage.log)、[包级验证](logs/u7-203-original-units-package-verify.log)退出 0，[结果 JSON](evidence/u7-original-units-package-result.json)记录 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动和匿名合成财报四实物。包内已包含下节七处单位和报告入口位置修正；**没有 `_12` 获准原生截图**，`_8` 图是旧状态。本机包级通过不代表全场景录屏一致或原版完整报告严格等价。

## 2026-10-08 四形式原版单位与底部报告入口：非截图修正

录屏 `full-028.png` 显示七处金额/税率单位为输入框右侧独立文字；Qt 源码现按原帧添加“元、%、元/月”，仍按原 `extraSocial` 等字段向引擎传值。原 `qgsdbcsdlg.cpp` 只有测算/清空操作，Qt 先前实算后出现的“打开完整报告”链接占用了底部四条资料的一部分；现四形式页不显示这条额外链接，完整 HTML 报告仍通过结果框右键菜单在独立浏览器打开。居间费原 `qjjfdlg.cpp` 有报告按钮，保持其结果态入口。

[Qt 构建](logs/u7-199-original-units-qt-build.log)、[业务构建](logs/u7-201-original-units-business-build.log)退出 0；[非截图测试](logs/u7-200-original-units-qt-tests.log) 6 Pass、0 Fail，验证七处单位相对位置、报告按钮状态与右键提示、两页 1248×828/96 DPI 零滚动、四/六卡计算及 54 场景契约。**此源码尚未进入 `_11` 包，亦无修正后获准原生截图**；`_8` 四图仍展示旧字段、旧复选框和旧报告链接。

## 2026-10-08 `_11` 四形式原版复选框完整包

`_11` 从应用源码 `55d83c5c2f9dfb18b14cc69cf6604777e0734379` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_11\START.cmd`，manifest SHA256 `79e5d061fbf98f41157bc538774f222345ca0565ee84d2523a7b9495d4197d37`、EXE SHA256 `3f41de87b9a6c944dc8b18bcab3c2627a69001923130e83686cd492ee86714a0`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-197-fourforms-social-checkbox-package-stage.log)、[包级验证](logs/u7-198-fourforms-social-checkbox-package-verify.log)退出 0，[结果 JSON](evidence/u7-fourforms-social-checkbox-package-result.json)证明 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动与匿名合成财报四实物。包中已包含下节原版复选框修正及 `_10` 字段原名；**没有 `_11` 获准截图**，`_8` 图仍是旧控件。本机包级通过不能证明逐页录屏一致或原版完整报告严格等价。

## 2026-10-08 四形式第一卡复选框：非截图修正

原录屏 `full-028.png` 的第一卡在卡头显示“单位额外还承担社保公积金单位方面的费用”复选框；原 `qgsdbcsdlg.cpp` 从 INI 布尔值恢复选中状态，缺键时为未选中，`CalcGZ` 依据它分支。Qt 现用相同文案和可见勾选，继续写入既有 `extraSocial` 0/1 请求字段，缺省从旧 Qt 的 1 改回原版的 0；默认计算因此会变化，两种取值的字段语义、公式和税率不变。原源码 SHA256 和回退点见 [当前版本](../current-version.md)。

[Qt 构建](logs/u7-194-fourforms-social-checkbox-qt-build.log)、[业务构建](logs/u7-196-fourforms-social-checkbox-business-build.log)退出 0；[非截图测试](logs/u7-195-fourforms-social-checkbox-tests.log) 6 Pass、0 Fail，涵盖勾选项文字与可见性、默认未勾选、两种原引擎实算结果、参数变动后旧结果失效、切页保存以及四形式/居间费零滚动。**该修正尚未进入 `_10` 包，也无新获准截图**；此前 `_8` 四图仅证明旧复选框布局之前的页面。独立打包与修正后视觉仍待完成。

## 2026-10-08 `_10` 四形式原名独立内部包

`_10` 从应用源码 `3007c3c1d5b9e35c37e85f2ebec935d0fb2fd250` 独立打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_10\START.cmd`；manifest SHA256 `9607ccec2240bd0dc2584a96e1ac5441dd3722f65e65e0a2db866bde78967660`、EXE SHA256 `65873d70e10b9604b36378dfe7075a54f457b82b6f958a21bd3acedc8233f932`，U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-192-fourforms-original-label-package-stage.log)、[包级验证](logs/u7-193-fourforms-original-label-package-verify.log)退出 0，[结果 JSON](evidence/u7-fourforms-original-label-package-result.json)记录 5518 文件哈希、149 篇文库、1506 份合同、Windows Qt 启动及匿名合成财报四实物。包中包含下节四形式原名修正和此前居间费年度标签；**没有本包修正后获准截图**，`_8` 图为旧文字状态。本机包级通过不代表逐页录屏或完整报告严格等价。

## 2026-10-08 四形式原帧标题和字段名：非截图修正

原录屏 `full-028.png` 的四形式页面标题为“四类缴纳个税方式对比测算；这里只考虑全年只取得其中某一项收入，不考虑同时取得多种收入的组合情况”，而 `_8` 截图中为解释性改写；原 `qgsdbcsdlg.cpp` 的 `lineEdit_zsr/sb/gjj/zxfjkc` 提示确认年税前总收入和每月个人承担额。现把标题及七个明显缩写字段恢复为原帧名称，依旧使用原 `gross/social/fund/special/assessedRate/exemptAmount/cost` 字段和原引擎，不更改公式或参数值。长字段通过调整标签宽度在原结果卡同排显示。

[Qt 编译](logs/u7-189-fourforms-original-label-qt-build.log)、[业务编译](logs/u7-191-fourforms-original-label-business-build.log)退出 0；[非截图 Qt 定向回归](logs/u7-190-fourforms-original-label-tests.log) 5 Pass、0 Fail：原标题与七个字段均未截断，1248×828/96 DPI 下结果卡几何仍为首框 `(238,321)`、第二排 `(238,562)`，外层/表单滚动为 0，四卡实算、居间费六卡实算及 54 场景契约通过。`_9` 包和此前 `_8` 获准截图**均不包含本次文字修正**；源码尚无新包或获准图片，不能由非截图断言宣称视觉一致。原帧独立“元/元每月”等单位显示及实算后报告入口还需继续核对。

## 2026-10-08 `_9` 居间费年度标签独立内部包

从源码 `c1f584289214f0edb3e2e1ea10585d4b519471f2` 完成 `_9` 内部包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_9\START.cmd`，manifest SHA256 `0eb3795a2285798f048f08c34b942d7efb4f540129c4ddbff4871b5a0b418942`、EXE SHA256 `d7cf26b07d3fb8aa8fe26ae7c84731cdfbce157c5015501153acd293656672e6`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-187-annual-input-package-stage.log)、[包级验证](logs/u7-188-annual-input-package-verify.log)退出 0，[结果 JSON](evidence/u7-annual-input-package-result.json)记录 5518 哈希、149 篇文库、1506 份合同、Windows Qt 启动与匿名合成财报四实物。上一节年度字段更正已进入此包；**无 `_9` 新图**，不能用 `_8` 旧标签画面证明其视觉效果。本机包级通过亦非原版报告严格同输入等价。

## 2026-10-08 居间费原字段年度口径核对与非截图修正

对照录屏 `full-140.png`，旧 Qt 将右下“年老板工资”写成“老板月工资”。原源码 `qjjfdlg.cpp` 的 `label_lbgz_tip`（第 238—240 行）说明输入的是**老板一整年的工资和年终奖总金额**，0/留空时自动优化；`qjjfthread.cpp`（第 509—519 行）使用 `m_dlbgz/12` 得月工资，证明该参数是年度总金额。现只更正场景字段标题与帮助、右下可见标签，并把已有年度成本字段标明“年”；保持 `bossSalary` 请求值、引擎函数和报告正文不变。原文件哈希及回退信息见 [当前版本](../current-version.md)。

[Qt 编译](logs/u7-184-intermediary-annual-label-qt-build.log)与[业务编译](logs/u7-186-intermediary-annual-label-business-build.log)退出 0；[非截图功能回归](logs/u7-185-intermediary-annual-label-tests.log) 5 Pass、0 Fail，覆盖原名与文字宽度、输入可访问名和全年提示、两页零滚动、原引擎实算、54 场景契约和计算样例。此源码**未进入 `_8` 包**；上一节 `_8` 四图仍显示旧“老板月工资”，不能作为本修正的视觉证据。新自动视觉核验需要另获许可。

## 2026-10-08 `_8` 获准原生 Qt 四图

用户批准一轮 `_8` 四形式和居间费的空态/实算截图。[测试程序编译](logs/u7-183-approved-u8-build.log)退出 0，[一次批量截图日志](logs/u7-183-approved-u8-visual.log) 3 Pass、0 Fail、0 Skip，1248×828/96 DPI。图片已直接贴在聊天，并归档：

| 场景 | 未测算 | 实算 | 对照结果 |
| --- | --- | --- | --- |
| 四形式 | [原生图](screenshots/u7-183-approved-u8-income-forms-empty-1248.png) | [原生图](screenshots/u7-183-approved-u8-income-forms-result-1248.png) | `_7` 顶部输入区可见竖滚动条已消失；整页、表单和四张卡片滚动最大值为 0。首蓝框 `(238,321)`，录屏约 `(236,321)`。四卡真实结果可读。 |
| 居间费 | [原生图](screenshots/u7-183-approved-u8-intermediary-empty-1248.png) | [原生图](screenshots/u7-183-approved-u8-intermediary-result-1248.png) | `_7` 首次进入误报“参数已变更”已消失；六框均为“尚未测算”。六卡真实结果可读、无省略，整页与可见滚动值为 0；右列 x=`703`，录屏约 x=`703`。 |

图片来自与 `_8` 包**相同应用源码的 Qt 测试程序，而非包内 EXE**。录屏原帧 `full-028.png` / `full-140.png` 为未测算状态；当前适配用户选择的蓝白配色。仍可见文字差异：四形式“全年收入”“每月社保”“每月公积金”等比原帧短，居间费“所在地”“月免税额”“成本费用”等也缩写；部分原帧含年/月单位，不能只为排版盲改字段。两页实算后“打开完整报告”与底部最后一条资料挤在同一行，原帧只证明未测算时无此按钮，尚无原版实算帧定论。须先以原源码核对文字与单位，再改界面。本轮自动视觉许可已用完；四图证明已观察到的两项修正，不证明全部 54 场景或原版报告等价。

## 2026-10-08 `_8` 独立包：滚动和空态修正已验，视觉待许可

源码 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe` 已组成独立 `_8` 内部候选，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`；manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`、业务 EXE SHA256 `f5a710e96713b6113bd5d709c0322d0534903ea7ca063696811543c3a8d18b59`。基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。[打包](logs/u7-181-scroll-state-package-stage.log)、[包级校验](logs/u7-182-scroll-state-package-verify.log)退出 0；[结果 JSON](evidence/u7-scroll-state-package-result.json)记录 5518 文件哈希、Windows Qt 启动、149 篇文章、1506 份合同与匿名合成财报四实物。此包包含下一节修正前图暴露的两处源码修复，但**没有修正后原生图**；本机包级和非截图 Qt 断言不等于逐页视觉验收。

## 2026-10-08 `_7` 获准原生截图与随后非截图修正

用户批准一轮 `_7` 四形式、居间费的空态/实算截图。[测试程序编译](logs/u7-175-approved-comparison-build.log)退出 0；一次批量运行 [原生 Qt 日志](logs/u7-175-approved-comparison-visual.log) 3 Pass、0 Fail、0 Skip，1248×828、96 DPI；画面已直接贴在聊天中。这四张来自**与 `_7` 包相同应用源码的 Qt 测试程序，不是包内 EXE**：

| 场景 | 空态 | 实算 | 对照结果 |
| --- | --- | --- | --- |
| 四形式 | [原生图](screenshots/u7-175-approved-income-forms-empty-1248.png) | [原生图](screenshots/u7-175-approved-income-forms-result-1248.png) | 结果卡蓝框首排 y=321，与录屏帧约 y=321 接近；顶部共同输入区右侧出现 1 像素溢出触发的竖滚动，违反无滚动要求。 |
| 居间费 | [原生图](screenshots/u7-175-approved-intermediary-empty-1248.png) | [原生图](screenshots/u7-175-approved-intermediary-result-1248.png) | 六卡蓝框约 y=243/437/623，右列 x=703；首次切换空态误显示“参数已变更，请重新计算”，继承了前一场景的结果标记。 |

[不抓图的诊断](logs/u7-176-comparison-diagnostic.log)测得四形式滚动区 81 像素、内容 82 像素，竖滚动最大值 1；居间费切换后可访问空态描述误为旧结果失效。随后把四形式网格纵向间距从 2 改为 1 像素，场景切换时清除上一场景结果标记。[修正后 Qt 功能回归](logs/u7-180-comparison-final-functional.log) 8 Pass、0 Fail：四形式滚动区和内容均 81 像素，整页/表单/卡片零滚动；居间费初开为“尚未测算”；两个场景均可实算，改参数后仍正确提示结果失效；54 场景契约和计算样例通过。[Qt 构建](logs/u7-177-comparison-final-qt-build.log)、[业务编译](logs/u7-179-comparison-business-build.log)退出 0。此次**没有抓取修正后自动图片**；本节四图只证明 `_7` 修正前状态，修正后视觉待另获许可，不宣称完整逐页录屏等价。

## 2026-10-08 `_7` 几何修正独立内部包

从源码 `c67bb4042f59ba1f77fe6f08af1fdb662cebf8bb` 打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_7\START.cmd`。manifest SHA256 `54f9a565e87933ed65e8e7d8b1582f6aea91cc2b587b02e58fe2208837501f8f`、EXE SHA256 `52c9486a8db0e0e0c1927729ec67da966baca4473694cc756edb287c35b89b8a`；[业务编译](logs/u7-172-comparison-business-build.log)、[打包](logs/u7-173-comparison-package-stage.log)、[包级验证](logs/u7-174-comparison-package-verify.log)退出 0，5518 哈希、Windows Qt 启动、匿名财报四实物、149 篇文章和 1506 份合同通过。[结果 JSON](evidence/u7-comparison-package-result.json)。包级校验不等于页面视觉核验；下一节几何数据来自同源码测试程序，但**尚未抓取 `_7` 原生 Qt 修正后图片**。

## 2026-10-08 多形式与居间费结果卡非截图几何修正

原帧 `full-028.png`、`full-140.png` 是未测算页；此前 `_4` 实算截图的四形式蓝框上沿约 y=333、居间费上/中/下三排约 y=245/449/635。检查 Qt 控件实测发现，卡片内原本指定 `setFixedHeight(26)` 的输入实际为 36 像素：全局 `QWidget#smartTaxWorkspace QLineEdit/QComboBox` 的 `min-height:34px` 覆盖了场景布局。仅在结果卡下把输入限制为 26 像素，卡片内部留白收紧；居间费两列宽度按录屏调整。没有改请求值、引擎或报告 HTML。

在原生 Qt 1248×828、96 DPI 上执行**非截图** `recordingComparisonGeometry recordingFooterLinks sidebarRecordingArticles peopleSyncSourceBehavior scenarioContracts calculationExamples`，[Qt 构建](logs/u7-170-comparison-compact-qt-build.log)退出 0，[日志](logs/u7-171-comparison-compact-qt-tests.log) 8 Pass、0 Fail。蓝框实测左上角：四形式首排 `(238,321)`、第二排 `(238,562)`，原帧约 `(236,321)`、`(236,559)`；居间费左上 `(203,243)`、中排 `(203,437)`、下排 `(203,623)`，右列 x=`703`，原帧约左 x=`200`、右 x=`703`，三排 y=`241/433/625`。卡片输入实测 26 像素，空态卡内无滚动；实算后的资料入口和结果回归亦通过。差异现为数个像素，**尚无修正后截图，不能凭几何断言宣称视觉完全一致**。旧 `_6` 包及以下 `_5`/`_4` 图片均不含本修正；独立新包待验。

## 2026-10-08 `_6` 右下角入口完整内部包

`_6` 包采用源码 `0aeb36639dd8a636309668639014e33a4bd9934b`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_6\START.cmd`。manifest SHA256 `ff5bd5d73151d8397dc594a4280c01c1f43361bf2fa1de69c0e39151ced11dcf`、EXE SHA256 `a54ddc5ea7e32c9ecbbae6d8772b33fbfbe22585621480eb7c39c5b40eaefe08`。[业务编译](logs/u7-167-people-footer-business-build.log)、[打包](logs/u7-168-people-footer-package-stage.log)、[包级验证](logs/u7-169-people-footer-package-verify.log)退出 0，5518 文件哈希、原生 Qt 启动、匿名财报四实物、149 篇文章及 1506 份合同通过。[机器结果](evidence/u7-people-footer-package-result.json)。包内右下角入口已按录屏文字和已有文库资源接通；**没有 `_6` 修正后的自动截图**。下一节两图属于 `_5`，仅证明修正前的同步状态和差异。

## 2026-10-08 `_5` 获准多人同步截图与后续右下角修正

用户允许一轮 `_5` 多人页原生 Qt 自动截图。固定 `_5` 应用源码 `af31298acae49cb69f0b2022be5320ed28db17c1` 的测试程序一次批量执行 `uiLifecycleAndCapture recordingViewportAndResultReveal peopleSyncSourceBehavior`，[原生日志](logs/u7-165-people-approved-visual.log) 5 Pass、0 Fail、0 Skip、约 42 秒；含 54 场景原引擎实算及可见滚动断言。1248×828 / 96 DPI 下，[一人同步未测算](screenshots/u7-165-people-sync-planning-1248.png)和[加入第二人后的实算](screenshots/u7-165-people-sync-result-1248.png)已直接贴在聊天中。两张均为与 `_5` 包**相同应用源码**的 Qt 测试程序截图，非包内 EXE 截图；截图只能记录结果终态，动效由现有 Qt 测试单独覆盖。

对照录屏 `full-024.png`：同步勾选、首行扣除、五个可见人员位置加汇总、测算与清空按钮同屏；表格上沿约 y=486（原版约 y=482），按钮上沿约 y=743（原版约 y=743），整页及可见区域滚动为 0。测试样例上方扣除 1000/500/2000 与录屏已保存的 912.9/172.8/3000 不同，因此金额值不是同输入视觉比较。`_5` 的空态用浅蓝边框明确框出，实算后深蓝底白字可读。**仍有明确差异**：录屏右下角“发工资的8个证据链”在 `_5` 中缺失，当前相近文章只在左栏且名称不同；表格提示语不同；录屏原样深色皮肤按用户选择适配为蓝白色。

此后源码已补右下角原名入口，使用包内已有 `article-1-9`，并把提示改成录屏措辞；[Qt 构建](logs/u7-166-people-footer-qt-build.log)退出 0，[非截图定向测试](logs/u7-166-people-footer-functional.log) 6 Pass、0 Fail。Qt 几何断言测得入口 x=1041/y=750，原帧约 x=1052/y=753；入口可见、文字完整、资源有效，54 场景契约和多人同步回归通过。该后续源码修正**不在 `_5` 包和本节两张截图中**，实际视觉及完整包待下一步验核。以上不证明逐页原样等价、严格报告同输入等价或 125%/150% DPI。

## 2026-10-08 U7 `_5` 独立内部包与 `_4` 获准修正后截图

U7 `_5` 从源码 `af31298acae49cb69f0b2022be5320ed28db17c1` 打包，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_5\START.cmd`，manifest SHA256 `08edb86a3bc4d20a54b33090980ce2bab41500bd7131d0bcc6585b88a681b63c`、EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`；[打包](logs/u7-163-people-package-stage.log)、[包级核验](logs/u7-164-people-package-verify.log)退出 0，5518 文件、149 篇文库、1506 份合同及匿名财报四实物通过。[结果 JSON](evidence/u7-people-package-result.json)。包内多人同步功能的非截图回归见下节；**本节六张图片均来自 `_4`，不包含新多人控件**。

用户批准一轮 `_4` 修正后抓图：在独立固定源码 `583c924508e214ec09b5de9f163d6577f26e78f8` 上编译 Qt 5.9 测试程序，[构建记录](logs/u7-162-postfix-visual-build.log)；一次批量运行 `uiLifecycleAndCapture recordingViewportAndResultReveal recordingEquityDrag nativeWindowSizesAndDpi`，[完整原生日志](logs/u7-162-postfix-approved-visual.log) **6 Pass、0 Fail、0 Skip**。本机 96 DPI / ratio 1，实测 1248×828、1366×828、1920×1080；其中 54 场景实算后所测整页与可见区域无横纵滚动。截图来自与 `_4` 包**相同源码**的测试程序，不是包内 EXE；一次批量抓图没有证明 125%/150% DPI 或所有录屏专属交互。图片已直接贴在聊天。

| 原录屏帧 | `_4` 修正后原生 Qt 图 | 观察 |
| --- | --- | --- |
| 多形式 `full-028.png` | [未测算](screenshots/u7-162-postfix-recording-income-forms-1248.png)、[实算](screenshots/u7-162-postfix-recording-income-forms-result-1248.png) | 底部四条标题横向铺开且可读；蓝色结果框仍约从 y=334 开始，录屏约 y=320。实算后“打开完整报告”占底部右侧位置。 |
| 居间费 `full-140.png` | [未测算](screenshots/u7-162-postfix-recording-intermediary-1248.png)、[实算](screenshots/u7-162-postfix-recording-intermediary-result-1248.png) | 五条标题横向分布；第一及第六结果长行已换行、画面中无省略号。蓝框约 y=245，录屏约 y=240；报告入口在算后另占底部右侧。 |
| 股权 `full-088.png` | [空席位](screenshots/u7-162-postfix-recording-equity-drag-empty-1248.png)、[实算](screenshots/u7-162-postfix-recording-equity-drag-result-1248.png) | 三条资料标题可见，结果区和十席位同屏；右侧先前的 3 像素滚动消失，实算文字在蓝框中可读。 |

此轮解决 `_3` 截图发现的标题拥挤、居间费省略与股权细滚动，但仍有上述位置差异及资料目标缺口。`_5` 新同步控件尚未获准新视觉核验，也未做严格原版报告等价、生产账号及干净 Windows 测试。

## 2026-10-08 多人同步交互源码与非截图回归

Qt 多人页新增录屏同名勾选，选中时“当前人数：1 人”对应一条真实可见记录，首行社保、公积金、专项扣除从上方单人字段同步且不可直接编辑；取消同步删除首行，再选中插入首行；清空时保留已同步的首行。仍须第二条实际人员记录才可通过原引擎测算。会话草稿、元/万元切换和五人上限保持一致。改动在 `app/smarttaxworkspace.*`，测试在 `tests/smart-tax-test.cpp`；未修改历史计算函数或报告正文。[Qt 定向测试](logs/u7-158-people-sync-qt-tests.log) 5 Pass、0 Fail，[测试程序编译](logs/u7-157-people-sync-qt-build.log)与[业务版编译](logs/u7-161-people-sync-business-build.log)退出 0。[UI 壳静态检查](logs/u7-159-people-sync-ui-shell-static.log)通过；[通用 build-readiness 尝试](logs/u7-160-people-sync-build-readiness-failed.log)因开发 PATH 与生成头文件位置失败，单列而不算通过。这些都是**非截图证据**；尚无本改动的完整包及原生视觉核验，旧 `_4` 不含本改动。

## 2026-10-08 多人页录屏与原源码交互复核

原帧 `build/recording-reference/full-024.png` 展示已勾选的同步项、表格第一行三项扣除及“当前人数：1 人”。原归档 `qgzchdrdlg.cpp`（SHA256 `859fe49bd0aa53fe81301fed6fe62b8f5a397f95157541969903a80d5e9bb74e`）核对结果：`on_checkBox_sync_clicked` 勾选时将上方单人扣除插入第一行、取消时移除；社保、公积金、专项附加扣除三个 `textChanged` 随勾选状态持续同步；清空人员时若已同步则保留第一行；原计算按钮在人数 ≤1 时给出至少两人的提示。人数还会由 `/grsds/dr_count` 的 INI 保存值恢复，不能把录屏这一帧当作全新安装默认值证明。当前 Qt 起始两条记录、缺同步控件，是可在不动引擎公式与至少两人校验的前提下修复的 UI 交互差异。下文较早的“不能仅改显示数字”应按此解释。此次只复查现存证据，没有新增自动截图，也未更改运行包 U7 `_4`。

## 2026-10-08 资料字条修正后 U7 `_4` 独立内部包

源码 `583c924508e214ec09b5de9f163d6577f26e78f8` / `checkpoint/20261008-u7-footer-visual-fix` 已组成独立目录 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`，不覆盖 `_3` 或 U6 `_2`。manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`，EXE SHA256 `d7015d7c5cbc9e89825b9481eb736f486d607bf3d0833658494f4420af499471`。[打包](logs/u7-155-footer-postfix-package-stage.log)和[包级校验](logs/u7-156-footer-postfix-package-verify.log)退出 0：5518 文件哈希、Windows Qt 平台启动、149 篇文库、1506 份合同和匿名财报四实物。[结果 JSON](evidence/u7-footer-postfix-package-result.json)。本机包级成功不能证明 `_4` 修正后画面与原录屏相同；下节六张截图仍是 `_3`，视觉重新抓取须按 impeccable 技能另获许可。严格原版报告等价、125%/150% DPI、生产账号与干净 Windows 未验。

## 2026-10-08 `_3` 获准的底部资料截图与后续源码修正

用户批准一次 U7 `_3` 原生 Qt 抓图轮次。以包内同源码 `201eb8ca00095721b03896c2379ccf8938b64a19` 的 Qt 测试程序，在实际 1248×828 / 96 DPI 窗口一次批量运行 `uiLifecycleAndCapture recordingViewportAndResultReveal recordingEquityDrag nativeWindowSizesAndDpi`，结果 **4 Pass、2 Fail、0 Skip**；[完整日志](logs/u7-150-footer-approved-visual.log)。测试在股权条件字段与按钮区域断言、实算后 3 像素表单滚动处失败，不能将这轮称为 U7 视觉通过。图片不是从 `_3` 包内 EXE 直接抓取。

| 原录屏帧 | `_3` 空态与实算截图 | 本轮看到的差异 |
| --- | --- | --- |
| 多形式 `full-028.png` | [空态](screenshots/u7-151-footer-recording-income-forms-1248.png)、[实算](screenshots/u7-151-footer-recording-income-forms-result-1248.png) | 原版底部四条资料在结果区下方横向铺开，当前四条虽出现但字号很小且挤在左侧；原版蓝结果框约从 y=320 起，当前约 y=334。测算后额外出现完整报告入口。 |
| 居间费 `full-140.png` | [空态](screenshots/u7-151-footer-recording-intermediary-1248.png)、[实算](screenshots/u7-151-footer-recording-intermediary-result-1248.png) | 五条原文案出现，但挤在左侧；第一与第六结果框的长行被省略号截断。原版六个蓝框从约 y=240 起，当前约 y=245。 |
| 股权 `full-088.png` | [空席位](screenshots/u7-151-footer-recording-equity-drag-empty-1248.png)、[实算](screenshots/u7-151-footer-recording-equity-drag-result-1248.png) | 三条资料位于结果区下方，原版位置大致对应；当前字号偏小、间距不同，右侧有可见细滚动条，实算时表单最大滚动值为 3。 |

依据上述画面，后续源码修正资料字条字号和横向分布、股权底部高度，以及居间费结果卡前四条叙述的自动换行/行距。没有改公式、税率、授权判断、请求字段或独立完整报告。修正后[非截图 Qt 回归](logs/u7-152-footer-postfix-qt-tests.log) 10 Pass、0 Fail，测得居间费六卡样本不再有自动省略号和内部滚动、股权实算后可见滚动区为 0，并核对三页资料标题与真实目标；[静态检查](logs/u7-153-footer-postfix-static.log)和[业务源码构建](logs/u7-154-footer-postfix-business-build.log)通过。**本轮截图均为修正前画面**；修正后尚无自动视觉核验或新完整包，不能据几何断言宣称录屏排版已验收。刚批准的视觉轮次已经用完。

## 2026-10-08 底部资料入口 U7 `_3` 独立内部包

源码 `201eb8ca00095721b03896c2379ccf8938b64a19` / `checkpoint/20261008-u7-footer-articles` 已组成独立目录 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_3\START.cmd`，不覆盖 U7 `_2` 或 U6 `_2`。manifest SHA256 `2bd90f2ab5ed0d75563a1892d9094a41e0384ee650897ed18b79dc6d09b602a5`，EXE SHA256 `c1c916133f96ecae620c92a988141ee4ff7bb4f99e84d57b20d91549f9eae3d1`。[打包](logs/u7-148-footer-package-stage.log)和[包级校验](logs/u7-149-footer-package-verify.log)均退出 0：5518 文件哈希、Windows Qt 平台启动、149 篇文库、1506 份合同，以及匿名财报生成财务/税务 HTML 和 PPTX 四实物。[结果 JSON](evidence/u7-footer-package-result.json)。这只证明本机包级路径可用；底部字条新画面尚无自动 Qt 截图，严格原版报告等价、125%/150% DPI、生产账号、干净 Windows 仍未验。

## 2026-10-08 三页底部资料入口源码回归（修正后视觉待核）

对照原录屏 `full-028.png`、`full-140.png`、`full-088.png`，多形式、居间费及股权结果下方分别恢复 4、5、3 条原文字条。已有文库可对应多形式 `article-1-17` / `article-1-16`、股权 `article-5-1`，居间费合同进入原合同资料类别；资料包找不到唯一原文的 8 条禁用并提示。多形式和居间费的“打开完整报告”在完成计算后显现，仍打开原引擎的独立 HTML；股权完整报告继续在结果框右上角。未改税率、公式、字段和报告正文。

[Qt 非截图回归](logs/u7-145-footer-qt-tests.log) 10 Pass、0 Fail、0 Skip：核对三页标题、次序、状态和 PDF/合同目标；在 1248×828 窗口检查标题未截断、字条在窗口内、股权表单横纵零滚动，并重跑左栏/年薪入口、54 场景合同、算税样例及展示契约。[静态检查](logs/u7-146-footer-static.log)通过；[独立业务版编译](logs/u7-147-footer-business-build.log)退出 0。本轮**没有新自动截图**，上述几何断言不等于视觉验收。上一节的 U7 `_2` 图片均是本次修改之前；当前已验完整包仍为 `_2`，尚不含底部字条。

## 2026-10-08 四页左栏修正后的获准原生截图

用户在 U7 `_2` 独立包完成本机包级检查后，批准一次新原生 Qt 截图轮次；只运行一次批量 `uiLifecycleAndCapture recordingViewportAndResultReveal recordingTaxBurdenDual recordingEquityDrag nativeWindowSizesAndDpi`。结果 7 Pass、0 Fail、0 Skip，54 场景原引擎实算与可见滚动断言为 0；当前屏幕 96 DPI / ratio 1，窗口实际 1248×828、1366×828、1920×1080。[完整日志](logs/u7-143-sidebar-approved-visual.log)。截图由当前源码的 Qt 测试程序生成，与 U7 `_2` 包内源码 `ec7779edd7da0ef1f361e355dec3669668e91730` 相同，但**不是从包内 EXE 抓图**。

| 页及原录屏 | 当前原生 Qt 截图 | 结论与仍有差异 |
| --- | --- | --- |
| 年薪 `full-008.png` | [未测算](screenshots/u7-144-sidebar-annual-1248.png)、[实算](screenshots/u7-144-sidebar-annual-result-1248.png) | 左栏 8 条和结果下方 6 条在录屏对应区域可见；白框输入、深蓝实算输出均同屏。底部 3 条缺原版正文而禁用；录屏按钮配色已按用户确认的 B 蓝白替换。 |
| 多人 `full-024.png` | [未测算](screenshots/u7-144-sidebar-people-1248.png) | 左栏 6 条可见，表格 5 行及汇总同屏，操作按钮在下方。原版默认 1 人并有同步勾选，当前默认 2 名真实记录且无同步勾选；原引擎要求 2–5 名输入，不能仅改显示数字。 |
| 多形式 `full-028.png` | [未测算](screenshots/u7-144-sidebar-income-forms-1248.png)、[实算](screenshots/u7-144-sidebar-income-forms-result-1248.png) | 左栏 6 条出现，其中核定个体户链接因目标不唯一禁用；四块结果及操作同屏。原版蓝色结果框从约 y=320 起，当前从约 y=334 起；原版底部四条资料未恢复，当前为“打开完整报告”。 |
| 股权 `full-088.png` | [空席位](screenshots/u7-144-sidebar-equity-1248.png) | 左栏 2 条出现；四类原身份图、十席位、连接线、按钮和蓝色结果框同屏。原版结果框下方三条资料仍缺，当前该处留白。 |

本轮显示左栏文字未被截断、单页没有可见横纵滚动；它不证明每个页面内容和交互都与录屏一致，也不代替包内 EXE 直接截图、125%/150% DPI 或严格报告等价。此前许可的一轮已经用完，后续自动截图须再获准。

## 2026-10-08 左栏入口独立 U7 内部候选包

从源码 `ec7779edd7da0ef1f361e355dec3669668e91730` / `checkpoint/20261008-u7-context-article-rail` 打包至 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，未覆盖 `_1` 或 U6 `_2`。manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`。Qt 5.9/MinGW Release `business_engine` 用 `-ffloat-store` 编译；U6 已验 manifest 中非 EXE 资源逐件核哈希后复制，含文库 149、合同 1506、workers 和 PPT 运行环境，共 5518 文件。[打包记录](logs/u7-141-sidebar-package-stage.log)。

`verify-smart-tax-internal.py` 在隔离开发环境变量的本机 Windows Qt 子进程中通过 5518 文件清单哈希、平台插件启动自检、同一合成财报的财务/税务 HTML/PPTX 四份实物生成；退出 0。[包级日志](logs/u7-142-sidebar-package-verify.log)、[结果 JSON](evidence/u7-sidebar-package-result.json)。这是本机包级运行证据，不证明新增左栏已经经过自动视觉核对，不证明原版报告严格同输入等价、125%/150% DPI、生产账号或干净 Windows。运行时可能新增清单外日志；核验只承诺清单所列 5518 文件哈希。下一步需在用户允许的新自动视觉轮次检查 `_2` 左栏画面。

## 2026-10-08 原录屏四页的左栏资料入口

关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，起点 `47e364aa5355c8648ecad81aa57f9abb2c24aaa3`。对照录屏 `full-008.png`、`full-024.png`、`full-028.png`、`full-088.png`：四页左下角都有随场景变化的文章标题；旧 Qt 仅有七项模块导航，左栏资料区缺失。现恢复年薪 8 条、多人 6 条、多形式 6 条、股权 2 条。包内 `library/index.json` 的 149 篇文章中，年薪、多人、股权的目标均可找到；多形式页 6 条中 5 条可直接匹配，核定个体户文章按定期定额、核定利润率和核定附征率分成不同正文，未证明录屏那一条的实际目标，因此禁用并提示，不任选其一。年薪“专项附加扣除如何扣”指向 `article-1-14`《发工资的8项专项附加扣除》，其 PDF 首屏确有该主题；“年中更新专项附加扣除如何处理”指向 `article-1-40-1`，首屏明确讨论年中变更。场景切换、返回首页、切换模块时左栏同步更新或隐藏；打开 PDF 走原 `tax-library` 授权和资料路径检查。

[Qt 非截图回归](logs/u7-139-sidebar-qt-tests.log) 9 Pass、0 Fail、0 Skip：检查左栏标题/ID/可用性、实际 PDF 文件 URL、长标题字体宽度、1248×828 的 y=484–794、四种场景切换、首页和文库切换；复跑年薪底部链接、文库导航、54 场景合同、计算样例、展示契约和股权稀疏席位。[静态检查](logs/u7-138-sidebar-static.log)通过，独立 Qt 5.9/MinGW `business_engine` Release `-ffloat-store` [编译](logs/u7-140-sidebar-business-build.log)退出 0，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`。本轮没有自动截图，也未从新源码制作完整测试包；左栏最终像素位置、文字观感尚不能宣称视觉通过。旧 U7 `_1` 仍是上一个已验包，左栏变化仅在当前源码构建中。

## 2026-10-08 年薪修正后获准的一轮 Qt 截图

关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，起点 `d44e6eb7beeef5bb4d8280c20ee1b151b0c6e8ed`。用户允许再抓取一次修正后的真实 Qt 页面。本轮仅运行一次批量 `uiLifecycleAndCapture recordingViewportAndResultReveal recordingTaxBurdenDual recordingEquityDrag nativeWindowSizesAndDpi`，7 Pass、0 Fail、0 Skip、耗时约 49 秒；其中 54 场景实际调用原引擎计算，所测可见整页、表单和结果区滚动断言为 0；本机 96 DPI、ratio 1，实际窗口分别为 1248×828、1366×828、1920×1080。[本轮完整日志](logs/u7-137-postfix-visual-round.log)。这是一轮批量截图，不是逐页人工交互验收，也没有测试 125%／150% DPI。

| 录屏对照 | 修正后 Qt 画面与判定 |
| --- | --- |
| 年薪 `full-008.png` | [未测算](screenshots/u7-137-annual-postfix-empty-1248.png)、[实算](screenshots/u7-137-annual-postfix-result-1248.png)：六个底部资料标题按原顺序显示在结果框下方，结果区深蓝底配白字可读；主要输入、按钮和结果上沿与录屏接近。录屏左栏还有工资相关资料列表，当前左栏没有；底部六项中三项因缺原版正文禁用，因此仍非完整功能复刻。 |
| 多人 `full-024.png` | 五行加汇总及计算按钮同屏。录屏初始仅 1 人并有将其参数同步至下方的勾选项；当前初始 2 名实际人员且无此勾选。现有多人引擎要求 2–5 名真实记录，不能直接将当前计数改为 1 而保持实算。 |
| 居间费 `full-140.png` | 六块结果分区与共同输入在 1248×828 同屏，但长结果文字在深蓝框中被截成省略号；原视频底部五个资料入口仍缺。零滚动不代表结果全文可见。 |
| 税负双场景 `full-160.png` | 两组白色输入/蓝色只读输出与各自测算、清空同屏。原视频场景一的选填进项发票不含税额在当前引擎没有同语义请求字段，不能补一个假计算字段；原底部两篇资料入口未恢复，当前完整报告入口位置不同。 |

本轮截图为**测试程序按当前源码渲染**；独立 U7 内部测试包的源码、manifest 与上一节保持相同，但未从包内 EXE 再抓画面。动态出现效果由现有 Qt 测试的结果渐显断言覆盖，静态截图只记录最终画面。其余录屏页仍须逐项对照文字、资料目标、位置和交互；这轮视觉许可已用完，后续自动截图需再获允许。

## 2026-10-08 独立 U7 内部测试包

从 `cd2d8299609931186ab6ab75834232e1fc7e3d65` / `checkpoint/20261008-u7-annual-recording-links` 打包。入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`；U6 `_2` 原包、已开启的 U6/U7 窗口未替换。Qt 5.9/MinGW Release `business_engine` 用 `-ffloat-store` 编译的 EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`。从 U6 已验 manifest 逐个验哈希复制 5518 个程序与资料文件，U7 manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`，`sourceCommit` 与检查点标签均为 `cd2d8299609931186ab6ab75834232e1fc7e3d65`；[打包日志](logs/u7-135-package-stage.log)。

`verify-smart-tax-internal.py` 在隔离 PATH、清除开发环境变量的 Windows Qt 子进程中通过清单逐件哈希、平台插件启动自检、同一合成财报的财务/税务 HTML/PPTX 四实物生成，149 篇文章和 1506 份合同均找到；[包级日志](logs/u7-136-package-verify.log)、[结果 JSON](evidence/u7-annual-package-result.json)。这证明包在本机可运行和相应合成样本路径可用，未证明四格式原版报告严格等价、真实客户输入、125%／150% DPI、生产账号或干净 Windows。包级自检在候选程序目录产生一个额外日志，不列入清单；自动审批拒绝删除，保留该文件并保持清单文件哈希不变。年薪资料字条修正后没有新的自动截图，按下节记录继续待视觉核验。

## 2026-10-08 续做：用户允许的一轮逐页截图与年薪资料字条

关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，起点 `4dc88958d3249ee69c0d33b71db63c11333769f1`。用户明确允许增加一轮逐页 Qt 核验。一次批量测试运行了 `uiLifecycleAndCapture`、`recordingViewportAndResultReveal`、`recordingTaxBurdenDual`、`recordingEquityDrag`、`nativeWindowSizesAndDpi`，结果 7 Pass、0 Fail、0 Skip；其中首项对 54 个场景填入合法输入并实际计算、保存，逐个检查可见滚动区。原生 1248×828、96 DPI、ratio 1；日志及截图来自**修正前源码**，存于本机 `build/smart-tax-test/capture/`，抽取的录屏原帧在 `build/recording-reference/`。这轮也查看了录屏的年薪、多人、多地、四形式、居间费、股权、税负、个人卖房等关键帧。54 个场景的零滚动测试不等于与录屏 54 页逐项等价：录屏没有展示所有 54 个场景，部分结果长内容和专属交互仍有差异。[批量原生日志](logs/u7-130-approved-visual-round.log)。

| 对照页 | 已确认的情况 |
| --- | --- |
| 年薪 `full-008.png` | 字段、两枚按钮和结果框主要位置接近原帧；原帧结果下方六个资料标题在本轮修正前的 Qt 截图中全缺失 |
| 多人 `full-024.png` | 当前默认 2 名真实人员，录屏默认 1 名并显示 5 行视觉占位；文字、按钮位置仍不完全相同，未改业务记录语义 |
| 多形式 `full-028.png`、居间费 `full-140.png`、股权 `full-088.png`、税负 `full-160.png` | 输入/输出分区和主要操作同屏；原帧底部专属资料字条在现行 Qt 页仍未核实目标，不能标为逐页一致 |
| 个人卖房 `full-204.png` | 两枚按钮与结果上沿的坐标回归保持通过；可见结果未要求整页滚动 |

年薪资料字条现按录屏从左到右恢复六个标题。当前包能确认 `【合同协议】劳务劳动合同` 中三份“签订劳动合同通知书”，以及文章 `article-1-5`《工资个税如何计算》和 `article-1-6`《年终奖个税如何计算》；前者进入真实合同类别，后两者直接打开资料包 PDF，均沿用既有授权检查。其余“入职流程指引”“工资只能通过对公发放吗?”“如何合规发放工资”在 1655 项索引和提供的原源码中无同名正文，显示为禁用并解释缺失，不伪造链接。Qt 非截图回归记录资料按钮顺序、三个真实目标、结果下方位置 `top=648,bottom=709`、切页隐藏，连同 54 场景合同等为 7 Pass、0 Fail；[回归日志](logs/u7-131-annual-links-tests.log)、[静态检查](logs/u7-132-annual-links-static.log)。未取得修正后的新截图；按 impeccable 技能的本轮自动视觉核验限额，不称最终视觉通过。

业务构建 `build/business-engine/release/caishui-ui-shell.exe` 已编译，部署环节因旧 U7 进程占用原部署目录 `qgif.dll` 而失败；[构建和占用记录](logs/u7-133-annual-business-deploy.log)。保留了用户当前打开的 U7 和 U6 窗口，未覆盖原目录。独立 `-ffloat-store` 业务源码编译退出 0，EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`，见[构建摘要](logs/u7-134-annual-floatstore-build.log)；清单和包级实测仍待完成，U6 `_2` 原包不变。

## 2026-10-08 续做：防止业务部署漏带文库

关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，起点 `af0d4b4519fba0a9fd0095fa67464e3f06747d25`。上次 U7 测试目录因未给业务构建传 `-LibraryPath` 而出现空文库。构建脚本此前将文库复制视为可选，即使同时使用 `-EnableBusinessEngine -Deploy` 也能产生可启动但缺资料的目录。本次只对业务版部署增加前置检查：无 `-LibraryPath` 且无 `SYY_LIBRARY_PATH` 时，在编译与替换旧部署目录前报错；普通 UI 壳与不部署的源码编译保持可用。

[缺资料拒绝日志](logs/u7-125-library-deploy-guard.log)：退出码 1，错误明确提示资料参数，旧部署目录时间戳不变。[两种路径预检](logs/u7-127-library-source-preflight.log)：显式参数与环境变量均通过资料检查，随后被故意指定的不存在 Excel worker 拦截，未实际编译或部署；这只证明参数路径处理，不是成功完整打包。[UI 壳静态回归](logs/u7-126-ui-shell-guard-regression.log)、[业务 Adapter 静态回归](logs/u7-128-business-build-static.log)和[Excel 构建静态回归](logs/u7-129-excel-build-static.log)通过。U6 `_2` manifest SHA256 仍为 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；用户已在 U6 窗口确认 149 篇文章。

对桌面 `codex-spec.html` / `phase1-report.html` 的 P3 再核对：原 `qgqsjdlg.cpp` 只调用一个 `GenerateReport` 评估入口，另有 `gqbl`、`gqgg`、`5wt` 三个说明按钮的回调。所引 `qgqsmxdlg`、`qdhdlg` 源文件和相应股权 GIF/视频均未在给定原源码、桌面代码包或 U6 完整包找到；嵌套公司图也没有可核实的原业务契约。股权任意席位及原报告编号已在上一节完成；说明动画与嵌套图按缺资源项登记，不用静态假图替代。此次脚本修改没有新 UI 截图和完整 U7 包验收。

## 2026-10-08 续做：文库空态定位与股权任意席位

关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)，基线 `52e354cee8058dfcd278e107fa1774b18e478144`。用户反馈 U6 文库为空时，本机正在运行的一个窗口实际位于 `build/business-engine/deploy/release/caishui-ui-shell.exe`，即上次给用户的 U7 测试构建；当时该目录没有 `library/index.json`。把 Qt 文库测试指向这个目录，`browseSearchAndOpen` 得到 0 条合同（预期 1506），复现了空文库；指向真正的 U6 `_2/program/library` 则通过。U6 包内 `index.json` 有 149 篇文章和 1506 份合同，1655 个索引条目的文件全部存在，包 manifest 与 EXE SHA256 仍分别为 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、`a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6`。用户随后在实际 U6 窗口确认文库显示 149 篇，空态问题已解决。

已将 U6 已验资料目录复制到 U7 测试构建旁，`index.json` SHA256 一致；Qt `browseSearchAndOpen` 与 `fullMigrationIntegrity` 共 4 Pass、0 Fail，后者核对 2962 个源文件/图片哈希，见[文库完整性日志](logs/u7-124-library-integrity.log)。旧 U7 进程是在复制之前启动，须重启才会重新加载目录。当前 U7 开发测试入口为同一部署目录的 `caishui-ui-shell-u7-next.exe`，使用同目录 Qt DLL、workers、PDFium、library；仅为源码测试构建，不是新的完整业务包或 U6 `_2` 的替换。最终业务源码编译退出 0、该 EXE 与构建输出哈希一致，SHA256 为 `2ebf6197ccde6efa91ee98ee90ad5e360130b73a8e87f3c2eeb22f8d9959e3ad`，隐藏启动存活检查通过；见 [业务构建日志](logs/u7-121-equity-sparse-business-build.log)及[运行检查](logs/u7-123-equity-candidate-smoke.log)。

股权席位修正先用 Qt 交互测试复现“第 6 个空位拒绝放入”和“已占席位无法移至其他空位”；随后将隐藏股东表的每行映射到独立席位编号。四类卡片可放进任意空位，已占卡片可移到空位，目标已占时拒绝且保留原股东；删除后不再压紧其他可见席位。草稿保存席位编号，切页恢复。计算请求把画布席位号传给既有报告入口；历史 `qgqsjdlg.cpp` 同样把占用席位索引传给原 `GenerateReport`。未带席位号的旧请求沿用顺序编号。稀疏席位测试验证第 2、6 号报告文字与画布一致。[Qt 重点回归](logs/u7-120-equity-sparse-regression.log)为 8 Pass、0 Fail、0 Skip，覆盖稀疏放置/移动/碰撞/切页/真实计算、会话草稿、54 场景合同、269 组原股权/注销报告以及 3564 组原函数对照。[静态检查](logs/u7-122-ui-shell-regression.log)通过。受先前 impeccable 自动视觉核验轮次限制，此次未新增或声称逐页视觉截图验收。

桌面 `codex-spec.html` 与 `phase1-report.html` 记录的是 2026-09-23 的 P0–P6 设想，不是当前源码状态；按实际资源与当前 U7 对照如下：

| 桌面文档阶段 | 当前核对结果与下一步 |
| --- | --- |
| P0/P1 集成和字段 | 已有 Qt 模块和 54 个真实场景；文档所写 52 是旧口径。业务字段和历史规则继续以现有引擎与回归为准，不从旧示例代码重新改公式 |
| P2 辅助弹窗 | 五个有历史来源的入口已在 U5 接入；两处文字可读，三处仅有动画引用、缺正文和媒体。另十个弹窗缺原源码/资源契约；按用户要求跳过无依据内容，不造动画或税法说明 |
| P3 股权画布 | 四张原图、十个席位、连接线、拖放和实算已在 U7；本次补任意空位、移动/碰撞及报告席位号。原 `qgqsjdlg.cpp` 已找到：只见一个“开始评估”入口，调用已迁移的原股权报告函数；文档“五种分析模式”并非原窗口的五个选择控件。三个说明按钮确有回调，但它们依赖的动画媒体仍须逐一核验；嵌套公司图尚未证明现有源码支持，不虚构交互 |
| P4 课程/我的 | 课程资源和播放器仍缺；普通构建无生产账号，现有账号专用构建只做本地演练。继续按真实缺口展示 |
| P5 问卷/咨询报告 | 原问卷题目、评分契约缺失；财税报告已有真实财务/税务 HTML/PPTX 路径，但严格原版同输入等价未完成。跳过推断问卷内容 |
| P6 结果动效 | Qt 预览已在 U7 渐显并支持立即显示，完整 HTML 报告另开且保持原字节；文档所写“一次性展示”为旧状态 |

下一步是继续对照原录屏逐页核对专属文字、按钮与文章目标；完整 U7 包、125%/150% DPI、四格式报告同输入和账号环境仍未验收。现有 U6 `_2` 完整包保持原样。

## 2026-09-24 续做：股权提示词与 CI 静态规则

从 `6d804db4c4895633c9e3631c0eea1206b960725e` / `checkpoint/20260924-qt-equity-drag-board` 继续，预定标签 `checkpoint/20260924-qt-equity-ci-guard`。远端三项源码检查均在 `tests/ui-shell-regression.ps1` 报“Enterprise-management concept leaked into UI shell: smarttaxworkspace.cpp”；定位到股权页悬停提示的“切换企业”连续字样。原规则用于阻止无关的企业管理工作台，股权页控件实际只切换本次评估的企业形式。仅把悬停提示改为“双击在有限公司与合伙企业之间切换”，不改可见画面、交互、引擎或报告。相同静态脚本本机复跑通过，见 [回归日志](logs/u7-119-ui-shell-regression.log)；完整 Qt 回归与两种 Release 构建仍以上一节原生证据为准。远端检查状态以 PR 实际运行结果为准。

## 2026-09-24 续做：股权架构原图与拖放席位

从 `39adb0b7312d351ccd980557a4d880c3e3652a3c` / `checkpoint/20260924-qt-tax-burden-dual-panel` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-equity-drag-board`。原视频 `full-84.png`（空态）和 `full-88.png`（已放股东）为视觉基准，色彩沿用用户选定 B 蓝白。四张股东身份图取自用户提供的原程序内嵌 PNG；录屏的白线席位在白色主题中采用白底浅灰边框标识输入，蓝线结果只显示现有引擎实算，完整报告另开。

| 核验 | 真实 Qt 结果与边界 | 证据 |
| --- | --- | --- |
| 空态和位置 | 1248×828；四张原身份图、十个白底浅灰边席位和下方连接线、居中企业形式卡片均同屏，顶部提示恢复录屏原句；完整报告入口在实算前隐藏。按钮左上约 `(552,625)` / `(756,625)`，原视频约 `(552,625)` / `(758,625)`；蓝色结果区上沿 `670`，原视频约 `670`。可见横纵滚动最大值为 0 | [空态原生图](screenshots/u7-84-equity-drag-empty-1248.png)、[全量回归](logs/u7-116-equity-smart-tax-full.log) |
| 拖放、编辑和实算 | Qt 拖放将自然人与有限公司加入席位 1、2，白线输入 60%／40%；原 `equity-structure` 引擎生成分析，蓝框文字渐显。双击已占席位设置比例、双击中央卡片切换有限公司/合伙企业并改写原 `targetType`，右键或拖出方框可删股东，右键可调整合伙人 LP/GP；“重置”恢复空席位。实算后“完整报告”入口出现在蓝色结果区右上角；`QDesktopServices` 另开本地 HTML，测试逐字比对 `ResultHtml()` | [实算原生图](screenshots/u7-84-equity-drag-result-1248.png)、[31 项回归](logs/u7-116-equity-smart-tax-full.log)、[重点页](logs/u7-115-equity-focused.log) |
| 构建 | Qt 5.9 / MinGW 5.3 i686 的 UI 壳和 `business_engine` Release 实际编译、部署通过；业务构建沿用 U6 已验 Excel/PDF worker 和 PDFium。测试程序和源码构建不等于新完整运行包 | [UI 壳日志](logs/u7-117-equity-ui-release.log)、[业务源码日志](logs/u7-118-equity-business-release.log) |

当前拖到非连续空席位会明确拒绝并提示从左到右，原版可任意放置。底部三篇说明文章尚无逐一核实的原版目标：本机资料库有同名“股权9条生命线”PDF，但未证实它是录屏按钮实际打开的文件；另外两篇名称与现存资料未匹配。不设置假链接。蓝色结果区右上角的完整报告入口是可用功能，位置不同于原版底部说明。没有完成 125%／150% DPI、完整包及其报告四格式同输入复验，也不据本页推断其他场景逐页一致。

## 2026-09-24 续做：税负率控制双场景同屏

从 `33ff2d314e4c8b46f3f2d4685fb428d8902ddaf6` / `checkpoint/20260924-qt-property-sale-recording-geometry` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-tax-burden-dual-panel`。对照原视频 `full-160.png`：白线为输入、蓝线为只读输出；上下两组分别用原有 `vat-sales` 与 `vat-credit` 请求实算，测算/清空彼此独立，参数变更使两组旧结果失效，两个完整报告分别另开。未改引擎公式、税率、授权、字段语义及原有报告输出。

| 核验 | Qt 结果与限制 | 证据 |
| --- | --- | --- |
| 原生空态与实算 | 1248×828；两组蓝框左边 x=321。`vat-sales` 入口的蓝框上沿 y=423/693，原视频约 423/693；反向入口第一框 y=415。原视频按钮横坐标约 x=447/882，Qt 两组均约 x=447/882。表单、结果和整页无横纵滚动 | [正向空态](screenshots/u7-71-vat-sales-empty-1248.png)、[正向实算](screenshots/u7-71-vat-sales-result-1248.png)、[反向空态](screenshots/u7-71-vat-credit-empty-1248.png)、[反向实算](screenshots/u7-71-vat-credit-result-1248.png) |
| 功能与回归 | 白框可编辑、蓝框只读；两组结果取各自原引擎，文字逐步显现；两份完整报告各自打开独立 HTML，测试比较主报告原文并检查另一份不同；独立清空和切换场景无遗留按钮。54 场景回归、30 Pass、0 Fail、0 Skip | [重点页日志](logs/u7-70-focused.log)、[完整回归](logs/u7-71-smart-tax-full.log) |
| 构建 | Qt 5.9 / MinGW 5.3 i686 UI 壳与 `business_engine` release 实际编译部署成功；业务版使用 U6 已验 Excel/PDF worker 和 PDFium | [UI 壳](logs/u7-72-ui-release.log)、[业务源码](logs/u7-73-business-release.log) |

录屏场景一另有“当月准备抵扣的进项发票不含税金额（选填）”；当前原引擎只接受进项税额。该输入没有可保持原语义的计算映射，本轮未添加假字段或改公式。顶部标题比原视频约高 15 像素，反向入口第一框高约 8 像素；录屏底部两篇说明文章缺对应内容/链接，当前底部是明确标注场景的完整报告入口。以上仍是待验收差异，不能称逐像素或功能完全一致；源码图也不是新的完整运行包。

## 2026-09-24 续做：个人卖房录屏坐标

从 `8b980ec457b6ed08751ed85b6433a545d6e55860` / `checkpoint/20260924-qt-people-visible-five-rows` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-property-sale-recording-geometry`。录屏参照 `full-204.png`。只调整 Qt 显示层的顶部间距、上下区域高度、分隔距离和结果内边距；原房产字段及补充条件、原引擎计算和保存 HTML 均未改变。

| 核验 | 本轮结果 | 证据 |
| --- | --- | --- |
| 原生空态 | 测算 `(521,378)`、清空 `(758,378)`、结果上沿 y=`430`，与录屏对应位置一致；结果左右边框约 x=`212/1199`，录屏约 `213/1199`。整页和表单无滚动 | [Qt 空态](screenshots/u7-49-property-sale-empty-1248.png)、[重点页日志](logs/u7-49-focused.log) |
| 原生实算 | 原引擎计算文字逐步呈现在深蓝结果区，保存测算单和完整报告仍由原路径处理 | [Qt 实算](screenshots/u7-49-property-sale-result-1248.png)、[重点页日志](logs/u7-49-focused.log) |
| 全量检查 | 54 个场景的原引擎计算与可见横纵滚动为 0；29 项算税/Qt 测试 0 Fail、0 Skip | [完整回归](logs/u7-49-smart-tax-final.log) |
| 构建 | Qt 5.9 / MinGW 5.3 i686 UI 壳与 `business_engine` release 均编译部署通过；业务构建显式沿用 U6 已验 worker/PDFium | [UI 壳](logs/u7-49-ui-shell-final.log)、[业务源码](logs/u7-49-business-final.log) |

此页的文字和可见按钮已贴近录屏，仍未做 125%/150% DPI、全部历史文章链接和产品运行包级验收。更多页面与历史资源缺口见 [GAPS](GAPS.md)。

## 2026-09-24 续做：多人收入五行与汇总

从 `0e58557eff5bf0cb7abf25ec0e61a9bf74cad61c` / `checkpoint/20260924-qt-multi-source-single-panel` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-people-visible-five-rows`。原录屏 `full-024.png` 的表格是五个人员位置加一条汇总，白线输入与蓝线结果并列。当前 Qt 表格固定显示序号 1–5 和汇总，蓝色列只读；实际参与计算的默认仍是两位人员，后三行为空白视觉位置，双击才新增为真实人员。右键可编辑名称或删除一人，最少保留两人；“当前人数”随实际人员变化。空白行和汇总不会传入 `SmartTaxEngine`。结果汇总直接取原引擎 HTML 表格最后一行，和人员结果逐步显现；输入更改后旧结果清空。

| 核验 | 本轮结果 | 证据 |
| --- | --- | --- |
| 原生空态 | 表头约 y=485，五行加汇总至约 y=715；录屏表头约 y=482、汇总下沿约 y=717。默认仅两位真实人员，额外行是视觉占位 | [Qt 空态](screenshots/u7-47-people-five-rows-empty-1248.png) |
| 原生实算 | 两位人员的六列输出来自原引擎、只读且渐显；汇总由原引擎合计行提供，不在 Qt 中另算税额 | [Qt 实算](screenshots/u7-47-people-five-rows-result-1248.png)、[重点页日志](logs/u7-47-focused.log) |
| 功能与回归 | 双击空白位置新增实际人员，清空恢复默认两人；54 场景真实计算与可见区零横纵滚动，29 Pass、0 Fail、0 Skip | [全量回归](logs/u7-47-smart-tax-final.log) |
| 构建 | Qt 5.9 / MinGW 5.3 i686 UI 壳和 `business_engine` release 编译部署成功；业务构建显式沿用 U6 已验 worker/PDFium | [UI 壳](logs/u7-47-ui-shell-final.log)、[业务源码](logs/u7-47-business-final.log) |

录屏空态为“当前人数 1 人”，当前引擎要求 2–5 位实际人员，因此 Qt 空态显示“当前人数 2 人”。原视频的单人信息自动同步勾选与提示文案等仍未完全复刻；详见 [GAPS](GAPS.md)，不能把本轮视为全部页面验收通过。

## 2026-09-24 续做：多地收入白框输入、蓝框结果同屏

从 `0b41d050aee049fb380f8b01b37de2a1e3bdf10f` / `checkpoint/20260924-qt-recording-input-output-parity` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-multi-source-single-panel`。原视频 `full-016.png` 为 1248×828：白线框是输入，蓝线框是结果，完整报告另开。Qt 页面把原有 7 项可见输入及条件显示的工资下限保留在同一白面板，测算和清空置于输入后、蓝线结果前；空态白底蓝边，计算后深蓝底高对比文字逐步显现。移动按钮布局一度造成连续切换崩溃，已改为可移动控件并通过同一路径复测。

| 核验 | 本轮结果 | 证据 |
| --- | --- | --- |
| 原生空态 | 测算按钮 `(467,431)`、清空 `(830,432)`、结果上沿 `484`、下沿 `766`；录屏分别约 `(467,439)`、`(831,439)`、`476`、`758`。横坐标吻合，纵坐标尚差约 8 像素；不是逐像素验收完成 | [Qt 空态](screenshots/u7-43-multi-source-empty-1248.png)、[重点页日志](logs/u7-43-focused.log) |
| 原生实算 | 样本用原引擎产生劳务报酬金额和税额，蓝框输出可读；完整报告按钮可见、可点击，并按原 `ResultHtml()` 另开 HTML；输入变化使旧结果失效 | [Qt 实算](screenshots/u7-43-multi-source-result-1248.png)、[重点页日志](logs/u7-43-focused.log) |
| 条件字段与切换 | 工资下限选项展开时不压住按钮，表单和整页均无滚动；连续走遍 54 场景并计算没有再崩溃 | [完整回归](logs/u7-43-smart-tax-final.log)：29 Pass、0 Fail、0 Skip |
| 构建 | Qt 5.9 / MinGW 5.3 i686 UI 壳与 `business_engine` release 编译部署通过。业务构建显式使用 U6 已验 Excel/PDF worker 与 PDFium | [UI 壳](logs/u7-43-ui-shell-final.log)、[业务源码](logs/u7-43-business-final.log) |

这批图仍是源码 Qt 测试程序，不是已验 U6 完整运行包的新版本。U6 manifest 实际 SHA256 仍为 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。录屏底部文章链接、多人页空态固定行和汇总、个人卖房等仍见 [缺口](GAPS.md)；不能以零滚动替代逐页文字/功能对齐。

## 2026-09-24 续做：录屏输入/输出分区和固定首屏

本次从 `7dc3586e130ed4da4059f68868bd79db401d2110` / `checkpoint/20260924-qt-income-forms-quadrants` 继续，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)，预定标签 `checkpoint/20260924-qt-recording-input-output-parity`。按用户明确的录屏语义核对：白线框供用户输入，蓝线框展示计算结果，完整报告在另一界面打开。B 蓝白方案只替换配色；未改 `SmartTaxEngine`、历史公式、税率、授权或保存的 HTML 字节。

| 页面/行为 | 真实 Qt 结果 | 截图或测试 |
| --- | --- | --- |
| 工资页签 | 原录屏 11 个名称与顺序均一致、无页签滚动和可见尾项；额外 3 个原工程场景保留在页签右键菜单，打开后不再插入第 12 个页签 | [年薪空态](screenshots/u7-11-annual-empty-1248.png)、`catalogNavigationAndCapture` |
| 年薪 | 测算按钮左上 `(476,451)`、蓝框上沿 `512`；录屏约 `(475,447)`、`511`。蓝框渐显原引擎月工资、年终奖及税额摘要，完整结果另开报告 | [空态](screenshots/u7-11-annual-empty-1248.png)、[渐显过程](screenshots/u7-11-annual-reveal-1248.png)、[计算态](screenshots/u7-11-annual-result-1248.png) |
| 多地收入 | 按录屏单列顺序放工资下限、总收入、三项月扣除、地区及发放方式；按钮 `(483,408)`，结果上沿 `526` | [空态](screenshots/u7-11-multi-source-1248.png) |
| 多人收入 | 总收入和月份在上，单人扣除在单人标题下；单人蓝线结果框上沿约 `285`（录屏 `286`），实算后显示原引擎的单人方案摘要。多人表恢复 10 列同表排布：序号、3 列白底扣除输入、6 列浅蓝只读结果；6 列结果逐格显示原引擎生成的表格数值，改输入即清空。表格上沿约 `485`（录屏 `482`），底部测算按钮上沿约 `744`（录屏 `744`）；模板导入与可选人员名称仍可在表格右键使用 | [空态](screenshots/u7-11-people-1248.png)、[计算态](screenshots/u7-11-people-result-1248.png) |
| 居间费 | 发放方式在标题行；四项共同输入在上方，六种模式的输入在各自标题行、蓝线结果框内只显示原引擎说明；补充条件仍可编辑。按钮 `(491,169)`，结果组上沿 `221`；录屏约 `(486,166)`，首框蓝线上沿 `241` | [空态](screenshots/u7-11-intermediary-empty-1248.png)、[计算态](screenshots/u7-11-intermediary-result-1248.png)、[补充条件](screenshots/u7-11-intermediary-extras-1050.png) |
| 四种收入方式 | 共同输入为录屏三行次序；四个模式输入在各框标题行，独立蓝线框展示原引擎四段输出 | [空态](screenshots/u7-11-income-forms-empty-1248.png)、[计算态](screenshots/u7-11-income-forms-result-1248.png) |
| 个人卖房 | 原录屏主要交易字段与按钮 `(521,362)`、结果上沿 `434` 同屏；额外测算日期、契税和核定税率进入可编辑的补充条件窗 | [空态](screenshots/u7-11-property-sale-empty-1248.png)、[补充条件](screenshots/u7-11-property-sale-extras-1050.png) |
| 零滚动与报告 | 54 场景真实计算、保存测算单后，所有可见 `QAbstractScrollArea` 横纵滚动最大值均为 0；10 张录屏重点页空态也为 0。完整报告按钮由 `QDesktopServices` 打开独立本地 HTML，测试拦截 URL 并逐字节比对 `ResultHtml()`。结果动效与参数失效回归均通过 | [完整算税日志](logs/u7-30-smart-tax-final.log)、[重点页日志](logs/u7-30-focused.log) |
| 源码构建 | Qt 5.9 / MinGW 5.3 i686 release UI 壳和 `business_engine` 均实际编译部署成功；构建产物不是完整业务验收包 | [UI 壳构建](logs/u7-30-ui-shell-final.log)、[业务源码构建](logs/u7-30-business-final.log) |

**当前还不等同于逐页原样复刻。** 多人页已恢复 10 列输入/结果，但录屏空态还显示五个固定序号和汇总行，当前只显示两名实际参与计算的人员；多地收入按钮、结果框分别比录屏约早 31 像素、晚 50 像素；个人卖房按钮约早 16 像素。部分未在上述关键帧出现的场景仍沿用通用字段编组。录屏的原说明链接、股权拖放和税负双场景专属结构也未完全恢复。上述均在 [缺口](GAPS.md) 保持开放，不把无滚动测试视为逐页视觉等价。

已验完整运行包继续是 U6 `_2`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。本节全部截图来自本分支 Qt 测试程序，不冒充 U6 包或客户安装版；匿名合成金额不含客户资料。

## 2026-09-24 续做：收入形式四象限

用户允许继续逐页修正后，从本轮首个检查点 `fd66abc50bc790f57947442b8a66d3a575139717` 出发，预定 `checkpoint/20260924-qt-income-forms-quadrants`。`income-forms` 已将共同条件、工资与年终奖、劳务报酬、核定个体户和查账个体户恢复为录屏中的上方条件加四象限结构；每张卡的结果片段直接提取自原引擎四个 `<h3>` 分支，字段仍写回同一请求。真实 Qt [空态](screenshots/u7-income-forms-empty-1248.png)与[计算态](screenshots/u7-income-forms-result-1248.png)均为 1248×828，计算态可在卡内滚动。最终回归和构建日志分别见 `logs/u7-income-smart-tax-final.log`、`logs/u7-income-ui-shell-build.log`、`logs/u7-income-business-build.log`；旧证据保留作为前一检查点记录。

2026-09-24；[Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。源码起点 `0c2fb3e2b49fa63ae1ef416bc5fa9b3441b6586d`（U6）；视觉参考是用户指定的 281 秒、1248×828 原始录屏，色彩仍按用户选定的 B 蓝白方案。截图是 Qt 5.9.0 / MinGW 5.3 i686 在 Windows 上运行 `MainWindow::grab()` 的原生窗口图，合成输入不含客户资料。

## 已核对的运行事实

| 范围 | 结果 | 证据 |
| --- | --- | --- |
| 主窗口 | 初始和最小窗口均为 1248×828；请求 1120×720 实际钳制到 1248×828，另抓取 1366×828、1920×1080 | [首页](screenshots/u7-home-1248.png)，[完整测试日志](logs/u7-smart-tax-final.log) 中的 `NATIVE_WINDOW` |
| 54 个算税场景 | 每个场景通过原引擎请求、Qt 表单计算、保存测算单及首屏断言；整页与表单滚动最大值均为 0。表格和长结果允许各自区域内滚动 | [完整测试日志](logs/u7-smart-tax-final.log) 中 54 条 `SCENARIO_VIEWPORT`；29 Pass、0 Fail、0 Skip |
| 年薪、开票两样板 | 保留录屏单列字段和结果位置；计算后深蓝区使用高对比的白色主文与浅蓝辅助文，未计算仍是白底提示；年薪预览去掉无用横向滚动条 | [年薪空态](screenshots/u7-annual-empty-1248.png)、[年薪实算](screenshots/u7-annual-result-1248.png)、[开票空态](screenshots/u7-invoice-empty-1248.png) |
| 居间费 | 共同条件在上、六种真实计算说明各进独立结果卡；六卡结果取自原引擎 `detailHtml`，卡内可滚动 | [六卡实算](screenshots/u7-intermediary-result-1248.png) |
| 逐月工资 | 共同字段、实际预扣结果摘要、月份表格和操作在一个窗口；表格内部滚动，结果显示实际税额及结论 | [逐月实算](screenshots/u7-monthly-result-1248.png) |
| 股权架构 | 四种股东身份入口、10 个席位及选中股东编辑器同屏；席位数据仍写回原股东表和计算请求；60%／40% 触发原引擎报告 | [股权实算](screenshots/u7-equity-result-1248.png)，完整测试中的 `recordingViewportAndResultReveal` |
| 结果动效 | 计算成功后按 24 ms／3% 自上而下展示，约 0.8 秒；点击、滚轮或按键立即显示全部，`SYY_REDUCE_MOTION=1` 直接显示；更改参数中断旧结果。Qt 预览换色，保存的 HTML 仍由原引擎提供 | 完整测试中的动效进度、完成和失效断言；[年薪完成画面](screenshots/u7-annual-result-1248.png) |
| 构建 | UI 壳和 `business_engine` 源码均按仓库脚本实际 release 构建并部署成功 | [UI 壳日志](logs/u7-ui-shell-build.log)、[业务源码日志](logs/u7-business-build.log) |

## 与录屏仍有差异

- B 蓝白配色是用户确认的替换方案，原录屏的深灰底、黄绿标题、紫色选中态和金色按钮不作为本轮目标颜色。
- 54 个场景已通过同屏和计算回归，但录屏每一页的专属字段编组、插图、说明链接、局部高度及长结果视觉尚未全部做逐像素核对。增值税税负页的双场景块和原股权页的拖拽交互仍不同；当前股权席位用点击添加。六卡居间费保留原引擎内容，未伪造独立结构化税额。
- 本轮没有制作新的 5518 文件完整业务包、重跑四类财税报告同输入等价、生产账号或 125%／150% 系统 DPI。上述范围继续按 [验收缺口](GAPS.md) 和 [报告等价范围](../report-parity.md) 判断。

已验完整运行包仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，其 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`。本轮 Qt 截图和构建来自当前源码工作树，**不是该 U6 包的画面**。源码回退使用 U6 检查点 `checkpoint/20260924-ui-redesign-u6-internal-acceptance`；完整运行包回退使用 U6 整目录，不能只换 EXE。
