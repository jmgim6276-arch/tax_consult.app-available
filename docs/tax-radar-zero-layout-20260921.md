# 税务 PPT 雷达图零值布局修正

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #27 的 `9786aad0769c4cbc9bccdbcb96c841d49ce09e58`。这是原版复用路径的显示修正，不作为未修改原版的等价证明，也不表示原生雷达绘制完成。

## 问题与修正边界

`GenEnding_RadarPng` 虽声明每维满分 10，但没有应用该标尺。全零时自动范围为约 `[-0.055, 0.055]`，标签仍在半径 0.3；六维图片扩大到 1285×1114，七维扩大到 1224×1249。仅一项 0.1 分时也会扩大图片并产生 tight-layout 警告。此前原始证据保留在 `build/tax-charts-verified`，详见 [仪表与雷达模型记录](native-ppt-tax-gauge-20260921.md)。

本次将显示半径固定为 0 至 10.5：评分上限仍为 10，额外 0.5 仅供标签留白。低分标签沿各自维度放在 `max(2, 分数+0.3)`，避开中心；多边形顶点仍使用实际分数，标签内容不变。满分、混合值也使用同一标尺，因此各图可按相同半径比较。未改变分数、维度顺序、随机配色、主题分支、权重或税务规则。

这有意改变原版自动缩放及低值标注位置；低值标签的位置不表示其评分半径，应读取标注数字及多边形。尚未引入新的 Python 运行依赖：修改的是已有显式启用的旧运行环境路径；默认原生路径仍待独立接入。

## 实际验证

- 新增 `tests/tax-radar-layout.py`，先对未修改的生成脚本执行，确认全零用例在固定评分标尺断言失败，捕获实际范围约 ±0.055。
- Qt 5.9 / MinGW 编译 `tests/native-ppt-tax-charts.pro` 成功；合成生成器运行成功，输出 60 组脚本及原生仪表/数据模型。
- 现有独立图表数据检查实际执行 120 个 Matplotlib 图表：仪表分数/指针、雷达各维分数/顺序/颜色仍与原生模型一致。
- 新布局检查实际执行 60 个雷达图（五主题 × 六/七维 × 全零、满分、混合、等值低分、单项极小值、舍入满分），全部通过：固定显示范围、分数不变、数值标签无两两相交、无画布越界、无布局警告。输出宽不超过 650、高不超过 550。
- 人工查看白底六维全零、暗黑七维极小值、白底七维混合值 PNG，确认中心数字可辨、图形未被放大撑出图片。此次未运行 PowerPoint 逐页验收，不将 PNG 检查等同于完整报告验收。

最终证据目录为 `build/tax-radar-layout`，自动记录为其中 `radar-layout-evidence.json`；编译、布局、数据日志分别为 `build/tax-radar-build.log`、`build/tax-radar-layout.log`、`build/tax-radar-data.log`。生成图片和私有运行环境不提交。

## 复跑

在 `build/tax-charts-test` 用 qmake 配置 `../../tests/native-ppt-tax-charts.pro` 后编译，在仓库根运行：

```text
build/tax-charts-test/release/native-ppt-tax-charts.exe build/tax-radar-layout
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-charts-oracle.py build/tax-radar-layout
<existing-oracle-python> -I -X utf8 tests/tax-radar-layout.py build/tax-radar-layout
```

下一步为原生雷达绘制及实际 PPT 页面接入；四项主线缺口仍未关闭。
