# 当前版本与下次续做

## 个体户页面内编辑补充（2026-10-16，待用户试用）

Issue65 / [Draft PR117](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/117) 继续于原 codex/next-65-individual-tax 工作树。业务共同base11d49319e2e39cd6be86ecff55def5d5366aa50e，本阶段接管base a2cee350b1964831e165367ffd3f7b6471fec69e；原两笔未推送文档及标签已随本阶段成功推送，历史未改写。源码/Runtime b0477cd25ec743b09a720f626f067d8430dfd7e4 / checkpoint/20261016-individual-inline-editors；本次文档交付检查点 checkpoint/20261016-individual-inline-handoff，文档base/回退b0477cd。用户要求的月社保/公积金及专项扣除已改为当前页内编辑，唯一写入执行thread01a1359f-4ab3-7db3-81b1-0f2e559aa594；仅私有面板及测试/记录，公共两窗/规则/全局样式保持。

新独立完整候选入口 C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261016_01/START.cmd。EXE SHA256 603da8ef53bb01029121791fe61d908ced4a3a1c77eb31ca219cb27fd5802c0f；最终manifest SHA256 352cf3902e4e9e77189c45f55bc2cdce543aaee951566e541a78b5b5fdbbebd0，5531声明文件长度/hash全部匹配。包级health、verify-install及四类匿名报告生成实际exit0，HTML UTF8封套和PPTX ZIP CRC/XML基本结构通过；不等于全报告原版等价。测试时manifest f93abf1aa89e6b600b876fd3edd52acb476c774602e5050c2f8d34a63aa38840；随后仅更新验证元数据，运行文件不变且完整清单复核通过。旧候选、现役统一包及回退目录保留，两报销模板继承偏差如实列示。

详见[接管及验证记录](modules/individual-inline-20261016.md)。私有及完整business_engine目标编译成功；B01无图9/1/0，1176双单位oracle和两尺寸/导航等七槽通过，社保确认回填失败。保持原断言修复信号先后后，B02单确认链复验3/0/0，OS exit0、冻结一致，未重复其他通过项。视觉预算仍2/2，未新增截图，正式候选主窗口未另起自动探针，用户验收待记。源码回退另建a2cee350 worktree；仅文档回退b0477cd；运行回退使用旧个体户20261015_01完整目录或统一20261010_02完整目录。下一步：用户按新入口试用两编辑器，记录日期/操作范围/结论并绑定本候选source/EXE/manifest和PR head，再由协调者核对合并。本执行者不合并。源码远端head/peeled标签已核b0477cd；三项Actions实际FAILURE，逐项annotation证实计费/额度原因未启动，不是代码测试结论；最终文档head/checks推送后回读。Issue65原写入被自动审批blocked by policy拒绝的边界保持，不绕写；新交付记录在本分支文档与PR，协调回执单列。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 个体户算税开发阶段（2026-10-14；未替换现役包）

[Issue65](https://github.com/jmgim6276-arch/caishui-suiyue/issues/65) / [Draft PR117](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/117), fixed base `11d49319e2e39cd6be86ecff55def5d5366aa50e`. 2026-10-15 supplement commit `23e4b64357adc8c60bb33844c4e24d5d3e016bcf` / `checkpoint/20261015-individual-tax-yuan-only` is the previous candidate runtime; The initial delivery commit is `8aff0a202d9a7544e2d7b881c0a1a872845603d2`; subsequent handoff-document commits are recorded by `checkpoint/20261015-individual-tax-check-status`; at the previous handoff, two documentation corrections remained unpublished after connection resets and the remote head was `b2045989640c883910f63203a17ee4bd72642397`; these commits are now pushed with the 2026-10-16 stage above. The initial delivery head and current handoff head each have three Actions checks that concluded FAILURE before starting: GitHub reports failed recent account payments or a spending limit. This is a CI billing blocker, not a code-test result. Candidate package: `C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261015_01/START.cmd`; EXE SHA256 `e45cfc84d085f9105afa7257fb760743096c9be1fcaa2c44615281f471916860`, final manifest SHA256 `d23b740ec693a71c57a2732e107f5cd56b1252f2c628491d49e2f25aacdf1375`. All 5531 declared files passed hash verification. Same-host health, install verification, and generation of four HTML/PPTX report types exited 0; report structure checks were not run. Runtime checks used pre-metadata manifest SHA `8f2f9d949af1b7db34a1f2b89fa738bbfbb38ff567fd0140014127f5a3bd9149`; only status metadata changed afterward. User acceptance is pending; clean Windows, production account, and complete report parity remain unverified. Visual budget remains 2/2; no screenshots in this supplement. Private GUI logs do not match the registered frozen SHA and lack an OS exit code, so they do not establish exact-build GUI pass. Earlier `_20261014_01` and the existing integrated package remain unchanged. See [stage record](modules/individual-tax-20261014.md).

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
