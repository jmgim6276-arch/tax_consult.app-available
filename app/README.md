# Qt 桌面应用

选择开发基线或打开验收程序前，先读[当前版本与下次续做](../docs/current-version.md)。该入口记录完整业务包、源码／清单哈希和回退点；下方普通构建命令不自动提供完整资料与 PPT 环境。

此目录提供 Qt Widgets 主窗口、文件分析工作区、智能算税工作区和业务适配层。默认构建包含可独立运行的智能算税，文件分析返回明确不可用状态；启用 `business_engine` 后接入真实文件解析、风险规则和报告生成代码。不生成模拟报告。

票据批量处理（Issue122）：合并首列勾选只影响合并；报销、Excel、图片使用全部导入文件，错误文件需先移除或重新导入。报销默认直接输出真正的 `.xlsx` 双栏报销单，可选 PDF 附票；多购方选择仅决定抬头，重复票及购方异常在列表提示且全部计入。Excel 的传统29项、数电19项、自定义列分别设置，可选择全部或首项商品。修正识别信息为可选入口；报销金额缺失时提示具体文件，不把未知金额当零。输出成功询问是否打开，底部不再常驻结果按钮。Excel 每页最多10条，长概要自动增高并提前分页，极长内容提示关闭概要；金额仍全部计入。独立内部验收包与统一发布版分开，入口以当前版本记录为准。

正常交互启动显示蓝色文字启动画面，初始化完成且展示至少 1.5 秒后交接主窗口；窗口显示通常使总时长接近 2 秒，较慢初始化会延长等待。窗口及运行时任务栏使用现有 FontAwesome 柱状图的蓝圆图标。无界面健康检查与安装验证不显示启动画面。五个计税对话框首次点击时创建，之后复用输入与结果。资料目录在启动时读取，文库／合同列表在首次进入模块时完成文件校验与填充；完整包仍包含全部资料，见[本次启动验证](../docs/startup-splash-icon-20260923.md)。

另有“财税文库”和“合同下载”资料模块。`LibraryCatalog` 读取 EXE 同目录 `library/index.json`，`LibraryWorkspace` 管理分类、搜索、打开与另存；可用 `SYY_LIBRARY_PATH` 指定资料目录。当前迁入 1,506 项合同／模板资料，149 篇文库保留目录和加密原包，本机已复核并接入全部 149 篇原软件 PDF 正文，目录缺件为 0。HTML 在内置阅读器显示；现役完整包通过既有 PDFium 动态库在文库双栏中显示 PDF 原文并翻页，系统文件关联打开仍可用；无 PDFium 的独立壳会明确提示并保留外部打开。实际资源验证见[批量复核记录](../docs/article-batch-audit-20260910.md)，原帧布局与功能边界见[资料视图证据](../docs/ui-redesign/RESOURCE_RECORDING.md)。算税详情通过具体文件和分类链接访问相关资料；[迁移说明](../docs/original-library-migration-20260909.md)列明来源、格式约定与复现命令。

