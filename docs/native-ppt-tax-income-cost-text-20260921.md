# 税务 PPT 收入成本费用原生正文候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #45 的 `0711bf8ebd7227dd2516df2c5d048a0eb3ee053e`，依赖其零收入费用表修复。

## 范围

新增 `HistoricalTaxIncomeCostChapter::BuildText`，适配原 `GenSRCBFYPng` 的取数/表格与 `GenSRCBFY` 的正文、条件选页及风险结论。原始页 32/33 为比较期/累计收入成本，34/35 为对应费用明细，36–44 为风险结论候选页。保留原表头、单位、行高、缺失比率及金额格式。

指标选择和文字继续调用 `SWTJ_ZB`，不修改规则、评分或随机入口。原版拼接表达式在本项目 MinGW 编译器下先调用副标题再调用标题；原生适配显式保留这一随机消费顺序，受控种子验证正文逐字一致。

零收入沿用 PR #45 的“收入为0”占比列。非有限金额及费用明细错误时保留调用者现有结果/输出计划。新增组件未切换产品导出入口；两张图表尚未插入，不能据此验收完整章节。

## 验证

Qt 5.9 / MinGW GCC 5.3 实际构建、运行：44 类合成输入 × 本期/累计 × 元/万元 × 32 个受控种子，共 **5,632 组**。覆盖全部 13 类收入成本指标及 24 类费用指标，包含零收入、负收入、负费用、净利润/营业利润/所得税费用附加行、空章和本期费用为零。

- 5,300 组成功案例的实际原版指令、23,028 行明细、文字、占位符、字号、表头、行高、删页逐项通过。
- 26 类期间/输入组合 × 五主题，130 对真实章节文件，执行原版表格帮助函数后整页 XML 相同。
- 本矩阵没有触发额外风险续页，不能将共享续页机制的既有验证当作本章节新增续页覆盖。

五主题八类代表输入实际 WPS 渲染 220 张页面，110 对原版/原生页面像素一致。查看暗黑零收入费用明细、白色累计四费用明细及商业高风险说明页，金额、占比和正文可见；左侧空白为尚未接入的图表区。COM 注册表确认实际渲染器为 WPS，不是 Microsoft PowerPoint。未据此声明全部随机正文长度均通过视觉验收。

## 原版缺陷与未决项

332 组在原版和候选均返回“成本费用列支分析数据错误2”：已选中指标，但按原版条件取出的费用明细只有表头。例如成本高于收入、费用全零时，会产生该错误。当前保持可观察的失败并单列，后续需要明确空明细展示与图表策略再修复；匹配错误不代表正确业务结果。

原规则部分阈值读取资产负债表单位，表格读取利润表单位。本矩阵两表单位相同，分表不同单位尚未在本阶段核准。图表、完整产品入口、Microsoft PowerPoint、完整 HTML/PPTX 对照及十套完整报告逐页验收仍未完成，四项报告级主线保持未关闭。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-income-cost.pro
mingw32-make -j4
release/native-ppt-tax-income-cost.exe <private-template-directory> ../native-tax-income-cost
cd ../..
python tests/native-ppt-tax-income-cost-oracle.py build/native-tax-income-cost <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-income-cost-visual.ps1 -ReportDirectory build/native-tax-income-cost -OutputDirectory build/native-tax-income-cost-visual
python tests/native-ppt-tax-income-cost-pixels.py build/native-tax-income-cost-visual
```

先等待 C++ 用例生成全部完成，再执行对照脚本。Qt DLL/MinGW 需在 PATH。Python 仅用于原版 QA；私有模板、报告、截图和受控规则副本保留在忽略的 `build/`。

后续独立修复：本文记录的 332 组空费用明细错误见[修复与回归记录](tax-empty-expense-detail-20260921.md)。本文数字保留 PR #46 原验收范围；后续脚本加入空明细成功、额外五主题页面及失败数为零断言。
