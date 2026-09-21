# 税务利润收益原生图文章节候选

本文保留 PR #58 的修正前证据。其 575 条标签相交记录已在[后续独立显示修复](tax-profit-chart-labels-20260922.md)中归零；完整报告级余项仍未关闭。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #57 的 `e7334886380e5e6c0fd5fa4b04b009a9c39b5b62`；其两项远端 Source checks 已通过。图表接入 `HistoricalTaxProfitAdjustments` 的文字层，填充原模板第 88 页（零基索引）的图表区。

## 原版映射与边界

`HistoricalTaxProfitChart` 对应 `GenLRCSPng`，输出 Qt 原生 PNG，再由共用模板编辑器与明细、风险页一并写入 PPTX。没有更改原版利润收益生成代码、税务规则、评分或已核准文字；生产候选不引入 Python。原版 Python 只用于既有导出路径及实际对照。

- 保留七类收益/损失的顺序和原期间筛选；累计口径只画比较列（本年累计），普通口径画比较期与本期两组。
- 图形自动选择保留原版状态：少于三项固定柱图并重置轮换状态；三项以上柱/线轮换。单组柱在科目中心，双组柱各偏移半柱宽。
- 采用原版 7×6 英寸画布；柱宽 0.25，折线宽 1.5 pt，圆点 8 pt、描边 1 pt。金额标签为 10 pt，纵轴单位为万元。
- 保留四种随机配色的选择：柱图用前两色，折线用后两色；暗色主题保持白色轴与浅色柱图标签。
- 保留原始金额生成两位小数数据、柱图千分位标签、折线数值标签，以及按原始金额范围确定的标注偏移。全空删除原页 88–100。
- 非有限/超出支持范围的金额、无效颜色或缺少序列明确失败。图表先在内存完成，再追加局部编辑计划，失败不污染旧结果。

本阶段恢复原版图形行为；没有把资产章节后续分组、换行、零值标签避让等显示修正静默套入利润收益图表。发现的问题通过独立可读性门槛记录后继续修复。

## 对照矩阵

共 320 组：1/2/3/5/7 科目、比较/累计、常规/正负与累计全负/恒定/舍入零值、允许的柱/线类型及五主题。少于三项不制造原版不支持的折线。金额组合交替使用元与万元；不是每组金额都交叉两种单位。

测试实际调用原版 `GenLRCSPng/GenLRCS`，获取该次图形及随机颜色，再生成原生候选。原版脚本实际交给 Matplotlib 执行，检查类别、数值、标签、颜色、轴刻度、单位、标注位置、线宽和圆点；保存实际原版及同 PNG 两套参考章节，分别比较可编辑内容和图片关系/位置。原生独立绘制与完整章节中的 PNG 必须字节相同。

实际 Qt 5.9 / MinGW GCC 5.3 编译运行通过。320 张独立原生 PNG 与整章组装中的图片一致；自动类型重置/轮换、空章节、无效输入保留旧数据/PNG 检查通过。累计全负的四十组在补齐该边界后单独重跑，随后完整执行了全部 320 组原版对照。

实际原版对照通过 320 张 Matplotlib 图、640 对完整章节文件和十张恒定折线光栅检查。企业模板、可编辑表格、风险文字及页序一致；数据、单位、标签、刻度与配色一致，绘图区最大坐标差异为 1 px。仅“同 PNG”路径要求图像字节与位置完全相同；独立 Qt/Matplotlib 光栅仍有字体和裁剪差异，不声称像素等价。日志为 `build/tax-profit-chart-oracle.log`。

WPS 实际导出六组代表输入 × 五主题 × 原生/实际原版/同 PNG 参考，共 90 张概览；30 对同 PNG 页面像素一致，登记了实际 COM 服务提供者。查看七科目双线原版/候选、暗色舍入零值及白色累计负数柱图，图表区已填充且数据与表格对应。这不等于 Microsoft PowerPoint 兼容性验收。

**独立可读性门槛仍失败**：`tax-profit-chart-readability.py` 返回 1，共 90 组中 575 条金额/科目标签相交记录。其中原生金额 115、科目 170，原版金额 120、科目 170。实际页面确认七科目长名称拥挤、接近金额及零值双序列重叠。该失败没有从对照中删除，也没有靠省略完整科目名或降低字号绕过；图文章节继续保留草稿。后续显示修复需同时保留原版行为证据和修正依据。

## 复跑

```text
python tests/prepare-tax-profit-oracle.py build/tax-profit-test
cd build/tax-profit-test
qmake ../../tests/native-ppt-tax-profit-chart.pro
mingw32-make -j4
release/native-ppt-tax-profit-chart.exe <private-template-directory> ../tax-profit-chart
cd ../..
python tests/native-ppt-tax-profit-chart-oracle.py build/tax-profit-chart <private-template-directory>
python tests/tax-profit-chart-readability.py build/tax-profit-chart
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-profit-chart-visual.ps1 -ReportDirectory build/tax-profit-chart -OutputDirectory build/tax-profit-chart-visual
python tests/native-ppt-tax-profit-chart-pixels.py build/tax-profit-chart-visual
```

测试可用 `--negative-only` 重跑四十组累计全负用例；该开关不代表完整矩阵通过。固定 Qt、中文字体、Matplotlib 和私有模板与前阶段一致。所有模板、生成文件和图像位于忽略的 `build/`。

## 未决项

独立标签可读性、字体/裁剪和极端金额仍需按实际结果验收。候选不切换产品默认入口。完整财务/税务原生 PPT 装配、HTML/PPTX 内容对照、十套完整报告逐页验收四项主线仍未关闭；局部对照通过不代表完整报告通过。
