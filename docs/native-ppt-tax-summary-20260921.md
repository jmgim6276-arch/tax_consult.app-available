# 税务 PPT 汇总文字与评分条原生适配

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基于 PR #25 的 `b3bb5c0ece1ea08f96fa03648d3685b0aa591923`，本阶段不关闭完整税务原生报告缺口。

## 范围

新增 `HistoricalTaxPresentationSections::Summary`，适配原 `GenEnding1`、`GenEnding2`、`GetEnding_ZB` 的文字、评分条及页面选择：

- 原第 102 页：总分、等级标题、说明、最多四项风险及四项优势；空槽按原版写入空格，非空说明沿用句末句号。
- 原第 103/104 页：六项或七项指标的得分和权重，按 `lrsyzb.bHaveValue` 保留对应页、删除另一页。
- 评分条按原 `dfs * 6.66f` 英寸、两位小数规则调整宽度；得分文字为已有 `dfs * 10`，权重为已有 `dqz / 10 * 100`。不调用规则引擎，不重新计算总分或等级。

新增通用模板操作 `PresentationTemplateShapeWidth`，按稳定形状 ID 调宽、保留位置/高度/样式，并校验期望预设形状。本地对原版 helper 的实际选择核对确认五套税务模板均选中 ID `8,21,29,37,45,53`，七指标页另有 `43`；不把原 helper 混用 shape-type 枚举的写法泛化到任意模板。模板目标不符时明确失败。

**仪表评分图、雷达图和其余税务章节尚未原生适配；此阶段样例的图区为空，是隔离文字/评分条的测试，不是完整报告。产品入口未切换。**

## 实际验收

2026-09-21，Qt 5.9 / MinGW 实际编译、运行 `native-ppt-tax-summary.pro`：

- 五主题 × 六组输入 × 六/七指标页 = 60 份候选。总分覆盖 0、59、60、79、80、100；优劣势数量覆盖 0–4 和两组全空；分项包含 0、0.001、0.1、0.3333、0.7999、0.9999、1，覆盖零宽条、小数显示和满宽条。
- 同输入实际执行原 C++ 方法发出的 python-pptx 程序，生成 60 份独立参考。60 对文件 CRC、唯一 ZIP 部件、两页顺序及**整页 XML**一致；XML 仅归一化属性顺序，文字、属性值、子节点顺序均比较。这包含全部评分条宽度、位置、颜色、段落、可编辑文字 run 及空槽。
- 五主题中分别选六指标零分、七指标 80 分、七指标全空 100 分，经 PowerPoint 渲染 60 张页面；30 对 1280×720 页面像素完全一致。已查看商业七指标评分条与暗色零分汇总，零宽、近满宽、空风险槽及说明显示符合参考。
- 非有限分项和超过四项风险失败，不改先前计划；缺失形状、负宽、错误预设形状、无效页号均失败且保留先前文件。
- 对共用模板编辑器重新编译并复跑十套模板的原有编辑与失败原子性检查，确认新增宽度操作没有改变原有空计划、文字、表格、插图和删页路径。

合成总分、分项和“合成等级”是刻意独立指定的展示快照，证明渲染器不擅自重算；不据此证明评分算法或业务等级阈值正确。参考及候选均不插入图表，所以整页像素一致不能用于认证仪表/雷达图。

## 复跑

在独立构建目录（Qt/MinGW 在 PATH）：

```text
qmake ../../tests/native-ppt-tax-summary.pro
mingw32-make -j4
release/native-ppt-tax-summary.exe <原模板目录> ../tax-summary
```

回仓库根目录：

```text
<existing-oracle-python> -I -X utf8 build/tax-summary/oracle.py
python tests/native-ppt-tax-summary-package.py build/tax-summary
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-summary-visual.ps1 -ReportDirectory build/tax-summary -OutputDirectory build/tax-summary-visual
python tests/native-ppt-tax-summary-pixels.py build/tax-summary-visual
```

测试参考使用现有 python-pptx；原生生成无 Python/Office 依赖。PowerPoint 与 Pillow 只作验收工具。原模板、生成文稿及截图不提交 Git。
