# Windows 构建与验证

选源码或构建验收包前先核对[当前版本入口](current-version.md)。完整包按源码 SHA、清单 SHA256、资源基线和编译参数识别；普通构建输出不等于该包。复现已验版本时沿用其清单记录的参数（包括额外编译选项），并携带资料库、workers、原版 PPT 模板及运行环境，重新运行包级验收。

## 结论

仓库能生成默认 UI 壳、包含真实解析/分析/报告链的业务版，以及独立的账号业务验证版。普通 UI 壳和业务构建没有账号限制，不可作为受后台约束的客户版本；账号版使用 `scripts/build-account-client.ps1`，构建参数与实测范围见 [C 阶段](desktop-account-phase-c-20260914.md)。客户试用交付入口是下述完整业务账号安装器；release 目录和单独的程序 EXE 仅供内部构建与验收。2026-09-14 的专用[自动更新验证安装包](auto-update-phase-a-20260914.md)已实现并获用户更新验收；本轮账号安装器仍需补齐脱敏样本门槛、同输入报告等价验收、第三方许可审查、代码签名和干净 Windows 验收。

## 账号试用版安装器

先按[当前版本入口](current-version.md)核对完整账号业务包的源码 SHA、`manifest.json` SHA256 和 5518 个文件。交付单文件安装器，包含程序、Qt/MinGW/Python 运行时、Excel/PDF worker、资料和 PPT 模板；支持 64 位 Windows 10/11，目标电脑无需开发工具。安装器只复制已验证完整包并创建快捷方式，不修改包内相对路径配置。安装与卸载采用当前用户权限。

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\build-hosted-customer-installer.ps1 `
    -PackageRoot <已验完整账号业务包目录> -OutputRoot <新的构建输出目录> `
    -ExpectedSourceCommit <包的完整源码 SHA> -ExpectedManifestSha256 <manifest.json SHA256> `
    -InnoCompiler <Inno Setup 7 ISCC.exe 路径> `
    -ChineseMessages <Inno Setup ChineseSimplified.isl 路径>

powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tests\Test-HostedCustomerInstaller.ps1 `
    -InstallerPath <输出目录\delivery\CaishuiAnalysis-Hosted-Preview-20260923-Setup.exe> `
    -EvidenceRoot <新的安装验证目录>
```

构建脚本先逐个验证包内文件、排除清单以外的程序文件并只允许三份固定哈希的合成示例，再执行 Windows 无界面健康检查和未登录拦截；编译后写 `installer-identity.json` 与安装器 SHA256。安装器测试在本机隔离目录静默安装，核对清单、Qt 启动与模块来源、可见登录窗口、随包 Python、桌面快捷方式、未登录拦截和卸载；它不等于一台未安装开发工具的全新 Windows。实际干净机器上还需用已开通账号核对登录、模块与四种报告，再记录系统版本、安装结果和卸载结果。没有这项证据时将 `cleanWindowsTested` 保持为 `false`，不要宣称正式客户发布通过。

验证基线为 Qt 5.9.0 / MinGW GCC 5.3.0 i686 主程序、Rust 1.88+ 构建的 Calamine 独立 worker，以及通过 C API 动态加载 PDFium 的 Qt 独立 worker。2026-09-03 的本机 Calamine worker 为 x64 静态运行时，因此这一组合当前要求 64 位 Windows。当前业务版不链接或部署 LibXL 或 Poppler，主程序不链接 CPython。原版 PPT 通过独立 Python 进程生成；普通构建脚本不携带该运行环境与原模板，专用安装打包流程已将其纳入完整版本目录并配置相对路径。

若本机 PowerShell 执行策略阻止直接运行 `.ps1`，使用 `powershell.exe -NoProfile -ExecutionPolicy Bypass -File <脚本路径>` 调用同一脚本；这只影响当前进程，不修改系统执行策略。

## 构建 UI 壳

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Clean -Deploy `
    -QtRoot C:\Users\<用户名>\Qt\5.9\mingw53_32 `
    -MingwRoot C:\Users\<用户名>\Qt\Tools\mingw530_32
```

