# 资产概览长金额宽表修复与验收

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #52，起点 `b5e8e9707d08e727d0b0397e113ccec75e93ad4a`。

## 原因与行为

五套原模板的变动金额列只有约 66.65 磅宽，左右内边距各 7.2 磅。在 12 磅字体下，`-3,190.00` 会将负号单独排到上一行。WPS 实际渲染后读取的该单元格为两行；单纯将边距缩到 2 磅，只能改善较短金额，`-99,999.99` 及更长金额仍换行，故未采用该方案。

旧复用和原生路径均增加条件宽表：任一概览数值单元格超过八字符时，保留独立图表页，随后每页最多五项资产使用全宽明细。保留原模板配色、单位、12 磅字体和原有内边距，不省略或缩写数字。期初、期末及变动金额列各 180 磅；长资产名称也获得更多横向空间。较短金额继续使用已有双栏分页布局。

图表保持原始数据与尺寸，长金额分支改为水平居中；所有概览数据页仍位于原第 61 页之后、风险明细之前。没有改动规则、评分、金额、比例或风险结论。原生编辑器新增可选列宽和形状编辑操作；默认行为不变，缺失必需形状/非法列宽等情况失败时保留旧输出。

## 实际验证

- Qt 5.9 / MinGW 实际编译运行。240 组柱/线、五主题、不同科目数与金额状态完成；480 对实际旧程序/同图章节文件、十张恒定折线检查通过。
- 对照 PR #52 已生成产物，240 组图表数值、标签、单位、刻度、概览每个单元格及后续风险正文不变。40 组采用宽表并增加一页；200 组较短金额的页面 XML（排除随机配色的图像节点）保持原状。
- 独立大金额文本样例使用两种正负方向，期初/期末为 `±999,999,999,999.99` 万元，差额达到 `±1,999,999,999,999.98` 万元。十对五主题文件的完整章节 XML、金额字符串与概览表边界检查通过。此处不将极端金额图表的刻度或风险明细可读性算作已验收。
- WPS 演示（Kingsoft COM）实际导出 360 张金额表截图。渲染后读取数字单元格行数、字体和文字实际宽度：修复前检查 2,400 个单元格，280 处失败；修复后含大金额样例共 3,600 个，**全部为 12 磅、单行且文字在单元格可用宽度内，失败数为零**。为避免 WPS 首次布局尚未计算导致误读，必须先导出页面再读取文字边界。
- 另导出 135 张图表/概览页；45 对原生/同图旧路径页面像素一致，直接查看了宽表长科目、负数、最大样例及图表独立页。
- 125 份原生风险续页、125 对实际旧程序风险续页检查通过。十份宽表与前/后排队风险续页的混合文件验证了完整行顺序、风险顺序/数量、单份居中图像以及包内关系。非法形状与列宽失败保留旧文件。

## 仍未通过

图表本身没有改变：240 张 PNG 重绘仍逐字节一致；实际再次执行图表可读性门槛，**返回 1、仍有 4,815 对标签框交叠记录**。科目名和金额标签重叠、单科目折线标签偏离点位继续修复。

本次关闭的是**资产概览表的长金额换行**。风险说明表的长金额/长文布局、极端比率或更长输入、Microsoft PowerPoint、完整报告入口、跨格式及十套完整报告验收没有借此关闭。六项报告级主线仍为两项关闭、四项未完成；未切换默认原生导出入口，未合并、未发布。

## 复跑

PR #52 产物保留在 `build/native-tax-assets-charts`；若不存在，需从上述基线提交在独立工作区重建。

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets-chart.pro
mingw32-make -j4
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-wide-charts
cd ../..
python tests/native-ppt-tax-assets-chart-oracle.py build/tax-assets-wide-charts <private-template-directory>
python tests/tax-assets-wide-content.py build/native-tax-assets-charts build/tax-assets-wide-charts
cd build/native-tax-payable-test
qmake ../../tests/tax-assets-wide-large.pro
mingw32-make -j4
release/tax-assets-wide-large.exe <private-template-directory> ../tax-assets-wide-large
cd ../..
python tests/tax-assets-wide-large.py build/tax-assets-wide-large <private-template-directory>
python tests/tax-assets-wide-mixed.py build/tax-assets-wide-large <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/tax-assets-wide-visual.ps1 -BeforeDirectory build/native-tax-assets-charts -AfterDirectory build/tax-assets-wide-charts -LargeDirectory build/tax-assets-wide-large -OutputDirectory build/tax-assets-wide-numeric-visual
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-chart-visual.ps1 -ReportDirectory build/tax-assets-wide-charts -OutputDirectory build/tax-assets-wide-charts-visual
python tests/native-ppt-tax-assets-chart-pixels.py build/tax-assets-wide-charts-visual
```

共用续页按原有两个 `.pro` 构建并运行本轮 `build/tax-assets-wide-risk-regression`、`build/tax-assets-wide-legacy-risk-regression`，再执行 `native-ppt-tax-continuations-check.py`、`legacy-ppt-tax-continuations.py`。

失败门槛可用图表测试程序的 `--bounds-only` 为新产物重绘记录边界，再执行 `tests/tax-assets-chart-readability.py build/tax-assets-wide-charts`；预期返回 1。私有模板、完整 PPT、截图和 JSON 保留在忽略的 `build/`，未提交 Git。
