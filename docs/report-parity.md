# 报告等价恢复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本页维护当前验收范围；各阶段的详细证据分别留在阶段记录中。

## 当前验收范围

| 报告与格式 | 本地状态 | 证据与后续 |
| --- | --- | --- |
| 财务 HTML | 阶段 1 已完成原版模板、图表分支和六主题对照；用户于 2026-09-11 再次明确已验收通过 | [阶段 1 记录](original-financial-html-20260907.md)；包含随机行为与原版疑点，不能据此认证全部会计规则 |
| 税务 HTML | 阶段 2 原版模板、图表和六主题已完成本地对照，2026-09-08 用户验收通过 | [阶段 2 记录](original-tax-html-20260907.md)；240 组、1,116 个 ECharts 实例逐字段零差异及最终页面对照 |
| 财务、税务 PPTX | 通用输出可运行；两类原版样式、模板和 HTML/PPTX 跨格式内容验收均未完成，用户于 2026-09-11 明确该缺口 | 恢复计划阶段 3；须核对原版 HTML/PPTX 的指标、章节与图表关联，原彩色模板仍缺两份 |
| 发票 HTML/PPTX | 独立原生输出链路 | 不属于财务 HTML 阶段 1 的原版等价结论 |
| 智能算税股权、注销 HTML | 2026-09-08 用户验收通过；原版正文与图表对照完成 | [两专题记录](smart-tax-equity-closure-20260908.md)；269 组正文、116 图配置，267 份有效输入报告离线浏览器通过；只交付 HTML |
| 智能算税细节补全 HTML／CSV | 52 场景本地对照通过，新交付包待用户验收 | [当前覆盖与交付](smart-tax-restoration-20260908.md)；新增 2,733 组完整输出／表格基准；原窗口、全部辅助说明及现行政策适用性不属于已核准范围 |

文件分析交付格式为 HTML/PPTX，智能算税为 HTML／CSV；PDF 是文件分析支持的输入格式。金额单位修正的依据和 33 组回归见[输出与单位记录](report-output-20260907.md)。架构以 [codebase-overview.md](codebase-overview.md) 为准；接入顺序、原版保留原则与资源缺件以[恢复计划](original-report-restoration-plan.md)为准。

## 选择验证工具

- 财务 HTML 原版图表：使用 [tests/report-oracle](../tests/report-oracle/README.md) 的九组合成基线；阶段 1 的完整本地对照另覆盖 48 组受控输入。测试控制随机入口，生产保留随机行为。
- 税务 HTML 原版对照：使用 [tests/tax-report-oracle](../tests/tax-report-oracle/README.md) 的 16 组日常回归与 240 组完整矩阵；Chart.js 配置、正文、表格和评分通过独立原版 HTML 与浏览器对照。离线资源用 `tests/report-assets-regression.ps1` 校验。
- 智能算税股权、注销 HTML：使用 [tests/smart-tax-reports](../tests/smart-tax-reports/README.md) 的独立原版生成器及合成基准；不以财务报表或税务风险报告基准替代专题验证。
- 智能算税其他完整说明与表格：使用 [tests/smart-tax-restoration](../tests/smart-tax-restoration/README.md) 的原方法基准、Qt 表单／文件流程和离线浏览器检查；原数值函数继续使用 [tests/smart-tax](../tests/smart-tax/README.md) 的 12,309 组基准。
- 当前生成与 UI 请求边界：使用 `tests/native-report-smoke.pro`、`tests/run-financial-business-smoke.ps1` 和 `tests/run-analysis-workspace-state-test.ps1`，命令见 [Windows 构建说明](build-windows.md)。
- PPTX：`tests/pptx-package-contract.py <报告目录>` 默认包含内容覆盖检查。当前财务 HTML 已恢复、PPTX 尚未恢复，严格跨格式验收仍未通过；显式 `--package-only` 仅验证包结构，不能替代内容或 Office 逐页视觉验收。该脚本按 PNG 计数的图表检查也须在跨格式阶段适配 ECharts。
- `tests/report-parity-diff.ps1` 保留前阶段通用 PNG 报告的结构基线：它要求固定最低表数、PNG 图表且禁止脚本，**不适用于当前原版财务或税务 HTML**。其迁移仍待处理；不能删除断言或降低阈值来冒充恢复验收。

完整等价还须以相同工作簿、行业、纳税人类型、企业规模、地区和对应主题为上下文，逐项比较企业与期间、单位、科目合计、变化额/率、指标口径、规则维度与分值、分析建议、图表数据、必需章节和免责声明。随机图形与措辞使用受控测试或明确的归一化规则；不得把未经说明的数值差异一并忽略。

## 历史证据：2026-09-04

以下属于前阶段通用报告，不代表现役财务 HTML：当时财务 7 表/11 图、税务 8 表/5 图，两类 PDF 各 6 页，已做逐页检查。旧成品的脱敏企业、期间和关键金额与工作簿吻合，旧 INI 留存参数为 `9/1/0/0`（其他行业/一般纳税人/小微企业/城区），并以该组参数复跑；INI 时间戳晚于报告，仍不足以证明原生成请求。

旧报告把元金额直接标成万元，旧分数 69 与单位修正后 72 的差异已记录；不能为追求字面一致恢复错误单位。财务前三节分类与税务章节顺序也在该阶段补齐。详细图形恢复由 2026-09-07 阶段 1 证据接续。

## 待完成

- 两类原版 PPTX、模板缺件与跨格式差分工具按恢复计划继续。
- 经会计确认的事实与规则 ID 基线，以及至少 10 份额外脱敏金蝶、云账房和旧版 XLS 样本。
- 完整规则正确性、更多供应商输入、签名安装器及干净 Windows 验收。

两类 HTML 的阶段验收不包含财务或税务 PPTX，不关闭 Issue #13，也不代表已提交、合并或客户发布。
