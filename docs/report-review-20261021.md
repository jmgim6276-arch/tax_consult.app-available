# 财税体检报告复核：原版源码与 20261018 集成包

关联 [报告恢复 Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13) 和 [集成 Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。本阶段为源码与实物复核，未修改产品报告、公式、评分或运行包。用户尚未提供具体偏差样例；不能将下面发现自动认定为用户所见问题的全部原因。

后续用户已将风险等级措辞、报告名称及五／七表变化列为重点；对应[修复方案](report-fix-plan-20261021.md)另行保存。下文保留复核时的实测状态。关于两张明细表，模式1改用文字列表，并不等于对应分析数据全部丢失。

## 已复现的重点问题

**同一输入的税负率板块，HTML 为“低风险”，PPT 为“中风险”。**

本轮重新编译 `tests/native-report-smoke.pro`，使用其既有合成报表和相同业务参数，通过真实 `NativeReportRenderer` 同时生成财务／税务 HTML／PPTX；PPT 使用 20261018 包内原 Python 和商业模板。税务 HTML 的“税负率相关指标分析”结论是“税务风险等级：低风险”；税务 PPT 实际显示的第 4 页，同一板块结论是“税务风险等级 —— 中风险”。

原因证据：

- [风险枚举](../cwtjbase.h#L380)只有 `efx_nofx`、`efx_dfx`（低风险）、`efx_gfx`（高风险），没有中风险枚举。
- [税务 HTML](../app/historicaltaxsource.cpp#L1189)把 `efx_dfx` 写为“低风险”。原始 `cwtjdcsw.cpp` 对应分支同样如此。
- [税务 PPT](../app/legacy-ppt/cwtjdcswppt.cpp#L596)把同一风险等级交给 [FXCL](../app/legacy-ppt/cwtjbaseppt.cpp#L237)选择模板候选页。替换表填写风险正文与建议，等级标题沿用模板文字。
- 包内五份 `sw_*.pptx` 均有 **27 个候选幻灯片部件含“中风险”，0 个含“低风险”**。这是模板中的既有措辞差异；不能仅凭当前包断言是 10 月 18 日新引入。此前[风险续页记录](legacy-tax-risk-continuations-20260921.md)也保留了该疑点。

[实际失败证据](evidence/report-review-20261021/risk-label-discrepancy.json)包含四份产物哈希、实际显示页数及两种等级。复核命令在未改产品代码的情况下退出 **1**：

```powershell
python scripts/check-report-review-output.py build/report-review-output `
  --require-risk-label-parity --output build/risk-label-discrepancy.json
# FAIL: Tax-rate risk label differs: HTML ['低风险']; PPTX [['中风险']]
```

建议下一阶段确认统一为领域文档的“低风险”，仅修复等级展示并覆盖五模板、短风险页及续页；评分、阈值和风险正文保持原计算。此次只交复核结果，不将待确认的术语调整混入“原版还原”。

## 对比版本与材料身份

| 对象 | 核验结果 |
| --- | --- |
| 用户提供的原版 | `岁月代码/财报分析相关代码.zip`，16 个 C++ 源文件／头文件；ZIP SHA256 `70d8acac9c8871f0438ff0e244143966d9dfacae3be49d09493e6a89ff35f755` |
| 用户提供的发布 ZIP | `Caishui_20261018_integrated_report_center_02.zip`，SHA256 `59ace4d001b4a8c63212701c58e5afe18586456a633318edb869db92b9f68114` |
| 包内源码身份 | `33b6de3b8532541433c8d59cef46ad1b3ce77f72`；`checkpoint/20261018-report-center-cache-fix` |
| 本次 PR 起点 | main `ba1eb06f586c8e43546ca87f3655d2017514dc4c`，其 app 树与包内源码完全一致 |
| manifest／EXE | manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a` |
| 文件与模板 | 5,564／5,564 项长度与 SHA256 全通过，财务五套、税务五套 PPT 模板齐全 |

原版 ZIP 保持只读，未把源码分析候选包当作新的权威原版。发布 ZIP 是可运行程序包；本机 Git 对象中找到了其身份所指的完整工程。16 个文件的逐项原始／当前哈希及 175 处改动范围见 [source-audit.json](evidence/report-review-20261021/source-audit.json)。改动范围数经过 HTML 类名和换行归一，不代表 175 个缺陷，也不证明语义等价。

## 四条报告生成链路

| 报告 | 原版入口 | 20261018 对应实现 |
| --- | --- | --- |
| 财务 HTML | `cwtjdccw.cpp:20`，`CWTJ_DC_CW::GenerateReport` | [HistoricalFinancialSource](../app/historicalfinancialsource.cpp#L23) → `HistoricalHtmlRenderer`，直接编译历史图表和 HTML 模板 |
| 税务 HTML | `cwtjdcsw.cpp:28`，`CWTJ_DC_SW::GenerateReport` | [HistoricalTaxSource](../app/historicaltaxsource.cpp#L50) → `HistoricalHtmlRenderer`，保留税务独立章节 |
| 财务 PPTX | `cwtjdccwppt.cpp:35`，`CWTJ_DC_CW_ppt::GenerateReport` | [legacy-ppt/cwtjdccwppt.cpp](../app/legacy-ppt/cwtjdccwppt.cpp#L64)，选用 `cw_*.pptx` |
| 税务 PPTX | `cwtjdcswppt.cpp:34`，`CWTJ_DC_SW_ppt::GenerateReport` | [legacy-ppt/cwtjdcswppt.cpp](../app/legacy-ppt/cwtjdcswppt.cpp#L37)，选用 `sw_*.pptx` |

界面 [两个导出按钮](../app/analysisresultwidget.cpp#L431)分别设置 `financial`／`tax`，再由 [Adapter::Export](../app/legacybusinessanalysisadapter.cpp#L446)冻结类型、格式和业务上下文。[NativeReportRenderer](../app/nativereportrenderer.cpp#L619)按两类 HTML 和两类 PPT 分派；[PPT 适配器](../app/legacypresentationrenderer.cpp#L186)调用对应原生成器。

本轮四种类型／格式请求的 UI 回归退出 0，合成实物封面／章节检查通过，**未发现两个按钮对调或财务／税务生成器串用**。这只覆盖所测路径，不能排除特定输入或历史状态下的问题。

“报告中心”共有六个既有入口，其中只有财务和税务属于财税体检；其余票据、周转、注销、股权有独立流程。不能把六入口、六种主题和四种导出组合混为六类财税体检报告。

## 其余需要分清的差异

| 项目 | 证据与可见影响 | 本次判断 |
| --- | --- | --- |
| 报告名称 | 当前按钮为“财务状况分析报告／税务风险评估报告”；HTML 文件为“财务分析报告／税务风险分析报告”，财务浏览器标题为“财务报表分析”，财务 PPT 封面为“财务状况分析报告” | 名称确有不一致，未证明类型错配；“评估”并未调用第三种报告引擎 |
| 财务 HTML 表格有时 5 张、有时 7 张 | 原版 `cwtjdccw.cpp:23` 与当前源码第 26 行都每次调用 `GetRandomInt(5)`；`s_nMSType == 1` 会成对省略资产、负债明细表，其他模式同时保留 | 原版本来就有的内容展示分支；固定主题也不固定该随机值。不能直接归因为迁移漏章 |
| 税务 HTML 章节顺序 | 原版 `cwtjdcsw.cpp:116`对一个特定账户跳过洗牌；当前第 138 行统一洗牌，移除了账户依赖 | 可确认的移植行为差异。若旧报告来自该特例账户，顺序会不同；不恢复硬编码账户值 |
| 权益明细缺失 | 原版财务 HTML／PPT 中止；当前通过 `EquityReportSection`保留可识别合计并显示明细不足说明 | [已记录的用户授权调整](customer-feedback-fix1-20260914.md)，不是新增报告类型 |
| 财务 PPT 空总结删页 | 原版三个总结列表都空时删零基 24／25；当前删 35／36，总结其他分支也补了空字段处理 | [此前已修复的原版问题](report-gap-closure-20260921.md#空总结删页修复)，页数差异需按实际显示页核对 |
| 税务 PPT 超长风险及资产明细 | 当前加入风险续页、资产图每组五项、明细分页；费用零收入和极小金额标注也有显示修正 | 当前生成器确有适配与修复，不能宣称逐行未改；相关阶段记录见报告缺口清单 |
| HTML／PPT 主题 | HTML 为活泼、暗黑、正式、复古、简洁、随机；PPT 为商业、暗黑、红、绿、白及五套跨页混配 | 是两个不同的主题集合。“多彩”是混配，不缺两份 color 模板；属[既有约定](original-report-restoration-plan.md) |
| 无配置的通用 PPT 与税务 HTML 回退 | 当前代码仍有通用输出路径；税务 HTML 历史渲染失败时会明确插入回退提示 | 本包 PPT 配置与依赖齐全，本轮走原 PPT；两份 HTML 均无回退标记，不能据此认定用户也触发了回退 |
| 金额、纯文本与运行方式 | 固定 ASCII 数字、税务正文转义、独立 Python 进程及私有临时目录替代旧的内嵌 Python 路径 | 已记录的显示／执行边界修正，不据此推断规则阈值或分数改变 |

财税体检当前四项预设是“软件与互联网／小规模纳税人／小微企业／县城或镇”，需要用户核对，并非根据文件自动识别的企业类型。原版 ZIP 没有原调用页面、原参数配置及税务 `swtjzb` 实现；缺少它们时，无法仅凭这 16 文件独立认证上游评分、行业口径与旧实际报告相同。需要同一份脱敏报表和原版实际选择的参数，不能把原版或当前默认值当作实际生成上下文。

## 本轮实际验证与复跑

在独立工作副本编译，Release `-O2`、Qt 5.9／MinGW 5.3 i686，未加全局 `-ffloat-store`。原仓、桌面 ZIP、原安装目录保持不变。仅将发布包解压到忽略的 `build/report-review-runtime`供测试读取。

| 检查 | 本轮实际结果 |
| --- | --- |
| 16 文件对比、完整包身份、十模板 | 审计脚本退出 0，5,564 项校验通过 |
| `analysis-result-flow-test` | qmake／make／执行退出 0，覆盖四种导出、冻结参数、防连点、过期回复、失败重试及返回 |
| `native-report-smoke` + 原 PPT 配置 | qmake／make／执行退出 0，实际生成四份合成报告 |
| 产物结构与类型 | 财务 HTML 11 图表容器／7 表，税务 HTML 5 图表容器／5 表；PPT 实际显示 17／23 页，全部 ZIP CRC、XML 检查通过；四份含合成输入的 120.00／72.00 万元 |
| 风险等级一致性 | **退出 1：HTML 低风险／PPT 中风险**，保留为未修复发现 |
| 防止检查器误报通过 | 内存模拟 EXE 改一字节被拒绝；复制产物改错财务 HTML 标题被拒绝 |
| 运行资源不被改写 | PPT 生成后，隔离包 5,564／5,564 项仍与原 manifest 一致 |

PPT ZIP 内还保留 40／107 个候选幻灯片部件；**实际页数必须读取 `presentation.xml` 的显示序列**，不能直接数 ZIP 里的 `slide*.xml`。

首次 UI 测试因 PATH 缺少 MinGW 运行时退出 `-1073741515`，补齐同一工具链路径后重新运行退出 0；未改产品代码规避。Qt 消息在本机捕获为空，保留退出状态与二进制哈希；详细构建和验证边界见 [validation.json](evidence/report-review-20261021/validation.json)，实物哈希见 [output-check.json](evidence/report-review-20261021/output-check.json)。历史 48／240 组 oracle 和 Office 视觉记录只作为背景，此次没有重跑，也不称其为本轮通过。

```powershell
python scripts/audit-report-sources.py --original "<原始财报分析相关代码.zip>" `
  --release "<20261018集成包.zip>" --output build/source-audit.json

# 在两个独立 build 目录分别 qmake 后 make；Qt 和 MinGW bin 均需在 PATH。
qmake ../../tests/analysis-result-flow-test.pro CONFIG+=release
mingw32-make -j2
# QT_QPA_PLATFORM=offscreen，执行生成的 analysis-result-flow-test.exe。

qmake ../../tests/native-report-smoke.pro CONFIG+=release
mingw32-make -j4
# SYY_LEGACY_PPT_CONFIG 指向隔离包 program/legacy-ppt.ini。
# native-report-smoke.exe <全新输出根>
python scripts/check-report-review-output.py <输出根> --output build/output-check.json
python scripts/check-report-review-output.py <输出根> `
  --require-risk-label-parity --output build/risk-label-discrepancy.json
```

本阶段完成源码差异复核及合成样本复现。要继续定位用户实际偏差，下一步先确认是否包含上述低／中风险差异；其他差异需要一组“所选类型／格式／主题／四项参数 → 实际异常段落或图表”的例子。完整原工具同输入对照、全部主题与 Office 逐页视觉等价仍未验证。
