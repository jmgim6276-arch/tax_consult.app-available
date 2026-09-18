# 财税岁月代码

这是财务报表与进销项发票分析产品的 C++/Qt 恢复仓库。目标交付物是 Windows EXE：用户在本机选择文件，在 APP 查看分析简报，再选择财务／税务与 HTML／PPTX，生成后自动打开报告。独立账号验证版已接入本机后台登录，财务文件保持本地处理；正式服务器尚未部署。PDF 仍可作为财务报表输入。

## 当前状态

- 当前全部版本仅供内部开发，不向客户分发。源码已通过[草稿 PR #1](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/1)保存；当前快照、回溯边界和阶段收尾见[开发快照记录](docs/development-checkpoint-20260918.md)。
- `app/` 已提供可独立构建的 Qt Widgets 桌面界面、异步业务 Adapter 和模块注册机制。
- 现有五个模块：财务报表分析、进销项发票分析、智能算税、财税文库和合同下载。智能算税已补至 52 个场景，包含工资批量／多人、采购、减资、互联网劳务和两个原版报告专题。旧 28 场景包于 2026-09-08 通过用户验收，52 场景包仍待验收。[界面阶段记录](docs/smart-tax-adaptive-ui-20260909.md)保留该阶段入口与版本。
- 原版资料迁移已接入 1,506 项合同／模板资料和对应算税链接；财税文库保留 149 篇目录及加密原包，本机已复核并接入全部 149 篇原软件 PDF 正文，目录缺件为 0。资料使用独立的本地 `library` 包，不提交到 Git。文库阶段验收包与核验范围见[149 篇正文复核记录](docs/article-batch-audit-20260910.md)，迁移命令见[迁移说明](docs/original-library-migration-20260909.md)。
- 财务报表的 XLS/XLSX 路径已接入独立 Calamine worker；文本型 PDF 路径已接入隔离的 PDFium worker。两条路径统一进入真实 `ParseCWTJ`、历史 `CWTJ_ZB` 财务规则、`SWTJ_ZB` 税务规则及原生 HTML/PPTX 报告器；扫描件 PDF 会明确提示需要 OCR，首版不内置 OCR。
- 进销项模块已接入原始发票导入控制器：分别读取税务平台导出的进项和销项 XLS/XLSX，完成字段别名、金额/税额、购销双方身份、发票去重、异常行、主要往来方和商品汇总，再生成原生 HTML/PPTX 报告。
- 财务、税务 HTML 均已恢复各自原版章节、图形分支和六种主题，并完成本地对照；财务 HTML 已获用户验收通过（2026-09-11 再次确认），税务阶段 2 于 2026-09-08 通过用户验收。财务、税务 PPTX 已支持显式配置启用的原版运行环境复用，各有五套固定模板及跨页“彩色（混合）”；该本地复用版本于 2026-09-11 获用户验收通过。未配置时使用通用 PPTX，完整跨格式内容核对仍待完成。PPT 配置及验收边界见[原版 PPT 复用说明](docs/legacy-ppt-reuse-20260911.md)，各格式状态见[报告等价恢复](docs/report-parity.md)。
- 业务版不再链接或部署 LibXL；Excel/PDF 解析、HTML、发票及智能算税不需要 Python。原版 PPT 通过独立 Python 进程生成；普通构建脚本不携带该环境，专用安装打包流程已包含 Python、依赖和模板，并使用安装目录内的相对路径。2026-09-04 已用一份脱敏的单工作簿四表样本、由该样本生成的文本型 PDF 及一组脱敏进销项文件完成真实链路与 PDF 渲染验证；这仍不是 10～20 份客户格式的迁移门槛。
- 尚缺至少 10 份脱敏金蝶、云账房及旧版 XLS 的会计核准基准，也未完成签名安装器和干净 Windows 验收，正式客户发布仍未完成；当前自动更新验证版的交付与用户验收统一见[A 阶段记录](docs/auto-update-phase-a-20260914.md)。
- 财务报表分析已接入 APP 简报、按需单份导出和默认程序自动打开；流程与阶段验证见[简报与导出记录](docs/analysis-result-flow-20260911.md)。安装器和自动更新样机已实现，2026-09-14 用户确认更新成功；账号后台第一阶段已新增独立 `backend/`，支持人工开户/开通、四设备和审计，入口与实测范围见[B 阶段记录](docs/backend-phase-b-20260914.md)。账号版正式分发、报告编辑、正式 HTTPS 发布源和生产部署仍待完成。
- 独立桌面账号验证版 0.3.1.918 提供“我的”、后台预开通手机号注册、自设密码登录、模块鉴权、DPAPI 和设备管理，见[手机号账号说明](docs/phone-account-20260918.md)及 [C 阶段](docs/desktop-account-phase-c-20260914.md)。[3 万账号容量首轮预检](docs/backend-capacity-20260914.md)已实施，未达满设备吞吐目标；服务器配置和域名仍待提供。
- 商业授权字符串和客户数据不得提交；GitHub 仓库保持私有。

## 当前处理流程

```text
单个财务工作簿或文本型 PDF（可选第二个补充文件）
        ↓
Calamine / PDFium 独立进程 + JSON 契约
        ↓
ParseCWTJ 标准化
        ↓
CWTJ_ZB 财务规则 + SWTJ_ZB 税务规则
        ↓
APP 分析简报（缓存原规则结果）
        ↓
选择财务／税务 + HTML／PPTX + 对应主题
        ↓
NativeReportRenderer 生成所选报告并交给默认程序打开
        ↓
财务 HTML → HistoricalFinancialRenderer（原版六主题）
税务 HTML → HistoricalTaxRenderer（原版六主题）
两类 PPTX → 有复用配置：LegacyPresentationRenderer（原版模板与独立 Python 进程）
          → 无复用配置：AnalysisReportComposer（通用内容）
```

进销项模块使用另一条窄链路：两份税务平台 XLS/XLSX → `InvoiceImportController` → 原生发票 HTML/PPTX 报告。两条链路都由业务线程执行，不阻塞 UI。

智能算税填写场景参数，经 `SmartTaxEngine` 计算并输出 HTML 测算单及 CSV 表格；工资批量／多人／减资支持 Excel、CSV 行数据导入。股权设计和注销清账由 `SmartTaxReports` 生成完整离线 HTML，注销余额自动导入尚未接入。

业务线程通过 `BusinessAnalysisAdapter` 与 UI 隔离。解析或生成不可用时会明确失败，不用模拟数据伪造成功。

## 文档

- `CONTEXT.md`：统一的财税领域词汇。
- `docs/codebase-overview.md`：代码边界、调用链与缺口。
- `docs/build-windows.md`：UI 壳和财务业务版的构建、验证命令。
- `docs/report-parity.md`：历史报告等价恢复的已完成范围、证据与剩余门槛。
- [智能算税当前覆盖与交付](docs/smart-tax-restoration-20260908.md)、[接入约束](docs/smart-tax-integration.md)、[缺件与资料清单](docs/smart-tax-source-inventory-20260908.md)；旧版验收范围保留在[股权与注销阶段记录](docs/smart-tax-equity-closure-20260908.md)。
- [原版恢复计划](docs/original-report-restoration-plan.md)：原版保留原则、HTML/PPTX 关联及剩余跨格式验收要求；两类 HTML 与本地 PPT 复用版本已通过各自阶段验收。
- `docs/secrets-setup.md`：当前无解析器密钥的约束，以及历史 LibXL 密钥处置要求。
- [自动更新 A 阶段记录](docs/auto-update-phase-a-20260914.md)：当前安装入口、更新验收、收尾状态和剩余发布门槛。
- [账号与自动更新方案](docs/backend-user-management-auto-update-plan-20260914.md)：人工开通、四设备、3 万客户及文件本地化约束。
- [后端使用说明](backend/README.md)、[B 阶段记录](docs/backend-phase-b-20260914.md)：本机后台入口、账号接口和验证边界；与桌面安装包分别运行。
- `AGENTS.md`：开发者与代理工作约定。
- `app/README.md`：桌面模块与 Adapter 接口。

## GitHub

- 源码快照仓库：<https://github.com/jmgim6276-arch/tax_consult.app-available>（私有）。2026-09-18 当前源码已推送至 `checkpoint/internal-development-20260918` 并创建[草稿 PR #1](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/1)，尚未合并。后续按[提交与 PR 规则](docs/agents/issue-tracker.md#pull-requests-and-stage-completion)逐阶段保留提交并送审；各业务验收范围继续由对应阶段记录承接。原始资料、客户报表、EXE 验收包和构建缓存保留在本机。
- 开发历史与现有问题追踪：<https://github.com/jmgim6276-arch/caishui-suiyue/issues>。文档中的历史 Issue 编号指向此仓库，快照提交不代表关闭这些任务或发布客户安装包。

新仓库从当前阶段快照开始，不复制旧 Git 历史；原开发仓库与本地交付程序继续保留。克隆快照后按 [Windows 构建说明](docs/build-windows.md)构建，原始压缩包不是现役构建依赖。

## 下一步

文库正文接入已完成，无需继续补导出。文库阶段的验收入口及边界见[2026-09-10 正文复核记录](docs/article-batch-audit-20260910.md)；当前自动更新验证版已获用户更新验收，现役入口见[A 阶段记录](docs/auto-update-phase-a-20260914.md)；简报流程与此前 PPT 验收保留在各自阶段记录。用户验收与完整产品发布门槛继续单独跟踪。

智能算税先验收 52 场景包；注销余额自动导入、合同自动填写及逐月专用源码缺件继续按[当前覆盖与边界](docs/smart-tax-restoration-20260908.md)推进，关联 Issue #10。已接入的批量工资、`cwtjgq.*`、`cwtjzx.*` 不再列为缺失功能。以下产品发布门槛仍未完成。

1. 收集并核准至少 10 份脱敏金蝶、云账房和旧版 XLS 样本，完成 Issue #12 的解析门槛。
2. 原版 PPT 模板选择和跨页彩色混配已接入并验收；继续完成 Issue #13 的会计核准、规则 ID、完整跨格式内容及全部固定主题逐页核对。
3. 按 Issue #14 用更多记账软件导出的文本型 PDF 和税务平台发票文件补齐格式矩阵；仅在真实客户样本证明有需要时再评估 OCR。
4. 完成已实现账号功能的线上部署、容量达标及客户分发，以及报告编辑、正式 HTTPS/CDN 更新源、启动器自身升级和灰度发布；本地自动更新样机已验收。
5. 在现有带版本号的验证安装器基础上完成代码签名、老版本过渡和干净 Windows 验收；[解析器发布门禁](docs/excel-parser-migration-gate.md)仍需适配已授权随包交付的 PPT 环境。

0.1.1.914 独立修复版保留供回退复核；其 PPT 路径和权益明细修复已纳入自动更新验证版，原修复范围见[客户修复版记录](docs/customer-feedback-fix1-20260914.md)。
