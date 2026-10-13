# 往来款项关键指标最大科目修复

关联 [报告恢复 #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。起点为 PR #38、`221e4ec12577c467869d0136025b335df9aac2a9`，其两项 Source checks 已通过。本阶段是原版复用路径的明确显示缺陷修正，不记作原版完全一致，也不修改 SWTJ 评分/风险规则。

## 失败与修正

`GenWLPng` 从九个往来科目选择最大绝对金额时，初始化 `dMax=0` 后从未更新。因此每遇到一个非零金额就替换 `strMaxName`，最后一个非零科目会被错误标注“占比突出”“绝对金额超过其他往来款项”。该额外卡片只在 5/7/9 个非零科目时出现。

现按原科目顺序累计最大绝对值；相同绝对值保留第一个科目。`GenWL` 另外判断并列最大，明确写“并列最大”“绝对金额与其他最大科目相同”，避免把相等写成超过。唯一最大仍保留原说明。没有改变输入金额、正负号、单位、科目顺序、风险规则或评分。

例如九项中应收账款 1000 万、合同负债 18 万，原卡片误选合同负债，修复后选应收账款。五项各 100 万时，改为应收账款并列最大。

实际渲染发现正确选中的“其他应收款占比突出”有九个汉字，7/9 科目模板的 211.4 pt 可用宽度容纳不了原 24 pt 字号，换行覆盖下方说明。仅该长标题改为 22 pt；所有金额及其他卡片样式不变。五主题对应模板宽度与原字号已逐一读取确认。

## 实际验收

- Qt 5.9 / MinGW GCC 5.3 编译，调用真实 `GenWLPng` 与 `GenWL`。覆盖 0–9 科目、唯一最大位于每个位置、全正/全负/并列、元/万元，共 **276 组**。
- 修复前 **114 组关键指标卡片**不符合预期；科目选择与文字两项断言共失败 228 次，退出 8。修复后失败为零，退出 0。
- 比较全部前后概览替换字段与删除页面，只有 114 张关键指标卡片的科目/并列说明改变，金额、其他卡片及选页不变。
- 六组代表输入 × 五主题 × 前后，生成 **60 份实际单页 PPTX**；核对真实文本运行中的所有替换值及长标题 22 pt 字号。
- WPS 实际渲染 60 张 1280×720 页面，20 对受影响页面有可见改变，10 对最后一个科目本来就是最大/没有关键指标卡片的控制页面像素相同。
- 人工查看简洁并列、暗黑九科目、绿色与暗黑七科目负金额页面；先复现长标题压住说明，再确认缩小后完整可读。记录注册表实际 COM 提供者为 WPS，未验证 Microsoft PowerPoint。

第一次测试因反复覆盖同一图表任务路径返回写入失败，改用每组独立目录后完整复现；该调整只涉及测试输出隔离，未改运行时文件保存实现。

## 复跑

在起点和当前提交分别构建 `tests/legacy-ppt-counterparty-maximum.pro`，运行 `legacy-ppt-counterparty-maximum.exe <输出目录>`。基线退出 8 为预期失败。然后执行：

```text
python tests/legacy-ppt-counterparty-maximum.py <before> <after> <private-template-directory> <decks>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/legacy-ppt-counterparty-maximum-visual.ps1 -ReportDirectory <decks> -OutputDirectory <screens>
python tests/legacy-ppt-counterparty-maximum-pixels.py <screens>
```

本次构建目录为 `build/tax-payable-sign-test`；证据目录 `build/counterparty-maximum-{before,after,decks,visual}`。源文件中文和 CRLF 保留，私有模板、生成报告/图和任务脚本均未提交。

验收只覆盖最大科目卡片及其标题，单页没有插入图表，未执行整个旧报告，也未完成往来章节原生适配。完整财务/税务原生 PPT、跨格式内容和十套完整报告视觉验收四项主线仍未关闭。
