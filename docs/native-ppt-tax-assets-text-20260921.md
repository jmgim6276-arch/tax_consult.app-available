# 税务 PPT 资产正文候选与长表验收发现

本页保留 PR #50 的失败基线。后续已修复概览长表分页，当前结果与复跑方法见[资产概览分页验收](tax-assets-pagination-20260921.md)；以下原命令及数量对应修复前提交，不作为当前断言。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，基线 PR #49 `207a5afc698791e10fc1fc8103125b30fccc8378`。

## 交付范围

新增 `HistoricalTaxAssetsChapter::BuildText`，适配原 `GenZCPng` 取数和 `GenZC` 正文计划。原始页 61 为概览，62–64 为资产风险明细，65–74 为风险结论候选页。

- 15 类资产按原顺序取数，期初期末均为零时省略。固定资产逐期使用“固定资产→固定资产账面价值→固定资产合计→固定资产净额”回退，保留原版非零优先级。
- 概览保留期初、期末、变动金额和幅度，元输入换算万元；正变动金额带 `+`。
- 各项说明与风险结论继续调用 `SWTJ_ZB`。明细不超过五项时一页；六至八项按四项分第一页；更多时每页最多五项，最多三页。风险结论复用既有双无风险模板选择机制。
- 期初为零时概览幅度为 `--`，说明明细按原版显示 `+100%` 或 `-100%`；这是原版展示差异，本阶段未静默统一。
- 非有限资产金额失败时不覆盖调用者原结果/计划。没有修改规则、评分或旧模板。

**图表尚未插入，产品导出入口未切换。** 本阶段是正文候选，不能据此宣布资产整章完成。

## 已通过的对照

Qt 5.9 / MinGW 实际构建并运行。0–15 项 × 十类输入 × 元/万元 × 四个受控种子，共 **1,280 组**，覆盖正负数、零期初/期末、不变金额、单科目、固定资产别名/优先级及零收入。

实际执行原版指令后，**17,520 行表格内容、表头、行高、字号、条件删页与正文**一致；**80 对五主题章节文件**整页 XML 一致。本矩阵没有触发额外风险续页，不扩张续页验证结论。

WPS 实际导出 **300 张页面，150 对原版/候选像素一致**。这证明复现程度，不代表页面内容都可读。

## 未通过：资产概览长表越界

`tests/tax-assets-table-bounds.py` 对十五项资产的五主题原版/候选共十份文件实际检查，**十张概览表均越界，程序返回 1**。16 行（含表头）的表底为 8,956,040 EMU，页面高度仅 6,858,000 EMU。

实际查看暗黑十五项概览，底部多项资产被裁切；同一章的第一页风险明细可见，但不能借此替代概览完整性。概览长表需要独立分页/布局修复，不能以原版也裁切为验收通过依据。保留此失败检查作为后续修复的红灯基线。

五主题完整可读性、资产图表、全部随机说明长度、Microsoft PowerPoint、完整报告与跨格式核对继续待验收。四项报告级主线不关闭。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets.pro
mingw32-make -j4
release/native-ppt-tax-assets.exe <private-template-directory> ../native-tax-assets
cd ../..
python tests/native-ppt-tax-assets-oracle.py build/native-tax-assets <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-visual.ps1 -ReportDirectory build/native-tax-assets -OutputDirectory build/native-tax-assets-visual
python tests/native-ppt-tax-assets-pixels.py build/native-tax-assets-visual
python tests/tax-assets-table-bounds.py build/native-tax-assets
```

最后一条在 PR #50 基线预期失败；后续分页修复后预期通过。私有模板、生成文件、截图及边界 JSON 保存在忽略的 `build/`。原生候选不依赖 Python；原版对照与已授权的旧复用路径仍使用原运行环境。
