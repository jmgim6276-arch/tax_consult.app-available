# Qt 桌面应用

此目录提供 Qt Widgets 主窗口、文件分析工作区、智能算税工作区和业务适配层。默认构建包含可独立运行的智能算税，文件分析返回明确不可用状态；启用 `business_engine` 后接入真实文件解析、风险规则和报告生成代码。不生成模拟报告。

另有“财税文库”和“合同下载”资料模块。`LibraryCatalog` 读取 EXE 同目录 `library/index.json`，`LibraryWorkspace` 管理分类、搜索、打开与另存；可用 `SYY_LIBRARY_PATH` 指定资料目录。当前迁入 1,506 项合同／模板资料，149 篇文库保留目录和加密原包，本机已复核并接入 148 篇原软件 PDF 正文，仅“个体户要做汇算清缴吗？”待补导出。HTML 在内置阅读器显示，PDF 通过本机文件关联打开，实际验证见[批量复核记录](../docs/article-batch-audit-20260910.md)。算税详情通过具体文件和分类链接访问相关资料；[迁移记录](../docs/original-library-migration-20260909.md)列明来源、数量与缺件。

智能算税现有 52 个场景，包含一层股权设计、手工余额注销清账、工资批量／多人、采购／减资表格及已接入场景的原版说明。两个构建通过 `smarttaxreports.pri` 引用离线 HTML 和共用 Excel 读取模块；运行计算不需要原 ZIP、Python 或 LibXL，导入 XLS/XLSX 需要 `excel-parser.exe`。业务版构建自动部署 worker，UI 壳构建需另行放置 worker 及许可材料或设置 `SYY_EXCEL_PARSER_PATH`，见[构建说明](../docs/build-windows.md#构建-ui-壳)。当前范围见[细节补全记录](../docs/smart-tax-restoration-20260908.md)。

## 模块与线程边界

智能算税首页使用与软件一致的白／灰／蓝配色，24 个业务分类覆盖全部 52 个场景；支持搜索、键盘选卡及返回当前分类。详情使用一行横向场景页签，按业务逐项配置字段分组、表格和结果宽度；返回后重进同一项目保留输入与结果。界面、验证和最新交付见[逐场景适配记录](../docs/smart-tax-adaptive-ui-20260909.md)。

`MainWindow::RegisterModule` 注册模块，`AnalysisModuleDefinition` 描述名称和所需文件，`AnalysisWorkspace` 管理文件选择、状态与按钮联动。它只向 `BusinessAnalysisController` 发出：

- `ValidationRequested`
- `GenerationRequested`

控制器把任务排入工作线程，再通过 `SetValidationResult`、`SetReportReady` 或 `SetModuleError` 回写 UI。每次请求携带递增的 `requestId`，工作区会丢弃用户换文件后到达的旧结果。

每轮分析还必须选择行业、纳税人类型、企业规模和地区。四项参数作为不可变快照随验证与生成请求一起进入 Adapter；文件或参数变化都会使旧请求失效。参数区默认展开，填写完整后可折叠查看摘要；完成一份报告后，首次修改文件会清空全部旧参数，首次修改参数则只保留本次明确改动、清空其余未重新确认项。

`BusinessAnalysisAdapter` 是文件分析模块的边界。`LegacyBusinessAnalysisAdapter` 通过 `BusinessWorkbookReader` 分派财务输入：XLS/XLSX 调用独立 Calamine worker，文本型 PDF 调用独立 PDFium worker；两者恢复为同一种 `FinancialWorkbook`。进销项模块通过 `InvoiceImportController` 读取一份进项和一份销项 XLS/XLSX，再由 `InvoiceReportRenderer` 生成独立报告。扫描件 PDF、缺失文件及不支持的扩展名会显式失败。

财务模块在“生成报告”旁提供独立的“财务 HTML 主题”和“税务 HTML 主题”，各有活泼、暗黑、正式、复古、简洁、随机六种选择。外观偏好跨启动保存，并随本轮请求形成快照；切换主题使旧校验失效，但不清空四项业务参数，生成期间不可切换。两种主题分别控制对应 HTML，不控制 PPTX 的外观。

`LegacyFinancialAnalysisEngine` 将归档中恢复的 `CWTJ_ZB` 约束在结构化 `CWZT_RESULT` 边界内；`SWTJ_ZB` 继续产出 `SWFX_RESULT`。`NativeReportRenderer` 输出财务/税务各一份 HTML 和 PPTX。财务 HTML 通过 `HistoricalFinancialRenderer` 恢复原版模板与 ECharts 图表；税务 HTML 通过 `HistoricalTaxRenderer` 恢复原版模板、ECharts 与 Chart.js 图表。两类 PPTX 仍从 `AnalysisReportComposer` 获取通用内容。生产报告链不执行 Python，也不加载 pyecharts 包。

财务、税务 HTML 的脚本、字体和样式使用随报告保存的本地 `assets`，移动报告时须一起保留；智能算税的专题 HTML 则内嵌资源，可单文件保存。财务 HTML 保留原版随机选择和各主题展示差异；阶段 1 的对照证据与原版疑点见[阶段 1 记录](../docs/original-financial-html-20260907.md)。税务 HTML 于 2026-09-08 通过用户验收；240 组对照及阶段交付入口见[阶段 2 记录](../docs/original-tax-html-20260907.md)；原版 PPT 和严格跨格式内容一致性继续按[恢复计划](../docs/original-report-restoration-plan.md)验收。

## 构建

“智能算税”使用 `SmartTaxWorkspace` 和 `SmartTaxEngine`，通过 `AnalysisModuleDefinition::SmartTax` 注册。计算和表格读取均使用后台线程；输入或场景变化会使旧结果失效。当前 52 场景支持元／万元、日期、行表、HTML 与 CSV 输出，完整清单和边界见[细节补全记录](../docs/smart-tax-restoration-20260908.md)。原先通过用户验收的是 28 场景交付版本，本次新版仍待用户验收；不将完整账号产品或缺失逐月算法算作已恢复。

计算与界面回归：`tests/run-smart-tax-test.ps1 -QtRoot <Qt kit> -MingwRoot <MinGW kit>`。常规测试使用仓库内固定的合成基准，不依赖私人 ZIP 或 Python；重新生成原版基准才需要开发用 Python 和原归档。

以下命令均从仓库根目录运行。安全 UI 壳：

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Deploy
```

财务业务版：

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Clean -Deploy `
    -EnableBusinessEngine
```

业务构建会使用 `excel-parser/target/release/excel-parser.exe`；若它不存在，则调用 `PATH` 中的 Rust 1.88+ Cargo 构建。PDF 入口需要 `pdf-parser.exe` 和同目录的 `pdfium.dll`，可通过 `-PdfParserPath`、`-PdfiumDllPath` 指定已验证文件。若 Qt 工具链不在 `PATH`，同时传入 `-QtRoot` 和 `-MingwRoot`。输出分别位于 `build/ui-shell/deploy/release/` 和 `build/business-engine/deploy/release/`。

业务版不需要 LibXL 授权或 Python 环境。业务参数直接在每轮分析的界面中选择，不从进程环境变量读取。

两个构建均支持 `-LibraryPath <已导入资料目录>`，将独立的 `library` 数据复制到 EXE 与部署目录旁。原版私有文档不进入 Git；克隆源码后没有资料时，界面会明确提示资料包缺失。迁移脚本与资料回归命令见[迁移记录](../docs/original-library-migration-20260909.md)。

`--demo-ready-state` 仅用于 UI 视觉检查，不会调用真实业务逻辑。
