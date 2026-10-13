# 税务 PPT 所有者权益原生图文章节候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。依赖 PR #42 的正文、表格及风险续页，基线 `08ee6e6e3d222966e1b7bc7f26e2ac4b3cfa0b68`。本阶段没有修改财务渲染或税务规则，也没有切换产品导出入口。

## 原版行为

`HistoricalTaxOwnersEquityChart` 读取上一阶段的六科目期初/期末金额与期间名称，适配原 `GenSYZPng`，并通过 `AppendChapter` 组合正文、表格、风险续页和图表。

- 排除两期都为零的科目，顺序沿用原版；图表不加入权益合计或“其他权益工具”。仍由正文取数层决定是否省略整章。
- 保留进程内随机起始后柱状/折线交替；一个科目时强制柱状，并重置下次自动选择。显式类型及两色仅用于可重现对照；默认使用原四颜色随机函数的前两色。
- 原 7×6 英寸、100 DPI，金额统一万元并按原函数保留两位数值。柱状双系列宽度 0.25，标签显示期间及分组金额；折线宽 3.5 pt、圆点 8 pt、圆点边线 1 pt。
- 柱状文字横移按原始金额极差是否达到 100 万元选择 1.5/15 pt。折线横移按科目数选择 0.05/0.2 数据单位，纵移按原始极差的 1/30 和 -1/15 保留两位；保留零和负数标签。
- 原版无图例、无标题。暗黑主题坐标轴为白色；柱状文字使用原浅/深色，折线文字与系列同色。网格位于柱状之上、折线之下。
- 一次原版 `tight_layout` 的边界包含双行金额文字、长科目和可见刻度；Qt 输出透明 PNG，超出有界画布则失败。
- 原始页 45 的图表位置为 x=47、y=178、高=520，经原厘米两位舍入后写入；宽度由实际 PNG 比例计算。失败不追加半个章节或替换旧 PNG。

Qt 绘图实现独立于财务概览图，Python 只用于测试中实际执行原版 Matplotlib 和 python-pptx。私有模板、报告和截图均在忽略的 `build/`。

## 验收方式与范围

六种科目数 × 四类金额 × 两个请求图型 × 五主题，共 240 组。金额覆盖普通正数、元输入正负变化、两条恒定序列、元输入的接近零金额；单科目的折线请求仍须生成柱状。

实际执行 `GenSYZPng` 产生的脚本，核对类别、双系列数值与标签、主题色、坐标范围、可见刻度、类型、宽度、圆点、标签锚点和偏移。绘图区坐标允许最多 2 px 的字体度量差；这不是 PNG 像素一致的声明。

原 `GenSYZ` 分别插入 Matplotlib 原图和同一张 Qt 图，再与原生章节逐页比较可编辑 XML、删页、表格、续页及插图几何。同一张图时同时比较图像字节及宽高；保留两种真实渲染的差别。

WPS 样例选择单科目强制柱状、双恒定折线、接近零的三科目折线、五科目柱状、六科目正负折线，覆盖五主题。实际 COM 实现通过注册表记录，不能称为 Microsoft PowerPoint 验收。

## 实际检查结果

Qt 5.9 / MinGW GCC 5.3 编译运行通过，240 份原生章节及交替选择、单科目重置、空章、无效金额和失败保留输出检查通过。实际原版图表 240 组、章节文件 480 对全部通过；绘图区最大坐标差异 **0.8125 px**。原版/候选共十张双恒定折线 PNG 的连续线段及八点圆点尺寸检查通过。头文件语法静态检查通过。

WPS 实际渲染 **75 张概览页，25 对同图页面像素一致**。人工对照商业五科目柱状、暗黑六科目正负折线、红色单科目强制柱状、绿色双恒定折线、白色接近零三科目折线（每组同时查看原版与候选）；图表、表格均存在，未见新增加的裁切。注册表证据指向 Kingsoft `wpp.exe`。

初次对照发现双行标签上方少留 4.8 px，以及长科目/边界刻度的外伸留白差异，已修正并完整重跑。测试脚本第一次到五科目行高调整时缺少 `Inches` 导入，补齐后 240 组完整重跑通过；这不是产品规则修正。

## 未决项

后续：下述近零两期文字重叠已单独修复并验收，见[近零标签修复](tax-owners-equity-zero-labels-20260921.md)。这里保留 PR #43 当时的发现，其他未决项继续有效。

- Qt 与 Matplotlib 的字体光栅化、PNG 裁边仍有细小差异；同图页面一致不能证明两种原生图像像素一致。
- 原版近零金额两位舍入后可能显示 `-0.0`/`0.0`，两条线及文字重叠；六科目负数折线也有文字贴近线段。候选保留原偏移，`case-3-3-1-10` 与 `case-6-1-1-7` 是可复现样例。需独立处理可读性，不把恢复一致当作已解决。
- 原正文阶段记录的“仅其他权益工具变化而省略整章”边界仍待业务复核。更多金额量级、科学计数显示、字体与打印环境尚未验收。
- 产品入口、完整报告及 Microsoft PowerPoint 验收未完成，保留草稿。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-owners-equity-chart.pro
mingw32-make -j4
release/native-ppt-tax-owners-equity-chart.exe <private-template-directory> ../native-tax-owners-equity-chart
cd ../..
python tests/native-ppt-tax-owners-equity-chart-oracle.py build/native-tax-owners-equity-chart <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-owners-equity-chart-visual.ps1 -ReportDirectory build/native-tax-owners-equity-chart -OutputDirectory build/native-tax-owners-equity-chart-visual
python tests/native-ppt-tax-owners-equity-chart-pixels.py build/native-tax-owners-equity-chart-visual
```

仍需完整税务/财务原生报告组合、全篇 HTML/PPTX 对照、十模板全页及更多字体/打印环境验收。该组件的通过不能关闭四项报告级主线。
