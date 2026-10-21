# 导航与场景映射（U0 源码核验）

来源：`app/modulecatalog.cpp`、`app/mainwindow.cpp`、`app/smarttaxworkspace.cpp` 和 Qt 运行时 `SmartTaxEngine::Scenarios()`。

| 一级入口 | 当前模块/页面 | 功能边界 |
| --- | --- | --- |
| 智能算税 | `smart-tax` / `SmartTaxWorkspace` | 可计算，24 卡片映射实际场景 |
| 财税体检 | `financial-statements` / `AnalysisWorkspace`（现名财务体检） | 已有文件分析入口 |
| 票据处理 | `purchase-sales-invoices` / `AnalysisWorkspace`（现名票据分析） | 已有进销项分析入口，其他录屏能力须单独核验 |
| 财税文库 | `tax-library` / `LibraryWorkspace` | 已有入口，内容需外部资料包 |
| 合同下载 | `contract-library` / `LibraryWorkspace` | 已有入口，内容需外部资料包 |
| 报告中心 | `MainWindow::ShowReportCenterPage` / `ReportCenterPage` | 六类既有报告入口；按目标模块校验权限，视频课程已移除 |
| 我的 | `MainWindow::SetAccountClient` 中的 `AccountWidget` | 仅账号构建接入；普通 UI 壳无账号服务 |

## 24 个现有卡片

卡片是入口分组，不能把 24 当作计算场景数。

| 卡片 ID | 当前可见名称 | 真实场景 ID |
| --- | --- | --- |
| `salary` | 工资个税规划 | `salary`, `bonus`, `salary-bonus`, `allocation`, `annual-planning`, `monthly-payroll`, `batch-planning`, `bonus-planning`, `salary-raise`, `boss-income`, `multi-source-income`, `people-planning`, `income-forms`, `severance` |
| `retirement` | 退休年龄 / 养老金 | `retirement-age`, `pension` |
| `personal-invoice` | 个人代开发票算税 | `labor`, `labor-payments`, `labor-settlement`, `labor-net`, `personal-business`, `personal-business-net` |
| `internet-labor` | 劳务报酬算税（互联网） | `internet-labor` |
| `individual` | 个体户算税 | `individual-fixed`, `individual-profit`, `individual-levy`, `individual-books`, `business-income` |
| `business-comparison` | 个体 / 公司缴税对比 | `individual-company` |
| `equity-structure` | 合伙创业股权评估 | `equity-structure` |
| `equity-income` | 股权分红转让算税 | `equity-income`, `dividend` |
| `business-entity` | 开公司类型选择 | `business-entity` |
| `capital` | 出资方式评估 | `capital-assessment` |
| `reduction` | 企业减资算税 | `capital-reduction` |
| `closure` | 企业注销算税 | `company-closure` |
| `intermediary` | 居间费算税 | `intermediary` |
| `invoice-uplift` | 开票加点测算 | `invoice-uplift` |
| `tax-burden` | 税负率控制测算 | `vat-sales`, `vat-credit` |
| `tax-cost` | 税负率倒算成本 | `vat-cost`, `income-cost` |
| `invoice-tax` | 开票缴税测算 | `invoice-general`, `invoice-small`, `corporate-income` |
| `procurement` | 采购比价 | `procurement` |
| `loan` | 借款利息算税 | `loan-personal`, `loan-corporate` |
| `construction` | 建筑业挂靠算税 | `affiliation` |
| `property-sale` | 个人卖房算税 | `property-sale` |
| `property-rental` | 房屋出租算税 | `property-rental` |
| `vehicle-rental` | 租车租金算税 | `vehicle-rental` |
| `vehicle-trade` | 买车 / 卖车算税 | `vehicle-purchase`, `vehicle-sale` |

合计：24 个卡片，54 个独立引擎场景；均由代码和 Qt 测试核验。
