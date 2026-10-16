# Issue80 借款利息页面与说明动画

## 80-R2：指定 LPR 公告与结果标题（2026-10-16）

候选03已独立打包：`C:/Users/10255/Documents/财税分析工具验收/财税工资_借款利息候选_20261016_03/START.cmd`。Runtime `b549e8ad21b78b017f3fab49230985ad94237da1`，EXE `09e2fb3634eb526f5da6a53b71b82042fcef8f6a9b0ecfb61ebf7d56a5cbe6b9`，manifest `f58184aebfb69c0789296a3bd2468794b20b94e427c4d8bac57d0081a57e7463`；5529项文件打包和运行后复核0差异。包级健康退出0、直接EXE主窗可见响应、qwindows来自候选包并与清单匹配、WM_CLOSE正常退出0。UTC04:17:28.171至04:17:46.657，health PID9972/主窗PID9712及直接子进程已释放，无强停、0截图。未实跑START或本包verify-install/四报告。交接检查点 `checkpoint/20261016-loan-interest-r2-package`，文档起点/回退b549e8ad，运行回退候选02整目录；用户验收待记。包级日志SHA256 `3d019e4ca321dbe02067e6612b1ab4c971b5ab3057420af293b42151ba694907`，详见同目录下 `r2-package03*.json`。旧候选、旧失败及历史报告证据各自保留。

最终定向复核：R2-COPY-B03 同冻结单槽2/1/0，仍为第二侧系统剪贴板写入错误；R2-COPY-TIMING-B04 单槽3/0/0（init/cleanup另计），仅测试增加100ms事件处理等待、鼠标点击、按钮可见/可用断言，原QCOMPARE逐字与保存字节比较保留，两侧均执行通过。运行UTC04:07:48.632至04:07:51.487，OS退出0、无强停，PID19376及直接子进程已释放；0截图。前后占用窗口均0、窗口visible=true/active=false。此组合诊断不能证明原错误的具体根因，不覆盖B01/B02/B03。原生其余4槽本轮B01已通过，不重复跑。完整证据见 `evidence/loan-interest-80/r2-verification.json`；原始公告另以`.html.gz`保留精确字节，避免Git文本换行影响原文哈希。

本段覆盖旧“手工填写同期 LPR”约定，其余 80-R1 与原任务要求保留。基点 `9b5dd7cb00485bf3f77aeb81b623119745f13883`；本阶段 `checkpoint/20261016-loan-interest-r2-source`，仅私有 `loaninterestpanel.h`、定向测试和模块证据，无引擎/共享样式/五动画改动。

