# 费用折线边缘标签避让纵轴刻度

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #48 `fa7dec7037be53aac36e08b9d93fc00a4bc07ffd`。仅修复税务收入成本费用章节的费用折线，不修改财务图表、金额、风险规则或评分。

## 问题与处理

原版将本期标签向左偏移、上期标签向右偏移。在四费用示例 `case-43-0-0-7`，首个标签越过绘图区左边缘，与纵轴刻度局部交叠；末端标签也可能越过右边缘。

原版 Matplotlib 和原生 Qt 现在均在布局确定后测量标签边界：按科目将两期标签一起横移至绘图区内，左右保留 3 像素。内部科目保持原位，数据点、标签文字和纵向位置不变。若单科目的两期标签组合过宽，则分别做最小横移，避免因组合宽度而拒绝可正常展示的金额；单个文字本身无法容纳才明确失败。

原版通过显示坐标变换平移，保留数据坐标；原生通过绘制锚点平移。`Render` 可选返回实际文字边界供验收，失败时不覆盖已有 PNG。

## 验证方法

复用上一阶段 240 个双图输入，基线只增加边界观测，不改变绘制。220 个非空费用图在两条路径共测得 520 个越界标签；同一基线作为前后输入运行 `verify`，实际返回 `label outside plot`，确认断言能复现问题。

`tax-expense-label-bounds.py record` 执行生成器产出的真实 Matplotlib 脚本，记录文字/数据坐标、金额、绘图区及绘制后边界；原生边界来自实际画字路径。`verify` 要求边界归位、纵向位置/文字尺寸不变、内部组不动、可整体移动时两期相对间距不变，同时检查收入成本柱图标注未变。配色由各次生成器随机选择，前后对照不以随机颜色差异判定布局变化；每次完整原版/候选对照仍使用相同实际配色。

Qt 5.9 / MinGW 实际编译和 240 个双图章节生成通过。最终 220 个非空费用图的两条路径中，520 个边缘标签组整体移动、180 个内部组不变，越界标签 **520→0**；数据、数据坐标、纵向位置及收入成本柱图标注不变。较长单科目金额在原版实际脚本及原生绘制边界检查中均通过。

完整回归通过 480 张图表模型、480 对章节文件，绘图区最大差异仍为 0.625 px。WPS 实际导出 150 张页面，50 对同图页面像素一致；查看暗黑四费用两条路径及商业单费用页面，首个标签已与纵轴刻度分开。COM 注册表确认为 WPS。该修复只处理横向边界，不等于所有标签、字体光栅、科学记数或完整报告验收完成。

## 复跑

使用[图表阶段](native-ppt-tax-income-cost-chart-20260921.md)的构建命令，基线模型留在 `build/expense-label-before`，候选全量输出至 `build/expense-label-after`。

```text
python tests/tax-expense-label-bounds.py record build/expense-label-before
python tests/tax-expense-label-bounds.py verify build/expense-label-before build/expense-label-before
python tests/tax-expense-label-bounds.py record build/expense-label-after
python tests/tax-expense-label-bounds.py verify build/expense-label-before build/expense-label-after
python tests/tax-expense-label-bounds.py wide build/expense-label-after
python tests/native-ppt-tax-income-cost-chart-oracle.py build/expense-label-after <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-income-cost-chart-visual.ps1 -ReportDirectory build/expense-label-after -OutputDirectory build/expense-label-visual
python tests/native-ppt-tax-income-cost-chart-pixels.py build/expense-label-visual
```

第二条命令预期失败，是修复前的复现命令。`wide` 使用原生成脚本，只将输入金额替换为 123456.78，确认较长单科目标签仍可显示；C++ 同时验证对应原生边界。该例只用于标签容纳检查，不扩大极大金额科学记数格式的验收结论。
