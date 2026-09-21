# 原生财务概览图：数据基线与绘制候选

关联需求：[报告恢复 Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。
依赖 [PR #22](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/22)，起点 `abb5d303868fe628680f8c348fc2cd22ee18fffb`。

本阶段状态：**数据对照通过，图片外观仍有差异，草稿交付**。不切换产品入口，不将原生财务 PPT、税务 PPT 或十套模板完整验收标为完成。

## 实现范围

新增 `HistoricalPresentationCharts`，分开构造渲染无关的双系列模型和 Qt 透明 PNG。第一批覆盖原版财务的三张概览图：

| 原版函数 | 类型 | 数据 |
|---|---|---|
| `GenZCFZB_zzcbh_png` | 分组柱状图 | 资产、流动资产、非流动资产，期初/期末 |
| `GenZCFZB_zfzbh_png` | 分组柱状图 | 负债、流动负债、非流动负债，期初/期末 |
| `GenLRB_whole_png` | 双折线图 | 收入、成本、营业利润、利润总额、净利润，上期/本期 |

沿用原版单位转换、两位小数数据、名称处理、零值触发的别名/差额回填和随机色板。测试显式传入原版实际选择的颜色，实现同次随机选择对照；不替换产品随机算法，也不将原版零值回填称为“缺项与真实零已解决”。规则引擎和评分未改。

Qt 绘制不启动 Python、Office、浏览器或其他进程。独立 `.pri` 尚未加入产品导出链路。现有 Python/Matplotlib 仅执行可信合成原版程序作为测试参考，Pillow 仅用于图片检查和本地对照页。

## 实际验证

2026-09-21，Qt 5.9 / MinGW GCC 5.3 编译 `tests/native-ppt-charts.pro` 并运行通过：6 组合成数据 × 5 个 PPT 主题 × 3 图，共 90 个候选。样例覆盖元/万元、普通金额、全零、负数、正负混合、大跨度及资产/负债别名回填。无效非有限金额和无效绘制模型检查通过，失败保留调用方先前输出。

`tests/native-ppt-charts-oracle.py` 实际执行原版发出的 Matplotlib 程序，并读取绘图对象；90 组的分类、标题、单位、名义尺寸、系列数值、颜色、标注文本、图例名和标注偏移全部一致。此检查对照的是原版实际绘图对象与候选模型，**不证明候选 PNG 的坐标和外观相同**。

`tests/native-ppt-charts-images.py` 检查 90 对真实 PNG：可解码、透明通道、100 DPI、可见内容与图像边界之间有留白，全部通过。输出 `image-evidence.json` 与 `comparison.html`；后者使用白色/暗色审阅背景，原报告 PNG 仍透明。

实际查看普通折线原版/候选、暗色资产柱状图、全零柱状图、负值折线原版/候选。最初候选的刻度选择、绘图区位置和末端文字裁切经对照修正。当前仍发现：

- 字体度量、留白、图例尺寸及标注基线与原版不同，不能宣称像素一致或外观验收通过。
- 负值折线中原版图例已遮挡末端标注；候选也有遮挡且程度不同。需要单列显示问题核准，不能静默更改原版再称完全恢复。
- 未完成全部 90 张图片人工审阅，未将图片放入十套模板检查实际幻灯片缩放。

原版完整代码、模板、生成图片、参考程序和对照页留在本地 `build/chart-reviewed/`，不提交 Git。

## 复跑

先把 Qt 和 MinGW 的 `bin` 加入 `PATH`，在独立构建目录运行：

```powershell
qmake ../../tests/native-ppt-charts.pro
mingw32-make -j4
./release/native-ppt-charts.exe ../chart-reviewed
```

在仓库根目录，用已有原版环境的 Python（含 Matplotlib）执行参考，再用有 Pillow 的测试 Python 生成对照页：

```text
<existing-oracle-python> -I -X utf8 tests/native-ppt-charts-oracle.py build/chart-reviewed
python tests/native-ppt-charts-images.py build/chart-reviewed
```

## 后续验收门槛

继续校准三图布局并记录原版已有遮挡问题；随后接入实际原版幻灯片并核对缩放、位置与暗色背景。其余财务图型、税务图型、完整业务章节、产品导出入口、HTML/PPTX 内容对照和完整十套模板视觉验收仍未完成。本阶段不能关闭 Issue #13。
