# 原生财务 PPT 总结与指标表

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #21（`441adb016b6dc6b63a903691d8471efba964dd6c`）。继续财务原版 PPT 原生接入；本阶段覆盖总结页和指标明细表，不包含图表页或产品导出入口。

## 实现与显式修正

`HistoricalPresentationSections::FinancialSummary` 接收已有 `CWZT_RESULT`，保持有优势选原页 35、无优势选 36、全空删除两页的行为；沿用标题、说明、结语和句号，非空不足三项补空。标题与说明数量不匹配或超出三项容量时明确失败且不改操作清单，不接受原版越界访问或无声遗漏。

本轮实际复现一项旧版缺陷：只有优势时，风险/建议空组没有清空，原版实际输出残留 `2-1`、`2-2`、`3-1` 等模板键。新断言对修复前产物失败。原版保留路径 `GenSummaryAndEnding` 和原生路径均改为清空这些空组；优势为空时使用的页 36 没有优势栏，不新增该栏。所有组全空仍删除总结页。该变化是明确的旧缺陷修正，**不称为与修复前原版完全一致**。保留空栏的标题、图标和几何布局，不增写“无风险”等业务结论。

`FinancialIndicatorsTable` 接收原生成器产出的四列或六列指标数据，不重新计算指标。保留原 33/34 页选择、六列输入的重排、左右成对排布、奇数项补空，以及两侧期间列名。9/10 项全部行高为 1 英寸，11/12 项为 0.9 英寸；其他数量保持原行高。新增模板行高操作同时更新 graphic frame 高度，匹配 python-pptx 的通知行为。空数据、混合列数及过大输入明确失败。

## 已运行的检查

- Qt 5.9 / MinGW GCC 5.3 编译与运行通过。
- 修复前 130 对原版/候选实际生成文件通过结构对照，但新增“不得出现模板键”断言明确失败：`summary_commercial_1` 残留十二个风险/建议键。原版和原生产物都复现，不只根据源码猜测。
- 修复后重新生成 130 对：五主题各 10 个总结样例，以及两种列布局 × 8 种指标数量（1、2、8、9、10、11、12、13）。总结覆盖八种列表有/无组合、1/2/3 条内容和空/非空结语。
- 独立 ZIP/XML 检查正文、表格值、字体颜色、段落样式、表格列、单元格样式、行高、框尺寸及原页面身份，全部一致；额外检查所有非空总结不得残留模板键。总结页删除决定在生成前也与原函数逐项核对。
- PowerPoint 对五主题各 7 个选定页面实际渲染原版/候选，共 70 张图；35 对 1280×720 页面像素一致。查看商业主题优势单独存在的总结、暗黑主题 11 项比较表、红色主题 13 项单期表：占位文字已清空，末行存在，原配色和布局保留。暗黑窄列中的较长负百分比保留原版单元格内换行，未将像素一致扩张为重新设计后的可读性验收。
- 既有十套模板的原字节往返、文字/图片/表格/删页检查继续通过；新增非法行高、表格索引越界均失败并保留已有文件。

参考侧运行保留的 C++ 原生成函数，再由既有独立 python-pptx 环境实际序列化。指标图表文件特意不存在，且图表页不进入本阶段的对照；不能据此证明图表生成。候选章节与模板编辑不调用 Python 或 Office。参考侧沿用此前已修正的 ASCII 金额及空总结删页规则。

## 复跑

Qt/MinGW bin 在 PATH 中，在 `build/financial-test` 执行：

```text
qmake ../../tests/native-ppt-financial-sections.pro
mingw32-make -j4
release/native-ppt-financial-sections.exe <原模板目录> <输出目录>
```

仓库根目录：

```text
<既有原版对照python.exe> -I -X utf8 <输出目录>/oracle.py
python tests/native-ppt-financial-check.py <输出目录>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-financial-render.ps1 -Output <输出目录> -Visual <截图目录>
python tests/native-ppt-financial-pixels.py <截图目录>
```

QA 像素比较使用 Pillow；PowerPoint 只用于 QA 渲染。修复前证据留在 `build/financial-output`，修复后在 `build/financial-fixed` 与 `build/financial-visual`，不提交生成脚本、私有模板和文档。

## 剩余范围

财务资产、负债、权益、收入成本及利润正文和原图表仍须完成原生适配；税务评分/风险章节需单独恢复。产品完整导出、HTML/PPTX 全内容对照、十套完整报告逐页验收保持未完成，不关闭 Issue #13。
