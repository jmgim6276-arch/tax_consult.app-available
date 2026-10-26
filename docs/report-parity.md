# 报告等价恢复

2026-10-27 报告中心新增 Word 格式是同冻结 HTML 的内容映射，不宣称与不存在的原 Word 样本逐像素等价。正文／表格／图片按块和格对账，Word与WPS实际提供者、编辑／目录、分页和视觉分别登记。首84页和第二93页完整审查的fix保留；集中修复后35变化页逐张有限ship、58页等价复用旧已读记录，继承源图和HTML层级边界明确。独立word_01已通过本机固定清单前后、实际EXE健康及同源页面helper的Excel／PDF验证；不将helper称为实际EXE UI自动化，也不把有限视觉扩成Word打印通过。本机Word正常打印仍阻塞，用户Word成品未验收。见[实施与未验范围](report-center-word-20261027.md)与[固定交付证据](evidence/report-center-word-delivery-20261027.json)。

2026-09-21 视觉工具来源更正：本机 `PowerPoint.Application` 的实际 COM 服务端确认为 WPS 演示。仅凭此接口名称形成的“PowerPoint”截图记录不能证明 Microsoft PowerPoint 兼容性；未记录提供者的历史批次保留为具体演示软件待核实。图片和数据对照仍按原范围有效，不扩大软件兼容性结论，详见[来源证据与新检查](native-ppt-tax-radar-20260921.md)。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本页维护当前验收范围；各阶段的详细证据分别留在阶段记录中。

## 当前验收范围

| 报告与格式 | 本地状态 | 证据与后续 |
| --- | --- | --- |
| 财务 HTML | 阶段 1 已完成原版模板、图表分支和六主题对照；用户于 2026-09-11 再次明确已验收通过 | [阶段 1 记录](original-financial-html-20260907.md)；包含随机行为与原版疑点，不能据此认证全部会计规则 |
| 税务 HTML | 阶段 2 原版模板、图表和六主题已完成本地对照，2026-09-08 用户验收通过 | [阶段 2 记录](original-tax-html-20260907.md)；240 组、1,116 个 ECharts 实例逐字段零差异及最终页面对照 |
| 财务、税务 PPTX | 2026-09-11 按用户要求接通原 Python 与五组模板的本地复用模式，并加入财务、税务独立模板选择及跨页彩色混配；同日用户确认该本地复用版本验收通过，未配置时仍为通用输出 | [运行环境复用](legacy-ppt-reuse-20260911.md)；生成与模板结构检查已通过，完整 HTML/PPTX 内容及全部主题逐页验收仍待做，彩色按用户要求跨页混用五套原配色，包关系核对及 40 页 PowerPoint 渲染检查已通过 |
| 发票 HTML/PPTX | 独立原生输出链路 | 不属于财务 HTML 阶段 1 的原版等价结论 |
| 智能算税股权、注销 HTML | 2026-09-08 用户验收通过；原版正文与图表对照完成 | [两专题记录](smart-tax-equity-closure-20260908.md)；269 组正文、116 图配置，267 份有效输入报告离线浏览器通过；只交付 HTML |
| 智能算税细节补全 HTML／CSV | 52 场景本地对照通过，新交付包待用户验收 | [当前覆盖与交付](smart-tax-restoration-20260908.md)；新增 2,733 组完整输出／表格基准；原窗口、全部辅助说明及现行政策适用性不属于已核准范围 |

2026-10-09 U7 `_18` 现役内部包的报告编译参数边界已单独复核：[269 组独立原版源指纹、116 图表配置、267 份展开 HTML 及 Edge 离线浏览器结果](ui-redesign/U7_LAYOUT_EVIDENCE.md)在同一合成输入与参数下零差异。此为同源码 Qt 测试程序的严格对照；[完整包校验](ui-redesign/evidence/u7-report-seam-package-result.json)另证明 `_18` 资源、Windows Qt 启动及四份匿名财税 HTML/PPTX 实物生成，未从包内股权／注销报告入口重做同输入对照。财税 HTML/PPTX、其它智能算税输出及未覆盖输入不继承这项等价结论。

文件分析交付格式为 HTML/PPTX，智能算税为 HTML／CSV；PDF 是文件分析支持的输入格式。金额单位修正的依据和 33 组回归见[输出与单位记录](report-output-20260907.md)。架构以 [codebase-overview.md](codebase-overview.md) 为准；接入顺序、原版保留原则与资源缺件以[恢复计划](original-report-restoration-plan.md)为准。

2026-09-11 新增 APP 简报与按需单份导出、默认程序自动打开，使用同一缓存的原规则结果；属于流程接入，不增加会计规则或跨格式等价的证明。入口和验证见[流程记录](analysis-result-flow-20260911.md)。

## 选择验证工具

- 税务指定枚举与有/无扣分状态：使用 [tests/report-oracle/tax](../tests/report-oracle/tax/README.md) 的 96 组定向矩阵与 21 组固定捕获，覆盖高毛利低费用高税负、低毛利高费用低税负及零收入高成本；候选 HTML 经过 `HistoricalTaxRenderer::Build`，原有 240 组覆盖继续保留。

2026-09-20 税务接入复核及通用 HTML 回退见[本轮记录](tax-html-verification-20260920.md)。240 组源码/配置对照与六主题浏览器对照已复跑；回退报告有明确标记，不属于原版等价结果。

