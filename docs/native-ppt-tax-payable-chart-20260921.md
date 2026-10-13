# 应交税费原生双面板图表候选

关联 [报告恢复 #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基于文字章节 PR #37、`2ef2e90791343ec9f297272f3f647eb01caeea04`；其两项 Source checks 已通过。本阶段保持草稿，未切换产品入口。

## 实现

新增 `HistoricalTaxPayableChart`，按原 `GenYJSFPng` 建立双面板数据并用 Qt 绘制透明 PNG：

- 左侧一项应交税费，期初/期末两组，柱宽 0.15；右侧收入、附加、所得税费用三项，柱宽 0.35。累计期间右侧只保留累计组，并保留原版偏左的柱位置。
- 两侧独立判断元/万阈值，保留原版资产负债表单位标记及“应交税金”回退。所有序列沿用原版两位小数序列化；保留原版左右不同的千分位、单位标题、图例和粗体标注。
- 原 1300×450 画布、1:1.5 坐标区比例、暗黑坐标颜色、原四随机颜色；显式 palette 供同输入验证，默认仍调用原随机配色函数。
- `AppendChapter` 组合金额卡片、说明、风险页和图表，原第 75 页插图位置为 1.94/7.72 cm、高 10.21 cm。各步骤失败不写入调用方计划，空章删除 75–87 页。

此模块不修改共用财务绘图器或已完成 HTML，不引入 Python 生产依赖。Python 只用于运行本地原版对照和检查。

## 验证

Qt 5.9 / MinGW GCC 5.3 构建并运行实际章节接口。8 类输入 × 累计/普通期间 × 五主题，共 **80 组图文章节候选**。覆盖元/万元、零、正负混合、全负值、小负数与大正数并存、99.99/100/100.01 单位边界、旧科目名和累计单序列。空章、NaN、无效配色、无效序列以及失败保留原计划/PNG/布局的检查通过。

独立执行原版生成的 Matplotlib 程序，取得两个真实坐标轴对象，逐项核对标题、分类、图例、序列数值、颜色、金额标注及纵轴范围。80 组通过；两个坐标区域位置/尺寸逐项偏差均小于 2 个名义像素，实测最大 **0.78750000004**。

每组同时生成实际原版图片的 PPT 和使用同一 Qt 图片的原版指令 PPT，共 **160 对章节文件**。除各自插入图片外的整页正文/布局 XML 一致；图片位置、高度一致；同图分支图片字节和全部插入几何一致。原版与 Qt 图片独立生成，未把两者视为像素相同。

五主题、三组代表输入，WPS 渲染 **45 张概览**。15 对同图页面像素一致；原版 Matplotlib 与 Qt 图表另作人工对照。查看商业累计页面前后、暗黑极小负数页面前后、简洁全零累计面板。记录真实 COM 提供者，不能据此声称 Microsoft PowerPoint 验证通过。

## 已发现的差异与未决项

- 初次对照发现 Matplotlib 对零基线有 `1e-5 * max(abs(lo), abs(hi), span)` 容差。例如 -0.01 与 10000 同图，原版下界为 0，候选最初为 -500.0105。现按真实原版行为恢复下界，数值和负金额标注保持不变。极小负数柱体可能被裁剪，这是原版已有显示疑点，后续如修正须独立记录，不能把保留它当成可读性已验收。
- 实际页面检查发现纵轴标题按基线定位使透明 PNG 边界扩大，导致两侧图表横向偏移；已改为按字形可见边界定位，并重新生成和验证。
- 二行图例最初行高过大，遮住柱顶金额末尾；改为原版 borderaxespad、borderpad、labelspacing 与实际文字高度，重新渲染检查金额可见性。
- 字体栅格、线条、图例及透明裁剪仍存在细微差异；图表视觉等价尚未通过。没有拉伸图片或跳过正文来宣称一致。
- 完整税务各业务章节与产品入口、财务完整接入、完整 HTML/PPTX 对照、十套完整报告视觉验收仍未完成。四项主线状态不变。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-payable-chart.pro
mingw32-make -j4
release/native-ppt-tax-payable-chart.exe <private-template-directory> ../native-tax-payable-chart
cd ../..
python tests/native-ppt-tax-payable-chart-oracle.py build/native-tax-payable-chart <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-payable-chart-visual.ps1 -ReportDirectory build/native-tax-payable-chart -OutputDirectory build/native-tax-payable-chart-visual
python tests/native-ppt-tax-payable-chart-pixels.py build/native-tax-payable-chart-visual
```

使用已配置 Qt/MinGW PATH 和既有 Matplotlib/python-pptx/Pillow QA 环境。`native.json` 保存候选数据和布局；`original.json` 保存真实原版图表数据；`layout-differences.json` 保存全部坐标差异。私有模板、合成报告、图片和测试副本留在忽略的 build 目录，不入库。
