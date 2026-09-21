# 原生税负率图表及整章候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #34 的 `0cf45ed6de209fe3f28018d53877f03d9e8f7f05`，沿用已单独说明的[百分比单位修正](tax-rate-percent-axis-20260921.md)。本阶段补上税负率文字候选的图表，并提供报告生成器可调用的整章组合入口；完整税务报告及产品入口仍未完成。

## 实现

`HistoricalTaxRateChart::Build` 读取上一层已经选定期间并计算的 `HistoricalTaxRates`，形成企业指标/行业均值两组柱状图。分类顺序、三/四指标分支、四个随机颜色及均值 0.4 透明度、百分比舍入、柱顶标注和图题沿用原 `GenSFLPng`。均值调用现有 `SWTJ_ZB` 参考函数，不重算评分或另建税务规则。

绘制复用 `HistoricalPresentationCharts` 的 Qt 画布，新增轴标题、标题/标注字号与坐标区顶部参数。默认值保持此前财务图设置。税负率图保持 1200×420 名义画布、百分比轴、原字号及原标题间距；图像仍为透明 PNG。

`Append` 使用原 `InsertPng(80,315,409)` 换算后的厘米位置及高度：1.99、7.84、10.18，宽度按实际图像比例计算。`AppendChapter` 一次组合概览文字、分项结论、图表和风险页；全部成功后才加入调用者计划。零收入保留原版省略整章行为。无效数据、配色或 PNG 失败时保留先前计划，图表错误不会留下半章文字。

只在对照测试中使用 Python/Matplotlib/python-pptx；原生生成及整章组合不执行外部进程。生产随机选色与措辞保留，测试从原绘图程序读取同一组配色，并控制测试副本的措辞随机种子。

## 验收方法及证据

- Qt 5.9 / MinGW 编译。七种数值状态 × 三/四指标 × 五主题，共 70 份整章候选，涵盖正常、零指标、负毛利/税费、100% 毛利、接近零正数、高费用和接近零负数。原生文件通过实际 `AppendChapter` 接口生成，不仅测试分散辅助函数。
- 执行原版实际 Matplotlib 程序，比较两组柱值、颜色、透明度、分类、全部标注、图题、轴单位及纵轴范围。坐标区四个边界按原版实际坐标检查，容许不同字体度量产生不超过 2 个名义像素的差异；此阈值不等于整张图片像素等价。
- 每组生成原版 PNG 参考及同一 Qt PNG 的原版插图参考，共 140 对候选/参考。移除各自唯一新增的图表图片节点后，剩余可见页面完整 XML 保持一致；同时比较实际图表位置、高度。同图参考额外要求图像字节、位置、宽高完全相同。原生候选与实际原版图片必须不同，避免误把原图片充作原生生成。
- 读取已有 `build/chart-layout-final` 的 90 份财务图模型，用新增参数的默认值重新渲染，PNG 字节与已有证据逐一比较。该检查验证共享绘图器默认行为，不重跑随机配色后假称图片一致。
- 失败及零收入检查验证调用者原有计划保持、零收入无图片；新增非有限字号检查保留之前 PNG。

初次配色对照发现测试还原 RGB 小数时走 Qt 5.9 `fromRgbF` 的 16 位通道路径，转回十六进制出现一个色阶偏差。已改测试为按原三位小数直接恢复 8 位通道，没有放宽配色断言或修改生产随机调色。初始坐标顶部偏差约 3.78 像素，已按原标题 20 pt 间距调整后复核。

最终上述 70 组图表、140 对文件、90 张财务 PNG 字节回归和失败边界检查均已运行通过；坐标区最大差异约 1.68 个名义像素。追加接近零负数样例后，舍入标注也与原版一致。

WPS 演示渲染普通四指标、负数三指标、高费用四指标在五套主题中的概览，共 45 张原生/原版/同图参考截图；15 对同图插入页面像素一致。人工查看普通商业主题的原生/原版、暗黑负数的原生/原版及白色高费用页，正文、单位、图表和标注均存在，未发现裁切。实际提供者在 `visual-renderer.json` 中记录，不能称为 Microsoft PowerPoint 验收。

**本项保持草稿。** Qt 与 Agg 的字体及透明边距仍有细微差异，本批 70 张 Qt PNG 为 1192×412，原版为 1189×409；以相同高度插入 PPT 后，宽度存在可见但较小的差异。没有通过拉伸、替换原图或忽略图片来宣称逐像素一致。暗黑负柱的浅色文字在浅色柱内对比度偏弱，原版也存在，应在完整视觉核准中单列考虑，未静默更换原随机配色。原生图形的完整视觉等价、更多极端数据与完整产品接入继续待验收。

证据目录为 `build/native-tax-rate-chart`、`build/native-tax-rate-chart-visual`，构建日志 `build/native-tax-rate-chart-build.log`，对照日志 `build/native-tax-rate-chart-oracle.log`。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-rate-chart-test
# 在 build/native-tax-rate-chart-test 中：
qmake ../../tests/native-ppt-tax-rate-chart.pro
mingw32-make -j4
# 回仓库根目录：
build/native-tax-rate-chart-test/release/native-ppt-tax-rate-chart.exe <templates> build/native-tax-rate-chart
build/native-tax-rate-chart-test/release/native-ppt-tax-rate-chart.exe --financial-defaults build/chart-layout-final
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-rate-chart-oracle.py build/native-tax-rate-chart <templates>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-rate-chart-visual.ps1 -ReportDirectory build/native-tax-rate-chart -OutputDirectory build/native-tax-rate-chart-visual
<existing-oracle-python> tests/native-ppt-tax-rate-chart-pixels.py build/native-tax-rate-chart-visual
```

必须等待样例生成、原版对照完成后再渲染。财务默认图回归所需的已有模型与 PNG 按此前[财务图表记录](native-ppt-chart-layout-20260921.md)产生，不允许用当前渲染器覆盖基准后自证通过。私有模板、运行环境及生成报告/图片不提交。

完整税务其他板块、完整原生财务报告、HTML/PPTX 全内容对照、十套完整报告逐页及 Microsoft PowerPoint 兼容性仍未完成，Issue #13 保持开放。
