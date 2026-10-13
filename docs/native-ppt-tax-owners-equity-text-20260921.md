# 税务 PPT 所有者权益原生正文候选

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #41 的 `20ac4014cdf352c270fbc5099d6c1f30cd71bad5`，源码在独立分支交付。本阶段为税务报告中的所有者权益章节，不是智能算税股权专题。

## 交付范围

新增 `HistoricalTaxOwnersEquityChapter::BuildText`，适配原 `GenSYZPng` 的取数/表格部分及 `GenSYZ` 的正文、选页和风险续页。使用原 `SWTJ_ZB` 六类科目说明及综合分析，不修改规则、评分或措辞随机入口。

- 原始页 45 为期初/期末明细，46–51 对应一至六项说明，52–60 为风险结论及条件选页。保留原序号；续页沿用现有机制。
- 实收资本逐期按“实收资本(或股本)净额→实收资本(或股本)→实收资本”回退。权益合计为零时，沿用原子项提取、按源顺序消除名称前缀重复及求和。表格保留六个主要科目的非零行和合计，元输入换算万元。
- 六项都不变且未分配利润小于 10 万元时省略整章；达到边界时保留未分配利润说明。此为原行为恢复，不是新增/核准税法阈值。
- 保留表头文字、原表格样式、五/六科目的行高调整、一至六项版式。五套原模板的五项说明页均没有副标题占位符，原替换器会忽略副标题；候选保留这一显示方式，QA 会检查五套模板的该结构。
- 非有限金额失败时不修改调用者的结果和计划。

**本阶段没有插入 `syz.png`，概览图表区仍为空。** 图表需继续迁移原双序列柱状/折线、强制单科目柱状、标签偏移和单位；未切换产品导出入口。

## 兼容性修正

五项说明页上的部分装饰形状没有文字框。原 Python 替换循环读取 `text_frame` 时会补空 `p:txBody`（`a:bodyPr`、`a:p`），原生编辑器此前没有这一副作用，整页 XML 对照因此失败。

`NativePresentationTemplate` 现保留该原行为，并将空文字框放在 `p:extLst` 前，保持元素顺序。没有修改模板文件或放宽 XML 对照。专用回归在十套模板中加入合成空形状/扩展节点，再与实际 python-pptx 属性访问后的形状结构逐项比较。

## 实际验证

Qt 5.9 / MinGW GCC 5.3 构建并运行。六项变动的 64 种组合 × 七类输入 × 元/万元 × 两个受控措辞种子，共 **1,792 组**。输入覆盖零、正负变化、9.9999/10/10.0001 万元临界值、资本净额/股本回退、子项合计回填与显式合计。原始 `GenSYZPng` 的表格数据与候选逐项相同。

独立执行原 `GenSYZ` 指令，比较占位符、文字、表头、行高、删页和风险续页：**8,432 行明细、28 次续页**通过。13 个代表案例 × 五主题生成 **65 对真实章节文件**，实际执行原表格/表头/行高帮助函数后的整页 XML 完全一致。

五主题十类案例实际 WPS 渲染 **290 张页面，145 对像素一致**，覆盖空章、一至六项说明、临界值、负数、资本回退及风险续页。人工查看商业五项说明、暗黑六项负数说明及其续页、白色六科目明细、白色 10 万元临界说明；未见这些样例正文裁切。COM 注册表确认渲染器为 WPS，不是 Microsoft PowerPoint。

共享编辑器回归：十套原模板的原样复制/编辑/包关系与失败保留输出通过；十套合成空文字框及扩展顺序通过；五类损坏输入拒绝且保留旧文件通过；十套空白字符回归通过。头文件语法静态检查通过。

## 保留的边界与未决项

- 原版仅“其他权益工具”及合计变化、六个主要科目不变且未分配利润低于边界时，仍会省略整章；矩阵中的 `case-0-6-*` 捕获了该行为。其业务合理性留待规则复核，不把同输出当作规则正确性证明，也不在渲染迁移中静默改变。
- 图表、完整产品入口、Microsoft PowerPoint、打印/更多字体环境、完整 HTML/PPTX 对照及十套完整报告逐页验收仍未完成。四项完整报告主线不关闭。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-owners-equity.pro
mingw32-make -j4
release/native-ppt-tax-owners-equity.exe <private-template-directory> ../native-tax-owners-equity
cd ../..
python tests/native-ppt-tax-owners-equity-oracle.py build/native-tax-owners-equity <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-owners-equity-visual.ps1 -ReportDirectory build/native-tax-owners-equity -OutputDirectory build/native-tax-owners-equity-visual
python tests/native-ppt-tax-owners-equity-pixels.py build/native-tax-owners-equity-visual
```

通用编辑器使用 `tests/native-ppt-template.pro` 构建；依次运行其测试程序及 `native-ppt-template-check.py`、`native-ppt-template-empty-body.py`、`native-ppt-template-errors.py`、`native-ppt-template-whitespace.py`。各脚本头部/参数列明用法。Qt DLL/MinGW 需在 PATH。Python 仅为原版 QA，私有模板、报告、截图及测试副本均留在忽略的 `build/`。