- 财务 HTML 原版图表：使用 [tests/report-oracle](../tests/report-oracle/README.md) 的九组合成基线；阶段 1 的完整本地对照另覆盖 48 组受控输入。测试控制随机入口，生产保留随机行为。
- 税务 HTML 原版对照：使用 [tests/tax-report-oracle](../tests/tax-report-oracle/README.md) 的 16 组日常回归与 240 组完整矩阵；Chart.js 配置、正文、表格和评分通过独立原版 HTML 与浏览器对照。离线资源用 `tests/report-assets-regression.ps1` 校验。
- 智能算税股权、注销 HTML：使用 [tests/smart-tax-reports](../tests/smart-tax-reports/README.md) 的独立原版生成器及合成基准；不以财务报表或税务风险报告基准替代专题验证。
- 智能算税其他完整说明与表格：使用 [tests/smart-tax-restoration](../tests/smart-tax-restoration/README.md) 的原方法基准、Qt 表单／文件流程和离线浏览器检查；原数值函数继续使用 [tests/smart-tax](../tests/smart-tax/README.md) 的 12,309 组基准。
- 当前生成与 UI 请求边界：使用 `tests/native-report-smoke.pro`、`tests/run-financial-business-smoke.ps1` 和 `tests/run-analysis-workspace-state-test.ps1`，命令见 [Windows 构建说明](build-windows.md)。
- 原版 PPTX：`tests/legacy-ppt-reuse.pro` 验证旧运行环境调用及失败收口，`tests/legacy-ppt-package.py` 检查五套固定模板的包结构与来源，`tests/legacy-ppt-mix.py` 核对跨页混配所选原页面、资源字节与关系；复跑参数见[复用说明](legacy-ppt-reuse-20260911.md)。这些检查不替代跨格式内容或 Office 逐页视觉核对。
- `tests/pptx-package-contract.py <报告目录>` 的内容覆盖断言仍属于前阶段通用报告；其按 PNG 计数的图表检查须在跨格式阶段适配 ECharts。显式 `--package-only` 仅验证包结构；严格跨格式验收仍未完成。
- `tests/report-parity-diff.ps1` 保留前阶段通用 PNG 报告的结构基线：它要求固定最低表数、PNG 图表且禁止脚本，**不适用于当前原版财务或税务 HTML**。其迁移仍待处理；不能删除断言或降低阈值来冒充恢复验收。

完整等价还须以相同工作簿、行业、纳税人类型、企业规模、地区和对应主题为上下文，逐项比较企业与期间、单位、科目合计、变化额/率、指标口径、规则维度与分值、分析建议、图表数据、必需章节和免责声明。随机图形与措辞使用受控测试或明确的归一化规则；不得把未经说明的数值差异一并忽略。

## 历史证据：2026-09-04

以下属于前阶段通用报告，不代表现役财务 HTML：当时财务 7 表/11 图、税务 8 表/5 图，两类 PDF 各 6 页，已做逐页检查。旧成品的脱敏企业、期间和关键金额与工作簿吻合，旧 INI 留存参数为 `9/1/0/0`（其他行业/一般纳税人/小微企业/城区），并以该组参数复跑；INI 时间戳晚于报告，仍不足以证明原生成请求。

旧报告把元金额直接标成万元，旧分数 69 与单位修正后 72 的差异已记录；不能为追求字面一致恢复错误单位。财务前三节分类与税务章节顺序也在该阶段补齐。详细图形恢复由 2026-09-07 阶段 1 证据接续。

## 待完成

- 原版 PPTX 本地复用、五套固定模板与跨页彩色混配已验收；完整跨格式差分、全部固定模板逐页核对及分发许可仍按恢复计划继续。
- 经会计确认的事实与规则 ID 基线，以及至少 10 份额外脱敏金蝶、云账房和旧版 XLS 样本。
- 完整规则正确性、更多供应商输入、签名安装器及干净 Windows 验收。

两类 HTML 与本地 PPT 复用按各自阶段记录验收，不互相扩张证明范围；完整产品门槛仍未完成，不关闭 Issue #13，也不代表已提交、合并或客户发布。

2026-09-14 用户授权调整权益明细缺失时的导出行为：财务 HTML/PPTX 继续出报告，并保留可识别合计、显示明细不足说明。该项是明确的行为调整，原版对照及回归见[客户修复版记录](customer-feedback-fix1-20260914.md)，不扩大其余规则验收结论。

2026-09-21 六项已知报告缺口进入修复与验收，进度见[缺口清单](report-gap-closure-20260921.md)。空总结误删收入/成本候选页已修复，八分支及五模板可见页面检查通过；金额字形与其他缺口仍未验收。

2026-09-21 金额异常字形已定位为系统 native-digit 与 Qt 5.9 格式化的组合问题并修复；格式、单位、HTML/PPTX 金额及局部视觉证据见[缺口清单](report-gap-closure-20260921.md)。特殊字符正文和输出目录时间戳两个验收发现仍待处理。

2026-09-22 原版 PPT 五主题 Writer、共享 UI 偏好及税务单份原生入口已接入；十模板结构、五主题税务导出及实际 WPS 打开结果见[本次证据](native-ppt-template-selection-20260922.md)。财务完整原生章节尚未齐，不能将模板编辑接口通过视为整份财务恢复。

## 2026-09-22 完整原工具 PPT 交付

用户已授权沿用 Python 完成交付。显式原工具配置优先于原生候选；五主题完整财务 17 页/税务 23 页生成、十包结构检查、LibreOffice 200 页视觉检查及九项密集明细验证已执行。原模板可读性限制、内部包边界及复核命令见 [完整交付记录](complete-original-ppt-delivery-20260922.md)。这不代表纯原生章节迁移或全部业务等价验收完成。
