# 所有者权益近零金额标签重叠修复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #43 的 `125cd4a433f8e4e903059fe66361afb39140a542`，单独修复此前视觉检查已记录的问题。本项属于报告显示修正，不修改税务规则、评分、金额、精度、分析结论或财务图表。

## 失败与原因

同一科目的两期小额金额都按原图表精度舍入为零后，折线落在同一位置，原文字偏移也可能舍入为零。原 Matplotlib 与原生 Qt 两条路径都会把双行期间/金额标签画在一起。柱状图的密集零值同样可能缺少足够的标注空间。

实际最小反馈环：`tests/native-ppt-tax-owners-equity-zero-labels.pro` 生成一至六科目、全部近零/混合普通与近零/普通控制三种输入、两种请求图型、五主题，共 180 组。使用元输入 -10/10 元触发原万元两位舍入；读取两条真实渲染路径的文字包围框检查两期是否相交。

修复前 Qt 测试报告 `cases=180 overlapping_zero_label_pairs=70` 并失败；Python 执行实际原版脚本后记录原版 70 对、原生 70 对重叠。基线数据和脚本在忽略的 `build/owners-zero-before/`。

## 修改

仅当同科目的两期**绘图数值**均为零时，将期初和期末双行标签分别放在数据点上方 8 pt、36 pt，保持原横坐标、文字、配色和数据点不变。图表仍按原规则省略/选择，`-0.0` 等舍入显示也不在这里更改。

原路径在唯一的一次 `tight_layout` 前更新文字位置：柱状保留原 Annotation 横偏移；折线使用数据变换加固定点偏移并以文字底部对齐。原生绘图使用相同的固定点偏移，在留白计算中纳入完整双行文字。原生可选返回实际绘制的字形边界，失败不修改调用者输出。

这是一项明确的原版显示修正。不能把修正后的图表与未修改的归档脚本称为完全一致；专用前后对照仍保留失败样例。

## 已执行验收

- Qt 5.9 / MinGW GCC 5.3 编译运行：180 组中零金额标签相交数为 0。
- 实际原版 Matplotlib：180 组中相交数也为 0。前后 180 组序列值和标签文本一致；60 组非零控制样例在原版和原生两条路径的文字边界都未移动。
- WPS 实际渲染 40 张页面：30 张候选章节概览，以及五主题各一对同底页、同配色的原图修复前后对照。抽查白色三科目原版前后及原生、商业六科目零柱状、红色六科目零折线、暗黑混合折线、绿色混合柱状；本次重叠已消除，未见新增裁切。
- 前后图对照是将实际 Matplotlib PNG 放到同一候选底页上，仅验证图表变化；不能用作原 PPT 编辑器等价证明。QA 最初用 python-pptx 重存候选包产生重复页部件警告，已改为定点替换图像及宽度，逐包检查重复名及 CRC 后重新渲染，最终产物无该警告。
- COM 注册表记录指向 WPS 的 `wpp.exe`，不是 Microsoft PowerPoint。头文件语法静态检查通过。
- 完整重建并重跑上一阶段矩阵：240 组实际 Matplotlib 图表、480 对章节文件、十张恒定折线 PNG 全部通过，绘图区坐标差异仍在 2 px 内。既有对照脚本现在显式检查零值对的 8/36 pt 偏移和底部对齐，其余位置检查保持原约束。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-owners-equity-zero-labels.pro
mingw32-make -j4
release/native-ppt-tax-owners-equity-zero-labels.exe ../owners-zero-final <private-template-directory>
cd ../..
python tests/native-ppt-tax-owners-equity-zero-labels.py build/owners-zero-final
# 保留修复前证据时可追加 build/owners-zero-before，验证普通控制不移动。
python tests/native-ppt-tax-owners-equity-zero-labels-decks.py build/owners-zero-before build/owners-zero-final
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-owners-equity-zero-labels-visual.ps1 -ReportDirectory build/owners-zero-final -OutputDirectory build/owners-zero-visual
```

完整章节回归继续使用 `tests/native-ppt-tax-owners-equity-chart.pro` 及 `tests/native-ppt-tax-owners-equity-chart-oracle.py`，本轮输出目录为 `build/owners-zero-full/`。

## 保留的未决项

本项没有解决所有非零/负数折线标签贴线、科学计数显示、完整原生报告组合、全篇 HTML/PPTX 对照、十模板全页及其他 Office/字体/打印环境验收。舍入到同一值的两条线仍按真实绘图值重合；没有通过篡改金额把线分开。四项报告级主线仍未完成。