输出：`build/ui-shell/deploy/release/caishui-ui-shell.exe`。文件分析请求会明确返回不可用；智能算税可独立计算和生成报告，不需要私人源码压缩包。智能算税的 XLS/XLSX 行表导入会调用真实 Calamine worker，CSV 导入不需要它。当前 UI 壳构建脚本只部署 Qt；需要 Excel 导入时另将已构建的 `excel-parser.exe` 及许可材料放在 EXE 旁，或用 `SYY_EXCEL_PARSER_PATH` 指向 worker。下面的业务版构建会自动部署该 worker。智能算税当前范围见[迁移验收记录](smart-tax-internal-validation-20260922.md)，文库阶段验证见[正文复核记录](article-batch-audit-20260910.md)，完整交付入口见[版本记录](current-version.md)。两个构建都需显式传入 `-LibraryPath <资料目录>` 才会部署本地资料；原版 PPT 环境另行打包。

## 构建财务业务版

业务版支持通过 `legacy-ppt.ini` 调用独立 Python 进程生成两类原版 PPT，各有五套固定模板及跨页“彩色（混合）”。本地复用版本于 2026-09-11 获用户验收；开发配置、依赖和阶段验证见[运行环境复用](legacy-ppt-reuse-20260911.md)。构建成功不代表已配置旧运行环境或完成客户安装包验收。

先在 `excel-parser/` 中构建固定依赖版本的 worker，或让业务构建脚本自动调用 `PATH` 中的 Rust 1.88+ Cargo。若仓库路径含中文，给 Cargo 指定 ASCII 输出目录：

```powershell
Push-Location ./excel-parser
$env:CARGO_TARGET_DIR = 'C:\build\caishui-excel-parser'
cargo test --locked
cargo build --locked --release
Pop-Location
```

然后构建业务版：

```powershell
./scripts/build-ui-shell.ps1 -Configuration release -Clean -Deploy `
    -EnableBusinessEngine `
    -QtRoot C:\Users\<用户名>\Qt\5.9\mingw53_32 `
    -MingwRoot C:\Users\<用户名>\Qt\Tools\mingw530_32
