# U6 内部候选运行与回退

本页保留 2026-09-24 U6 的构建/运行历史；不作为当前年薪试用入口。最新入口、manifest、回退点及未验范围统一见[当前版本](../current-version.md)。

此运行说明对应 [Issue #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47) 和 U6 内部候选。它是 Windows Qt 5.9/MinGW 5.3 i686 的业务程序，**不是客户发布版本或已验 U0–U6 全视觉/业务完成版**。当时工程根目录是 `C:\Users\10255\.paseo\worktrees\1j4cssp1\melodic-tiger`。

## 本机入口与身份

| 项 | 固定值 |
| --- | --- |
| 交给用户的内部候选 | `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`；EXE 在同目录 `program/caishui-ui-shell.exe` |
| 开发验收副本 | `build/u6-internal-candidate/START.cmd`；另一个带运行日志的中文路径测试副本 `U6_内部候选_20260924_蓝白界面` 保留作复跑证据，不作为最终入口 |
| 候选应用源码 | U5 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；U6 另改测试、候选整理脚本和验收文档，不改应用计算/授权源码 |
| 候选 manifest SHA256 | `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233` |
| 候选 EXE SHA256 | `a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6` |
| 基线完整包 | `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2\START.cmd`；manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f` |

候选是内部只读基线资源的独立副本：149 篇文库、1506 项合同、Excel/PDF workers、PDFium、Qt DLL、原 PPT Python/模板与相对路径配置均随包。最终入口按 5518 条 manifest 哈希逐件复制，没有 `syylog`；最终路径的清单、EXE、文件数和日志状态见 `logs/u6-final-handoff.log`。旧完整包本身未改。先在开发候选及中文路径测试副本运行包级 Windows/四报告验证，再逐件哈希复制为上表最终入口；最终入口本身为保持无运行日志未再次启动。不要只替换某一版的 EXE 来选包，先核对整个目录的 manifest。

## 打开与复核

1. 打开上表用户入口的 `START.cmd`。进入 Qt 主窗口后，智能算税为 24 卡/54 场景；财税体检和票据处理仅能使用台账中已有的真实能力。文库需要包内 `program/library`；课程为空态，普通业务候选“我的”提示无账号服务。候选程序不需要开发机器的 Qt、Rust 或 Python PATH。
2. 验证清单哈希及四份匿名报告：从仓库根目录运行 `python tests/verify-smart-tax-internal.py --package <上表候选根目录> --evidence <新建且不存在的目录> --workbook build/u4-financial-fixture.xlsx --platform windows`。脚本清除 `SYY_`、`PYTHON`、`QT_`、`QML` 覆盖变量并从验收子进程 PATH 移除开发工具，核对全部 5518 文件、Windows Qt 插件、149/1506 资料及财务/税务 HTML/PPTX 四实物。本轮在开发候选及另一个中文路径测试副本各运行一次，结果：`logs/u6-bundled-windows.log`、`logs/u6-documents-bundled-windows.log`、`evidence/u6-internal-report-summary.json`。运行会把合成财报输出到当前用户文档的“财税分析报告”目录；输出不含客户资料，并在程序目录生成运行日志。
3. 原生画面：`screenshots/u6-native-1248x828.png`、`u6-native-1366x768.png`、`u6-native-1920x1080.png` 是 Windows Qt `MainWindow::grab()`。本次屏幕 2560×1440、Qt 96 DPI / ratio 1。125%/150% 缩放仍需在真实系统设置下重验；不能用调整 QWidget 像素大小替代。

## 复现候选构建

从 U5 源码检查点以 `qmake app/caishui-ui-shell.pro "CONFIG+=release business_engine" "QMAKE_CXXFLAGS+=-ffloat-store"` 构建（Qt/MinGW bin 需在 PATH 前部）。本次命令和编译器输出为 `logs/u6-floatstore-build.log`，EXE 在 `build/u6-floatstore/release/`。先将旧完整包 `manifest.json` 列出的 5518 个 `program/` 文件及 `START.cmd` 复制进**新建**候选目录，跳过未列入清单的 `syylog`；然后用 `scripts/finalize-ui-redesign-candidate.py --baseline <旧包/manifest.json> --candidate <候选根> --exe <新构建 EXE> --source-commit 074b117969d80b6091c74a8ed62ac4d90838ba6f --makefile <构建目录/Makefile.Release>` 校验未变资源、替换 EXE、生成候选清单。脚本拒绝已有候选清单，不删除目录。完整重做须换一个新目录；当前候选清单不得原地覆盖。

## 范围、回退与下一步

- 本机内部包四报告生成通过，只证明这些合成输入和包内依赖可用。财务 HTML、税务 HTML、财务 PPTX、税务 PPTX 各自的原版等价边界见 `docs/report-parity.md`；严格跨格式/五固定主题逐页验收未完成。生产账号、干净 Windows、断网、目标 125%/150% DPI、客户发布未验。
- U3 的其余场景逐页录屏外观与居间费/独立股权页仍有差异；U4 三个票据能力缺接口；U5 课程、正文全文索引和三处原版动画/说明内容缺资源。缺口详见 `U6_ACCEPTANCE.md` / `GAPS.md`，不因候选包自检通过而关闭。
- 源码回退至 `checkpoint/20260924-ui-redesign-u5-resource-help`；运行包回退为上表 `_2` 的**完整目录**及其 `START.cmd`，先验 manifest SHA256，不混用 EXE/worker/模板。新候选只作内部核验，不合并、部署或分发客户。
- U6 验收表有 Blocked/NotRun，需补齐相应内容、接口与实际环境并复测，再由用户确认 U0–U6 可用验收。U7 在此之前不启动。
