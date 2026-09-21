# 税务风险结论原生选页候选

后续更新：原生路径已在[风险续页候选](native-ppt-tax-risk-continuations-20260921.md)中支持超过四条的完整分页。下文拒绝超容量输入的描述保留为本阶段历史边界；旧复用路径仍待同步修复。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #29 的 `35012bdd2a9d55ddf35c9e384abbccd2af7417ca`。本阶段适配七个税务板块共用的 `CWTJ_Base_ppt::FXCL` 选页与文字填充能力；不修改风险判断，不切换完整报告入口。

## 范围

`HistoricalTaxPresentationSections::RiskConclusion` 接收既有风险等级、既有段落及原模板板块起始页，输出原生文本替换与删除页计划。七个入口为税负率 5、往来款 23、收入成本费用 36、所有者权益 52、资产 65、应交税费 79、利润收益 92（均零基原模板页码）。资产板块有两种无风险版式，其余各有一种。

支持原版无风险、低风险、高风险，以及一至四条风险加建议；沿用原段落分隔方式、原标点、原版单段回退行为。单风险建议超过 150 个 QString 字符时，风险正文设为 12pt、建议设为 11pt；精确 150 保留模板字号。资产板块无风险纯正文超过 250 字时选择长文候选页并保留段落换行，精确 250 使用短文页。不会重算分数、阈值或风险等级。

命名差异保留记录：`efx_dfx` 在源码/领域文档中称“低风险”，对应原 PPT 模板可见标题为“中风险”。本次保留原模板标题，不把选页等价当成术语或规则已核准，也不在渲染适配中静默更改等级。

## 新发现的原版容量缺陷

原版 `FXCL` 在低/高风险段落数大于 5 时，只填前四条风险和最后建议，中间风险被丢弃。本次不把这一行为作为原生正确输出：超过四条风险或低/高风险空正文时明确失败，并保留调用前的计划；未知板块、未知等级同样失败。

这只是防止静默漏项的保护，**多页承接仍待实现**，不代表超容量功能已经完成。旧复用路径仍有原版截断行为，后续须独立修复并建立五条以上风险的分页验收。该未决项属于完整税务原生接入缺口；不能据本阶段局部通过关闭主线。

原版“低/高风险只有一段时改用单段模板”的行为在本候选中按原样对照，尚不能凭合成字符串认定业务规则正确；完整章节接入须验证实际引擎输出的等级与段落组合。

## 验证

- Qt 5.9 / MinGW 编译及合成生成成功；133 组计划覆盖七个板块、无风险空正文、249/250/251 长度、低/高风险一至四条、单段回退、150/151 建议长度和含换行长文。
- 原版 `FXCL` 实际生成的 Python 指令在合成对象上执行，逐项比较保留页、删除页集合、全部替换文字及字号。参考不读取候选文字来生成正文。
- 245 对实际 PPT 文件：税负率板块完整 19 条件 × 五主题，其余六板块每个选五条件 × 五主题，包含高风险四条、低风险四条、长建议和长无风险段落。独立核对选中页完整 XML，以及母版、版式、主题原始部件。
- 90 张 WPS 演示截图覆盖七板块高风险四条、资产长文、税负率长建议及五主题，另做 45 对像素比较。Microsoft PowerPoint 兼容性未据此证明，实际 COM 注册来源写入 `visual-renderer.json`。
- 人工查看商业主题长建议、暗黑资产长文、白色利润高风险四条原尺寸页面，样例正文可辨、换行正常，未见风险正文或建议裁切。此为限定样例视觉检查。
- 空风险、五条以上、未知等级和未知板块返回失败，不覆盖既有计划。原始模板和合成导出不提交。

数据和文件位于 `build/tax-risk`，视觉证据位于 `build/tax-risk-visual`；构建、原版执行日志分别为 `build/tax-risk-build.log`、`build/tax-risk-oracle.log`。视觉及 XML 检查只对应这些候选页，不替代十套完整报告的逐页验收。

## 对照发现并修复的空白文字丢失

第一轮文件差分定位到 `case-23-10-commercial` 原 slide25 的纯空格 `<a:t>` 被原生编辑器清空。`NativePresentationTemplate::ReadXml` 原使用 QDomDocument 的字节数组读取入口，本轮改用 Qt 5.9 安装头支持的 QXmlInputSource/QXmlSimpleReader 入口，显式保留空白字符数据。相关开关语义见 [Qt XML 文档](https://doc.qt.io/qt-6/qxmlsimplereader.html#setFeature)；本工程实际在 Qt 5.9 编译和执行，没有升级 Qt。

新增 `tests/native-ppt-template-whitespace.py` 在十套模板封面注入空格、制表符、换行及混合空白文字，并执行实际封面替换：修改前四种文字均变为空节点，断言失败；修正后十套全部保留。十套通用模板编辑、表格、图片、删页和失败原子性回归亦通过。证据分别为 `build/whitespace-before`、`build/whitespace-after`，日志为同名前缀 `.log`；最终重新生成 245 份原生风险页后文件差分全部通过。

XML 比较只忽略声明引号、编码声明后的换行及属性排列；关系部件按唯一 Id 比较，避免 python-pptx 对关系列表排序造成假差异。正文空白、字体、其他节点顺序及全部属性均保留参与对照。未通过删除空白断言绕过失败。

## 复跑

在独立 `build/tax-risk-test` 目录 qmake `../../tests/native-ppt-tax-risk.pro` 并编译，回仓库根依次运行：

```text
build/tax-risk-test/release/native-ppt-tax-risk.exe <templates> build/tax-risk
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-risk-oracle.py build/tax-risk <templates>
python tests/native-ppt-tax-risk-package.py build/tax-risk
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-risk-visual.ps1 -ReportDirectory build/tax-risk -OutputDirectory build/tax-risk-visual
python tests/native-ppt-tax-risk-pixels.py build/tax-risk-visual
```

空白回归额外运行（模板测试程序先按 `tests/native-ppt-template.pro` 编译）：

```text
python tests/native-ppt-template-whitespace.py <native-ppt-template.exe> <templates> build/whitespace-after
python tests/native-ppt-template-check.py build/whitespace-after/inputs build/whitespace-after/outputs
```

Python/python-pptx/Pillow/WPS 仅用于原版对照和视觉验证；原生选页、文字写入不新增这些运行依赖。
