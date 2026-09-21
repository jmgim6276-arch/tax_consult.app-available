# 利润收益图表标签修复与验收

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基于 PR #58 的 `98cdc4af79b53cd59c34dc2d4f594b4e5f1868a4`；其两项 Source checks 已通过。本阶段解决该候选中已复现的 575 条金额/科目标签相交记录，属于独立显示修正。

## 修正范围

原版 `GenLRCSPng` 和原生 `HistoricalTaxProfitChart` 同时保留完整科目名称、金额、10 pt 字号、随机配色、柱/线类型和七科目同图；科目名称按五字换行。金额标签根据实际文字边界避让已排入的标签、所有折线圆点和连接线；横向限制在绘图区内，纵向选取距离原位置最近的可容纳位置。没有空间时明确失败，原生输出保持旧值。

原始数据坐标锚点保留，只有文字显示偏移变化。未更改规则、评分、金额计算、可编辑表格、风险正文、页序或财务 HTML。原版行为变化在本记录中单列，PR #58 的旧输出继续作为修正前证据；没有把显示修正冒充原版完全一致。

## 实际检查

| 检查 | 结果 |
| --- | --- |
| Qt 5.9 / MinGW GCC 5.3 实际编译和生成 | 320 组成功；自动类型切换、空章节和无效输入保护通过 |
| 新增边界检查 | 320 张重新渲染的 PNG 与已生成文件逐字节相同；标签/科目相交、金额越界、遮挡圆点和连接线均为零 |
| 修正后的原版程序实际执行 | 320 张 Matplotlib 图、640 对章节文件、10 张恒定折线光栅检查通过；绘图区最大坐标差异 0.8125 px |
| 独立可读性检查 | 320 组中原版/原生金额与科目标签相交由 575 条、90 组降为零 |
| 修正前后内容保护 | 320 组业务模型、原版正文指令及原生 PPT 可编辑章节相同；图像位置和高度不变 |
| WPS 实际打开与渲染 | 六组代表输入 × 五主题 × 三路径，共 90 张概览；30 对同 PNG 参考/原生页面像素相同 |

内容保护检查排除图表排布、运行输出路径和独立运行间的随机调色板；每次生成的原版/候选配色仍由实际 Matplotlib 对照逐项验证。金额、类别、纵轴、标签、原始偏移、删页和全部可编辑正文没有排除。

实际查看了七科目普通双折线的原版/原生、暗色舍入零值双折线的原版/原生，以及白色累计全负柱图。科目名称完整，接近金额和零值的两期标签分开，负柱仍向下延伸；图表金额与右侧表格对应。COM 注册提供者为 WPS，不能据此声称 Microsoft PowerPoint 已验收。Qt/Matplotlib 字体与光栅仍有差异，只有使用同一 PNG 的参考路径要求页面像素相同。

## 复跑与证据

```text
python tests/prepare-tax-profit-oracle.py build/tax-profit-test
cd build/tax-profit-test
qmake ../../tests/native-ppt-tax-profit-chart.pro
mingw32-make -j4
release/native-ppt-tax-profit-chart.exe <private-template-directory> ../tax-profit-labels
cd ../..
build/tax-profit-test/release/native-ppt-tax-profit-chart.exe <private-template-directory> build/tax-profit-labels --bounds-only
python tests/native-ppt-tax-profit-chart-oracle.py build/tax-profit-labels <private-template-directory>
python tests/tax-profit-chart-readability.py build/tax-profit-labels
python tests/tax-profit-labels-content.py build/tax-profit-chart build/tax-profit-labels
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-profit-chart-visual.ps1 -ReportDirectory build/tax-profit-labels -OutputDirectory build/tax-profit-labels-visual
python tests/native-ppt-tax-profit-chart-pixels.py build/tax-profit-labels-visual
```

`--bounds-only` 必须读取完整 320 组已生成模型，并核对重绘 PNG 字节，不能只检查旧元数据。修正前目录 `build/tax-profit-chart` 来自 PR #58；在当前修正代码下重新生成它会破坏前后对照依据。原版执行日志为 `build/tax-profit-labels-oracle.log`；`readability.json`、`layout-differences.json`、WPS 图片及实际 COM 提供者记录均在上述忽略目录。私有模板、报告与图片不入 Git。

本阶段关闭这套矩阵的标签相交问题。字体、极端金额、完整报告长表和整体验收仍须各自取证；完整财务/税务原生 PPT、HTML/PPTX 内容对照、十套完整模板逐页验收这四项主线尚未关闭。产品默认入口未切换。
