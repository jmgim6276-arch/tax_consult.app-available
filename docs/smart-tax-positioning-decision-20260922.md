# 智能算税定位与迁移决策

日期：2026-09-22。核查基线：`1a3fb497da7383ab363e40366622ca22ddaa2303`。关联 [Issue #16（P5/P6/P7）](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)；既有实现与交付关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。本文交付决策与源码盘点，不实施新的规则、迁移或产品发布。

## 1. 决策结论

**纳入新版，保留现有“智能算税”一级模块，不另建重复模块，不单独发布，也不放弃旧业务能力。** 这是延续已确认的五模块产品范围。用户引用的“两类文件分析”定义来自 9 月 2 日旧工作区；当前 [PRODUCT.md](../PRODUCT.md) 已明确智能算税、股权和注销专题。产品定位是辅助财税人员进行场景测算、方案比较和客户解释；测算单不是申报表，不承诺自动报税。

推荐 **C 为主、按需采用 B 的工作流组织方式**：继续抽取计算和业务分支，使用当前界面；不要整体搬入旧对话框或整个 `func.cpp`。C 不能狭义理解成“只复制 func.cpp”：大部分条件分支、说明、工资搜索和表格流程在旧对话框、线程和专题生成器内，必须一并对照。

| 问题 | 决策 | 依据/后果 |
| --- | --- | --- |
| ModuleCatalog 是否新建 | 不新建；沿用 `smart-tax` / `AnalysisModuleDefinition::SmartTax` | [modulecatalog.cpp](../app/modulecatalog.cpp) 已注册，mainwindow 已创建 SmartTaxWorkspace |
| 放在哪 | 当前代码继续在 `app/`；侧栏与财务、发票、文库、合同并列 | 普通算税直接填参数，不强塞到财报上传流程 |
| A：搬对话框 | 不采用整批迁移；只把旧代码作为证据 | 缺 40 个 `.ui` 及旧公共控件/依赖；旧账户、计数与计算混杂 |
| B：全量 Controller + Adapter 重写 | 不整体重写；复杂异步工作流再抽 Controller | 已有 Engine 请求/结果 Interface；没有第二种计算实现时不增加转发型 Adapter |
| C：提取计算，重建 UI | 延续现有路线；包括对话框内部有效业务逻辑 | 现有 52 场景、输入校验、历史对照和新版 UI 都可复用 |
| 独立 tax-calculators 库 | 先保持逻辑独立；有第二调用方或需要独立构建时再抽 Qt Core 静态库 | 使用 qmake `.pro/.pri`，不引入 CMake、DLL ABI 或单独发布承诺 |
| Python | 不进入普通税额计算核心 | 上一任务批准的 Python 回退用于完整 PPT；不是把算税引擎也改成 Python 的理由 |

## 2. 当前实现与统计口径

静态读取 `SmartTaxEngine::Scenarios()` 的 28 项和 `SmartTaxRestoration::Scenarios()` 的 24 项，得到 **52 个唯一场景 ID**。UI 通过 `smarttaxworkspace.cpp` 的 `categories[]` 组织为 24 个业务分类；`smarttax-presentation.json` 配置各场景表单和页签展示。52 个场景不等于 52 个旧窗口，也不证明全部辅助能力已恢复。

本轮重新核查原归档解出的 88 个源文件：40 个 `*dlg.cpp`；加上 include 中的不同对话框名，共 **111 个名称**，其中 59 个缺实现但有未注释引用，12 个缺实现且只见注释引用。未注释 include 不证明运行入口可达，注释引用也不证明业务已经废弃。缺失的顶层 `widget.*`、工程配置和 `.ui` 限制了可达性判断。

因此“80+”只能作为需求背景，不能作为验收分母。以下逐名列出 111 项；分别标识核心、辅助、历史禁用候选。**有充分证据确认“业务已废弃”的项为 0**；12 个历史禁用候选暂不迁移，保留来源，不能删除或宣布放弃。

来源归档 SHA256：`84f391b85cc3f1545a0141699d1e5856e3ae869c30afd8d91cf64cff81014d18`。本地只读来源为原工作区 `build/tax-calculation-inspection-20260908/source/`；附表中的旧文件行号均相对该目录。原文件不提交 Git。既有[资料盘点](smart-tax-source-inventory-20260908.md)记录的是有效依赖缺件，不能与本文把注释引用也纳入的名称全集混为同一统计。

## 3. func.cpp 可复用性评估

本轮文件大小 **130,729 字节**，4,000 余行；与原归档副本字节相等。SHA256：`392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e`。按自由函数定义位置计 **74 个定义**，重载分别计数；不是 130K 行，也不是 74 个算税算法。

| 类型 | 处理 | 关键证据 |
| --- | --- | --- |
| 纯数值计算及税率档位 | 函数体可在特征测试约束下复用；由 Engine 校验输入 | GetGZGS、GetNZJGS、GetGZOptgs、GetMingsGZNZJ 及四个 SL_KCS；“纯”只指无 I/O，不代表政策已经核准 |
| 带全局业务状态的公式 | 先显式化上下文，再复用 | GetCZGTH_GS 读 g_dGTH_YHBL；GetLWBC_yjse 读 g_dFJS_YHBL。现有适配把前者固定为历史 0.5、后者变成参数；不可把整个原文件并入以恢复全局状态 |
| 行业/地区与日期、格式工具 | 分类复用；政策/地区映射与通用格式分开 | GetYBNSR_ZZSSL 是硬编码规则与说明；GetAreaName 是硬编码地区名表；不等于在线有效版本数据。日期算法需闰年/月末测试 |
| 界面和使用计数 | 不进入计算库 | 两个 StepShowPlainText 重载依赖 Qt Widgets；其中使用 CountCtrl。用当前结果展示/忙碌反馈承接 |
| 文件、INI、日志、剪贴板 | 放应用基础设施，按需复用窄工具 | SaveIni 写旧程序旁配置，WriteLog 有文件/时钟/全局缓冲，剪贴板代码依赖 Windows shell |
| DES/3DES、MD5、AES/Base64 | 排除出算税模块 | 归入遗留协议证据；不搬旧授权、不用空实现替代缺失头文件，也不在本任务设计新鉴权 |

`func.cpp` 未发现直接 Python C API、QNetwork 或 HTTP 调用；`func.h` 的 `USE_PYTHON_3810` 宏不是函数依赖证据。真正的旧 Python 引用在 `qgqsjdlg.cpp`、`qzxnewdlg.cpp`；网络/缓存线索在 `qgthdlg.cpp`、`qjklxdlg.cpp`、`qlzbcjdlg.cpp`、`qyljdlg.cpp`，合同 Word 辅助在 `qzfdlg.cpp`。这些要按流程隔离，不能误报“所有 func 公式依赖 Python/网络”。附表 B 对 74 个定义逐项归类。

现有 [historicaltaxcalculations.h](../app/historicaltaxcalculations.h) 已隔离十个兼容函数；其余计算见 `historicalsmarttaxdialogs/flows/workers/payroll.*`，专题见 `smarttaxreports.*`。提取库时以这些现役文件为基础，不重复从原文件搬第二套算法。

## 4. 与 app 的集成

当前实际路径：

```text
ModuleCatalog("smart-tax") → MainWindow → SmartTaxWorkspace
  → SmartTaxRequest（场景、单位、字段、人员/股东记录）
  → SmartTaxCalculationThread → SmartTaxEngine::Calculate
  → HistoricalTaxCalculations / SmartTaxRestoration / SmartTaxReports
  → SmartTaxResult（规范化输入、金额、说明、明细/专题 HTML）
  → UI 阅读、HTML/CSV 导出、上下文资料入口
```

1. **入口和鉴权**：沿用现有模块 ID 与账号授权。`ENUM_SetMeal::eSetMeal_ssgj` 只是旧套餐语义，不能拿其整数值直接对应新权限，也不能据“纳入”自动给全部账号开权限。
2. **计算 Interface**：保留 `Scenarios()` / `Calculate(request)`。UI 不复制公式；归一化金额、必填/真实零、非法选项、有限值和分位校验由引擎集中处理。新业务日期、规则版本、外部参数来源可作为显式请求上下文逐步增加，输出保存所用版本；这是建议，当前结构尚没有完整版本字段。
3. **异步生命周期**：当前使用不可变请求副本、`m_revision/m_runningRevision` 屏蔽旧结果，并非已复用财务 `BusinessAnalysisController`。新增工资长搜索、取消或多阶段导入时可抽 `SmartTaxController` 管理状态；先锁定现有测试，再迁移。登录切换、取消、返回保留位置要单独验收，不用财务控制器的成功代替算税验证。
4. **外部数据**：地区平均工资、社保上下限、LPR、行业基准建立版本化查询模块；返回数值、来源、生效/失效日及缺失原因。在线同步只更新参数数据，计算只消费快照；缺值要求填写，不能默认为零或沿用无日期缓存。无需恢复旧 netcache/账号代码。
5. **导入和文档**：工资/减资继续复用 `SmartTaxTabularIO` 与 Calamine；注销回填复用 BusinessWorkbookReader 的解析结果，展示映射、单位和余额供确认后计算。合同填写由独立模板流程承接，返回保留输入；计算库不依赖 Word、LibXL、Python 或浏览器。
6. **未来静态库**：建议顺序为数值核心 → 规范化请求/校验 → 各场景计算。先把 HTML/文件生成留在应用层，Qt Core 可暂留，Qt Widgets/网络/加密排除。保护 x87/float-store 和金额舍入现有行为；不在拆库时静默切换 Decimal、long double 或新公式。

## 5. 分批迁移、依赖与估算

以下为**剩余工作**的工程估算，不把已实现 52 场景重新报价。单位为人日：一名熟悉当前 Qt/C++ 工程的开发者、专注工作日；包含实现和开发验证，不包含等待原材料、业务核准或用户验收。公式调整须另附官方来源、适用日期/主体和核准样例；本文没有认定历史规则在今天全部有效。

| 批次 | 可观察交付 | 依赖 | 开发及验证估算 | 验收样例 |
| --- | --- | --- | --- | --- |
| T0 | 将 52 场景按输入/分支/输出/帮助逐项闭环；登记原版疑点 | 本清单、现有固定 oracle | 3–5 人日 | 每场景至少正常/边界/错误；旧结果失效、元/万元一致；缺项不能当真实零 |
| T1 | 逐月工资独立重建，累计数据、税前/到手倒算、批量/导出 | T0；缺源行为证据和核准规则样例 | 6–10 人日 | 年中起算、前期已缴、零发放、跨税档、倒算回代误差到分、列重排/失败不覆盖 |
| T2 | 版本化参数查询与输入回退 | T0；数据来源、日期、地区范围明确 | 4–7 人日 | 同地区不同生效日取不同值；缺地区/离线/过期时提示填写；已生成结果不随数据更新漂移 |
| T3 | 场景/字段/指标关联帮助；搜索、复制与返回位置 | P0 素材实际用途映射；T0 | 4–7 人日 | 52 场景相关帮助可达；打开帮助返回不丢输入；缺原帮助标来源缺口 |
| T4 | 注销财报导入与人工确认回填 | 现有解析模型；T0 | 3–5 人日 | 两表元/万元、乱序、负余额、缺项；确认前不计算；扫描 PDF 明确失败 |
| T5 | 合同/收据填写、预览、另存 | 9 模板逐个字段核对；T0 | 首模板 2–3；其余每模板 1–2，合计 10–19 人日 | 每类一份合成填写对照；长名称、空字段、原模板不覆盖；返回保留本次输入 |
| T6 | 一层股权交互与余额/比例确认完善 | T0；现有一层模型 | 2–4 人日 | 股东增删、合计 99.99/100/100.01、GP/LP、改比例后旧结果失效；不扩展多层穿透 |
| T7 | 五模块内部包中的算税专项验收 | T1–T6；既有安装包工作 | 4–6 人日 | 所有 52 场景加新增场景、两窗口尺寸/DPI、断网计算、退出账号、异常重试、无开发环境启动 |
| 可选拆库 | Qt Core 静态库和独立测试目标 | T0 稳定；第二调用方或明确构建收益 | 3–5 人日 | 原数值/全文/表格基准无回归；依赖扫描无 Widgets/网络/Python |

T0–T7 合计 **36–63 人日（约 7–13 个五天工作周）**；可选拆库另计。这个范围是完整剩余算税能力与专项验收，不是新增导航所需时间。若只做“确认定位和文档”，本任务即可交付。未知缺源业务、数据覆盖地区扩张或规则核准新发现会增加范围，应按具体场景重估，不承诺一个固定日期覆盖全部旧窗口。

T1/T2/T3/T5 在依赖齐备后可由不同执行者独立推进；这只是计划依赖，本文未启动并行实施。每个可独立演示功能单独 PR，沿用 #16 P5/P6/P7 与 #10 包交付任务；不重复建立“新增智能算税”项目。

## 6. 验收与本轮证据边界

- 本轮执行：源码文件/哈希核对，111 个名称与引用位置盘点，74 个函数定义归类，52 场景 ID 唯一性与现有模块调用检查，文档链接/清单完整性检查。
- 历史证据：3,564 公共数值、8,745 选定对话框数值及全文/表格/专题测试，见[数值基准](../tests/smart-tax/README.md)、[完整流程基准](../tests/smart-tax-restoration/README.md)、[专题报告基准](../tests/smart-tax-reports/README.md)。本轮没有重跑这些测试，不能登记为新一轮验收通过。
- 未验证：原程序逐窗可达性、缺源函数体、所有政策现时有效性、全部旧窗口像素还原。本轮仅更改决策文档，不需为此重新编译产品。
- 原版恢复与规则核准分开：已禁用分支不自动恢复；疑似错误单列规则任务；不得用模板表头推测逐月算法，不得以现有 52 场景或 111 个名称直接声明完整迁移。


## 附表 A：111 个对话框名称逐项去向

分类合计：核心 36、辅助 63、历史禁用候选 12。用途来自有源实现或调用方；**缺源辅助项的中文含义是调用方/名称线索，不是已读到缺失函数体**。同类帮助可以合并为内容条目，不能按名称数创建同等数量新场景。

| # | 旧名称 | 分类/用途 | 来源证据 | 新版去向/状态 |
| --- | --- | --- | --- | --- |
| 1 | `djzlcdlg` | 辅助：减资流程说明 | 有源 `djzlcdlg.cpp:1` | 辅助/资料阅读；与缺失 qjzlcdlg 名称不同，不能直接视为同一个实现 |
| 2 | `qavegzdlg` | 辅助：平均工资口径 | 缺源；`qlzbcjdlg.h:14` | 参数帮助/查询 |
| 3 | `qbsrgzdlg` | 辅助：补偿工资口径 | 缺源；`qlzbcjdlg.cpp:9` | 补偿场景帮助 |
| 4 | `qcgbjdlg` | 核心：采购比价 | 有源 `qcgbjdlg.cpp:1` | procurement |
| 5 | `qczdlg` | 核心：出资方式评估 | 有源 `qczdlg.cpp:1` | capital-assessment |
| 6 | `qdhcontroldlg` | 辅助：说明播放控制 | 缺源；`qgzchmultidlg.h:11` | 共用帮助播放控件，不做算税场景 |
| 7 | `qdhdlg` | 辅助：共用说明窗口 | 缺源；`qczdlg.h:5` | 共用阅读层，不做算税场景 |
| 8 | `qdhxzdlg` | 辅助：说明/选择窗口 | 缺源；`qkgsdlg.h:10` | 共用帮助，具体行为待核 |
| 9 | `qdqdlg` | 辅助：地区选择 | 缺源；`qlzbcjdlg.h:6` | 参数查询 |
| 10 | `qgkdlg` | 核心：工程合同费用 | 有源 `qgkdlg.cpp:1` | affiliation |
| 11 | `qgqdlg` | 核心：股权分红/转让 | 有源 `qgqdlg.cpp:1` | dividend、equity-income |
| 12 | `qgqfhzrjsdlg` | 辅助：混合持股分红汇总说明 | 有源 `qgqfhzrjsdlg.cpp:1` | 辅助/汇总展示；有源码不代表多层股权模型核准 |
| 13 | `qgqggdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgqsjdlg.cpp:9`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 14 | `qgqsjdlg` | 核心：股权设计 | 有源 `qgqsjdlg.cpp:1` | equity-structure；一层股东表，旧画布未照搬 |
| 15 | `qgqsjwtdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgqsjdlg.cpp:10`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 16 | `qgqsmxdlg` | 辅助：股权说明 | 缺源；`qgqsjdlg.cpp:8` | 上下文帮助 |
| 17 | `qgqzrjsdlg` | 辅助：股权转让计税说明 | 缺源；`qgqdlg.h:7` | 上下文帮助/公式核准 |
| 18 | `qgschdlg` | 核心：工资十一页签容器 | 有源 `qgschdlg.cpp:1` | 当前工资分类承接；逐月仍待重建 |
| 19 | `qgscsdlg` | 核心：工资/奖金测算 | 有源 `qgscsdlg.cpp:1` | salary、bonus、salary-bonus |
| 20 | `qgsdbcsdlg` | 核心：多形式收入比较 | 有源 `qgsdbcsdlg.cpp:1` | income-forms |
| 21 | `qgthcbdlg` | 辅助：个体户成本说明 | 有源 `qgthcbdlg.cpp:1` | 辅助/上下文帮助 |
| 22 | `qgthdlg` | 核心：个体户四种征收 | 有源 `qgthdlg.cpp:1` | individual-profit/levy/fixed/books、business-income |
| 23 | `qgthsldlg` | 辅助：个体户税率 | 缺源；`qgthdlg.h:8` | 版本化税率帮助 |
| 24 | `qgthvsgsdlg` | 核心：个体与公司比较 | 有源 `qgthvsgsdlg.cpp:1` | individual-company |
| 25 | `qgzadduserdlg` | 辅助：工资增加人员 | 缺源；`qgzchdrdlg.cpp:6` | 现有人员行表承接，校验按场景补核 |
| 26 | `qgzandgthdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgsdbcsdlg.h:7`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 27 | `qgzandlwbcdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgzchmultidlg.h:6`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 28 | `qgzchdlg` | 核心：年薪规划 | 有源 `qgzchdlg.cpp:1` | allocation、annual-planning |
| 29 | `qgzchdrdlg` | 核心：多人规划 | 有源 `qgzchdrdlg.cpp:1` | people-planning |
| 30 | `qgzchmultidlg` | 核心：多来源/多地收入 | 有源 `qgzchmultidlg.cpp:1` | multi-source-income |
| 31 | `qgzdjdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgzchmultidlg.h:5`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 32 | `qgzffdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgzchdlg.h:11`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 33 | `qgzhgdlg` | 辅助：工资合规说明 | 缺源；`qgzchdlg.h:9` | 上下文帮助 |
| 34 | `qgzlwbclowerdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgsdbcsdlg.h:5`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 35 | `qgzmonthdlg` | 辅助：工资月度明细 | 缺源；`qgscsdlg.h:13` | 明细帮助，不能代替 qgzzycsdlg 完整逐月测算 |
| 36 | `qgzplchdlg` | 核心：批量规划 | 有源 `qgzplchdlg.cpp:1` | batch-planning |
| 37 | `qgzssdlg` | 辅助：工资税率/算式说明 | 缺源；`qgscsdlg.h:7` | 上下文帮助 |
| 38 | `qgzvslwbcdlg` | 辅助：工资与劳务五大差异 | 有源 `qgzvslwbcdlg.cpp:1` | 辅助/图示；有源码，调用引用被注释，旧入口待核 |
| 39 | `qgzzcdlg` | 辅助：工资六项组成 | 有源 `qgzzcdlg.cpp:1` | 辅助/图示；有源码，调用引用被注释，旧入口待核 |
| 40 | `qgzzjldlg` | 历史禁用候选：仅注释引用 | 缺源；`qgzchdrdlg.h:6`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 41 | `qgzzycsdlg` | 核心：逐月工资测算 | 缺源；`qgschdlg.h:16` | 缺源；独立重建累计/倒算/批量/导出，不以年薪替代 |
| 42 | `qhydlg` | 辅助：行业选择 | 缺源；`qkgsdlg.h:6` | 场景字段/版本化参考数据 |
| 43 | `qjjfdedlg` | 辅助：居间费定额说明 | 缺源；`qjjfdlg.cpp:11` | 上下文帮助 |
| 44 | `qjjfdlg` | 核心：居间费六方案 | 有源 `qjjfdlg.cpp:1` | intermediary |
| 45 | `qjjfhgdlg` | 辅助：居间费合规说明 | 缺源；`qjjfdlg.cpp:12` | 上下文帮助 |
| 46 | `qjjfhtdlg` | 辅助：居间合同 | 缺源；`qjjfdlg.cpp:10` | 合同模板填写 |
| 47 | `qjkgrdlg` | 辅助：个人借款说明 | 缺源；`qjklxdlg.h:5` | 上下文帮助 |
| 48 | `qjkgsdlg` | 辅助：公司借款说明 | 缺源；`qjklxdlg.h:6` | 上下文帮助 |
| 49 | `qjkhtdlg` | 辅助：借款合同 | 缺源；`qjklxdlg.cpp:7` | 合同模板填写 |
| 50 | `qjklxdlg` | 核心：借款利息 | 有源 `qjklxdlg.cpp:1` | loan-personal/corporate；LPR 显式输入 |
| 51 | `qjyztlxdlg` | 辅助：经营主体类型 | 缺源；`qkgsdlg.h:8` | 主体选择帮助 |
| 52 | `qjzadduserdlg` | 辅助：减资增加股东 | 缺源；`qjzdlg.cpp:8` | 现有股东行表承接，校验按场景补核 |
| 53 | `qjzdlg` | 核心：企业减资 | 有源 `qjzdlg.cpp:1` | capital-reduction |
| 54 | `qjzlcdlg` | 辅助：减资流程 | 缺源；`qjzdlg.h:8` | 上下文帮助；与有源 djzlcdlg 不合并认定 |
| 55 | `qkgbhdlg` | 辅助：客观变化情形 | 缺源；`qlzbcjdlg.cpp:10` | 补偿场景帮助 |
| 56 | `qkgsdlg` | 核心：创业主体选择 | 有源 `qkgsdlg.cpp:1` | business-entity |
| 57 | `qkpjddlg` | 核心：开票加点 | 有源 `qkpjddlg.cpp:1` | invoice-uplift |
| 58 | `qkpjdhtdlg` | 辅助：开票加点合同 | 缺源；`qkpjddlg.cpp:8` | 合同模板填写 |
| 59 | `qkpjsdlg` | 核心：开票缴税 | 有源 `qkpjsdlg.cpp:1` | invoice-general/small、corporate-income |
| 60 | `qlblgzdlg` | 核心：老板领收入 | 有源 `qlblgzdlg.cpp:1` | boss-income |
| 61 | `qldhtdlg` | 辅助：劳动合同 | 缺源；`qgzchdlg.cpp:9` | 合同模板填写 |
| 62 | `qldhtdqdlg` | 辅助：劳动合同到期 | 缺源；`qlzbcjdlg.cpp:11` | 补偿场景帮助 |
| 63 | `qlwbcdlg` | 核心：个人代开/劳务/经营所得 | 有源 `qlwbcdlg.cpp:1` | labor、labor-settlement、labor-net、personal-business、personal-business-net |
| 64 | `qlwbchlwdlg` | 核心：互联网劳务 | 有源 `qlwbchlwdlg.cpp:1` | internet-labor |
| 65 | `qlwbchsqjssdlg` | 辅助：劳务含税/税前计税口径 | 缺源；`qlwbcdlg.cpp:12` | 上下文帮助 |
| 66 | `qlwbcnofpdlg` | 历史禁用候选：仅注释引用 | 缺源；`qlwbcdlg.h:14`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 67 | `qlwbcsbdlg` | 辅助：劳务申报说明 | 缺源；`qlwbcdlg.cpp:8` | 上下文帮助 |
| 68 | `qlwbcssdlg` | 辅助：劳务计税说明 | 缺源；`qlwbcdlg.cpp:11` | 上下文帮助 |
| 69 | `qlwbczjldlg` | 历史禁用候选：仅注释引用 | 缺源；`qlwbcdlg.h:9`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 70 | `qlwhtdlg` | 辅助：劳务合同 | 缺源；`qgzchmultidlg.cpp:9` | 合同模板填写 |
| 71 | `qlzbcjdlg` | 核心：离职补偿 | 有源 `qlzbcjdlg.cpp:1` | severance |
| 72 | `qmfdlg` | 核心：个人卖房给公司 | 有源 `qmfdlg.cpp:1` | property-sale |
| 73 | `qmlldlg` | 辅助：毛利率说明 | 缺源；`qkpjddlg.cpp:6` | 指标帮助 |
| 74 | `qmmcdlg` | 核心：买车/卖车 | 有源 `qmmcdlg.cpp:1` | vehicle-purchase/sale |
| 75 | `qnobcdlg` | 辅助：无需补偿情形 | 缺源；`qlzbcjdlg.cpp:8` | 补偿场景帮助 |
| 76 | `qnorn1dlg` | 辅助：N/N+1 口径 | 缺源；`qlzbcjdlg.cpp:7` | 补偿场景帮助 |
| 77 | `qnzjchdlg` | 核心：年终奖规划 | 有源 `qnzjchdlg.cpp:1` | bonus-planning |
| 78 | `qnzjdlhbjsdlg` | 辅助：年终奖单独/合并比较说明 | 缺源；`qgscsdlg.h:11` | 上下文帮助 |
| 79 | `qnzjhbjsdlg` | 辅助：年终奖合并计税 | 缺源；`qgscsdlg.h:10` | 上下文帮助 |
| 80 | `qnzjjsdlg` | 辅助：年终奖计税 | 缺源；`qgscsdlg.cpp:8` | 上下文帮助 |
| 81 | `qnzjlqdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgscsdlg.h:6`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 82 | `qnzjssdlg` | 辅助：年终奖税率/算式 | 缺源；`qgscsdlg.h:8` | 上下文帮助 |
| 83 | `qnzjzysxdlg` | 辅助：年终奖注意事项 | 缺源；`qnzjchdlg.h:5` | 上下文帮助 |
| 84 | `qqysdssldlg` | 辅助：企业所得税税率 | 缺源；`qgqdlg.h:8` | 版本化税率帮助 |
| 85 | `qqysxdlg` | 历史禁用候选：仅注释引用 | 缺源；`qgzchdlg.h:12`（注释） | 不直接迁移；恢复旧入口/行为证据后再决定，未认定业务废弃 |
| 86 | `qrdqdlg` | 辅助：地区/范围选择 | 缺源；`qgqsjdlg.h:10` | 调用方用于地区，具体口径待核 |
| 87 | `qrzlcdlg` | 辅助：入职流程 | 缺源；`qgzchdlg.h:6` | 上下文帮助 |
| 88 | `qsbgjjdlg` | 辅助：社保/公积金 | 缺源；`qgscsdlg.cpp:6` | 参数查询与填写 |
| 89 | `qscjysdsldlg` | 辅助：生产经营所得税率 | 缺源；`qgqdlg.h:9` | 版本化税率帮助 |
| 90 | `qsdssfldlg` | 辅助：所得税税负率 | 缺源；`qsfldsdlg.cpp:7` | 行业参考值/指标帮助 |
| 91 | `qsfldsdlg` | 核心：税负倒算成本 | 有源 `qsfldsdlg.cpp:1` | vat-cost、income-cost |
| 92 | `qsflkzdlg` | 核心：税负控制 | 有源 `qsflkzdlg.cpp:1` | vat-sales、vat-credit |
| 93 | `qsjcontentdlg` | 辅助：收据内容 | 缺源；`qlwbcdlg.cpp:13` | 模板填写 |
| 94 | `qsjdlg` | 辅助：收据 | 缺源；`qzcdlg.cpp:8` | 模板填写 |
| 95 | `qxshtdlg` | 辅助：销售合同 | 缺源；`qkpjsdlg.cpp:7` | 合同模板填写 |
| 96 | `qyljdlg` | 核心：退休年龄/养老金 | 有源 `qyljdlg.cpp:1` | retirement-age、pension；地区参数填写 |
| 97 | `qyljdqdlg` | 辅助：养老金地区参数 | 缺源；`qyljdlg.h:5` | 参数查询 |
| 98 | `qzcdlg` | 核心：个人租车 | 有源 `qzcdlg.cpp:1` | vehicle-rental；禁用倒算不算活跃缺口 |
| 99 | `qzchtdlg` | 辅助：租车合同 | 缺源；`qzcdlg.cpp:9` | 合同模板填写 |
| 100 | `qzdgzdlg` | 辅助：最低工资 | 缺源；`qgzchmultidlg.cpp:6` | 版本化参数查询 |
| 101 | `qzfdkfpdlg` | 辅助：代开发票辅助 | 缺源；`qjjfdlg.h:8` | 操作帮助，不能认定已接税局申报 |
| 102 | `qzfdlg` | 核心：房屋出租 | 有源 `qzfdlg.cpp:1` | property-rental；合同/收据填写待补 |
| 103 | `qzfhtdlg` | 辅助：租房合同 | 缺源；`qzfdlg.cpp:6` | 合同模板填写 |
| 104 | `qzflcdlg` | 辅助：租房流程 | 缺源；`qzfdlg.cpp:11` | 上下文帮助 |
| 105 | `qzfwszbdlg` | 辅助：完税相关辅助 | 缺源；`qzfdlg.cpp:9` | 具体内容待核，不生成虚假完税凭证 |
| 106 | `qzxchdlg` | 核心：涨薪规划 | 有源 `qzxchdlg.cpp:1` | salary-raise |
| 107 | `qzxdlg` | 核心：旧注销文本流程 | 有源 `qzxdlg.cpp:1` | 与 qzxnewdlg 并存；入口版本待核，不认定废弃 |
| 108 | `qzxfjkcdlg` | 辅助：专项附加扣除 | 缺源；`qgscsdlg.cpp:7` | 参数填写/上下文帮助 |
| 109 | `qzxlcdlg` | 辅助：注销流程 | 缺源；`qzxdlg.h:9` | 上下文帮助 |
| 110 | `qzxnewdlg` | 核心：注销报告流程 | 有源 `qzxnewdlg.cpp:1` | company-closure；18 项余额手填，自动回填待补 |
| 111 | `qzzssfldlg` | 辅助：增值税税负率 | 缺源；`qkpjddlg.cpp:7` | 行业参考值/指标帮助 |

## 附表 B：func.cpp 的 74 个定义

下表按源文件定义行排序；重载分别列出。枚举、数组、宏、函数声明和注释中的示例不计入定义。映射“可复用”是工程判断，不是税法或数据正确性核准。

| # | 函数（原行号） | 可复用性/去向 |
| --- | --- | --- |
| 1 | `GetSetMealName`（29） | 旧套餐文案；映射到新授权语义，不复用整数编号 |
| 2 | `setHdropToMimeData`（57） | 平台剪贴板；应用层工具，不进入计算库 |
| 3 | `copyFilePathToClipboard`（106） | 平台剪贴板；应用层工具，不进入计算库 |
| 4 | `getNextGreaterInteger`（171） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 5 | `getNextSmallerInteger`（187） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 6 | `transformDouble14int`（202） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 7 | `transformNumber1dot1`（230） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 8 | `findMinNumberWithSameDigits`（259） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 9 | `findNumberWithSameFirstDigit`（292） | 纯数值工具；按调用需求复用并测零/负值/溢出 |
| 10 | `excelDateToString`（353） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 11 | `StepShowPlainText`（406） | 旧 UI/计数；用新结果展示替代 |
| 12 | `StepShowPlainText`（531） | 旧 UI/计数；用新结果展示替代 |
| 13 | `GetZK`（651） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 14 | `GetYBNSR_ZZSSL`（767） | 硬编码映射/规则文字；抽版本化数据，不当成实时查询 |
| 15 | `GetCZGTH_GS`（869） | 全局优惠参数；先隔离再复用，已有兼容适配 |
| 16 | `GetCutZeroDouble`（890） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 17 | `GetLWBC_yjse`（900） | 全局优惠参数；先隔离再复用，已有兼容适配 |
| 18 | `GetMingsGZNZJ`（984） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 19 | `GetGZGS`（1065） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 20 | `GetNZJGS`（1086） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 21 | `GetGZOptgs`（1107） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 22 | `GetGZSL_KCS`（1151） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 23 | `GetNZJSL_KCS`（1190） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 24 | `GetLWBCSL_KCS`（1229） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 25 | `GetGTHSL_KCS`（1248） | 数值公式/档位；可复用现有适配（需入口校验与规则核准） |
| 26 | `HexToAscii`（1403） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 27 | `AsciiToHex`（1428） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 28 | `GetMD5`（1470） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 29 | `EncodeContent`（1487） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 30 | `EncodeBase64`（1520） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 31 | `DecodeContent`（1528） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 32 | `DecodeBase64`（1547） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 33 | `SaveIni`（1554） | 文件/配置/日志副作用；应用层隔离 |
| 34 | `WriteLog`（1568） | 文件/配置/日志副作用；应用层隔离 |
| 35 | `movram`（1614） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 36 | `setbit`（1621） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 37 | `getbit`（1635） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 38 | `selectbits`（1647） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 39 | `shlc`（1655） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 40 | `strans`（1668） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 41 | `shrc`（1691） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 42 | `des`（1704） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 43 | `tri_des`（1739） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 44 | `XOR`（1746） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 45 | `ASCHex2Hex`（1753） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 46 | `AsciiToHex`（1764） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 47 | `desjs`（1772） | 加密/编码簇；排除算税核心，遗留协议另行评审 |
| 48 | `copyFile`（1817） | 文件/配置/日志副作用；应用层隔离 |
| 49 | `deleteDir`（1838） | 文件/配置/日志副作用；应用层隔离 |
| 50 | `isDigitStr`（1862） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 51 | `isJEStr`（1873） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 52 | `isDateFormat`（1886） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 53 | `IsStringContentEqual`（1896） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 54 | `isValidEmail`（1907） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 55 | `findTextInParentheses`（1914） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 56 | `FullWidthToHalfWidth`（1930） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 57 | `GetDaysAfter`（1947） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 58 | `Get3DaysAfter`（1971） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 59 | `GetMonthLastDay`（2059） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 60 | `GetNextDay`（2086） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 61 | `GetTriple365DaysAfter`（2147） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 62 | `Get365DaysAfter`（2194） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 63 | `GetXMonthLastDay`（2240） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 64 | `GetXYearBefore`（2285） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 65 | `GetXMonthAfter`（2308） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 66 | `IsValidNsrsbh`（2380） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 67 | `IsValidSFZ`（2406） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 68 | `GetAreaName`（2428） | 硬编码映射/规则文字；抽版本化数据，不当成实时查询 |
| 69 | `WriteLog`（3880） | 文件/配置/日志副作用；应用层隔离 |
| 70 | `DPToHalf`（3925） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 71 | `CutDoubleStringTailZero`（3944） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 72 | `GetRMBJE`（3964） | 字符串/格式/校验；通用辅助，不属于税额算法 |
| 73 | `GetNBetween`（4065） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |
| 74 | `GetMonthBetween`（4119） | 日期运算；Qt Core 辅助，需闰年/月末/无效日期特征测试 |

## 附表 C：现役 52 个场景 ID

以下按实际注册表顺序列出；用于检查未重复立项。分类以 smarttaxworkspace.cpp 的 categories[] 为准，场景表单布局以 smarttax-presentation.json 为准，不以旧文件名作为 UI 分类。

| ID | 标题 | 注册来源 |
| --- | --- | --- |
| `salary` | 工资个税 | `smarttaxengine.cpp:106` |
| `bonus` | 年终奖单独计税 | `smarttaxengine.cpp:108` |
| `salary-bonus` | 工资与年终奖比较 | `smarttaxengine.cpp:112` |
| `allocation` | 工资奖金分配 | `smarttaxengine.cpp:115` |
| `labor` | 劳务报酬预缴 | `smarttaxengine.cpp:119` |
| `labor-settlement` | 工资劳务汇算测算（原版） | `smarttaxengine.cpp:123` |
| `loan-personal` | 个人借款利息 | `smarttaxengine.cpp:136` |
| `loan-corporate` | 企业借款利息增值税 | `smarttaxengine.cpp:140` |
| `business-income` | 经营所得个税 | `smarttaxengine.cpp:145` |
| `individual-profit` | 个体户核定应税所得率 | `smarttaxengine.cpp:154` |
| `individual-levy` | 个体户核定附征率 | `smarttaxengine.cpp:157` |
| `individual-fixed` | 个体户定期定额 | `smarttaxengine.cpp:163` |
| `individual-books` | 个体户查账征收 | `smarttaxengine.cpp:171` |
| `corporate-income` | 企业所得税 | `smarttaxengine.cpp:173` |
| `dividend` | 个人股东分红 | `smarttaxengine.cpp:176` |
| `vehicle-purchase` | 公司购车抵税测算 | `smarttaxengine.cpp:187` |
| `vehicle-sale` | 公司售车税费测算 | `smarttaxengine.cpp:194` |
| `vehicle-rental` | 个人租车给公司 | `smarttaxengine.cpp:197` |
| `property-rental` | 个人出租房屋 | `smarttaxengine.cpp:207` |
| `vat-cost` | 增值税税负倒算成本 | `smarttaxengine.cpp:217` |
| `income-cost` | 所得税税负倒算成本 | `smarttaxengine.cpp:221` |
| `vat-sales` | 由进项倒算销售额 | `smarttaxengine.cpp:225` |
| `vat-credit` | 由销售额倒算进项 | `smarttaxengine.cpp:229` |
| `invoice-general` | 一般纳税人开票测算 | `smarttaxengine.cpp:239` |
| `invoice-small` | 小规模纳税人开票测算 | `smarttaxengine.cpp:242` |
| `affiliation` | 工程合同费用测算 | `smarttaxengine.cpp:244` |
| `equity-structure` | 股权设计分析 | `smarttaxengine.cpp:250` |
| `company-closure` | 企业注销清账分析 | `smarttaxengine.cpp:267` |
| `equity-income` | 股权分红与转让 | `smarttaxrestoration.cpp:136` |
| `capital-assessment` | 个人股东出资方式评估 | `smarttaxrestoration.cpp:140` |
| `invoice-uplift` | 开票加点与报价 | `smarttaxrestoration.cpp:142` |
| `labor-net` | 劳务到手金额倒算税前 | `smarttaxrestoration.cpp:146` |
| `personal-business` | 个人经营所得代开测算 | `smarttaxrestoration.cpp:147` |
| `internet-labor` | 互联网劳务逐月与汇算 | `smarttaxrestoration.cpp:154` |
| `retirement-age` | 延迟退休年龄与年月 | `smarttaxrestoration.cpp:156` |
| `pension` | 退休养老金预测 | `smarttaxrestoration.cpp:159` |
| `property-sale` | 个人卖房给公司 | `smarttaxrestoration.cpp:162` |
| `salary-raise` | 年中涨薪与年终奖规划 | `smarttaxrestoration.cpp:165` |
| `severance` | 离职补偿金与个税 | `smarttaxrestoration.cpp:168` |
| `personal-business-net` | 经营所得到手倒算税前 | `smarttaxrestoration.cpp:170` |
| `business-entity` | 创业经营主体类型选择 | `smarttaxrestoration.cpp:174` |
| `procurement` | 不同发票与采购报价比较 | `smarttaxrestoration.cpp:179` |
| `individual-company` | 个体户与有限公司全年缴税对比 | `smarttaxrestoration.cpp:183` |
| `intermediary` | 居间费六种领取方式比较 | `smarttaxrestoration.cpp:186` |
| `boss-income` | 老板领取企业利润规划 | `smarttaxrestoration.cpp:187` |
| `capital-reduction` | 企业减资逐股东测算 | `smarttaxrestoration.cpp:189` |
| `bonus-planning` | 年终奖与工资重新分配 | `smarttaxrestoration.cpp:196` |
| `multi-source-income` | 工资、奖金与劳务多来源规划 | `smarttaxrestoration.cpp:198` |
| `annual-planning` | 年薪规划与社保联动 | `smarttaxrestoration.cpp:202` |
| `people-planning` | 多人领取收入规划 | `smarttaxrestoration.cpp:203` |
| `batch-planning` | 批量年薪规划 | `smarttaxrestoration.cpp:206` |
| `income-forms` | 工资、劳务与两类个体户对比 | `smarttaxrestoration.cpp:209` |
