# 金额来源和值状态（Issue #22）

任务：[caishui-suiyue #22](https://github.com/jmgim6276-arch/caishui-suiyue/issues/22)。起点 `74b5b57` / [PR #7](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/7)，独立分支 `feature/financial-value-sources-20260920`。目标是让概览能区分真实零、缺行、空白、无效金额及未知单位，并为 #23/#24 提供相同的来源数据。

## 数据与展示约定

- `FinancialStatementValues` 跟随资产负债表、利润表各自保存；两张表的单位、原始单位声明、期间、本期/期末和比较期/期初列名称分别记录。不会用资产负债表单位覆盖利润表。
- 每项金额状态为 `Present`、`MissingRow`、`Blank`、`Invalid` 或 `Untracked`。最后一种表示旧调用者没有来源记录，不能把默认构造的数值当成真实零。单位状态独立为已知、未声明、未识别、声明冲突。
- 解析器使用已经识别的项目行和金额列采集来源，不在 UI 重做解析。利润表保留全部 24 个已有字段；资产负债表保留识别到的原始项目，包含未进入旧数值模型的零/空白项目。缺行没有地址，存在但空白的 Excel 单元格有实际地址；PDF 空白处不伪造单元格或文本框，仍可记录项目文字位置。
- Calamine 来源为文件名、Sheet 和实际单元格地址。PDFium 来源为文件名、页码和实际文本框坐标（PDF 页面坐标）；项目名称保留被识别的原文本片段，规范字段名另存。无原始定位信息的构造工作表不会生成 Excel 地址。
- 首页八项金额与净利率、结果页的口径与来源、后续明细数据均来自同一成功分析快照。真实零显示 `0.00`；净利润为零且收入非零时显示 `0.00%`；收入为零明确不可计算。无效/缺失值不参与展示层净利率。
- 既有数值模型及报表生成器保持原路径。旧模型的默认零、缺单位默认元、部分合计回填等行为仍作对照；新增来源数据不会把这些默认值包装成已核准来源。既有报告的单位/速动比率等疑点仍见 [#21 对照记录](financial-content-inventory-20260920.md)，没有在本任务修改公式或阈值。

## 检查依据

先添加并运行 `financial-values-test`，保存 [修改前行为基线](../tests/financial-values-baseline.json)，再接入来源状态。基线仅包含合成数据。A/B/B-yuan/B-mixed 沿用 #21 的完整样例；另有零费用、空白费用、缺费用行、非法金额、破折号、零收入、零利润、千元、缺单位、乱序、缺表、损坏、加密和无文本层 PDF。

实际检查：

- Qt 5.9 / MinGW 编译及 34 个 Excel/PDF 输入运行；修改前后已有金额、单位、税务评分、风险标题与风险项相同。A 的 Excel/PDF 评分均为 100，季度三种单位组合均为 98；这些是既有程序的特征结果，不是税务规则核准结论。
- 四个基础样例逐项核对 24 个利润字段及 22 个资产负债表项目的双列金额、状态、原项目、单位和位置；遗漏字段保持缺行。年度/季度列名、混合单位、负利润、净利润零、零分母分别断言。
- 正常样例的八项金额与净利率和输入一致；Excel 与文本 PDF 的零/空白/缺行/非法值可区分。未知单位和未声明单位不显示默认金额。六个缺表/损坏/加密/无文本输入被明确拒绝，没有成功分析。
- 真实 Adapter 执行分析、财务/税务 HTML 导出、失败后保留、被丢弃回调释放及会话清理；已有 Qt 流程测试执行四种导出请求、来源正文保留、重复点击/陈旧回调/失败/取消及会话清理。
- HTML/PPTX 回归使用 #21 的四个基础样例 × 两个固定随机种子，逐项比较当前/旧生成器以及实际文件表格和可编辑图表缓存。完整证据保留在忽略目录 `build/financial-content-audit/captures-22` 和 `semantic-evidence-22.json`。
- include、期间配对、Adapter、输入链路静态检查及 `git diff --check` 通过。源文件原有中文与未修改行的字节换行保留。

## 复现与限制

开发机需要已有 Qt/MinGW、Calamine/PDFium worker，以及开发期的 openpyxl、reportlab；不增加 App 运行依赖。

```powershell
python tests/prepare-financial-values.py build/financial-values/fixtures
# 在 build/financial-values/compile 中运行：
qmake ../../../tests/financial-values-test.pro
mingw32-make -j4
# 设置 QT_QPA_PLATFORM=offscreen、QT_QPA_FONTDIR 和 Qt/MinGW PATH 后：
build/financial-values/compile/release/financial-values-test.exe build/financial-values/fixtures $workerDirectory build/financial-values/after.json
python tests/verify-financial-values.py build/financial-values/after.json build/financial-values/fixtures
```

每步检查退出码。工作目录与产物仅含合成数据；私有旧源码、报告模板和生成产物不提交。报告回归命令沿用 #21 文档，将输出改为 `captures-22` / `semantic-evidence-22.json`，不覆盖 #21 的历史证据。

PDF 测试样例已渲染检查两张表的中文及列可读性。它们是输入解析测试，并非新增 PDF 报告输出。任意复杂 PDF 布局、扫描 OCR、生产环境、完整无开发环境 Windows、外部程序打开和报告分页验收不在本轮证明范围。没有新增 Qt 截图轮次，原有视觉额度 2/2 不变。#23/#24 明细页面与 #25 依据关联在独立 PR 继续；这份状态模型本身不等于它们已交付。
