# 税务往来款项原生图文章节候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #40 的往来正文、明细与风险选页。起点 `971d097304f62de0429cdbdd9ba82c6561e50135`。本阶段保持草稿，产品导出入口尚未切换。

## 实现范围

新增 `HistoricalTaxCounterpartyChart`，将原 `GenWLPng` 适配成 Qt PNG，并通过 `AppendChapter` 组合原生正文、可编辑明细表、风险页和图表。复用上一阶段科目提取结果，不复制税务规则。财务图表、SWTJ 规则和评分未修改。

- 1–8 个非零科目保留进程内柱状/折线轮换；首次状态仍随机。9 科目强制横向柱状图、反转显示顺序和颜色，并将轮换状态复位为柱状；下一次普通图为折线。
- 保留原画布大小、主题调色板、随机折线颜色、柱宽 0.3、线宽 3.5 磅、直径 6 磅/描边 1 磅的圆点、金额轴标题及万元换算。网格在柱体上方、折线与圆点下方。对照时捕获原实际随机颜色，不重新猜测随机结果。
- 柱状标注使用千分位和两位小数；折线使用原浮点标注及原金额极差 / 50 的偏移。原图中负的小额数舍入后的 `-0.0万元` 继续保留，这是展示恢复，不是核准新的金额规则。
- 保留原各数量分支与红色主题的插图位置、固定高度及厘米两位舍入。九科目横图两次布局收紧时，为右侧金额标注预留空间；竖图也保留单次布局收紧时末端金额/科目文字超出绘图区的右侧余量。
- 空章沿用删除 14–31 原始页；无效/过大金额、无效结构、绘图或编码失败不追加半个章节、不覆盖调用者已有 PNG。候选目前拒绝绝对值超过 `10^12` 万元的图表数值，未宣称对超大数与所有字体环境等价。

## 验证口径

`native-ppt-tax-counterparty-chart.cpp` 调用实际 `GenWLPng`，通过下一次原始轮换选择所需图形，不修改原脚本。矩阵为 1–9 科目 × 两组金额/单位 × 两种请求图形 × 五主题，共 180 组；九科目的两种请求均须落在横向柱状图。包含正数、全负数、正负混合、常数、舍入为零、预付/预收别名。另验证自动轮换、九科目复位、空章、非有限输入和失败输出保留。

独立 Python QA 执行真实 Matplotlib 脚本，比较标题、轴标题、类别顺序、类型、序列、颜色、金额标注、标注数据位置、数值轴范围、可见刻度/刻度文字和画布尺寸。执行真实 `GenWL` / `InsertTableFun` 后，比较 180 对原图章节及 180 对同图章节的正文、表格、风险页 XML、图位置与高度；同图还比较完整图片尺寸和字节。

布局坐标差异写入 `layout-differences.json`，并要求各坐标差异不超过 2 px；不把语义或同图插入一致当作 Matplotlib/Qt 像素一致。另直接检查五主题恒定折线的原版/候选 PNG：完全不透明同色线段须连续覆盖图片宽度的至少 60%，圆点不透明像素高度须在 6–10 px 内（容纳两种栅格器的抗锯齿）。原程序的 6 磅圆点、1 磅边线、轴/图形绘制顺序另有实际绘图对象断言。旧候选曾因网格盖线只能留下最长 7 px 连续线段而明确失败，修正后的同一 PNG 通过。

视觉脚本选取舍入为负零、两科目正负折线、混合柱状、正数折线、九科目负数横图，在五主题上生成候选/原版/同图共 75 张 WPS 页面，逐对核对同图插入。

绘图区原有约 6.961 px 的差异已收敛，180 组实际对照最大约 0.625 px；没有放宽数据、刻度或章节对照。最终图层修正后再次实际通过 Qt 构建、180 组章节生成、180 组 Matplotlib 对照、360 对章节文件、10 张恒定折线 PNG 检查。此前头文件语法与 Python 引用静态检查通过。

最终文件重新导出 75 张 WPS 概览，25 对同图原版/候选页面像素一致。原图与 Qt 仍有字体、抗锯齿及裁剪差异，不扩展为逐像素等价。

人工查看暗黑九科目负数横图与原图、商业/绿色六科目折线、红色四科目正负柱状、白色负零单点图，以及新增暗黑两科目正负折线：这些页面的金额、标题及卡片未见裁切或互相遮挡。单点文字与点的相接保留原行为。实际 COM 提供者由注册表记录为 Kingsoft WPS，不能称为 Microsoft PowerPoint 验收。

## 未验收范围

Qt 与 Matplotlib 的字体度量、抗锯齿、部分绘图区尺寸和裁剪仍存在差异；未宣称原始图与候选逐像素相同。Microsoft PowerPoint、全量字体/DPI/打印兼容性未验证。此前九科目负数长表底边余量不足的记录继续有效。

本阶段不关闭完整财务/税务原生 PPT、HTML/PPTX 全内容对照或十套完整报告视觉验收四项主线。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-counterparty-chart.pro
mingw32-make -j4
release/native-ppt-tax-counterparty-chart.exe <private-template-directory> ../native-tax-counterparty-chart
cd ../..
python tests/native-ppt-tax-counterparty-chart-oracle.py build/native-tax-counterparty-chart <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-counterparty-chart-visual.ps1 -ReportDirectory build/native-tax-counterparty-chart -OutputDirectory build/native-tax-counterparty-chart-visual
python tests/native-ppt-tax-counterparty-chart-pixels.py build/native-tax-counterparty-chart-visual
```

Qt 5.9 / MinGW GCC 5.3。本次 QA 使用既有 Matplotlib 3.7.5、NumPy 1.24.4、Pillow 10.4.0 和 python-pptx，只用于原版对照，不进入候选运行依赖。私有模板、合成报告、PNG 和测试规则副本均留在忽略的 `build/`。
