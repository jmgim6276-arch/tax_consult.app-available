# 税务利润收益与损失：原生文字层

本页记录 PR #56 的恢复基线；其中 280 条水平边界问题已由后续[标点悬挂修复](tax-profit-text-bounds-20260922.md)实测归零。原始失败记录仍保留，图表及完整章节验收仍未完成。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本阶段基于 PR #55 的 `f0499859ba6f365e5a0293c89e9591cd7866ba21`；其两项远端 Source checks 已通过。新增独立候选 `HistoricalTaxProfitAdjustments`，尚不切换产品导出入口。

## 原版映射

源为 `GenLRCSPng` 的数据筛选、`GenLRCS` 和 `GetLRCS_XM`。所有页码均为原模板的零基索引。

| 原页 | 内容 | 保留行为 |
| --- | --- | --- |
| 88 | 利润收益概览及合计 | 其他收益、投资收益、净敞口套期收益、公允价值变动收益、信用减值损失、资产减值损失、资产处置收益；按原顺序 |
| 89–91 | 五列表格 | 每页最多三项，显示科目、两期间金额、分析及应对；无数据的尾页删除 |
| 92–100 | 综合风险结论 | 直接调用 `SWTJ_ZB::GetLRCS_ZHFX`，复用已验收风险结论/续页编辑器 |

累计口径按比较列（本年累计）非零筛选，普通比较口径按本期非零筛选；另一期间即便非零也不会单独触发显示。概览两列始终保持原始列顺序，明细则按累计/本期口径选择列顺序。概览为万元；明细保留原版 100 元边界、差额条件、损失及减值转回注记。全空时删除 88–100。上述是行为恢复，未核准或修改税务规则。

新接口先构建局部数据和编辑计划，非有限金额或合计溢出明确失败，不改调用方旧数据/计划。没有把 UI、Python 指令或新的税务公式引入候选实现。

## 对照与证据

合成矩阵为 128 种科目掩码 × 4 种金额组合 × 累计/比较 × 元/万元，共 2,048 例。四种金额覆盖正数、负数、99.99/100 边界和微额/比较零；种子随用例取 0–3，覆盖不同主体和行业参数，不声称每份输入都跑四种种子。十六组代表输入各保存五主题，共八十份候选文字章节。

测试实际调用原版生成器，执行生成的 Python 表格/替换指令；比较每个单元格、期间表头、段落编号、字体调整、行高、删除页面和续页。再在私有五套模板中保存原版与候选，核对完整可编辑幻灯片 XML。

最初对照在资产减值损失的随机段落失败。查明 `SWTJ_ZB` 中四处调用 `CWTJ_Base::GetRandomInt`，未受既有测试种子控制。`prepare-tax-profit-oracle.py` 仅在生成的测试副本中把这四处选择接入已有受控 RNG；生产规则及随机逻辑未修改。初始失败产物保留为 `build/tax-profit-text-final`，不作为最终验收证据。

最终受控产物为 `build/tax-profit-text-controlled`：Qt 5.9 / MinGW GCC 5.3 实际编译运行通过，2,048 例、14,322 行表格内容、58 个风险续页及 80 对完整文字章节 XML 对照通过。对两种非有限金额的失败保留检查通过。新增 ZIP 无重复成员、内部关系均可解析检查后再次运行，全部通过；日志为 `build/tax-profit-controlled-package.log`。

WPS 实际渲染八组代表输入 × 五主题的全部保留文字页，共 300 张页面，150 对候选/原版像素一致；登记的 COM 服务提供者为 WPS，非 Microsoft PowerPoint。实际查看了七科目概览和两张明细页：金额、表头、段落均存在，概览图表区尚为空，长科目自动换行。

`build/tax-profit-text-visual/table-layout.json` 的 3,970 个单元格测量中，有 280 条水平文字边界超出内边距的记录（原版和候选合计，宽度差最大约 7.50 pt），纵向溢出为零。列 3/4/5 分别为 70/130/80 条。该结果是待查排版问题，不能因两边相同就判为可读性通过；还需进一步核对字形、边距与相邻列的实际关系并修复。脚本的像素检查通过不代表该边界门槛通过。

## 复跑

```text
python tests/prepare-tax-profit-oracle.py build/tax-profit-test
cd build/tax-profit-test
qmake ../../tests/native-ppt-tax-profit-adjustments.pro
mingw32-make -j4
release/native-ppt-tax-profit-adjustments.exe <private-template-directory> ../tax-profit-text-controlled
cd ../..
python tests/native-ppt-tax-profit-adjustments-oracle.py build/tax-profit-text-controlled <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-profit-adjustments-visual.ps1 -ReportDirectory build/tax-profit-text-controlled -OutputDirectory build/tax-profit-text-visual
python tests/native-ppt-tax-profit-adjustments-pixels.py build/tax-profit-text-controlled build/tax-profit-text-visual
```

仅测试使用既有 Python 与原版依赖。模板、财报及生成产物不提交 Git；本轮全部输入为合成数据。

## 尚未完成

本阶段不包含利润收益图表，故样例图表区为空；文字与模板一致不能替代完整章节验收。还需接入原生图表、修复实测的排版缺陷、完成整份财税 PPT 装配及产品入口、HTML/PPTX 内容对照和十套完整模板逐页视觉验收。四项报告级缺口仍未闭环。