智能算税包含一层股权设计、注销清账及余额导入、工资批量／多人／逐月、采购／减资表格及已接入场景的原版说明。场景数量和迁移验收统一见[9 月 22 日记录](../docs/smart-tax-internal-validation-20260922.md)。两个构建通过 `smarttaxreports.pri` 引用离线 HTML 和共用 Excel 读取模块；运行计算不需要原 ZIP、Python 或 LibXL，导入 XLS/XLSX 需要 `excel-parser.exe`。业务版构建自动部署 worker，UI 壳构建需另行放置 worker 及许可材料或设置 `SYY_EXCEL_PARSER_PATH`，见[构建说明](../docs/build-windows.md#构建-ui-壳)。

年薪规划的社保编辑按钮、两个缴费模式勾选框和独立 `QGZCHDlg` 共用原生“社保公积金缴纳设置”窗口。勾选模式后须在弹窗点确定，取消恢复原方案；未确认配置不能测算。部署时 `app/assets/social-contribution/regions.json` 被复制到 EXE 旁 `social-contribution/regions.json`；App 每次打开窗口和测算前读取该文件，版本／内容过期时拒绝旧配置。技术维护页通过 `prototypes/social-contribution/server.py --data-file <部署文件路径>` 写同一文件，App 正常运行不需要启动该服务。窗口金额是最低基数预览；联动模式的正式扣除按引擎每个候选月工资和已确认规则逐项算至分，结果回填只读的社保金额。仅社保基数联动时公积金金额由用户填写；两种基数都联动时公积金由引擎回填。录屏整理的 38 地区尚未核实政策适用期，只用于内部候选；详细数据路径和维护步骤见[原型说明](../prototypes/social-contribution/README.md)。

年薪规划两处“每月专项附加扣除”编辑入口使用原生 Qt“扣除项”窗口。部署时 `app/deduction-items/rules.json` 复制到 EXE 旁 `deduction-items/rules.json`；技术人员修改金额、租金档位或项目来源后须递增版本。窗口打开、确认、测算前核对规则内容指纹，旧确认需重新复核。用户勾选只保存在当前窗口的年薪方案内存，不写入全局规则文件或参考原型的 `current.json`。面板月均含年度项目的十二分之一，仅供配置预览；表单回填的是月度专项附加项，年薪引擎分别按发薪月数、年度一次和其他扣除处理，见[接入说明](../docs/ui-redesign/DEDUCTION_ITEMS_QT.md)。独立 UI 壳手工运行时，需把规则文件放到 EXE 同目录上述路径，或设置 `SYY_DEDUCTION_RULES_DATA` 为规则文件路径。

当前统一内部包采用用户指定的 PR98／PR102 Release 配置，全局不添加 `-ffloat-store`；`smarttaxreports.pri` 仍保留注销报告源码的单文件 `-fno-float-store` 编译规则，计算公式未变。旧 U7 的全局 `-ffloat-store` 及 269 组股权／注销 HTML 对照属于[历史证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)，不能推导当前统一配置已经重做该完整 oracle。现役配置、运行源码和已验范围以[当前版本](../docs/current-version.md)为准。

## 模块与线程边界

“股权分红转让算税”卡片打开独立 `QGQDlg`，复用 CalculatorDialogSession、CalculatorController 与 StepPlainText。本次转让价格减对应实缴成本传入原溢价所得模型；比例、双方与关联关系仅作复核记录，见[迁移记录](../docs/equity-income-dialog-20260923.md)。

智能算税首页沿用原始录屏的四列白色卡片和 24 类真实业务入口，顶栏可搜索场景；B「稳重品牌蓝」用于主框架、首页和全部通用场景的 Qt 显示层。两处 U2 样板保留录屏单列输入与下方结果框；年薪规划空态不绘制额外提示，错误仍显示反馈，其他场景保留原白底提示。切换场景后会话内恢复字段、单位、记录表和股东表；导出继续保存引擎原文。54 场景的计算台账见[U3 台账](../docs/ui-redesign/U3_LEDGER.md)，完整包身份见[版本入口](../docs/current-version.md)。

U7 源码候选把桌面窗口最小尺寸定为 1248×828；未计算页面及其他紧凑场景沿用原版面。年薪规划 v1.1 只显示年收入、社保、公积金、专项附加扣除和发薪月数五项输入；结果出现时标题和表单上移，并在同一页面显示现有引擎的完整说明与三类企业表格，无需滚动。年薪结果沿用 App 的蓝白配色，隐藏本场景额外的完整报告入口；其他场景的精简预览和完整 HTML 报告入口继续保留。记录表采用分页，居间费六框、收入形式四象限及多地收入等页沿用各自布局，额外但仍参与原引擎计算的参数可从补充条件窗填写。股权设计显示 10 席位并用原股东表保存计算值。计算成功的深蓝预览逐步显现，滚轮、按键或点击可立即显示全部；设置 `SYY_REDUCE_MOTION=1` 直接显示。仅 Qt 预览换色和排版，保存的 HTML 不改。年薪规划原版辅助窗口与逐月表的缺源范围见[逐项审计](../docs/ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)；当前内部包身份以[版本入口](../docs/current-version.md)为准。

“多地领收入”现将白框输入、测算/清空和蓝框结果连续显示于同一面板；工资下限字段条件展开时结果框收紧以保持首屏无滚动。完整报告仍打开单独 HTML，按钮、结果数值均沿用原请求和引擎。与原视频的纵向位置及文章链接差异见 [U7 证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。

“多人领收入”的表格可见五个人员位置与底部汇总：选中同步时，上方单人扣除自动进入不可直接编辑的第一行，空白位置双击可再加入人员；取消同步移除第一行，清空人员保留已同步的第一行。原引擎仍要求至少两人才能测算，计算与保存只使用实际人员；蓝色结果列和汇总取自原引擎表格，且随结果动效显示。右下角“发工资的8个证据链”使用包内 `article-1-9`，提示语已按录屏修正；该处位置通过非截图 Qt 几何测试，包含修正的独立完整包已验，修正后视觉仍待验，详见 [U7 证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。

“个人卖房算税”的测算/清空按钮和结果框按录屏坐标摆放，字段与补充条件仍可编辑，原引擎的实算文字在蓝框渐显；完整报告另开。其他场景的逐页差异继续见 [U7 证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。

“税负率控制”现在同屏展示由进项倒算销售额和由销售额倒算进项：白框是原有真实输入，两个蓝框分别显示原引擎输出；各组独立测算、清空和打开完整报告，参数变更时两组旧结果一起失效。录屏中的可选进项不含税金额在现有引擎合同中无对应字段，未伪造输入或改算式；坐标与资源差异见 [U7 证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。

“合伙创业股权评估”按录屏显示四张原版股东身份图、十个白底浅灰边输入席位及连接线，支持拖放身份、双击设置比例、双击中央卡片切换企业形式、右键或拖出方框移除、右键调整合伙人角色；“开始评估”调用原股权引擎，蓝线结果渐显，完整 HTML 报告另开。“重置”清空席位。当前只能从左到右连续添加，底部说明文章目标仍待核实，见 [U7 证据](../docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。

`MainWindow::RegisterModule` 注册模块，`AnalysisModuleDefinition` 描述名称和所需文件，`AnalysisWorkspace` 管理文件选择、状态与按钮联动。它只向 `BusinessAnalysisController` 发出：

财税体检采用单一 Excel/PDF 导入入口，校验成功即展示八个真实财务指标，金额波浪、利润示意和比率环执行一次入场动效后停在实际数值。唯一“出具财税分析报告”入口直接进入完整正文与主题选择页，不自动导出报告。票据页面保留票据批量处理、进销项分析、传统电票生成、发放工资条四个录屏页签；现已接进销项原版 HTML、商品周转 XLSX、PDF 合并/拼版导出；批量四组完整恢复（R10）、OFD、传统电票及工资条仍未完成。报告中心复用六类既有报告入口，视频课程已移除。见[财税改版记录](../docs/ui-redesign/FINANCIAL_REVIEW_20261010.md)和[U4 台账](../docs/ui-redesign/U4_LEDGER.md)。

- `ValidationRequested`
- `ReviewRequested`：财务报表分析，返回 APP 简报
- `ExportRequested`：从缓存分析按所选类型／格式导出
- `GenerationRequested`：既有发票整包生成

控制器把任务排入工作线程，再通过 `SetFinancialPreview`、`SetValidationResult`、`SetAnalysisReady`、`SetExportReady`、`SetReportReady` 或 `SetModuleError` 回写 UI。财务预览先于校验完成信号送达；每次请求携带递增的 `requestId`，工作区丢弃用户换文件后到达的旧结果。

财税体检四组参数预设为软件与互联网、小规模纳税人、小微企业及县城／镇，并明确要求用户核对；这是预设，不是对企业的自动分类。修改参数只使既有分析结果失效，不重新解析、清空财务指标或重播动效；点击报告入口才冻结最终参数并运行原规则。新文件清空旧指标与分析，恢复同一组预设；源文件在预览后改变则要求重新导入。票据模块的既有参数失效流程不变。

`BusinessAnalysisAdapter` 是文件分析模块的边界。`LegacyBusinessAnalysisAdapter` 通过 `BusinessWorkbookReader` 分派财务输入：XLS/XLSX 调用独立 Calamine worker，文本型 PDF 调用独立 PDFium worker；两者恢复为同一种 `FinancialWorkbook`。进销项模块通过 `InvoiceImportController` 读取一份进项和一份销项 XLS/XLSX，再由 `InvoiceReportRenderer` 生成独立报告。扫描件 PDF、缺失文件及不支持的扩展名会显式失败。

财务模块首次点击“出具财税分析报告”运行原规则，直接进入 `AnalysisResultWidget`；上方连续展示财务与税务的原有完整条目说明，下方固定图文／PPT 模式、六张真实模板缩略图及独立财务／税务导出按钮。HTML 保留活泼、暗黑、正式、复古、简洁、随机；PPT 保留五套原模板及“多彩绚丽”按页混排，不增加第六套模板。主题切换不使分析失效；导出冻结选项并锁定控件。同一结果可反复导出，返回保留阅读位置。名称默认遮蔽，显示与导出使用副本，原始分析快照不变。分享入口明确未接入，不上传企业资料。

启用原版 PPT 复用并选择 PPTX 格式后，显示所选报告对应的“财务 PPTX 模板”或“税务 PPTX 模板”，各有商业、暗黑、红色、绿色、白色五套原模板及“彩色（混合）”，共六项。首次从程序配置读取默认值，之后分别记住界面选择，并随本次请求冻结；财务与税务可以选择不同模板。“彩色（混合）”按不同页面循环使用上述五套原配色，完整保留每页对应的原模板样式与图表；该模式复用五套模板，无需独立彩色模板文件。

`LegacyFinancialAnalysisEngine` 将归档中恢复的 `CWTJ_ZB` 约束在结构化 `CWZT_RESULT` 边界内；`SWTJ_ZB` 继续产出 `SWFX_RESULT`。`NativeReportRenderer` 接收 `ReportOutputSelection`，从简报页仅输出所选的一份 HTML 或 PPTX；兼容旧整包调用的默认四份输出。`SetExportReady` 返回实际文件路径，由 `QDesktopServices` 交给默认浏览器／演示程序打开，若自动打开失败则显示文件保存位置。财务 HTML 通过 `HistoricalFinancialRenderer` 恢复原版模板与 ECharts 图表；税务 HTML 通过 `HistoricalTaxRenderer` 恢复原版模板、ECharts 与 Chart.js 图表。默认两类 PPTX 从 `AnalysisReportComposer` 获取通用内容。配置 `legacy-ppt.ini` 后，`LegacyPresentationRenderer` 调用原 PPT 生成器，通过独立 Python 进程调用环境与模板；专用安装包已随包提供该环境并使用相对路径，源码开发也可显式配置外部环境。配置、阶段验证和适用范围见[原版 PPT 复用记录](../docs/legacy-ppt-reuse-20260911.md)。HTML 单独生成不读取 PPT 配置，不依赖 Python。简报与按需导出验证见[流程记录](../docs/analysis-result-flow-20260911.md)。

财务、税务 HTML 的脚本、字体和样式使用随报告保存的本地 `assets`，移动报告时须一起保留；智能算税的专题 HTML 则内嵌资源，可单文件保存。财务 HTML 保留原版随机选择和各主题展示差异；阶段 1 的对照证据与原版疑点见[阶段 1 记录](../docs/original-financial-html-20260907.md)。税务 HTML 于 2026-09-08 通过用户验收；240 组对照及阶段交付入口见[阶段 2 记录](../docs/original-tax-html-20260907.md)；原版 PPT 本地复用版于 2026-09-11 获用户验收；完整跨格式内容及全部固定模板逐页核对仍按[恢复计划](../docs/original-report-restoration-plan.md)推进。

## 构建

U5 资料入口使用已导入的 `library`：文库可按标题/分类查找，PDF 在完整包内由 PDFium 显示原文并翻页，HTML 在 Qt 内读取；显式“阅读原文”仍调用系统默认程序。合同以真实缩略图分页，打开与“下载工作副本”沿用原有程序及文件复制。当前无正文全文索引。视频课程入口已移除，报告中心只连接六类既有报告流程；普通 UI 壳的“我的”没有账号服务，账号版仍由 `CONFIG+=account_client` 接入现有组件。五个历史说明入口的数据来源、三处缺失动画与验证范围见 [U5 台账](../docs/ui-redesign/U5_LEDGER.md)。

U6 的 `-ffloat-store` 完整依赖内部候选入口、manifest、四报告自检和整目录回退见 [运行说明](../docs/ui-redesign/RUNBOOK.md)；55 项逐条验收有未完成项，见 [最终报告](../docs/ui-redesign/FINAL_REPORT.md)。普通构建命令仍不自动生成该内部候选。

“智能算税”使用 `SmartTaxWorkspace` 和 `SmartTaxEngine`，通过 `AnalysisModuleDefinition::SmartTax` 注册。计算和表格读取均使用后台线程；输入或场景变化会使旧结果失效。场景支持元／万元、日期、行表、HTML 与 CSV 输出，当前完整清单和验证边界见[迁移验收记录](../docs/smart-tax-internal-validation-20260922.md)。本机内部验证与客户业务核准、完整账号产品验收分别记录。

计算与界面回归：`tests/run-smart-tax-test.ps1 -QtRoot <Qt kit> -MingwRoot <MinGW kit>`。常规测试使用仓库内固定的合成基准，不依赖私人 ZIP 或 Python；重新生成原版基准才需要开发用 Python 和原归档。

以下命令均从仓库根目录运行。安全 UI 壳：

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Deploy
```

财务业务版：

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Clean -Deploy `
    -EnableBusinessEngine `
    -LibraryPath <已导入资料目录>
```

业务构建会使用 `excel-parser/target/release/excel-parser.exe`；若它不存在，则调用 `PATH` 中的 Rust 1.88+ Cargo 构建。PDF 入口需要 `pdf-parser.exe` 和同目录的 `pdfium.dll`，可通过 `-PdfParserPath`、`-PdfiumDllPath` 指定已验证文件。若 Qt 工具链不在 `PATH`，同时传入 `-QtRoot` 和 `-MingwRoot`。输出分别位于 `build/ui-shell/deploy/release/` 和 `build/business-engine/deploy/release/`。`-ApplicationVersion <四段版本号>` 同时生成 qmake 文件版本和界面版本。

业务版不需要 LibXL 授权；财税/进销项 HTML 和智能算税为原生实现。原版 PPT 与商品周转 XLSX 需要 Python；周转另需 worker 和原表模板。普通业务构建不自动携带这些外部资源，完整包以清单核对。业务参数直接在每轮分析的界面中选择，不从进程环境变量读取。

两个构建均支持 `-LibraryPath <已导入资料目录>`，将独立的 `library` 数据复制到 EXE 与部署目录旁。业务版执行 `-Deploy` 时必须提供该参数或 `SYY_LIBRARY_PATH`，脚本会在构建前拒绝缺资料的运行目录；只编译源码及普通 UI 壳仍可在没有资料的环境进行。原版私有文档不进入 Git；克隆源码后没有资料时，界面会明确提示资料包缺失。迁移脚本与资料回归命令见[迁移记录](../docs/original-library-migration-20260909.md)。

`--demo-ready-state` 仅用于 UI 视觉检查，不会调用真实业务逻辑。

## 安装与自动更新

2026-09-14 自动更新演练版的固定桌面入口为 `Launcher.exe`；当前内部业务包入口另见[版本记录](../docs/current-version.md)。`UpdateClient` 在后台查询/准备更新，Qt 主程序持有运行锁，退出后由启动器在下次打开时切换完整版本目录；直接打开主程序也受运行锁保护。启动自检覆盖 Qt/PPT，失败保留旧版。

验证包已经包含 Python/PPT、模板及完整本地资料库。当前源为包内本机签名源，用户已确认第二版更新成功；该安装中的 0.2.1.914 没有账号限制。独立 0.3.1.918 账号版通过“我的”完成后台已开通手机号的注册和登录，并保留五模块鉴权、设备管理和 DPAPI，见[手机号账号说明](../docs/phone-account-20260918.md)及 [C 阶段记录](../docs/desktop-account-phase-c-20260914.md)。正式 HTTPS 服务、账号版客户分发和启动器自身升级尚未交付。原安装入口见[A 阶段记录](../docs/auto-update-phase-a-20260914.md)，构建与发布命令见[更新器说明](../updater/README.md)。

票据第三轮（Issue124 / Draft PR177）：纵向报销采用单栏10票位及两行审批；纵向四合一对有效横页旋转后排版。企业候选归一化不影响票据计数/金额。修正识别信息仍为可选，正常识别直接生成；分片表头及备注识别已补齐。独立新候选状态以docs/current-version.md为准。
