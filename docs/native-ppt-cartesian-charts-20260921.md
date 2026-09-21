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
- 未完成全部 90 张图片人工审阅。下文新增五套财务模板的三页插图检查；十套完整报告仍未验收。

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

继续校准三图布局并处理原版已有遮挡问题；三页业务正文仍须适配。其余财务图型、税务图型、完整业务章节、产品导出入口、HTML/PPTX 内容对照和完整十套模板视觉验收仍未完成。本阶段不能关闭 Issue #13。

## 追加：实际模板插图验证

新增 `AppendOverviewImage`，将三图写入原财务模板第 2、8、19 页，沿用原版固定高度和实际 PNG 宽高比。只追加图片操作；解码失败不改调用方计划。模板中的分析正文占位符有意保留以隔离插图检查，**这些三页样例不是可交付业务报告**。

对照暴露了两个换算细节：Qt 将 `2.94` 解析成 double 后截断到 EMU 会少 1；`1.245` 在原编译路径和内联常量折叠路径出现不同两位小数结果。最终直接采用原 `InsertPng` 实际输出的厘米百分位：柱图 `(2.94,3.04,10.08)`，折线 `(1.24,3.24,14.94)`，整数转 EMU；不以宽松误差阈值绕过检查。

Qt 5.9 / MinGW 实际编译 `tests/native-ppt-chart-slides.pro` 并生成 60 份候选；用原 `InsertPng`/`DeletePage` 生成程序，现有 python-pptx 实际生成 60 份原版参考。6 输入 × 5 主题分别执行同图定位组和 Qt 图候选组：

- 30 对同图文件：插图位置、宽高、媒体字节、模板文字和三页顺序检查通过。
- 30 对候选文件：实际 Qt 图片、原版位置/高度、模板文字和三页顺序检查通过；宽度由候选图片比例决定，不要求等同原版不同尺寸图片。
- 五主题普通输入及商业主题负值输入，经 PowerPoint 实际渲染 54 页；18 对同图页面的 1280×720 像素完全相同。其余 18 页是 Qt 图候选，未声称像素等价。
- 已查看商业主题资产图、暗色主题利润图、商业主题负值利润图。图片在模板内可见，透明背景正确；暗色随机红字对比度、负值图例遮挡与底部标注靠近坐标轴仍需后续处理。各页数字 `1`–`4` 是未适配的正文占位符，不误报为正文已恢复。

复跑（先完成前述图表参考生成）：

```text
qmake ../../tests/native-ppt-chart-slides.pro
mingw32-make -j4
release/native-ppt-chart-slides.exe <原模板目录> ../chart-reviewed ../chart-slides
<existing-oracle-python> -I -X utf8 build/chart-slides/oracle.py
python tests/native-ppt-chart-slides-package.py build/chart-slides
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-chart-slides-visual.ps1 -ReportDirectory build/chart-slides -OutputDirectory build/chart-slides-visual
python tests/native-ppt-chart-slides-pixels.py build/chart-slides-visual
```

前两条在独立构建目录运行，后三类脚本在仓库根目录运行。原模板、报告和渲染图不提交。
