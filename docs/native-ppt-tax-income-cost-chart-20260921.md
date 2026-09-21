# 税务 PPT 收入成本费用原生图表候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线 PR #47 `949037fb99467c2e286b509c8de56b0f2d2a8bd7`，沿用空费用明细修复。

## 内容与边界

新增 `HistoricalTaxIncomeCostChart`，将原 `GenSRCBFYPng` 两张图适配为 Qt PNG，并与已有正文计划组合：

- 收入成本柱图：收入、成本及按既有指标选出的净利润/营业利润/所得税费用。比较期按上期、本期排列，累计只保留累计系列；柱宽 0.25，期间和两位小数金额标注，单位万元。
- 费用折线：沿用正文非零费用筛选及科目顺序，比较期先本期后上期，累计只保留累计值。线宽 1.5 pt，圆点 8 pt、边线 1 pt；标签 8 pt，沿用按原始金额跨度计算的上下偏移及科目数决定的横偏移。
- 两图均保持 600×370 原始画布、原主题文字色与随机四配色入口。测试从实际原版脚本提取同一组配色，不用不同的随机选择比较。
- 无费用行时，序列保持空，显示既有说明；原版空轴裁切 PNG 为 523×359，候选保留该尺寸及说明文字颜色，不补零值。
- 按原版厘米舍入插入原始页 32/33 和 34/35，位置 x=60、y=128、高度=400；正文、表头、风险结论及条件删页沿用上一阶段。

产品导出入口尚未切换。没有修改财务图表或 `SWTJ_ZB` 规则；Python 只用于 QA 执行原版图表/模板指令，候选输出使用 Qt 与原生模板编辑器。

## 验证方法

12 类合成输入 × 本期/累计 × 元/万元 × 五主题，240 个双图章节。覆盖收入/成本附加指标、单费用、多费用、正负金额、零/负收入、空明细。QA 直接执行原 Matplotlib 脚本，核对类别、系列顺序、标签、主题色、单位、范围、刻度、标题、标注偏移、柱宽和线/圆点参数。

PPT 对照实际执行原模板编辑指令，逐页检查正文 XML、两张图片的位置与高度。另将相同原生 PNG 交由原版插入，要求图片几何及媒体字节相同；这一对照不将 Matplotlib/Qt 光栅差异冒充完全一致。

Qt 5.9 / MinGW 实际编译、240 个双图章节生成通过；空图裁切修正后另外重跑全部 20 个空明细章节。最终全量对照通过 **480 张图表模型、480 对章节文件**，非空图绘图区最大坐标差异 **0.625 px**。空章省略、无效图表输入及输出保留检查通过。金额、正文、模板原文件及业务规则未修改。

WPS 五主题五类代表案例的两张图页，共实际导出 **150 张页面**；**50 对同图页面像素一致**。查看暗黑四费用含负值折线、商业累计负所得税费用柱图、白色空费用图及各自原版页面，图表已填入上一阶段留空区域，表格/正文完整。COM 注册表记录为 WPS，不是 Microsoft PowerPoint。

仍有明确的视觉边界：Qt/Matplotlib 字体光栅和最终 PNG 裁切产生少量位置/线条差异；`case-43-0-0-7` 原版与候选首个费用标注均靠近纵轴并与刻度局部交叠，保留为后续独立标签布局修复。极大金额科学记数、更多字体环境及完整报告逐页验收不在本矩阵结论内。保持候选状态，不关闭四项报告级主线。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-income-cost-chart.pro
mingw32-make -j4
release/native-ppt-tax-income-cost-chart.exe <private-template-directory> ../native-tax-income-cost-charts
cd ../..
python tests/native-ppt-tax-income-cost-chart-oracle.py build/native-tax-income-cost-charts <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-income-cost-chart-visual.ps1 -ReportDirectory build/native-tax-income-cost-charts -OutputDirectory build/native-tax-income-cost-charts-visual
python tests/native-ppt-tax-income-cost-chart-pixels.py build/native-tax-income-cost-charts-visual
```

测试程序的 `--models-only` 仅刷新模型/PNG，不刷新 PPT，不可用于宣称整章验收；`--empty-only` 只重跑 20 个空明细章节。完整验收需使用全量输出并运行对照脚本。所有私有模板、合成文件、原脚本及截图保留在忽略的 `build/`。

后续独立修复已解决上述费用标签横向越界及与纵轴刻度交叠，见[边缘标签修复记录](tax-expense-label-bounds-20260921.md)。本文保留 PR #48 的原阶段证据，其他报告级边界继续有效。
