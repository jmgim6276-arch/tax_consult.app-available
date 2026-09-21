# 税务 PPT 资产图文章节候选

本页保留 PR #52 的对照与失败基线。后续长金额概览已增加[宽表布局](tax-assets-wide-amounts-20260921.md)，2026-09-22 又完成[分组图表及遮挡修复](tax-assets-grouped-charts-20260922.md)：同一 240 组输入生成 400 张分组图，文字相交和点/线遮挡检查通过。本文截图数量、失败记录及旧复跑命令对应 PR #52 提交，不代表后续修复仍失败，也不代表整份报告已验收。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #51，基线 `e8eb3bc3fa7ddde48e937946432e6cb046a5cc65`。

## 实现范围

`HistoricalTaxAssetsChart` 提供图表模型、Qt PNG 绘制及资产整章组合接口。复用已适配的十五项资产取数、固定资产别名回退、万元换算、风险明细与概览分页。正文模型单独保留原始期间短名，避免把表头的“余额(万元)”错误拼进图表标签。

柱状图与折线图按原版轮换；一个资产科目仍允许折线图，不沿用权益图表的单科目强制柱状规则。保留两期顺序、原随机配色、700×600 逻辑画布、柱宽 0.25、折线宽 3.5 pt、8 pt 圆点和 1 pt 描边，以及金额标签原有格式/偏移。资产图表自身的原版零值标注行为未静默改变。

原第 61 页插入 `zc.png`，沿用原坐标换算和 520 高度参数。概览续页保留同一完整资产图及各自的五项明细，图片关系与内容由分页编辑器承接。原生路径没有 Python 依赖；测试运行原版 Matplotlib 程序作为对照。没有修改财务 HTML、规则、评分或产品导出默认入口。

## 验收边界

Qt 5.9 / MinGW 已实际构建并运行。六种科目数（1/2/5/6/10/15）×四种金额状态×柱/线×五主题，共 **240 组**，覆盖元/万元、正负数、恒定序列及显示时舍入为零的正负数。原版实际生成的图形类型与配色被固定用于候选对照；规则措辞另以受控随机数复现。

实际 Matplotlib 240 组数据、标签、配色、单位及刻度一致；**480 对章节/同图对照文件**通过正文 XML、图片位置/高度及续页媒体核对；绘图区最大坐标差异 **0.8125 px**，十张恒定折线光栅检查通过。Qt 重绘 240 张 PNG 字节完全一致，金额标签包围盒从实际绘制过程采集。自动轮换、空章、非法输入保留输出检查通过。

WPS 演示（Kingsoft COM，非 Microsoft PowerPoint）导出 **120 张概览页面**，**40 对同 PNG 页面像素一致**；已直接查看单科目、舍入零值及十五科目原版/候选页面。真实 Qt 与 Matplotlib 光栅差异未被归一化为通过。

科目较多时，原版横轴长名称和金额标签存在重叠，候选保留该行为。本阶段独立失败门槛 `tests/tax-assets-chart-readability.py` **实际返回 1**：105 组出现标签框交叠，共 4,815 对记录，其中原版金额 1,780、原版科目 1,520、原生金额 1,515。原生科目框尚未自动统计，已在实际页面确认重叠，不能把统计缺失解释为零。包围盒相交超过双轴 2 px 是定位证据，并不等于独立缺陷数；金额框与科目框的统计范围也不能相互替代。

另在十五项正负数页面确认：变动金额如 `-3,190.00` 的负号可单独换行；单科目折线金额标注沿用原偏移，位于图形两侧而非点位附近。这些可读性疑点连同金额标签压线、舍入零值标注继续独立修复。没有因与原版一致而宣布通过。

资产图表可读性修复、Qt/Matplotlib 字体与透明边距细微差异、极端数值、Microsoft PowerPoint、完整报告入口及跨格式验收仍待完成。本候选保持草稿，六项报告主线仍为两项关闭、四项未完成。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets-chart.pro
mingw32-make -j4
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../native-tax-assets-charts
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../native-tax-assets-charts --bounds-only
cd ../..
python tests/native-ppt-tax-assets-chart-oracle.py build/native-tax-assets-charts <private-template-directory>
python tests/tax-assets-chart-readability.py build/native-tax-assets-charts
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-chart-visual.ps1 -ReportDirectory build/native-tax-assets-charts -OutputDirectory build/native-tax-assets-charts-visual
python tests/native-ppt-tax-assets-chart-pixels.py build/native-tax-assets-charts-visual
```

可读性命令当前预期失败。`--bounds-only` 从已生成模型重绘并确认 PNG 未改变，再记录实际标注边界；`--guards-only` 只运行轮换、空章和失败保留检查，两者都不能代替完整 240 组矩阵。私有模板、测试成品、PNG 与 JSON 保留在忽略的 `build/`，不提交 Git。
