# 收入、成本、费用和利润明细（Issue #24）

需求：[caishui-suiyue #24](https://github.com/jmgim6276-arch/caishui-suiyue/issues/24)。基于 #22 和 #23 / [PR #9](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/9) 的 `394dbfb`，分支 `feature/financial-income-details-20260920`。

结果页新增“收入利润明细”定位入口，展示 #21 确认的全部 24 个利润字段；包括研发、所得税、营业外收支和各项其他收益/损失。沿用 #23 的三列明细与来源排版，列头保留源表“本年累计金额 / 上年金额”“本期金额 / 上年同期金额”等实际含义。比较列是本年累计时明确说明所列差额、变动率不代表同比或环比。

显示数据在 Adapter 成功分析快照内生成；不做单位换算，也不从资产负债表借用单位。缺行、空白、非法值及未确认单位保留原因；任一比较金额不可用时不计算变动。差额/变动率沿用 #23 记录的现有数值口径，没有更改任何财税规则或报告生成路径。

## 实际检查

- Qt 5.9 / MinGW 编译通过。#22 的 34 个 Excel/PDF 输入回归通过，既有金额、单位、税务评分及风险项未变。
- 每个有效样例的 24 个字段逐项核对本期/比较期金额、来源、状态、差额和变动率；八项概览指标与对应明细的金额或缺失原因完全一致。覆盖 A/B/B-yuan/B-mixed、负利润、零收入、零利润、零费用、空白、缺行、非法金额、未知单位及乱序。
- 新增季度“本年累计”样例（本期收入 30 万元、累计 55 万元）和完整 24 字段样例（原遗漏的 11 项明确为零）；均通过真实 Calamine/Adapter 检查。累计列保留真实名称和说明，完整样例的 24 项均为明确存在的值。
- 阅读测试在默认、125%、150% 配置各 12 PASS，包含查找负金额、复制、200% 缩放、同一结果返回保持位置，以及既有两种窗口几何。结果流程测试携带资产负债及利润明细验证失败/取消保留、陈旧回调、替换与退出清理，通过。
- 证据：忽略目录 `build/income-details/`。准备样例：`python tests/prepare-income-details.py build/financial-values/fixtures build/income-details/fixtures`；运行 `financial-values-test` 输出基础/额外 JSON 后，通过 `tests/verify-financial-values.py` 和 `tests/verify-income-details.py` 复核。源代码 CI 状态以远端 PR 为准。

首次提交是功能验证范围，视觉额度 2/2，无新增截图，该 PR 保持 Draft。#25 已独立接入依据跳转；用户随后批准的 #23–#25 追加两轮检查见[统一复核](financial-visual-review-20260920.md)。重复利润标题、缩放查找及横向溢出已修正，整体因资产首屏密度仍为 `fix`，不宣称所有真实 Windows DPI 通过。没有新安装包、合并或客户发布。
