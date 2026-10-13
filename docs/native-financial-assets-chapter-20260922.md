# 财务 PPT 内容及图表接入：资产重点项目候选（2026-09-22）

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #62，基线 `fe3b30fe6a2e5f8224b22dc9b26aff163f91c4b4`。本阶段不是完整财务原生报告交付；只关闭本章节的原版数据、措辞、表格、删页及同 PNG 组装对照，图表独立视觉等价尚未通过。

## 原版源码结论与方案

`app/legacy-ppt/cwtjdccwppt.cpp::GenerateReport` 调用各 `Gen*_png` 生成 Matplotlib 程序，`CWTJ_Base_ppt::InsertPng` 读取 PNG 宽高，按固定厘米位置及高度插入。高度沿用 `12.45 * 原坐标 / 500` 的转换及两位厘米舍入，宽度保持图片比例。未使用 `c:chart` Office 原生图表，PPT 路径也没有调用 HistoricalChartCompiler 的 ECharts 配置。当前归档适配器的 GenPngPython 明确指出原版 PPT 不使用 ECharts snapshot 路径。

| 原版章节 | 原版图形 | 模板索引（从 0 起） |
| --- | --- | --- |
| 封面 | 无图，替换企业和期间 | 0 |
| 总资产概览 | 分组柱状图 | 1 |
| 资产重点项目 | 横向分组条形图；1–4 项卡片，更多项目表格 | 2–6 条件选一 |
| 总负债概览 | 分组柱状图，不是饼图 | 7 |
| 偿债指标 | 三轴雷达图 | 8 |
| 负债重点项目 | 柱状图及明细 | 9–13 |
| 所有者权益 | 折线图及明细 | 14–17 |
| 利润表概览 | 折线图，不是柱状图 | 18 |
| 收入、成本 | 柱状图及明细 | 19–28 |
| 利润指标说明 | 文本/表格 | 29–31 |
| 财务指标 | squarify 矩形树图及指标表，不是雷达图 | 32–34 |
| 总结、附表、结束 | 文本与可编辑表格 | 35–39 |

采用 PNG 插图方向，并复用工程已有 Qt 原生绘图路线：从原 PPT 章节得到中间数据，以 QPainter 生成 PNG，再调用原模板编辑器。无需产品 Python、无头浏览器或新 Office 图表模块。它并非 ECharts JSON 的通用截图器；HTML/PPT 各自保持原图形种类。原版 Matplotlib/python-pptx 仅作为本地测试对照工具。原版图像与候选的外观仍须独立核对，不能把两边插入同一张图片的组装一致当成绘图等价。

## 已实现

`HistoricalFinancialAssetsChapter`：

- Build：原版资产名称白名单、原顺序和反序图例/数据；忽略期末负值及双零非存货，保留双零存货；元转换万元，沿用原格式化；复用原 CWTJ_ZB 说明函数与 CWTJ_MS 措辞。没有改规则或随机生产行为。
- 1–4 项填充原卡片的八个占位符；5 项及以上填充原两列表格，保留原行高和原条件删页。
- Render：透明 PNG、双系列横向条形图、主题文字色、两期金额及单位；长标签/密集图表不足时明确失败，输出不交付半成图片。
- AppendImage：原页面、坐标、高度和 PNG 比例，使用 PR #62 的 Writer 放入原模板。文字及表格仍可编辑，图表是图片。
- 此模块通过独立 `.pri` 和测试程序构建，**未切换产品财务报告入口**。

## 实际验证

| 项目 | 本地结果 |
| --- | --- |
| Qt 5.9 / MinGW 5.3 独立章节程序 | 编译、链接、运行通过 |
| 原版行为对照 | 400 组：0–9 项 × 元/万元 × 普通/零负值 × 2 种子 × 5 主题 |
| 原版对照维度 | 占位符内容、表格每个单元格、条件删页、图表系列名称/顺序/金额；候选使用本轮原版实际选中的颜色 |
| 随机控制 | 只生成 CWTJ_ZB、CWTJ_MS 的测试副本并控制 RNG；未修改生产源 |
| 图像生成 | 1–8 项的 320 组成功；0 项 40 组不生成图；9 项 40 组触发空间不足，暂未验收支持 |
| 无效数值 | 非有限数值失败且不改已传入的图表/编辑计划 |
| 五模板章节样例 | 每主题 1 份候选 + 1 份原版组装对照，各 2 个可见页面（封面、5 项资产章节） |
| 真实原版 helper 组装 | 10 页对照全部通过：可编辑 XML、页序、图片坐标及相同 PNG 字节 |
| WPS 实际打开 | 10 份文件各 2 页，导出 20 张；同 PNG 的 10 对页面像素一致 |
| 人工图像检查 | 五套候选全部 10 页已查看；文字和表格落在页面内，金额/零负值可见 |
| 包结构 | tests/pptx-package-contract.py --package-only：10 个成品包及 5 份输出资源模板通过 |
| 检查器回归 | 无 HTML 可做纯包检查；严格模式仍拒绝不合要求的章节包；损坏内部关系必失败 |
| 静态 | header-syntax 与 diff whitespace 通过 |

模板编辑器保留未引用的原 slide XML 部件以保持资源完整，故包内 40 个 slide XML 不等于可见页数；实际 presentation manifest/WPS 都是 2 页。检查器输出已明确称为 `slide XML parts`。

## 未通过与下一步

- 已独立生成五张原版 Matplotlib PNG。Qt 候选的边距、图例、字体和轴刻度排版尚未建立合格的原图差分，**不能声称原图外观等价**。
- dark 随机浅色柱上的负数标注对比度偏低。原色和原标注语义保持，需另行核对原版并修正显示方案。
- 9 项密集图形、长科目和长说明的完整排版/分页仍待补，不缩小字号或省略项目冒充通过。
- 1–4 项及6–9项已做数据/指令对照，尚未逐主题实际保存并阅读所有版式分支；本轮五个可视样例只覆盖5项表格分支。
- 财务负债明细、偿债雷达、权益、收入/成本、利润指标、财务树图及完整组合器继续开放；已有概览、附表和总结实现不重复建设。
- 本机 COM 提供者为 WPS。PATH 和常见安装路径未找到 Office/LibreOffice，本次不声称完成用户指定的 Office/LibreOffice 逐页验收。
- 未生成“完整五套财务报告”，不关闭 Issue #13。五份文件明确是章节验收样例，产品默认入口不变。

## 包检查器修正说明

此前 `--package-only` 仍无条件读取同名 HTML，并把合法的模板出血负坐标视为无效包。现在只有严格模式读取 HTML/做覆盖和非负坐标断言。纯包模式仍解析坐标整数、全部 XML/ZIP CRC、内部关系、表格及原生图表结构，不表示视觉或 HTML/PPTX 等价通过；严格模式原有断言保留。

## 复跑

```powershell
python tests/prepare-financial-assets-oracle.py build/financial-assets-test
# 在该 build 目录运行 qmake ../../tests/native-ppt-financial-assets.pro 和 mingw32-make
native-ppt-financial-assets.exe <原模板目录> <样例目录>
python tests/native-ppt-financial-assets-oracle.py <样例目录>
python tests/pptx-package-contract.py <样例目录> --package-only
python tests/pptx-package-only-regression.py <任一候选章节.pptx>
powershell -ExecutionPolicy Bypass -File tests/native-ppt-financial-assets-visual.ps1 -Root <样例目录> -Visual <图像目录>
```

私有产物目录：`build/financial-assets-cases/`、`build/financial-assets-visual/`、`build/financial-assets-test/`。样例和原模板不提交 Git。
