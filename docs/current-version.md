# 当前版本与下次续做

## Issue74 补充修正（2026-10-16）

最终原始日志归档检查点 `checkpoint/20261016-invoice-uplift-package-logs`，基点 `37b84a70b0c694c63b83d2c3e0126c0fdc007d15`；补入被通用忽略规则排除的两份包验证日志，使日志与证据哈希清单完整对应。应用、候选身份和验证结论不变，Runtime仍17e4a15，源码回退37b84a7/运行回退04整目录；下一步核对PR126最终head/tag/checks并交用户试用。协调者已独立核对包两阶段进程JSON、manifest及CIM释放；按回执停止运行，不再截图。

**本阶段最新包级证据**：检查点 `checkpoint/20261016-invoice-uplift-candidate05-verified`，证据起点 `e890f9fb785aae545e4281bb4ac8e78867c49404`，应用与候选_05仍固定源17e4a15，未改包清单。实际 `I74-PACKAGE05-20261016-B01`：health PID31816、四报告PID33984均exit0、未超时、normalExit/released=true，Job剩余进程0且CIM确认两PID不存在；运行UTC03:51:32—03:52:40。财税HTML生成、财务17页/税务21页PPT及ZIP/XML/关系/五模板循环检查通过，资料149篇/合同1506份通过。证据 `ui-redesign/evidence/invoice-uplift-vat-20261016/package/`，每阶段PID/UTC/结果与runner均保留。本批0截图、不含正式主窗探针，不证明干净Windows、全报告等价或用户验收。回退保留17e4a15源码及04整目录；下一步用户试用05，正式主窗口独立验证另排，不合main、不发行。下方此前“排队/待实际ID”是本批启动前快照，已由本段更新。

最新证据检查点 `checkpoint/20261016-invoice-uplift-vat-visual`，基点/源码运行提交 `17e4a15dd602c2d0f679ef87d6134d5b922d6c5e`。实际批次 `I74-VISUAL-VAT-20261016-R1-B01`：Windows Qt测试3/0/0、exit0，8次grab/8图；1248×828与1360×860空态、两类结果白底蓝字正文/公式可读，税负率入口可见，毛利率22项与VAT20项弹窗完整。本人逐张检查通过，协调者独立复核其中4图与进程释放；证据见 `ui-redesign/evidence/invoice-uplift-vat-20261016/visual/review.json`。PID8028正常退出并经CIM确认不存在。用户追加1轮额度已使用完毕，不再截图；这是同源码原生测试程序视觉，不是包内正式主窗口或用户验收。

新完整内部候选 `C:/Users/10255/Documents/财税分析工具验收/开票加点测算_内部候选_20261016_05/START.cmd`，运行源17e4a15，manifest SHA256 `85fcd8a07a1406d78159b01433a42cf40e08a5d8664c1e22129e433f75b4f732`，EXE SHA256 `23e5dd93e54cca28ceb15a97cb5062dab82ece96657aed46f527ed503296ae49`。5527运行+4辅助静态扫描零差异；包health/四报告独立批次等待协调时段，旧04结果不继承。主窗口独立检查待验：原探针按版本号匹配不再适用，STARTUPINFO隐藏不证明全程隐藏；本轮不扩展新桌面方案。源码PR126与17e4a15标签已远端核对一致，3项CI因账户付款/额度未启动而FAILURE。此证据提交不改应用/包；回退17e4a15及保留的04整目录。下一步完成05包级独立验证并记录用户验收，不合main、不发行。

阶段检查点 `checkpoint/20261016-invoice-uplift-vat-reference`，起点 `c883f03cfc1261715d7246e7835180b24916c9f7`。一般纳税人的税负率字段接入现有20项行业增值税税负率弹窗，小规模纳税人的22项毛利率弹窗保留。复用来源为 Issue79 提交 `2ed8e545c23ddfb37cb226cd23b8316f17b6414a` 的 `app/taxburdenpanel.h`，原字节引入，blob `857543f2699f6a4cf4a08ced59845fd4b7704082`；不修改79消费者、不代表79已合主线。历史参考值不是新税务规则。

私有离屏测试12/0/1、exit 0（仅截图跳过），完整business_engine Release -O2构建exit 0。确认回填百分数、取消保留、手动改值清行业索引、页面往返及过期回填已验证。结果预览沿用此前白底蓝字修复，计算与保存HTML不变。冻结记录见 `ui-redesign/evidence/invoice-uplift-vat-20261016/freeze.json`。用户新增最多1轮视觉尚未使用，计划8图，待协调者实际编号；真实视觉仍未验收。