- 用户指定[央行 2026-08-20 公告](https://www.pbc.gov.cn/zhengcehuobisi/125207/125213/125440/3876551/2026082008353223017/index.html)。HTTP200 原文字节及哈希见 `evidence/loan-interest-80/pbc-lpr-20260820.html` 和同名前缀的 `-source.json`。一年期3.0%、五年期以上3.5%；公告称至下一次发布前有效，不声称是当前最新或自动匹配历史同期。
- 原版 `qjklxdlg.cpp` 两个场景均只调用 `GetLPR_Year()`，支付月份只参与除12乘月份，不用于选五年期。请求采用百分数3.0而非0.03；按钮显示公告日期与3.0%，点击原文，不弹编辑窗、不改已有结果。界面提示为固定指定公告值，不自动更新。
- 仅借款结果开头 `<h3>原版计算过程与说明</h3>` 被移除，屏幕/复制/保存一致；其余原HTML逐字保留，引擎原输出与其它模块不改。固定LPR不等同税法要求的同期同类可比利率证明，不新增行业/企业分类或风险等级。
- 合成样例：本金100万元、已实缴、约定4%、12个月，原算法实际利息40000元，按3%参数得扣除额度30000元；无息企业借款原算法全年视同利息30000元。保留原数值/正文基准，补3%上下边界、零/负值、元/万元等价。

完整业务与定向测试编译退出0；数值5/0/0（含init/cleanup），162原数值与单位等价、48原正文及边界通过；9项静态脚本文本直接执行退出0，未更改执行策略，初次 `.ps1` 被策略阻止另存记录。原生 `GUI-80-R2-NOCAP-20261016-B01` 为6通过/1失败：链接与无编辑窗、ABA、两尺寸布局、动画均通过；复制/保存槽在系统剪贴板 `OleSetClipboard 0x800401d0` 后断言空文本失败，后续该槽未走完。PID5292退出1、无强停，协调核实PID/直接子进程释放。原失败保留；当前剪贴板无占用不能反推当时根因。

定向 `GUI-80-R2-COPY-20261016-B02` 在启动前因身份摘要的LF/CRLF字节差异被守卫阻止，未启动Qt进程；仅修正runner守卫为实际落盘哈希，产品和测试断言保持。后续复核单独记录，不以失败前的部分断言推定整槽通过。新增截图0，两轮既有截图预算已耗尽，不追加截图。

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/80 。父任务Issue66。用户需求文件SHA256 `5d05a603c37b122d1c68259bee722b3ffbe7f746a0f0c887c1a52c14c73955da`；用户后续修订 **80-R1：你做动画**，授权五个原缺失入口新制作动画，覆盖先前“缺素材暂无法播放”安排，其他要求继续保留。

## 固定起点与范围

- Base `11d49319e2e39cd6be86ecff55def5d5366aa50e` / `checkpoint/20261013-module-integration-closeout`；分支 `codex/next-80-loan-interest`，PR目标main。
- worktree `C:/Users/10255/.paseo/worktrees/1j4cssp1/sticky-shrimp/build/loan-interest-80`；原sticky-shrimp现场保留。
- 执行者 Codex/codex_tui `01a135a8-6537-7681-bb4a-f61afa64b8e0`；协调者 `01a13595-be84-7423-8a84-0296b2ee751e`。共享workspace限定接入及两个共享测试函数均有直接回执，详见Issue80。
- 个人、企业借款同页；条件输入、各自计算/清空/完整正文/复制/保存；固定元；移除问号、全部分类和单位选择。原引擎、算法、正文、字体及蓝白配色承接。
- 仅借款面板私有实现及workspace限定接入；不变更mainwindow、公共构建、资源、全局样式或税务计算。完整报告正文在结果区展示，保存保持原正文；不需另开报告窗口。

## 80-R1 动画内容依据

原ZIP的qjklxdlg.cpp只保留动画调用，缺少QJKGRDlg/QJKGSDlg/QDHDlg和专用QJKHTDlg实现；当前包未发现对应借款动画。新动画明确为本轮制作，不宣称恢复原视频。合同使用包内`doc-1a3abf828b9a458d`原借款合同及现有填写工具，不冒充缺失的原专用预填弹窗。

动画为只读、离线原生Qt呈现，三个步骤，8秒/步，可暂停、手动上/下一步、重播、返回；外部依据仅在用户点击链接时打开。弹窗销毁时QTimeLine随父对象销毁，离开借款页主动关闭弹窗。没有新的后台任务或自动联网。

2026-10-14核对以下官方来源。日期为文件成文日期或已明确的法规施行日期；未明示单独生效日期的不自行补写。动画不改变原算法的LPR、税率、阈值或风险等级；它提示需要核对的条件，不作个案违法判断。

| 入口 | 依据与期间 | 适用范围及必须保留条件 |
| --- | --- | --- |
| 个人年利率 | [国税函〔2009〕777号（2009-12-31）](https://liaoning.chinatax.gov.cn/art/2020/10/30/art_99_51832.html)；[公告2011年第34号（2011-06-09）](https://shanghai.chinatax.gov.cn/zcfw/zcfgk/qysds/201106/t306342.html) | 企业向自然人借款；区分关联/非关联，真实合法有效及合同，同期同类利率依据；不推荐统一百分比，不将LPR自动等同可比贷款利率证明。 |
| 企业年利率 | [企业所得税法实施条例第三十八条](https://12366.chinatax.gov.cn/bzds/054/054-5-2.html)，2008-01-01施行；公告2011年第34号；[财税〔2008〕121号（2008-09-19）](https://fgk.chinatax.gov.cn/zcfgk/c102416/c5203296/content.html) | 聚焦非金融企业间借款；同期同类贷款条件及首次付息扣除的利率说明，关联方条件和例外另核。 |
| 未实缴影响 | [国税函〔2009〕312号（2009-06-04）](https://fgk.chinatax.gov.cn/zcfgk/c100012/c5194060/content.html) | 规定期限内未缴足应缴资本；仅对应差额利息，不将所有未实缴认缴资本直接判为不得扣除；按期间余额核对。 |
| 老板从公司借款 | [财税〔2003〕158号第二条（2003-07-11）](https://fgk.chinatax.gov.cn/zcfgk/c102416/c5202842/content.html) | 个人投资者向其投资企业借款，排除该条中的个人独资/合伙企业；纳税年度终了后未归还且未用于企业生产经营，方讨论红利分配处理。 |
| 老板借钱给公司 | 国税函〔2009〕777号；财税〔2008〕121号 | 区分借款与出资，股东/关联自然人借款核对关联方扣除条件；收息纳税与企业扣除分别核对，不认定支付即全额可扣。 |

说明没有新增行业专用规则、税额例子或风险分级。可观察反例：未到出资期限不能仅因未实缴判定不得扣；老板借款不能仅因跨年判定分红；利率不是仅填某个固定百分数即可全额扣除。金额计算仍由既有引擎及同输入oracle验证，不由动画计算。

## 验证与验收安排

- 定向：`tests/loan-interest-test.pro`；原数值162组及元/万元等价、完整原正文48组SHA256、正负零和期间/本金边界；独立结果、逐字保存、错误、条件、确认/取消/重开、过期回复、借款→工资→借款。
- 两个窗口1248×828、1360×860；实缴/未实缴、收息/无息、LPR0/3.5、企业两种纳税人；完整正文真实尺寸与可见控件边界，不用隐藏滚动条冒充内容装得下。
- 动画五入口：真实计时推进、暂停不推进、逐步前后、重播从首步、返回与重开、不修改原结果、离页关闭、计时器销毁。
- 共享：`tests/smart-tax-test.pro`，借款适配仅两函数，其他原判定保留；测试抓图guard显式关闭时执行无截图批次。
- 截图最多两轮、每轮最多8张，不重置预算。首次主页面8张（两尺寸×四状态），第二次五动画关键状态5张；实际执行须协调者唯一GUI startID。未执行不能记为通过。
- 用户试用结论须绑定本次候选包、源码SHA、PR head及日期；自测不代替用户验收，执行者不合并。

## 包与回退

统一包仍为`财税工资_全模块整合_20261013_01/START.cmd`，Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`。本模块另建候选目录，不替换统一入口。`scripts/package-loan-interest-80.py`只复制原manifest声明的运行文件并替换本轮完整business_engine程序，检查全部文件，明确披露原包两份报销模板的继承差异。

Qt5.9/MinGW5.3 i686 Release -O2，全局无-ffloat-store。旧包、输入、失败日志保持原状；运行回退用`财税工资_统一整合_20261010_02`整目录，源码回退另建worktree。新整合包整体验收、奖金额外压缩39px历史失败、干净Windows/生产账号/全部原报告等价未验继续保留。

实际日志和最终包/源码/PR身份以Issue80交接评论及本模块证据为准；未完成的构建、GUI批次、截图或用户试用不预记通过。

## 2026-10-14 实际验证记录

运行源码 `a79e210ada0599ab0ddf19fb9e680b3e489fbef1`，打包记录提交 `0e2d5314d34214796ae63e688eeab61899b3c826`；[Draft PR132](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/132) 目标main，用户尚未验收。日志在 [evidence/loan-interest-80](evidence/loan-interest-80)。以下数量包含各批次init/cleanup，不累加冒充独立用例数。

| 验证 | 实际结果 | 证据 |
| --- | --- | --- |
| 定向原数值、完整正文、边界 | 5通过/0失败/0跳过 | numeric.txt |
| 共享原数值及场景合同 | 11通过/0失败/0跳过 | shared-numeric.txt |
| 新动画、独立结果、保存、条件、ABA与最长正文 | 7通过/0失败/0跳过；0截图 | gui-N1-animation.txt |
| 共享合同导航及54场景生命周期 | 4通过/0失败/0跳过；0截图 | shared-GUI.txt |
| 两尺寸主页面 | 3通过/0失败/0跳过；8张逐图检查通过 | visual-V1.txt、V1/ |
| 五动画 | 3通过/0失败/0跳过；5张逐图检查通过 | visual-V2.txt、V2/ |
| 本地静态检查 | 9项退出0 | static-checks.json |
| 候选02健康/安装 | 均退出0；149文库、1506合同、匿名Excel实际分析与四份HTML/PPTX报告生成 | package02-health.txt、package02-install.json |
| 候选02文件 | 5529项大小/哈希通过，运行后复核0差异 | package02-after-runtime.json |

截图预算已用完两轮，共13张；未追加截图。候选02入口为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_借款利息候选_20261014_02/START.cmd`。manifest SHA256 `0ebdf3730ae7e5d994b501411aeb1ae6704c910656ca41dcc88d8186fbde4c72`；EXE SHA256 `04ea7d559ee0bb918d7c199b7a3445b8efe609baf5c339191fd123c642c4a169`。

失败单列：候选01漏复制auxiliaryFiles匿名示例，安装退出65，原包保留；候选02首个启动探针B01已看到主窗口并收到WM_NULL，但Process.Modules未列出qwindows.dll，探针退出1，程序ExitCode未捕获为null，不能据此认定启动检查全部通过。B01窗口已关闭、无遗留新进程。新Toolhelp32探针等待单独GUI许可。远端三个CI检查均FAILURE，注释为账户支付/额度导致作业未启动，steps为空；不是代码检查通过，也未修改账户或工作流规避。

用户验收、干净Windows、生产账号、全部原报告等价仍未验；两份旧报销模板哈希差异及奖金额外压缩39px历史失败仍保留。实际四份报告生成不扩大为全部原报告等价。

## 2026-10-16 B02 evidence checkpoint

Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/80 ; Draft PR132.
Checkpoint: `checkpoint/20261016-loan-interest-b02-evidence`. Base / documentation rollback: `7d93255611dea037cef9ca4a93cfcdd8e4746b80`. Runtime unchanged: `a79e210ada0599ab0ddf19fb9e680b3e489fbef1`; candidate02 EXE and manifest identities above remain unchanged.

The previous evidence commit and its handoff tag were successfully pushed and verified on 2026-10-16. Three new remote checks reported FAILURE; job 116788713974 had no steps and the annotation reported account payment / spending-limit restrictions.

Coordinator-authorized `GUI-80-WINDOW-20261016-B02` ran once with zero screenshots, directly launching the candidate EXE (not START.cmd), with Hidden launch and a required visible formal Qt window. UTC 03:16:19.334Z to 03:17:02.633Z, 43.29 seconds. The probe timed out without finding the required visible main window; normal close did not finish and bounded cleanup killed only the owned process PID 27836. Probe exit 1, application exit -1, forcedTermination true. Subsequent read-only process query found neither PID 27836 nor direct children. The coordinator received release acknowledgement.

No window-response or loaded-plugin path evidence was obtained. The reason for the missing matching window remains unconfirmed; this is not proof of a product startup defect. Candidate qwindows.dll on disk matched the manifest SHA256 `1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f`. B01 and all old packages remain preserved.

Evidence: `package02-window-B02-failed.json` SHA256 `5a6a55873e2e58c02be57f0efe031636f3c02adf9902d3bcd5f3f4df720fba5b`; frozen probe `verify-window-B02-frozen.ps1` SHA256 `5afc9b3f301c6e04c79f2f14ee15d72de4b33dcaf0027c6a84358a3d173ad50a`. This archived probe retains the exact original build paths and HEAD guard; do not rerun it as a current runner.

Next: arrange a newly reviewed visible-launch diagnostic with the coordinator after explicit visible-window authorization; do not reuse B02. User acceptance remains pending. PR remains Draft, unmerged, internal development only.

## 2026-10-16 B03 verified startup

User explicitly authorized a visible candidate window. Coordinator assigned GUI-80-WINDOW-20261016-B03. The frozen probe changed only the launch mode to Normal, its own path, and the evidence HEAD guard. Direct candidate EXE launched once; START.cmd was not executed.

PASS: UTC 03:23:00.404Z to 03:23:02.531Z, 2.118 seconds, zero screenshots. PID 37228 owned a visible formal Qt5QWindowIcon main window and responded to WM_NULL. Loaded qwindows.dll came from candidate02/program/platforms and matched manifest SHA256 1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f. WM_CLOSE completed normally, application and probe exit 0; no forced termination. Read-only process query found neither PID 37228 nor direct children. Release sent to coordinator.

Evidence package02-window-B03-passed.json SHA256 aa5251ff4e2529b08a06dea4cdac4c3ac0db6a36326ace2e2114e0e41b5d849a. Executed runner SHA256 a6cf8e27b77d09b6b4dd0071141825baea52d3ce478473c05cd11771c81f9e23. Archived runner retains historical absolute paths and HEAD guard; do not rerun unchanged. B01 and B02 failures remain preserved; B02 did not establish a product startup defect.

Checkpoint checkpoint/20261016-loan-interest-b03-verified; base / documentation rollback 8d1ec98b7b39db3e9deb45b463371749dacb92e2. Runtime remains a79e210ada0599ab0ddf19fb9e680b3e489fbef1, candidate02 EXE and manifest unchanged. This verifies startup/window/plugin/normal exit only, not user business acceptance or clean Windows. Next: verify remote PR/tag publication and current CI; record user trial of candidate02. Draft, no merge or customer release.
