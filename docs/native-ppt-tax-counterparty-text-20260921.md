# 往来款项原生文字与明细章节候选

关联 [报告恢复 #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。起点为 PR #39、`bcd264444c180427f7d30bbc8072ce720d990552`，其两项 Source checks 已通过。本阶段保留草稿，图表和产品入口尚未接入。

## 实现

`HistoricalTaxCounterpartyChapter::BuildText` 从同一 CWBB 提取九个往来科目的期末金额，输出原生模板操作计划和供后续图表使用的数据。保留原科目顺序、零值跳过、预付款项/预收款项别名回退及原单位口径；最大科目、并列文字和长标题字号沿用 PR #39 的已说明修正。

- 非零科目数 1/2/3/4/5–6/7–8/9 对应原零基概览页 14/15/16/17/18/19/20；全零删除 14–31 整章。
- 原第 21/22 页保留四列表头与金额、主要风险点、应对措施，直接复用 `SWTJ_ZB::GetWL_FX`。5 项以下一表，6–8 项按 4 项分前表，9 项按 5 项分前表，保持编号、换行和两表顺序。
- 综合结论复用 `GetWL_ZHFX` 和已有风险页面组件，使用原 23–31 候选页。未改变风险规则、阈值、评分或随机措辞。
- 非有限金额拒绝输出，已有数据和计划保持原样。原生输出不依赖 Python。

## 实际证据

Qt 5.9 / MinGW GCC 5.3 构建并运行 `tests/native-ppt-tax-counterparty.pro`。九科目全部 **512 种取舍组合 × 正数/负数/并列 × 元/万元 × 两个受控措辞种子 = 6,144 组**。负数组同时覆盖预付/预收别名；输入行业、纳税人及企业类型按确定组合变化。此为渲染恢复矩阵，不代表税法正确性或所有规则边界已核准。

分别调用真实原 `GenWLPng`/`GenWL` 和候选，原始科目、金额、最大科目逐项相同。独立执行原版指令后核对文字、占位符、字号、删除页和 **27,648 行明细数据**，全部通过。该矩阵未触发风险续页（数量为零），不扩大续页验收结论；组件保留既有续页计划的传递。

12 个代表案例 × 五原模板生成 **60 对真实章节 PPTX**，使用原 `InsertTableFun` 实际填表并比较整页 XML，包含克隆的行、长文换行、表格样式与正文，全部一致。标题和金额仍是可编辑文本，表格仍是 OOXML 表格。

五主题、五个代表案例实际 WPS 渲染 **150 张页面、75 对像素一致**，包括空章封面、概览、单/双明细表和风险结论。人工检查简洁五科目正数表、暗黑九科目负数双表及商业主题负数表。真实 COM 提供者为 WPS；Microsoft PowerPoint 未验证。

## 限制与后续

- 本次未插入 `wl.png`，概览图表区为空；不能据此宣称完整往来章节完成。后续须保留原柱状/折线轮换、九科目横向布局、各主题插图位置与原版图表单位。
- 九科目负数样例第一张明细表底部很紧。WPS 打开后，五主题原版/候选均测得表格 top=70.5 pt、height=469.55 pt、bottom≈540.05 pt，页面高 540 pt；边界超出约 0.05 pt（1280×720 下约 0.07 像素）。人工未见该样例正文缺失，但没有底部留白，打印版面仍待验收；没有为了通过对照而删减文字或改变分页。
- 完整财务/税务原生 PPT 产品入口、HTML/PPTX 完整内容对照及十套完整报告视觉验收四项主线仍未关闭。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-counterparty.pro
mingw32-make -j4
release/native-ppt-tax-counterparty.exe <private-template-directory> ../native-tax-counterparty
cd ../..
python tests/native-ppt-tax-counterparty-oracle.py build/native-tax-counterparty <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-counterparty-visual.ps1 -ReportDirectory build/native-tax-counterparty -OutputDirectory build/native-tax-counterparty-visual
python tests/native-ppt-tax-counterparty-pixels.py build/native-tax-counterparty-visual
```

需要已有 Qt/MinGW PATH，QA 使用既有 Python/python-pptx/Pillow。措辞 RNG 只替换测试副本。`case-*.json` 保留原实际指令和候选计划；`table-helper.py` 来自编译后的原表格帮助函数。私有模板、合成报告、截图和测试副本留在忽略的 build 目录，不入库。
