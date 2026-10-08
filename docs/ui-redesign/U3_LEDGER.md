# U3 场景迁移台账

> 本页保留 U3 当时的 54 场景计算台账。U7 当前的零滚动、页签及录屏输入/结果修正以 [U7 最新证据](U7_LAYOUT_EVIDENCE.md) 和 [当前版本入口](../current-version.md) 为准；下文“仍需滚动”等为 U3 历史判断。

关联 [Issue #44](https://github.com/jmgim6276-arch/caishui-suiyue/issues/44)。来源为 U0 实际 Qt 枚举的 54 个 `scenarioId`，不是执行包声称的 52。状态“结果通过”只表示本轮原引擎有效样本、Qt 表单计算和保存流程通过；不表示逐页视觉已符合原始录屏。`invoice-uplift` 与 `annual-planning` 的 U2 样板单独记为“UI通过”。

统一证据：`logs/u3-full-with-resources-test.log` 的 `scenarioContracts`、`uiLifecycleAndCapture`（26 Pass、0 Fail、0 Skip；54 场景均走真实计算），以及 `screenshots/u3-*-1120.png` 和 `build/smart-tax-test/capture/adaptive-<scenarioId>-1120.png` 原生 Qt 截图。此桌面会话的剪贴板不可用，复制断言显式跳过，日志保留 `QWARN`；此前 U2 有通过记录。测试输出目录不属于完整业务交付包。源字段和选项真值见 `SCENARIOS.json`。

| 批次 | 场景 ID | 名称 | 模板 | 字段/记录列 | 状态 | 未完成核验 |
| --- | --- | --- | --- | ---: | --- | --- |
| U3-A | `salary` | 工资个税 | compact | 5/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `bonus` | 年终奖单独计税 | compact | 1/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `salary-bonus` | 工资与年终奖比较 | comparison | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `allocation` | 工资奖金分配 | comparison | 3/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `labor` | 劳务报酬预缴 | compact | 3/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `labor-settlement` | 工资劳务汇算测算（原版） | comparison | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `labor-payments` | 劳务等额多笔预缴（原版） | compact | 4/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `loan-personal` | 个人借款利息 | report | 8/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `loan-corporate` | 企业借款利息增值税 | report | 8/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `business-income` | 经营所得个税 | compact | 2/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `individual-profit` | 个体户核定应税所得率 | compact | 5/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `individual-levy` | 个体户核定附征率 | compact | 5/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `individual-fixed` | 个体户定期定额 | report | 7/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `individual-books` | 个体户查账征收 | report | 10/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `corporate-income` | 企业所得税 | compact | 2/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `dividend` | 个人股东分红 | compact | 1/0 | 结果通过 | 首页实际进入独立 Qt 对话框，需单独对照 |
| U3-B | `vehicle-purchase` | 公司购车抵税测算 | report | 9/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `vehicle-sale` | 公司售车税费测算 | report | 7/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `vehicle-rental` | 个人租车给公司 | report | 9/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `property-rental` | 个人出租房屋 | report | 9/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `vat-cost` | 增值税税负倒算成本 | compact | 4/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `income-cost` | 所得税税负倒算成本 | compact | 5/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `vat-sales` | 由进项倒算销售额 | compact | 3/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `vat-credit` | 由销售额倒算进项 | compact | 3/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `invoice-general` | 一般纳税人开票测算 | report | 7/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `invoice-small` | 小规模纳税人开票测算 | report | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-A | `affiliation` | 工程合同费用测算 | compact | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-E | `equity-structure` | 股权设计分析 | report | 1/0 | 结果通过 | 表格与只读预览已同步；录屏外观待核对 |
| U3-B | `company-closure` | 企业注销清账分析 | report | 21/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `equity-income` | 股权分红与转让 | report | 5/0 | 结果通过 | 首页实际进入独立 Qt 对话框，需单独对照 |
| U3-B | `capital-assessment` | 个人股东出资方式评估 | report | 2/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `invoice-uplift` | 开票加点与报价 | comparison | 7/0 | UI通过 | 原录屏逐页外观待核对 |
| U3-A | `labor-net` | 劳务到手金额倒算税前 | compact | 2/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `personal-business` | 个人经营所得代开测算 | report | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `internet-labor` | 互联网劳务逐月与汇算 | ledger | 18/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `retirement-age` | 延迟退休年龄与年月 | timeline | 4/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `pension` | 退休养老金预测 | timeline | 7/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `property-sale` | 个人卖房给公司 | report | 10/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `salary-raise` | 年中涨薪与年终奖规划 | comparison | 7/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `severance` | 离职补偿金与个税 | report | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `personal-business-net` | 经营所得到手倒算税前 | report | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-B | `business-entity` | 创业经营主体类型选择 | report | 5/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `procurement` | 不同发票与采购报价比较 | ledger | 13/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `individual-company` | 个体户与有限公司全年缴税对比 | comparison | 11/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `intermediary` | 居间费六种领取方式比较 | comparison | 17/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `boss-income` | 老板领取企业利润规划 | comparison | 6/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `capital-reduction` | 企业减资逐股东测算 | ledger | 3/5 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `bonus-planning` | 年终奖与工资重新分配 | comparison | 8/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `multi-source-income` | 工资、奖金与劳务多来源规划 | comparison | 8/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `annual-planning` | 年薪规划与社保联动 | comparison | 15/0 | UI通过 | 原录屏逐页外观待核对 |
| U3-D | `people-planning` | 多人领取收入规划 | ledger | 5/3 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `batch-planning` | 批量年薪规划 | ledger | 1/4 | 结果通过 | 原录屏逐页外观待核对 |
| U3-C | `income-forms` | 工资、劳务与两类个体户对比 | comparison | 11/0 | 结果通过 | 原录屏逐页外观待核对 |
| U3-D | `monthly-payroll` | 逐月工资累计预扣与到手倒算 | ledger | 10/8 | 结果通过 | 原录屏逐页外观待核对 |

## 本轮仍需完成

- 按原始录屏逐页对照并修正 52 个 U3 页面。通用表单已收紧为行式输入和下方独立结果框；字段多的页面仍需滚动，且部分页面与录屏原有多结果区结构不同。自动 UI 流程通过不等于视觉验收。
- 对 `equity-income`、`dividend` 的实际独立对话框，以及记录导入、所有条件和异常分支做专门验收；现有 U0/U2 测试覆盖不代替每个分支。
- 完整业务包、账号权限及四类报告的包级回归属于后续 U6，不能用 UI 壳构建代替。