运行包尚未更新：候选_04仍对应源a117f0e。10月15日该包health及四报告复跑、导出结构检查通过，首次PPT超时/输出限制失败保留于Issue74；隐藏启动和用户验收仍待办。源码回退c883f03，运行回退保留候选_04整目录。下一步：冻结本次源码，执行一次8图视觉核验，另建完整候选并验证，核对远端PR/head/tag；不覆盖旧包、不合main、不发行。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 本分支模块阶段：开票加点测算（Issue74，用户验收待记）

此段只记录本任务，不改变下方统一交付结论。任务：[Issue74](https://github.com/jmgim6276-arch/caishui-suiyue/issues/74)，父任务[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)；分支 `codex/next-74-invoice-uplift`，PR目标 `main`。固定业务Base `11d49319e2e39cd6be86ecff55def5d5366aa50e` / `checkpoint/20261013-module-integration-closeout`；本阶段拟检查点 `checkpoint/20261014-invoice-uplift-palette-contract`，Runtime `pending:checkpoint/20261014-invoice-uplift-visual-fix-02`。蓝白原版布局、固定元、毛利率参考弹窗和全文同屏结果见[模块记录](ui-redesign/INVOICE_UPLIFT_QT_20261014.md)。具体PR/head、视觉和候选身份由后续冻结凭证填写，不将未提交源码当成已交付版本。

本次已实际完成原生N0七slots（10/0/0，无图）、两个窗口各144组全文及保存核验；共享N1十九slots实际21/0/0，含54场景、原oracle及动画时序，无图并已明确释放时段。私有／共享测试和完整business_engine均编译exit0。静态10项9通过，`build-readiness`未识别两份构建生成头的原失败保留。用户74-R1仅做毛利率弹窗、不新增社保／专项；74-R2本次额外最多2轮自动视觉，历史U2预算不重置，实际用量按模块凭证记录。视觉与完整候选运行验证仍待各自实际开始编号，用户验收待本会话实际结论。

统一现役包继续使用下方 `财税工资_全模块整合_20261013_01/START.cmd`，源码／manifest／EXE身份不变。2026-10-14本轮实际扫描5530项，5528匹配；两份费用报销模板（横版3行、竖版6行）仍与原manifest不符，旧包／清单保留。新候选只能在新目录中从完整回退包提取符合原声明哈希的两模板，并逐项记录来源，不覆盖旧包、不改旧清单。统一包历史“全部匹配”记录不是本轮复核结果。

本轮协调：Codex / 本机codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`；执行回邮 `01a135a2-0c8c-7862-8fc1-7ef05cb3a253`。已取得具体共享块回执，不再重复等待范围；GUI每批另等实际开始编号。旧协调ID仅历史依据。源码回退另建worktree至固定11d；运行回退使用下方 `财税工资_统一整合_20261010_02`整目录。下一步：完成共享无图与已授权最多2轮视觉，绑定新候选完整包及远端PR/head/checkpoint后交用户试用；协调者核验后合并，执行者不合main。

## 唯一现役检查点与运行包

- 下一批固定基线／本次文档交接检查点：`checkpoint/20261013-module-integration-closeout`，起点为已合入且本机重新验证的主线 `d9677cca84f80dead0c98295f4bc3da38beeb213`。收尾短期分支 `codex/module-integration-closeout-20261013` 的文档PR目标main；最终head／标签／checks和合并状态由远端及Issue52核对。不要把附注标签对象SHA当成提交SHA。
- 文档PR的main合并使用检查点 `checkpoint/20261013-module-integration-closeout-main`，基点／回退为 `d9677cca84f80dead0c98295f4bc3da38beeb213`；Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`，其实际提交由远端标签解析，只记录事实，应用源码与包不变。
- 当前统一内部包入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`。
- Runtime运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。文档／merge提交不冒充运行源码。
- 资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`；5527运行文件、3辅助文件，包括Qt、PDFium、Excel/PDF workers、149篇文库、1506合同、原PPT环境、工资扣除／社保／最低工资JSON和补偿金帮助素材。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2`，全局无`-ffloat-store`，原注销报告单文件例外保留。窗口版本仍0.2.0.914，必须用源码／manifest／EXE身份区分完整包与普通UI壳。
- 本机包内健康、安装及四类实际财务／税务HTML/PPTX验证通过，17页财务PPT与21页税务PPT的ZIP CRC、全部XML／关系文件及五模板逐页循环通过；所有已声明文件长度／SHA256匹配。隐藏进程实际创建主窗口、响应原生消息、正常退出。详见 [包级凭证](ui-redesign/evidence/module-integration-package-20261013.json)。
- 用户已验收九个模块；新整合候选本机验证通过，整合包用户试用验收独立待记，未推定客户或干净Windows就绪。

## 本次实际验证与限制

源码整合回归（Pass/Fail/Skip）：smart-tax-test 77/0/2；salary-measurement-test 51/0/0；salary-raise-test 12/0/1；multi-source-income-test 22/0/1；bonus-planning-test 13/0/1；monthly-employee-test 8/0/0；monthly-payroll-panel-test 6/0/0。真实匿名财税Controller 3/0/0、阅读10/0/0、状态／结果／票据链路退出0，9项静态检查通过。工资原oracle、完整HTML保存、单位、过期回复、54场景、年度／批量和真实鼠标补偿金／逐月导航保留。

PR103合main后再次重编完整业务和共享测试，退出0；主线应用源码树与Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`完全一致，EXE SHA256相同，完整共享回归再次77Pass/0Fail/2按需捕图Skip。见 [主线验证](ui-redesign/evidence/module-integration-main-verification-20261013.json)和 [整合记录](ui-redesign/MODULE_INTEGRATION_20261013.md)。Source checks、本机构建／运行、用户模块验收、整合包用户验收分别记录，不互相代替。

已修复整合发现的老板纵向splitter、退出横向策略恢复、年薪输入底部2px滚动；既有测试按已验收私有面板选择活跃控件，生成时间跨秒仅对齐唯一经过格式和运行时间范围验证的字段，其他HTML逐字比较。双轴评审Standards／Spec发现均已处理，无剩余范围或规范阻碍。

**保留限制**：奖金实际最小窗口通过，但再人为压缩39px的历史压力用例仍失败，本次复现且源用例／失败日志保留，不宣称原完整bonus套件零失败。未验干净Windows、生产账号和全部原报告等价；分享及票据未接入的其他三页不推定完成。本轮不追加截图或重置视觉预算。

## 来源、依赖与新Agent启动

九模块及协调PR104–113均已合入原整合分支，并随PR103进入main；准确冻结SHA／最终远端状态见 [收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)。PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包括串页修复；旧9504及其包保留。旧PR98、PR101仍OPEN/Draft，PR102仍OPEN/Ready，目标为各自旧来源分支；其年度／财税／批量源码早已在7ed祖先内并已进入main，此次不重复合入或改动旧PR状态，它们不再是本批运行依赖。PR101历史三个FAILURE保留，不改写为成功。

本轮模块源码／PR103依赖已解除。本次文档收尾PR不增加业务或运行依赖，其最终状态核对远端和Issue52，不因旧待合入快照停工。新任务从上述固定收尾标签在独立worktree开短期分支，PR目标main，遵循 [模块工作流](module-development-workflow.md)，使用 [本轮可发给Agent的启动说明](module-agent-start-20261013.md)。原 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 与 [2026-10-11启动快照](module-agent-start-20261011.md)仅保留已完成批次，不再作为新批默认起点。

协调入口仍为原slick-emu Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，当前整合核验工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。此ID不是Paseo Agent ID；模块登记Issue精确范围后用`codex_tui.send_message_to_thread`直接通知，GitHub评论不会自动唤醒会话。已确认范围内继续工作，仅协调实质差异，不沿用历史等待记录。

## 回退与现场

源码回退可在另一个独立worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed；仅回退本次文档使用主线整合标签 `checkpoint/20261013-module-integration-main` / `d9677cca84f80dead0c98295f4bc3da38beeb213`。保留现有目录和未提交工作，不重写main历史。

运行回退用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**，源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`未变。各模块候选、旧包、工作树、分支和测试输出全部保留，未清理；全局记忆／客户发行／部署不在范围。

交接时先核对本标签、远端PR/head/checks、Issue52与模块Issue，确认本轮已合入事实。后续新功能按其Issue与本固定基线另开任务；新整合包试用验收独立记录。全部历史快照见 [历史版本](current-version-history.md)。


### Issue74视觉阶段追加记录（2026-10-14）

Visual status: V1 used 1/2 additional rounds and found the dark result palette and long heading. Commit 349a653 was tested under GUI-74-N1-FIX-20261014-2030: private 6/1/0, exit 1; shared stage stopped and captures were 0. The title assignment was then corrected at the final sample text branch. Offscreen oracle/boundary/palette checks are 5/0/0, exit 0; full app and test targets rebuilt. Candidate_02 is preserved but not eligible for user trial. Latest checkpoint is checkpoint/20261014-invoice-uplift-visual-fix-02; package and GUI verification remain pending.


Issue74 correction freeze in progress: after the assigned failure on commit 349a653, the title condition moved to the final sample-description assignment. New source semantic snapshot bb0080c3a963a0b16224aa5e4305441c88ac55e4b7264cd4c147307b3d39035f; private/shared test EXEs 247da5aa644253ff6012f7fc06fd6051d616435adb59d734d68504f232a7e7e9 and ac788d6880bdd6cfe452a8b18cbc194314c8ff0f57d1266180ff4eb49413d8dc; business EXE b32bc528c84671e993f21673e078b04d2c66d43f2fbac36e5727e468fb759997. Offscreen tests 5/0/0 exit 0. GUI and package verification remain pending; candidate_02 is preserved with its failed title evidence and must not be trialed.

Issue74 shared palette contract retest: the coordinator-approved invoice-uplift-only assertion in samplePagesAndCapture now checks white background, blue text, and absence of the previous dark background. Isolated native run GUI-74-PALETTE-N0-20261014-B01 passed the selected slot (Qt totals 3/0/0 including init/cleanup), exit 0, 3948ms, captures 0; annual-planning old dark assertion remained active. The preceding shared batch was 20/1/0 exit 1 only on that outdated assertion; its other 18 slots and private 7/0/0 passed. Full evidence is invoice-uplift-palette-contract-20261014.json. Visual budget remains 1/2; V2 and candidate_03 runtime verification await separate actual IDs.

### Issue74 V2交接补充（2026-10-14）

V2 GUI-74-V2-FINAL-20261014-B01 已实际完成并释放：自动捕图槽3/0/0、exit0、9张图；视觉判定FAIL，企业结果正文深蓝底深蓝字不可读。V1+V2已用尽本轮额外2轮，旧U2不重置；不再截图。图像、日志及清单保存在 `docs/ui-redesign/evidence/invoice-uplift-v2/`，详细哈希与Issue74评论对应。只读代码诊断：`BlueSamplePreview`把`#050f28`正文颜色改为`#103D6B`，`FullPreview`未转换该文本色；ready态`ResultBrowser`也设置`#103D6B`背景。嵌入HTML样式优先于`smartTaxResult`的白底蓝字QSS，解释了实图低对比度。仅有字符串palette断言通过，不等价于渲染通过。修复视觉后的重新验证须另获明确额外轮次授权。

本阶段证据提交标签为`checkpoint/20261014-invoice-uplift-palette-contract`；后续视觉失败凭证提交应另用唯一checkpoint。运行候选仍为候选_03（源120e170，manifest `a62936a6f1e2834bc00a245066e0a83b50cee5039a9d18736be0c4fbccf05da9`，EXE `b32bc528c84671e993f21673e078b04d2c66d43f2fbac36e5727e468fb759997`），包级运行待独立协调启动编号；用户验收待定。当前分支为`codex/next-74-invoice-uplift`，PR126保持Draft。下一步：保存V2原图证据、核对并推送当前源码提交/标签及PR head/checks；视觉修复须等待额外授权，不能宣称候选完整可用。
### Issue74 preview palette fix and candidate 04 (2026-10-14)

Runtime source: `a117f0ec5e135ece33f9280138c5b5c4c62bb5d6` / `checkpoint/20261014-invoice-uplift-preview-palette-fix`. Qt 5.9 / MinGW 5.3.0 i686 Release business_engine rebuilt successfully with `-O2`; global `-ffloat-store` is absent. EXE SHA256: `e1ead5a0c7f715bf9de94a9825e7094666f36c53a329792a91d3284c533ffaa7`.

Fresh internal candidate 04: `C:/Users/10255/Documents/财税分析工具验收/开票加点测算_内部候选_20261014_04/START.cmd`. Manifest SHA256 `61382b74dd2396bd1ceb1696543177e234bb2bc85e080eed89b5b67e75177c7b`; 5,527 runtime plus 4 auxiliary files scanned with zero mismatches. The two known reimbursement template repairs exist only in this new candidate and use the complete rollback package as source. Freeze record: `docs/ui-redesign/evidence/invoice-uplift-palette-fix-20261014/candidate-04-freeze.json`.

No-capture health, four-report and hidden-window checks are pending a coordinator start ID. Runner: `scripts/verify-invoice-candidate-04.ps1`, SHA256 `34e864cb9938ff18e2498c7fc7ea2a347b852bef9cc0da19dea7bbf36b672bee`, estimated 10-15 minutes, no visible window and no screenshots. V2 visual failure remains; the 2/2 visual budget is exhausted. User acceptance is pending.

Candidate 04 freeze documentation checkpoint (intended): `checkpoint/20261014-invoice-uplift-candidate-04-freeze`. This documentation/runner commit leaves runtime at source `a117f0ec5e135ece33f9280138c5b5c4c62bb5d6`, candidate EXE and manifest identities above. Rollback source remains `checkpoint/20261013-module-integration-closeout`; runtime rollback remains the complete `财税工资_统一整合_20261010_02` directory. Next: receive actual coordinator start ID and run only the frozen no-capture runner; keep visual failure and user acceptance pending.
