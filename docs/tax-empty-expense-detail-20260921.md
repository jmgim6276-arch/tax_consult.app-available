# 税务 PPT 空费用明细不再中断报告

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，基线 PR #46 `d5f7ede2c0fffdaa47149b92ccb8e5ed5672760b`。这是正文迁移对照发现的独立错误修正，不宣称与错误原版完全相同。

## 触发与修复

当规则已选出收入成本和费用指标，但按当前期间/指标筛选后没有费用行，原 `GenSRCBFYPng` 只产生表头。`GenSRCBFY` 随后返回“成本费用列支分析数据错误2”，中断输出。可复现输入：收入 1,000 万元、成本 1,100 万元、其他费用均零，比较期/累计均可触发。

原版和原生取数层现在保留一行“无可展示明细”，其余金额、变动率、占比栏均为 `--`。这是显示状态，不是财务数据，不参与图表序列或规则计算；不将没有选入表格的科目推断为零。原版空图表隐藏坐标轴，显示“当前展示条件下无费用明细”。收入成本页面和原风险说明继续生成。

没有更改指标筛选、评分、风险等级或随机入口。原版生成器仍拒绝调用方传入的非法空表。原生图表尚未接入，后续组件需保留空序列状态及同一显示语义。

## 验证与复跑

修复前运行以下专用断言，在 `case-10-0-0-10.json` 上确认失败：`empty detail still aborts chapter`。

```text
python tests/tax-empty-expense-detail.py build/native-tax-income-cost build/native-tax-income-cost
```

基线用 PR #46 的程序生成至 `build/native-tax-income-cost`，候选生成至独立的 `build/tax-empty-expense-after`，避免覆盖原证据。完整矩阵构建方式见[正文阶段记录](native-ppt-tax-income-cost-text-20260921.md)。

```text
release/native-ppt-tax-income-cost.exe <private-template-directory> ../tax-empty-expense-after
python tests/native-ppt-tax-income-cost-oracle.py build/tax-empty-expense-after <private-template-directory>
python tests/tax-empty-expense-detail.py build/native-tax-income-cost build/tax-empty-expense-after
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-income-cost-visual.ps1 -ReportDirectory build/tax-empty-expense-after -OutputDirectory build/tax-empty-expense-visual
python tests/native-ppt-tax-income-cost-pixels.py build/tax-empty-expense-visual
```

专用检查逐项验证修复前成功案例的正文、表格、表头、行高、页选择和指令不变；恢复案例要求完整列数、占位行、收入成本表格及风险说明。另实际执行两种期间的空图表源脚本，检查坐标轴隐藏、说明文字及空数据序列，PNG 写入 QA 目录，不污染章节对照使用的图片目录。

Qt 5.9 / MinGW 实际编译和运行通过：5,632 组输入全部成功，原 332 组空明细错误归零；5,300 组控制的上述字段及指令不变。修复后原版/原生 24,356 行明细与 140 对五主题整章 XML 对照通过，全部 13/24 类指标继续覆盖。实际执行两张空图表并查看说明可见。

WPS 五主题十类样例实际导出 280 张页面，140 对原版/原生像素一致；查看暗黑比较期和白色累计空明细页面，列数、占位文字、原风险正文可见。注册表记录确认实际渲染器为 WPS。该章节原生图表区仍为空，未将单张 Matplotlib PNG 检查扩大为原生图表或完整产品验收。
