# 财税岁月代码

这是财务报表与进销项发票分析产品的 C++/Qt 恢复仓库。目标交付物是 Windows EXE：用户登录后上传文件，程序生成 HTML 与 PPTX 分析报告。PDF 仍可作为财务报表输入。

## 当前状态

- `app/` 已提供可独立构建的 Qt Widgets 桌面界面、异步业务 Adapter 和模块注册机制。
- 现有五个模块：财务报表分析、进销项发票分析、智能算税、财税文库和合同下载。智能算税已补至 52 个场景，包含工资批量／多人、采购、减资、互联网劳务和两个原版报告专题。旧 28 场景包于 2026-09-08 通过用户验收，52 场景包仍待验收。[界面阶段记录](docs/smart-tax-adaptive-ui-20260909.md)保留该阶段入口与版本。
- 原版资料迁移已接入 1,506 项合同／模板资料和对应算税链接；财税文库保留 149 篇目录及加密原包，本机已复核并接入全部 149 篇原软件 PDF 正文，目录缺件为 0。资料使用独立的本地 `library` 包，不提交到 Git。当前验收包与核验范围统一见[149 篇正文复核记录](docs/article-batch-audit-20260910.md)，迁移命令见[迁移说明](docs/original-library-migration-20260909.md)。
- 财务报表的 XLS/XLSX 路径已接入独立 Calamine worker；文本型 PDF 路径已接入隔离的 PDFium worker。两条路径统一进入真实 `ParseCWTJ`、历史 `CWTJ_ZB` 财务规则、`SWTJ_ZB` 税务规则及原生 HTML/PPTX 报告器；扫描件 PDF 会明确提示需要 OCR，首版不内置 OCR。
- 进销项模块已接入原始发票导入控制器：分别读取税务平台导出的进项和销项 XLS/XLSX，完成字段别名、金额/税额、购销双方身份、发票去重、异常行、主要往来方和商品汇总，再生成原生 HTML/PPTX 报告。
- 财务、税务 HTML 均已恢复各自原版章节、图形分支和六种主题，并完成本地对照；财务 HTML 已获用户验收通过（2026-09-11 再次确认），税务阶段 2 于 2026-09-08 通过用户验收。财务和税务 PPTX 仍使用通用输出，原版样式及 HTML/PPTX 跨格式内容验收均未完成，详见[财务阶段 1](docs/original-financial-html-20260907.md)与[税务阶段 2](docs/original-tax-html-20260907.md)。
- 业务版不再链接或部署 LibXL，也不携带 Python。2026-09-04 已用一份脱敏的单工作簿四表样本、由该样本生成的文本型 PDF 及一组脱敏进销项文件完成真实链路与 PDF 渲染验证；这仍不是 10～20 份客户格式的迁移门槛。
- 尚缺至少 10 份脱敏金蝶、云账房及旧版 XLS 的会计核准基准，也未完成签名安装器和干净 Windows 验收，因此当前产物不是客户安装包。
- 登录/四设备账号后台、报告详情页、安装器和自动更新尚未接入。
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
NativeReportRenderer 组织输出
        ↓
财务 HTML → HistoricalFinancialRenderer（原版六主题）
税务 HTML → HistoricalTaxRenderer（原版六主题）
两类 PPTX → AnalysisReportComposer（通用内容）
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
- [原版恢复计划](docs/original-report-restoration-plan.md)：两类 HTML 已通过对应阶段用户验收；财务、税务 PPTX 与 HTML 的关联、原版样式恢复及缺失模板的后续顺序。
- `docs/secrets-setup.md`：当前无解析器密钥的约束，以及历史 LibXL 密钥处置要求。
- `AGENTS.md`：开发者与代理工作约定。
- `app/README.md`：桌面模块与 Adapter 接口。

## GitHub

- 源码快照仓库：<https://github.com/jmgim6276-arch/tax_consult.app-available>（私有），远端 `main` 于 2026-09-10 只读核对为 `fdef13c`，保留此前智能算税浅色／52 场景阶段。后续资料迁移、PDF 接入及 149 篇复核位于本地 `migrate-resource-library-20260909` 分支，尚未推送。本机当前验收包、固定源码版本与续做位置见[正文复核记录](docs/article-batch-audit-20260910.md)；[智能算税适配记录](docs/smart-tax-adaptive-ui-20260909.md)保留该阶段验收依据。原始资料、客户报表、EXE 验收包和构建缓存保留在本机。
- 开发历史与现有问题追踪：<https://github.com/jmgim6276-arch/caishui-suiyue/issues>。文档中的历史 Issue 编号指向此仓库，快照提交不代表关闭这些任务或发布客户安装包。

新仓库从当前阶段快照开始，不复制旧 Git 历史；原开发仓库与本地交付程序继续保留。克隆快照后按 [Windows 构建说明](docs/build-windows.md)构建，原始压缩包不是现役构建依赖。

## 下一步

文库正文接入已完成，无需继续补导出。当前验收入口、工作树、验证边界和收尾状态见[2026-09-10 正文复核记录](docs/article-batch-audit-20260910.md)。用户验收与完整产品发布门槛继续单独跟踪。

智能算税先验收 52 场景包；注销余额自动导入、合同自动填写及逐月专用源码缺件继续按[当前覆盖与边界](docs/smart-tax-restoration-20260908.md)推进，关联 Issue #10。已接入的批量工资、`cwtjgq.*`、`cwtjzx.*` 不再列为缺失功能。以下产品发布门槛仍未完成。

1. 收集并核准至少 10 份脱敏金蝶、云账房和旧版 XLS 样本，完成 Issue #12 的解析门槛。
2. 按恢复计划恢复独立 PPT 主题和原模板；继续完成 Issue #13 的会计核准、规则 ID 和跨格式内容验收。
3. 按 Issue #14 用更多记账软件导出的文本型 PDF 和税务平台发票文件补齐格式矩阵；仅在真实客户样本证明有需要时再评估 OCR。
4. 完成登录/四设备账号后台、报告结果页与自动更新机制。
5. 制作带版本号和代码签名的覆盖安装包，并在无开发工具链的干净 Windows 上验收。
