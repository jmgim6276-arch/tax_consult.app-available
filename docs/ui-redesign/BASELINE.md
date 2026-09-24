# U0 · 真实 Qt 工程基线

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42)。核验日期：2026-09-23。

## 源码与运行包身份

- 实际开发根目录：`C:\Users\10255\.paseo\worktrees\1j4cssp1\melodic-tiger`，它是 `C:\Users\10255\Desktop\财税岁月代码` 的 Git 工作树；起点 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff`，标签 `checkpoint/20260923-startup-splash-icon-delivery`。主工作树有大量未提交修改，本任务未覆盖它。
- 执行包位于主工作树的 `caishui-ui-redesign-codex/`；其 `CODEX_FIRST_RUN.md`、`PLAN.md`、`TASKS.md`、`ACCEPTANCE.md`、`EVIDENCE.md`、`AGENTS_APPEND.md`、`source/codex-spec.html` 已作为需求和旧录屏证据读取。旧录屏不是当前程序的运行证明。
- `docs/current-version.md` 记录的完整业务包 `manifest.json` SHA256 为 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`；实际文件哈希一致，`sourceCommit` 为 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，含 5518 个文件。本任务的普通开发构建不是该完整交付包。

## 工程与工具链

| 项目 | 核验结果 |
| --- | --- |
| 工程入口 | `app/caishui-ui-shell.pro`；Qt Widgets、qmake、C++11 |
| 应用入口 | `app/main.cpp` → `MainWindow` → `SmartTaxWorkspace` / `AnalysisWorkspace` / `LibraryWorkspace` |
| Qt | `C:\Users\10255\Qt\5.9\mingw53_32`，`qmake -query QT_VERSION` = 5.9.0 |
| 编译器 | `C:\Users\10255\Qt\Tools\mingw530_32\bin\g++.exe`，GCC 5.3.0，`i686-w64-mingw32` |
| 中文编码 | `.pro` 指定 `-finput-charset=UTF-8 -fexec-charset=UTF-8`；本轮保持现有文件编码 |
| 构建形态 | `scripts/build-ui-shell.ps1` 可构建 UI 壳；`-EnableBusinessEngine` 才包含财报/票据业务链，详见 `docs/build-windows.md` |
| 资源 | `app/resources.qrc`、`app/smarttaxrestoration.qrc`、`app/historical-report-resources.qrc` 等；历史资料包另行部署 |

U0 原壳构建实际命令：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\build-ui-shell.ps1 -Configuration release -Deploy -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32
```

退出 0，输出 `build/ui-shell/deploy/release/caishui-ui-shell.exe`；完整日志见 [`logs/u0-baseline-shell.log`](logs/u0-baseline-shell.log)。这证明 UI 壳编译部署，不代表完整业务包或账号构建验收。

## 算税链路与测试

`SmartTaxEngine::Scenarios()` 的 Qt 运行时清单有 **54** 个场景，`SmartTaxWorkspace` 的 24 个分类卡片把它们各映射一次。规格书的 52 是旧基线陈述。动态字段、Choice 真值、默认值、范围和 recordColumns 见 [`SCENARIOS.json`](SCENARIOS.json)；卡片与七项语义见 [`NAVIGATION_MAP.md`](NAVIGATION_MAP.md)。清单由 `SmartTaxTest::scenarioContracts()` 实际枚举，再运行 `scripts/export-ui-redesign-inventory.py` 与当前展示配置合并生成。

样板 A 为 `invoice-uplift`，7 个真实字段，原算法源 `qkpjddlg.cpp::Calc`；样板 B 为 `annual-planning`，15 个真实字段，原算法源 `qgzchdlg.cpp::on_pushButton_calc_clicked`。两者有真实 Engine 结果，但默认样本均无结构化 `rows`，结果仅在 `detailHtml` 中，故 U2 不得伪造指标卡。默认请求及完整说明哈希见 [`baseline/sample-contracts.json`](baseline/sample-contracts.json)。样本是测试用合成值，不含客户数据；回归一致不等于对税法正确性重新背书。

界面用 `SmartTaxCalculationThread` 在后台调用 `SmartTaxEngine::Calculate`，结果经 `m_revision` / `m_runningRevision` 拒绝过期返回；`SmartTaxRecordImportThread` 另处理行表导入。引擎不直接触碰 QWidget。现有 `ChangeScenario()` 重建表单，切换场景时尚无两样板的会话草稿恢复；U2 需补足。`ChangeUnit()` 对 Money 控件与表格金额换算；税率/人数保持不变。`UpdateConditionalFields()` 控制开票选项和年薪社保联动字段。

原页面截图由 Qt 测试中的 `MainWindow::grab()` 捕获：[`baseline/catalog-1360.png`](baseline/catalog-1360.png)、[`baseline/invoice-uplift-1120.png`](baseline/invoice-uplift-1120.png)、[`baseline/annual-planning-1120.png`](baseline/annual-planning-1120.png)。测试运行时使用实际 Windows Qt 平台、系统中文字体和合成输入。截图不是录屏帧，也不是网页原型。

## 原测试基线

原始 `tests/run-smart-tax-test.ps1` 在本工作树先得到 19 Pass、2 Fail、2 Skip，日志为 [`logs/u0-baseline-smart-tax.log`](logs/u0-baseline-smart-tax.log)。两个失败均落在旧测试硬编码 `moduleList` 第 2 行；真实导航的智能算税已是第 0 行。将测试按真实 `moduleId` 查找后，计算与结果用例通过；分类测试又暴露旧断言假定“股权分红转让”卡片进入通用详情，而实际入口打开专用 Qt 对话框。测试按现有行为修正，并保留原失败日志。Excel 行表导入需独立 Excel worker 与资料包，未将 Skip 冒充 Pass。

后续 U1/U2 的构建和回归状态单独记录在 `TEST_RESULTS.md`。当前版本的源码、运行包和回退基线仍以 `docs/current-version.md` 为准。
