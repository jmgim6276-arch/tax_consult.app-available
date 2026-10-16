> 2026-10-16修订候选已另交付，以下为2026-10-14历史证据；当前源码/入口/未验限制以 [current-version](../current-version.md) 及 [新证据](evidence/invoice-header-20261016/delivery.json) 为准。

# 开票缴税测算（Issue68）

本模块自测完成，等待用户试用；用户验收尚未记录，未合main、发布、部署或清理。任务：[Issue68](https://github.com/jmgim6276-arch/caishui-suiyue/issues/68)，父[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)，源码[Draft PR118](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/118)。

## 固定身份及联系人

| 项目 | 实际值 |
| --- | --- |
| 业务base / PR目标 | 11d49319e2e39cd6be86ecff55def5d5366aa50e / main |
| 本模块运行源码 | d16f4f838d14e31ce45f6065fc973681d7334071 / checkpoint/20261014-invoice-tax-html |
| 应用源码树 | b24845553a4e758d575cdf6c31bcca47e7bad93b |
| 本次交接标签 | checkpoint/20261014-invoice-tax-handoff-final（基点/文档回退1a50b3222b0e3ec97923e02e9824bfbea0b69269，Runtime源码不变）；此前handoff/evidence标签保留 |
| 候选入口 | C:/Users/10255/Documents/财税分析工具验收/财税工资_开票缴税_20261014_01/START.cmd |
| EXE SHA256 | 1db24751c705dc32d29111e40865c1df771c1cf9c310c85b3bb6d4b880664492 |
| manifest SHA256 | eb9ef2a39ff202bd8833b8ea70e3dc2e84e4cccaa582cb3b1f83401fb748b344 |
| 工作树 / 分支 | C:/Users/10255/.codex/worktrees/caishui-next-68-invoice-tax / codex/next-68-invoice-tax |
| 协调者 | Codex / codex_tui / 01a13595-be84-7423-8a84-0296b2ee751e |
| 执行者 | Codex / codex_tui / 01a1359f-4ab3-7db3-81b1-0f2e559aa594 |

[共享范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/68#issuecomment-6163182697)与[精确测试宿主回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/68#issuecomment-6163685527)已收到。最终head、远端peeled标签、真实checks和交接回执在推送后记入Issue68及PR118，文档不预言自己尚未产生的提交/检查。

读取文档快照checkpoint/20261013-next-round-launch-kit，peeled acb29b26a1fcd561842793abad6f16bb71a9064e；没有改变11d业务起点。开工时PR115/116均OPEN/Draft、三个Source检查成功，只是文档依赖，非运行依赖。旧Issue5261/64不承接本业务任务。原frail-monkey/ec74943现场和其他模块工作树保留。

## 需求、权限和已实现范围

用户本会话提供“开票缴税测算.txt”，SHA256 331a1615e5462bf396d8d7d8c94fccee9b785674d2cc9e63f6e53093ac04f6af，其中“请完成/信息齐全直接继续/自测交试用”授权本任务实施、独立worktree、阶段提交推送PR和新内部候选；未授权新增Agent。参考图实际位于Screenshots/开票缴税测算子目录，图1 SHA256 a812e9a96bec05785762ff7eecae7ef0a48a2b016866f73f39b2ec4edd233229，图2 SHA256 ab50ae64cc511ce18800b6dbc2612b8073f33a6341806b07c05e2a5a3d914f07。图2结果为空，只作为布局/控件/交互/文案参考；继续沿用蓝白、字体和原计算。

- INV-01：两种纳税人共享输入页，三企业属性、地区、金额/票种、计算/清结果及完整结果同屏。最小1248×828和1360×860；常规14px，结果最低12px。
- INV-02：原SmartTaxRequest/Result、Engine及AddDetails不变；原数值、单位及边界保留。原Calc完整文字绑定原引擎值；销项/进项/所得额、负VAT原数及原注释均保留。HTML完整保存所有正文、数字、单位和参数，原亮色说明置于既有深色块；CSV沿用ResultCsv。
- INV-03：“立即前往”调用原OpenScenario(individual-fixed)。输入/元万元恢复，结果隔离和离页失效；corporate-income保留独立可达入口和原实现。此ABA只覆盖共同基线消费者，不代表Issue65/67新页面组合验收。
- INV-04：原企业属性/纳税人区别和字段tooltip全文保留；销售合同用真实文库doc-55efead5a540291b、原权限/可用性/默认外部打开行为。两缺源辅助组件明确缺件，不自编税务文字或政策。
- INV-05：改参、清空、类型切换、离页及权限变化拒绝旧回复；清结果保留输入。Controller公共实现不变，只同步两invoice场景公共primaryButton busy合同。

私有文件app/invoicetaxpanel.h、app/invoicetaxdetail.h及定向测试/原文fixture。workspace只在invoice-general/small装配/退出/单位/计算/失效/保存委派和对应回调；共享测试只调整uiLifecycleAndCapture中两invoice分支的旧通用控件/splitter宿主预期，改验新面板真实控件、完整保存字节、输入更改失效及零滚动，原oracle/阈值/其他场景不变。MainWindow、公共Dialog、Engine、全局样式、资源/工具链配置和其他模块未改。

## 实际验证及视觉记录

| 检查 | Pass/Fail/Skip | 适用身份与结果 |
| --- | --- | --- |
| 最终私有全套 | 7/0/0，exit0（含init/cleanup） | d16f4f8；2016组全部字段逐组元/万元误差<0.000001，2016全文逐字，交互/单位/保存/错误/权限/过期/两尺寸无图 |
| 共享纯计算 | 17/0/0，exit0 | 源码阶段，公共引擎至最终未改；函数/原Dialog/完整说明/优化/表格/工资/54契约及269专题报告等；offscreen字体警告不能作视觉证明 |
| 共享实际UI单slot | 3/0/0，exit0（含init/cleanup） | fc67b0f，54场景；只跑uiLifecycleAndCapture，SYY_SKIP_CAPTURE=1，实际0截图 |
| 原独立Dialog入口/键盘/验证 | 3/0/0，exit0（含init/cleanup） | fc67b0f；只跑entryKeyboardAndValidation，0截图；未声称整套原Dialog重跑 |
| 第1轮正式原生图证 | 3/0/0，8图 | EXE27676cf…；逐张读取，视觉fix为属性间距及header返回/单位拉宽 |
| 第2轮正式原生图证 | 3/0/0，8图 | fc67b0f/EXE0260b5a…；逐张读取，前两项解决，全文/数字/控件无裁切/滚动 |
| 完整业务Release编译 | exit0 | Qt5.9/MinGW5.3 i686 business_engine -O2，全局无-ffloat-store，原注销单文件例外保留；实际Makefile含两新头依赖 |
| 候选包级 | health0 / install0 / 正常退出0 | 限候选program+Windows PATH；真实主窗口创建/原生消息响应、Qt DLL来自候选；0截图 |
| 包内真实匿名导出 | 4份成功 | 财务/税务各HTML及PPTX；HTML UTF8及封套、PPTX ZIP CRC/全部XML及rels通过；不扩大为所有原报告等价或新五主题视觉通过 |
| 清单核验 | 5530声明文件全部匹配新清单 | 5527运行+3辅助；缺失0、长度/hash不符0；另有两项明确继承的旧资源偏差未解决 |

命令由tests/invoice-tax-panel-test.pro构建，正式main与app一致的Fusion/微软雅黑UI10/原qss/图标/高DPI初始化。最终私有全套不设SYY_INVOICE_CAPTURE_DIR且清除其他capture/screenshot环境变量；共享slot仅用SYY_SKIP_CAPTURE=1，不把此结论外推给含无保护grab的共享全套。原Dialog originalThreeCasesPerMode会无条件4图，因此未运行，数值/原文由2016组独立oracle验证。

自动截图预算2/2已用尽。两轮8图各保留，全部由执行者读取评审，没有独立Agent评审的说法。原U3通用报告/旧QKPJS独立窗口属于历史不同表面，已核对并保留，不以换树或会话重置。第2轮图明确绑定fc67b0f及0260b5a7924f63a8f472628ec520b60c32225cbdf2fcac725ab1caee3a1b1018；随后仅保存HTML背景与材料错误回调改变，原生预览/布局不变，最终版本重跑无图功能/机械判定，没有宣称追加截图。

全文fixture tests/invoice-tax/expected-original.qz，2016组，SHA256 807212a3e397f2f577ae9b0d7dc62e12a571cf46004fea81d18a6b445170f8e7；generate-original.py独立编译hash锁定原Calc，未链接app引擎。源SHA256 d147faed93d15ab521b28acbe127ebf6d508f926d1c1e1fde123bfaeddd6290a，字面百分号机械修正不改文字。原“综和税负”文字保留，未作现行法规核准。

精确命令、二进制/清单/图片/日志hash及导出证明见[完整证据](evidence/invoice-tax-20261014.json)和[日志目录](logs/invoice-tax-20261014)。初始3097808提取头混合换行已在fc67b0f独立修正、fixture再生hash不变；d16f4f8补保存背景及可见合同错误。所有checkpoint保留，无amend/force-push/重打标签。

包级助手的失败记录均保留：attempt1退出码null，改自有Process采集后attempt2健康明确0；attempt2总55s限时在第四份报告中止，attempt3以150s有界重验完整四报告明确0；attempt3隐藏窗口MainWindowHandle为0，改仅枚举自有PID后attempt4确认窗口；attempt4的64位模块枚举未列32位Qt DLL，改相同32位探针后attempt5五项DLL来源/消息响应/正常退出明确通过。成功项不再重跑，应用源码/二进制/业务断言未改，未把助手失败写成产品通过，也未忽略失败证据。

## 保留限制、回退与下一步

本候选没有用户验收：moduleUserAccepted/invoiceTaxUserAccepted/newModuleAccepted=false；上一轮九模块验收单列true，整合包整体验收仍false。它不是本轮其他新模块整合包。统一旧入口、Runtime218e、manifest c5ed…及EXE3b1e…保持原状。

两旧费用报销模板（横版3行/竖版6行）的旧expected与实际继承hash在新manifest.inheritedResourceDeviations逐项列出，未覆盖旧包、未修改旧清单、未称原资源全部等价。原进项抵扣汇总/公司3大税种配套讲解组件缺源，入口明确说明。外部Word关联失败仅有实现守卫，权限错误弹窗实测；未冒称所有本机外部软件状态完成。奖金额外压缩39px历史压力失败保留；干净Windows、生产账号、全部原报告等价和旧统一包整体用户验收独立未验。

源码回退在另一个worktree取11d49319e2e39cd6be86ecff55def5d5366aa50e；仅撤本阶段可取fc67b0f旧检查点，不reset/覆盖当前树。运行回退使用C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02整个目录，运行源码a69e2da8b21be0b051d036f2d3283ab1a45d2dbc，manifest cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5。保留旧包、其他worktree、失败及未跟踪合成输出，无清理。

下一步：用户从新START.cmd试用本模块的两类型、企业/地区/票种、同屏全文、清结果/单位、立即前往和返回、帮助及完整保存。Issue记录用户实际结论、日期与范围，绑定本候选目录/source/manifest/EXE及具体PR head；局部结论不扩大。验收后由协调者核对精确head/依赖/checks执行合并及组合回归，本执行者不自行合main。后改提交须重新说明差异及受影响验收。

原始日志/探针的Windows字节快照另存evidence/invoice-tax-raw-execution-20261014.zip，ZIP CRC及逐项原hash已核对；防止仓库text行尾规范化使远端文本字节与采集时原hash不同。正文JSON保留原采集hash，另绑定该zip。这是证据封装，无业务/测试/图片变更。前一文档阶段经PowerShell默认ASCII管道产生的中文问号已在此UTF8修正，应用源码/候选包不受影响。