```

也可传入 `-ExcelParserPath <excel-parser.exe>`，或在调试运行时使用 `SYY_EXCEL_PARSER_PATH`。PDF 路径还可传入 `-PdfParserPath <pdf-parser.exe>` 与 `-PdfiumDllPath <pdfium.dll>`；脚本会构建或复制 worker、PDFium 及其许可材料到主程序目录。为避开旧 MinGW 对中文长路径的目录遍历问题，业务构建会把明确列出的输入复制到经校验的临时 ASCII 目录，成功或失败后均清理该目录。

业务版支持：

- 上传一份包含资产负债表和利润表的 `.xls`/`.xlsx`，必要时再选择第二份补充文件；
- 上传记账软件导出的文本型财务 `.pdf`；隔离 worker 设有 15 秒超时、50 MB 文件、200 页、200 万字符和 32 MB 响应上限，无文本或扫描件会返回需要 OCR 的明确错误；
- 分别上传一份税务平台导出的进项与销项 `.xls`/`.xlsx`，识别汇总表、字段别名、金额税额、购销双方、发票去重、异常状态、往来方及商品，并生成发票分析 HTML/PPTX；
- 通过 JSON 契约调用隔离的 Calamine 进程；30 秒超时、64 MB 响应上限及工作表/行列/单元格限制由双方校验；
- 每轮分析在界面选择行业、纳税人类型、企业规模和地区，参数与文件作为同一请求快照；
- `ParseCWTJ` 解析和合并标准财报模型，并把 `元至角分` 等单位标签规范化为规则引擎可识别的 `元`/`万元`；
- `CWTJ_ZB` 生成历史财务分析结论，`SWTJ_ZB::GetZHFXZB` 生成税务风险结果；
- 财务分析完成后先在 APP 显示简报，再按所选财务／税务与 HTML／PPTX 在“文档\财税分析报告\时间戳”下生成一份报告并调用默认程序打开；HTML 同时保存本地样式、字体与图表资源。旧整包入口及发票模块保留各自输出。

财务和税务 HTML 已分别接入原版模板、图表分支与独立六主题入口；两类 PPTX 在原版复用配置启用时使用原生成器及模板，未配置时使用通用内容。当前范围及适用检查见 [report-parity.md](report-parity.md)，各报告阶段的验证与独立交付入口见[财务阶段 1](original-financial-html-20260907.md)和[税务阶段 2](original-tax-html-20260907.md)。

2026-09-04 的干净业务版构建仍有 632 条历史告警：211 条未使用变量、168 条未使用参数、163 条赋值后未使用、76 条未穷举 `switch`、14 条有符号/无符号比较。已优先修完缺少返回值、格式串和条件优先级告警（这三类均为 0）；余项属于后续受测试保护的规则核心清理范围，不能为了降低数字而批量删改业务分支。

运行不需要解析器授权密钥。以下业务参数由界面必填，不使用 `SYY_ANALYSIS_*` 环境变量：

| 参数 | 可选值 |
| --- | --- |
| 行业 | 消费品及零售、制造业、房地产、建筑工程、软件与互联网、生活服务、现代服务、医疗、金融、其他行业 |
| 纳税人类型 | 小规模纳税人、一般纳税人 |
| 企业规模 | 小微企业、高新技术企业、一般企业 |
| 地区 | 城区、乡镇、其他地区 |

没有完整、有效的参数时不会开始文件校验或生成报告，也不会悄悄套用“其他行业”。完成一份报告后，首次修改文件会清空全部旧参数；若先修改某项参数，则保留该项明确选择并清空其余旧参数，避免不同企业串用分析上下文。

## 自动检查

```powershell
Get-ChildItem ./tests/*-regression.ps1 | ForEach-Object { & $_.FullName }
```

当前检查覆盖头文件语法、历史 Python 引用、报表期间、金额单位、报告路径副作用、UI 工作流、业务 Adapter 接线、PDF/发票输入路由、原生报告包和 Calamine JSON 契约。契约测试包含正常四表、损坏 ZIP、加密 OOXML 容器签名和恶意超大稀疏范围。

用一份财务工作簿和一组进销项样本同时验证新增入口：

```powershell
./tests/run-input-business-smoke.ps1 `
    -WorkbookPath <脱敏财务工作簿.xlsx> `
    -PurchasePath <脱敏进项发票.xlsx> `
    -SalesPath <脱敏销项发票.xlsx> `
    -QtRoot C:\Users\<用户名>\Qt\5.9\mingw53_32 `
    -MingwRoot C:\Users\<用户名>\Qt\Tools\mingw530_32
```

该测试由财务工作簿生成文本型 PDF，再实际执行“PDFium → `FinancialWorkbook` → `ParseCWTJ`”以及“两份发票 → `InvoiceImportController` → 原生发票报告”。它不伪造扫描件成功，也不替代更多供应商格式的样本验收。

用本地脱敏样本验证当前技术链：

```powershell
./tests/run-financial-business-smoke.ps1 `
    -WorkbookPath <脱敏财务工作簿.xlsx> `
    -QtRoot C:\Users\<用户名>\Qt\5.9\mingw53_32 `
    -MingwRoot C:\Users\<用户名>\Qt\Tools\mingw530_32
```

该测试实际执行“Calamine → ParseCWTJ → CWTJ_ZB/SWTJ_ZB → 完整原生报告包”，默认输出只写入自动清理的临时目录；传入 `-OutputRoot <目录>` 可保留验收成品。`tests/native-report-smoke.pro` 另行覆盖原版财务/税务章节、财务五张必需表与成对可选明细表、本地图表资源和非空 PPTX。发布候选还需 HTML 离线视觉核对，以及原版 PPTX 的内容与逐页视觉验收。

需要复跑历史配置时，可在指定 `-OutputRoot` 的同时传入 `-Industry`（0～9）、`-TaxpayerType`（0～1）、`-EnterpriseSize`（0～2）和 `-Region`（0～2）。当前本地旧版证据对应 `9/1/0/0`；这些数字只是测试入口，正式 UI 始终显示中文选项。`-FinancialHtmlTheme` 与 `-TaxHtmlTheme` 可独立指定 0～5（活泼、暗黑、正式、复古、简洁、随机）。

以下脚本保留前阶段通用 PNG 报告基线，仅用于复查相应旧产物，不适用于当前财务或税务 HTML：

```powershell
./tests/report-parity-diff.ps1 `
    -ReferenceFinancialHtml <旧财务报告.html> `
    -ReferenceTaxHtml <旧税务报告.html> `
    -CandidateDirectory <本次报告目录>
```

该脚本要求 PNG 图表、固定最低表数、两份 PPTX 并禁止脚本，尚待迁移到当前 ECharts 架构。财务 HTML 使用 [report-oracle](../tests/report-oracle/README.md) 的受控对照；当前跨格式内容门槛和脚本限制见 [report-parity.md](report-parity.md)。

完成报告后的跨企业参数隔离由可执行的 Qt 状态回归测试覆盖：

```powershell
./tests/run-analysis-workspace-state-test.ps1 `
    -QtRoot C:\Users\<用户名>\Qt\5.9\mingw53_32 `
    -MingwRoot C:\Users\<用户名>\Qt\Tools\mingw530_32
```

该测试覆盖跨企业业务参数隔离，并验证财务/税务 HTML 独立六主题、偏好保存、生成快照、过期请求拒绝和生成期间禁用。外观偏好可保存，四项业务参数仍须按本轮请求确认。

简报与按需导出另由 `tests/analysis-result-flow-test.pro`、`tests/analysis-review-integration.pro` 及报告器四种组合覆盖，构建／参数见[流程验证记录](analysis-result-flow-20260911.md)。其中默认程序调用的自动测试与实际 WPS／浏览器打开分开记证。

## 仍未接入或未关闭

- 扫描型财务 PDF 的 OCR；当前产品假设记账软件导出的是文本型 PDF，遇到无文本文件会明确拒绝；
- 更多记账软件 PDF 版式与税务平台发票导出变体的样本门槛；
- 两类原版 PPTX 与跨格式内容的同一输入、同一参数等价验收（税务 HTML 阶段 2 已于 2026-09-08 通过用户验收）；
- 单会话账号服务已部署，桌面联网鉴权通过本机检查；容量达标、离线政策、账号试用版完整业务验收和正式客户发布仍未完成；
- 报告编辑、正式品牌图标与代码签名；APP 简报结果页、统一版本资源及验证安装器已接入，正式 HTTPS 更新服务和启动器自身升级待完成；
- 至少 10 份额外脱敏金蝶、云账房和旧版 XLS 的会计核准基准。

文本型 PDF 与发票导入的剩余格式矩阵、许可及干净 Windows 验收由 Issue #14 跟踪；完整报告等价仍由 Issue #13 跟踪。

根目录的 `func.*` 和历史发票路径仍引用 Python 及缺失的 MD5、AES、Base64、`CountCtrl` 等内部依赖；当前财务业务版通过 `analysishelpers.*` 避开这些无关依赖，不用空实现改变授权或加密行为。

## 发布门槛

正式发布前必须完成[解析器发布门槛](excel-parser-migration-gate.md)：以会计核准清单核对企业、期间、表型、关键科目与合计值；确认无 LibXL，解析器不依赖 Python，PPT 专用运行环境来自明确清单且与客户文件隔离；审查并随包提供全部依赖许可；对安装器、启动器、主程序与 workers 完成代码签名；再在没有预装 Qt/MinGW/Rust/Python 的干净 64 位 Windows 上测试覆盖安装、登录、分析、HTML/PPTX 打开、升级回滚和卸载。现有 `Stage Release` 脚本仍会全目录禁止 Python，尚待按已授权的 PPT 打包边界适配；本轮没有改脚本，也未宣称通过该门禁。

## 自动更新验证版构建与复验

Qt 构建可传 `-ApplicationVersion <四段版本号>`，由同一参数生成界面与 PE 文件版本。独立 Rust 更新器使用 `scripts/build-updater.ps1`，本机演练构建显式启用 `-LocalPreview`；正式构建仅允许 HTTPS 更新源。Windows GNU 工具链可显式传 `-LlvmBin <LLVM bin 目录>`，完整命令和发布工具边界见[更新器说明](../updater/README.md)。

`scripts/prepare-update-preview.py` 与 `packaging/update-preview.iss` 负责签名文件清单、配套环境和安装器；`tests/verify-auto-update.py` 验证实际安装、更新、报告、回退与卸载。最终交付、11 项自动化测试和用户确认统一见[A 阶段记录](auto-update-phase-a-20260914.md)。本次知识收尾只复核现有证据、安装状态与文档，没有重新编译或重装。


## 独立算税计算模块

纯计算函数已接入 Qt Core 模块 taxcalculators；构建命令、原版对照、2024 工资税率验证及基线遗留失败见[提取验收记录](tax-calculators-extraction-20260922.md)。根目录 func.cpp 不加入业务构建。
