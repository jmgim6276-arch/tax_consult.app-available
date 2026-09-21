# 原生税务雷达图与评分页候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，基线为 PR #28 的 `430ed9a9da23e172b27d68e77442e1aa9e9f5fae`。本阶段接通原生雷达图片和汇总页组合测试，尚未切换完整税务 PPT 产品入口，不关闭四项主线缺口。

## 实现与对照边界

`HistoricalTaxPresentationCharts::Radar` 使用 Qt 绘制透明 PNG，沿用六/七维顺序、10 分制数据、固定/随机颜色、填充透明度、线宽、圆形网格和数字。图层顺序为填充、网格、数据线、外框、文字。显示标尺与低分标签位置依照 [独立修正记录](tax-radar-zero-layout-20260921.md)，不能称作与未修正原版完全一致。

原版修正后固定文字、Microsoft YaHei 和 600×500 画布的六/七维布局分别冻结为两套圆心、半径；径向标题中心距圆周约 19.444 名义像素。Qt 使用相同字体，最终按实际文字边界裁图并留 10 像素空白，编码 100 DPI。字体栅格化仍与 Matplotlib 有差异：比较尺寸检查允许最多 5 像素宽高差，此容差不用于分数、主题、章节或位置数值，不是像素等价阈值。字体替代环境未验收。

`AppendRadar` 把六维放在原 slide102、七维放在原 slide103：x 为 1.12cm，y 分别为 5.48/5.23cm，高度分别为 10.71/11.95cm，宽度保留各 PNG 实际比例。模型非法、非有限或超出 0–10 的数据、错误图片都明确失败且不覆盖旧输出。

评分页合成测试现从图表样例 `input.json` 取分项数据，同时用于原版和原生正文/评分条，避免拿不同分数的图与文字拼接。两套图片分别插入原版与原生文件，正文和评分条仍为可编辑原模板对象。

## 验证与证据

- Qt 5.9 / MinGW 编译与运行 `native-ppt-tax-charts`、`native-ppt-tax-summary`。覆盖五主题、六/七维、六类合成状态；包括空模型、负数、超上限、NaN、坏图片不覆盖旧结果。
- 120 个实际参考图表的数据检查：评分、指针、雷达数据/顺序/颜色不变。
- 60 对 PNG 检查：透明通道、100 DPI、边缘留白、尺寸差范围；60 组参考布局检查覆盖零/极小值数字不重叠及不越界。
- 60 对含仪表和雷达的两页文件：去除新增图片后整页 XML 内容一致；两个图的 x/y、高度一致；媒体字节正确且宽度分别保持自身 PNG 比例。雷达宽度可以随实际文字裁图略有差异，不把它归为完全相同几何。
- 60 张 WPS 演示页面渲染：五主题 × 全零六维/极小七维/满分七维 × 原版/原生 × 两页。查看五套主题评分页并排图及商业主题极小值原尺寸页面；正文、评分条与图表未见错位或裁切。细微字体差异保留为待验收，不声称像素一致。

最终图表证据目录为 `build/native-radar-final`，PPT 文件为 `build/native-radar-final-slides`，视觉输出为 `build/native-radar-final-visual`。`radar-image-evidence.json`、`radar-layout-evidence.json` 和 `visual-renderer.json` 分别保存图片、布局及软件来源。中间候选位于 `build/native-radar` / `native-radar-slides` / `native-radar-visual`，不替代最终版本。

## 视觉工具来源更正

本机的 `PowerPoint.Application` ProgID 在 32 位 COM 注册中指向 Kingsoft WPS 的 `wpp.exe /Automation`，运行进程也确认为 WPS。因此本轮证据属于 **WPS 演示渲染**，不是 Microsoft PowerPoint 验收。

此前记录中仅因使用该 ProgID 而写作“PowerPoint”的图片证据，不能据此证明 Microsoft PowerPoint 兼容性；需补查各次实际渲染软件，无法补查的保留为“COM 演示程序，具体提供者未记录”。原有 XML/数据差分和实际截图仍有效，但不能扩大软件兼容性结论。`tests/native-ppt-tax-summary-visual.ps1` 已加入两种注册视图的实际服务端记录，完成信息改为 COM 演示页面。

首次批量绘制留下 8 页后 COM 调用停滞；进一步检查发现 WPS 自动化进程仍在、调用被拒绝。停止本任务的残留无窗口自动化进程后补跑成功，并重新完整运行带来源记录的脚本。没有把超时当作验收通过。

## 复跑

分别在独立构建目录 qmake 并编译 `tests/native-ppt-tax-charts.pro`、`tests/native-ppt-tax-summary.pro`。仓库根按以下依赖顺序运行；原版实际图片生成完毕后再生成 PPT，避免旧图片和新随机颜色混用：

```text
build/tax-charts-test/release/native-ppt-tax-charts.exe build/native-radar-final
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-charts-oracle.py build/native-radar-final
<existing-oracle-python> -I -X utf8 tests/tax-radar-layout.py build/native-radar-final
python tests/native-ppt-tax-radar-images.py build/native-radar-final
build/tax-summary-test/release/native-ppt-tax-summary.exe <templates> build/native-radar-final-slides build/native-radar-final
<existing-oracle-python> -I -X utf8 build/native-radar-final-slides/oracle.py
python tests/native-ppt-tax-gauge-package.py build/native-radar-final-slides build/native-radar-final
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-summary-visual.ps1 -ReportDirectory build/native-radar-final-slides -OutputDirectory build/native-radar-final-visual
```

Python、Matplotlib、python-pptx、Pillow 和 WPS 仅用于参考/验收，本次原生图片和模板写入没有新增这些运行依赖。完整业务章节、完整跨格式核对、十套完整报告逐页检查及 Microsoft PowerPoint 兼容性仍待完成。
