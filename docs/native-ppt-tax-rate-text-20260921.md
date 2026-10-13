# 原生税负率章节文字与指标候选

后续更新：本阶段发现的暗黑百分比轴误标金额，已独立[修复并验收](tax-rate-percent-axis-20260921.md)。下文“待处理”描述本阶段提交时的状态；原生图表仍未完成。

后续已补[原生图表及整章组合候选](native-ppt-tax-rate-chart-20260921.md)，数据及组合检查通过，完整视觉等价与产品入口继续待验收。下文图表区域为空仅指本阶段文字候选。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #32 的 `9aa5f5563fb94e2d02888fffd4b98e2e0c54956a`。本阶段把原 `GenSFLPng` 的输入计算和 `GenSFL` 的全部文字、条件选页适配为 Qt 模板操作，连接上一阶段共用风险结论页。**这是文字及指标候选，图表区域尚未填入；不切换产品入口，不代表完整章节或整份税务 PPT 已完成。**

## 保留的行为

`HistoricalTaxRateChapter::BuildText` 输出 `HistoricalTaxRates` 及模板操作计划。调用方传入同一财报、行业、纳税人类型、企业类型和地区；没有改写 `SWTJ_ZB` 规则、风险枚举、评分或原版随机措辞。

| 原模板零基页 | 内容及条件 |
| --- | --- |
| 1 / 2 | 指标概览、行业参考范围、计算说明、百分比；有可推导增值税税负率时选 2，否则选 1 |
| 3 / 4 | 毛利率、所得税税负率、费用率及可选增值税税负率的分项结论；与前页保持相同列数 |
| 5–13 | 原综合风险分支，调用已适配的 `RiskConclusion` 选择模板及填充建议 |

按 `bSQIsBNLJ` 选择累计或本期金额。仅在原城建税字段存在且纳税人类型为一般纳税人时推导增值税税负率，沿用原地区与小微分支。收入恰为零时沿用原版删除 1–13 页的行为，不填入人为零值；负收入仍按原版计算和展示。行业范围和结论来自原规则函数，百分比格式使用现有辅助函数，保留负零归一化。

新边界校验拒绝非有限收入/指标及无效地区；失败不修改此前计划或指标输出。这里的对照证明原版实现被保留，不构成税务规则、参考阈值或负收入业务意义已核准的结论。

## 已运行的检查

- Qt 5.9 / MinGW 编译并运行独立候选。
- 12 种合成数值状态 × 36 组期间/城建税字段/地区/企业类型组合 × 2 个受控措辞种子，共 864 组。数值状态覆盖本期或累计零收入、负收入、成本超过收入、低成本、负/零/高所得税费用及高费用；十种行业、一般/小规模类型、元/万元均在矩阵中出现，不声称所有维度全笛卡尔组合覆盖。
- 实际调用原 `GenSFLPng` 返回的四项原始比率与候选逐值相等。实际执行原 `GenSFL` 发出的 Python 文字操作，864 组占位符、正文、字号、页选择和删页完全一致。测试只替换构建目录内 `SWTJ_ZB::GetRandomInt` 的随机入口，不修改生产规则源文件。
- 每种数值状态选择一组参数，在五套原模板生成 60 对文字章节文件，全部可见页 XML（包括空白正文、属性和顺序）一致。没有把图片当作文字或用截图代替可编辑正文。
- WPS 演示渲染零收入保留封面、负收入三列及两种四列状态，五主题共 100 张截图，50 对像素一致。人工查看白色四列分项结论、暗黑综合风险页及商业概览页，正文可读；概览下方图表区为空是明确未完成项。`visual-renderer.json` 记录实际 COM 提供者，Microsoft PowerPoint 尚未验收。
- 非有限指标失败时，已存在计划及先前指标保持不变。

## 未决项及下一步

接下来为这份 `HistoricalTaxRates` 增加原生图表数据模型与绘制、原版实际 Matplotlib 对照和真实插图页面验收，再组合其他完整税务板块及产品入口。本阶段没有新增 Python 产品依赖，Python 只用于原版对照。

已读源码另确认：原 `GenSFLPng` 暗黑分支会把百分比纵轴覆盖成“金额（万元）”。此是原版疑点，单列待核准/修正；本阶段没有默改。原模板“中风险”与枚举“低风险”的命名疑点继续保留。零收入整章省略与 HTML 的内容差异须纳入后续跨格式清单，不以本轮删页一致直接认定全内容等价。

原六项中的完整原生财务 PPT、完整原生税务 PPT、HTML/PPTX 完整内容对照、十套完整报告逐页视觉验收仍为未完成；不关闭 Issue #13。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/tax-rates-test
# 在 build/tax-rates-test 中执行：
qmake ../../tests/native-ppt-tax-rates.pro
mingw32-make -j4
# 回仓库根目录：
build/tax-rates-test/release/native-ppt-tax-rates.exe <templates> build/tax-rates
<existing-oracle-python> tests/native-ppt-tax-rates-oracle.py build/tax-rates <templates>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-rates-visual.ps1 -ReportDirectory build/tax-rates -OutputDirectory build/tax-rates-visual
<existing-oracle-python> tests/native-ppt-tax-rates-pixels.py build/tax-rates-visual
```

先等待样例生成结束，再开始比较。证据位于 `build/tax-rates`、`build/tax-rates-visual`，构建日志 `build/tax-rates-build.log`。私有模板、运行环境、合成成品及截图不提交。
