# 税务仪表图候选与雷达图数据基线

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #26，起点 `742b31f8e8b1d9a155e3cfedf2b7afaaae9ab0f0`。**草稿阶段：仪表图已原生生成并放入模板，完整图片外观尚未验收；雷达图仅建立数据基线，未提供原生渲染。**

## 实现

`HistoricalTaxPresentationCharts::Build` 从现有 `SWFX_RESULT` 提取总分、原版指针角度/颜色、六或七个雷达维度和数值。雷达颜色为空时沿用原随机色板；测试传入原版此次实际选择的颜色。数据取值和两位小数沿用原版，不重算评分或风险。

`Gauge` 使用 Qt 生成 640×480、100 DPI、透明 PNG：五段半圆、原版分档色、旋转文字、指针及分数。`AppendGauge` 按原 `InsertPng(95,-16,260)` 的实际厘米结果 `(2.37,-0.4,6.47)` 放入原第 102 页，保持 4:3 比例。负的顶部位置为原版布局，不裁掉图片透明留白。

初次白底预览误以为同色扇区细缝是候选独有；将原版也进行透明合成后确认它同样存在，最终保留原版五段绘制，没有合并红色分段。黑色仪表文字也沿用原版，暗色背景对比度不在本阶段静默更改。

## 实际检查

2026-09-21，Qt 5.9 / MinGW 编译运行通过；非有限分项、非法总分、无效 PNG 失败时保留原模型、图片或插图计划。

- 六组输入 × 六/七维度 × 五主题，60 组数据。总分为 0、59、60、79、80、100；分项覆盖全零、满分、混合、相等、小正值和舍入至满分。
- 执行原 C++ 方法发出的 120 个 Matplotlib 图表程序。60 个仪表的分数字样、指针端点/角度和颜色，与原生模型一致；60 个雷达的维度顺序、闭合数值序列、随机线色和文字色，与原生数据模型一致。**雷达数据模型通过不是雷达图片通过。**
- 60 对仪表 PNG 的真实解码、640×480、100 DPI、透明通道和可见边界留白检查通过。
- 60 对实际税务 PPTX：除新插入图片节点外整页 XML 相同，原版/候选仪表位置和尺寸一致，媒体字节分别对应此次真实原版/Qt PNG，原汇总文字、评分条和六/七项页选择保持一致。
- PowerPoint 实际渲染五主题共 60 页；查看商业 80 分、暗色 0 分汇总页及独立 60 分仪表原版/候选。图表已进入正确位置，分数和指针可见。字体字形、栅格化和少量文字尺寸仍有差异，**未声明这些带图页面像素一致**。

最终证据在 `build/tax-charts-verified`、`build/tax-gauge-verified`、`build/tax-gauge-verified-visual`。`build/tax-charts-sanity` 另验证最后追加的失败不覆盖断言。之前试验输出不作为最终外观证据。

## 新确认的原版雷达图缺陷

原代码声明 `max_values=[10]`，但没有设定径向范围；数值标注固定加 `0.3`。实际运行：

- 全零六维：径向范围 `[-0.055,0.055]`，PNG 达到 1285×1114；七维为 1224×1249。
- 只有一项为 0.1 分：六维 PNG 为 1326×990，七维为 1272×1110，并出现 tight-layout 无法容纳装饰的警告。
- 正常满分六维的实际径向上界为 10.55，PNG 为 584×490；不能把声明的 `max_values` 当成已生效配置。

这些是原版实际图片和坐标证据，不是候选引入的问题。下一独立步骤须明确修复径向标尺/标注布局的范围、保留分数和维度，先记录原版差异再实现原生雷达图。仪表细微外观差异及其余业务图表继续跟踪；不切换产品入口、不关闭四项主线缺口。

## 复跑

在独立构建目录 qmake `../../tests/native-ppt-tax-charts.pro`、make，运行：

```text
release/native-ppt-tax-charts.exe ../tax-charts-verified
```

仓库根目录运行参考及图片检查：

```text
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-charts-oracle.py build/tax-charts-verified
python tests/native-ppt-tax-gauge-images.py build/tax-charts-verified
```

重新编译 `tests/native-ppt-tax-summary.pro`，通过新增的第三个位置参数装入仪表图：

```text
release/native-ppt-tax-summary.exe <原模板目录> ../tax-gauge-verified ../tax-charts-verified
```

回仓库根目录执行生成的 `build/tax-gauge-verified/oracle.py`，再运行：

```text
python tests/native-ppt-tax-gauge-package.py build/tax-gauge-verified build/tax-charts-verified
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-summary-visual.ps1 -ReportDirectory build/tax-gauge-verified -OutputDirectory build/tax-gauge-verified-visual
```

Python/Matplotlib/python-pptx/Pillow/PowerPoint 仅作参考或验收工具；原生仪表生成没有这些运行依赖。生成报告、原模板及截图不提交。
