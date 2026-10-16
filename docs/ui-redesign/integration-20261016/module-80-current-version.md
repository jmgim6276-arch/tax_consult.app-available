# 当前版本与下次续做

## 借款利息 80-R2 内部候选03（2026-10-16，未合并）

定向复核补记：R2-COPY-B03 同冻结单槽再次出现剪贴板写入错误，2/1/0，失败保留；R2-COPY-TIMING-B04 在测试增加100ms事件等待、真实鼠标点击及按钮可见/可用断言后3/0/0（1业务槽），两侧复制逐字、保存字节均通过，PID19376及直接子进程释放。产品复制逻辑未改；组合时序通过不证明原失败的具体根因。其余4个原生业务槽沿用本轮B01通过证据，详细结果见 [R2验证](ui-redesign/evidence/loan-interest-80/r2-verification.json)。

本阶段检查点 `checkpoint/20261016-loan-interest-r2-source`，起点与源码回退 `9b5dd7cb00485bf3f77aeb81b623119745f13883`，延续 Issue80 / Draft PR132。仅改私有面板和定向测试：取消 LPR 手工填写，按用户指定 2026-08-20 央行公告内置一年期 3.0%，显示日期并提供原文链接；屏幕、复制和保存的借款结果仅去掉“原版计算过程与说明”标题，余下 HTML 逐字保留。引擎、五动画及其余已确认要求不变。

该公告值不声称实时最新或自动匹配历史同期；公告适用期为发布日至下次发布前。原文、哈希、原版两处 GetLPR_Year 调用及百分数口径见 [来源凭证](ui-redesign/evidence/loan-interest-80/pbc-lpr-20260820-source.json)。本机完整业务与定向测试编译通过，162 原数值、48 原正文、3% 边界与元/万元通过，9 项静态通过；原生 B01 为 6通过/1失败，失败为复制时系统剪贴板写入错误，原日志保留，定向复核另记。

候选03入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_借款利息候选_20261016_03/START.cmd`；Runtime `b549e8ad21b78b017f3fab49230985ad94237da1` / `checkpoint/20261016-loan-interest-r2-source`，EXE SHA256 `09e2fb3634eb526f5da6a53b71b82042fcef8f6a9b0ecfb61ebf7d56a5cbe6b9`，manifest SHA256 `f58184aebfb69c0789296a3bd2468794b20b94e427c4d8bac57d0081a57e7463`。资料基线及Qt5.9/MinGW5.3 Release -O2配置沿统一包；5529项打包及运行后复核无差异，两个历史报销模板差异继续披露。

包级 `GUI-80-R2-PACKAGE03-20261016-B01` 健康0、直接EXE正式主窗可见/响应、实际加载包内qwindows且匹配清单、正常关闭退出0；PID9972/9712及直接子进程释放，0截图。未执行START.cmd或本包安装/四报告验证，不继承旧包实测结论。见[候选03证据](ui-redesign/evidence/loan-interest-80/r2-package03-health-window.json)。交接检查点 `checkpoint/20261016-loan-interest-r2-package`，文档起点/回退为Runtime b549e8ad；运行回退用保留的候选02整目录，统一整合入口不变。下一步核对远端PR/标签/checks后记录用户对候选03的验收；CI付款/额度阻碍与用户待验分列，未合并、未客户发布。以下较早版本记录均为历史。

2026-10-16 latest Issue80 checkpoint: `checkpoint/20261016-loan-interest-b03-verified`; base / documentation rollback `8d1ec98b7b39db3e9deb45b463371749dacb92e2`; runtime unchanged `a79e210ada0599ab0ddf19fb9e680b3e489fbef1`. User-authorized visible B03 direct-EXE startup PASSED: visible/responding formal main window, manifest-matching package qwindows.dll, normal exit 0, no owned PID/direct children remaining. Zero screenshots. B01/B02 failures below are historical and preserved. Candidate02 EXE/manifest/old packages unchanged. Next: verify remote publication/checks and record user acceptance (pending). See [B03 evidence](ui-redesign/LOAN_INTEREST_80.md#2026-10-16-b03-verified-startup).

2026-10-16 Issue80 checkpoint: `checkpoint/20261016-loan-interest-b02-evidence`; base / documentation rollback `7d93255611dea037cef9ca4a93cfcdd8e4746b80`; runtime unchanged `a79e210ada0599ab0ddf19fb9e680b3e489fbef1`. B02 direct-EXE probe failed to find a visible formal main window and required bounded termination (probe 1 / application -1); PID and direct children absent after cleanup. Loaded plugin path remains unverified. Prior evidence commit/tag now published; CI still blocked by payment / spending limit. User acceptance pending. Next: coordinator-reviewed visible-launch diagnostic after explicit visible-window authorization, no automatic rerun. See [B02 record](ui-redesign/LOAN_INTEREST_80.md#2026-10-16-b02-evidence-checkpoint). Older B02-pending statements below are historical.

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 借款利息模块阶段（Issue80，未合并）

[Issue80](https://github.com/jmgim6276-arch/caishui-suiyue/issues/80) 已获用户实施授权及80-R1“你做动画”修订；固定Base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，分支 `codex/next-80-loan-interest`，源码检查点 `checkpoint/20261014-loan-interest-ui`，交接检查点拟 `checkpoint/20261014-loan-interest-handoff`，[Draft PR132](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/132)目标main。执行者 `01a135a8-6537-7681-bb4a-f61afa64b8e0`；本轮协调者 `01a13595-be84-7423-8a84-0296b2ee751e`，旧协调ID只作历史依据。

个人与企业借款同页、金额固定元、原完整正文直接显示；新增五个有依据的分步动画，不更改税务引擎及数值。私有面板、动画、限定workspace接入、两个共享测试函数及本模块版本段均已获得范围回执。详见[模块范围、依据与验证安排](ui-redesign/LOAN_INTEREST_80.md)。

运行源码已冻结 `a79e210ada0599ab0ddf19fb9e680b3e489fbef1` / `checkpoint/20261014-loan-interest-ui`，完整business_engine EXE SHA256 `04ea7d559ee0bb918d7c199b7a3445b8efe609baf5c339191fd123c642c4a169`。定向及完整业务编译、162组原数值/单位等价、48组完整正文和边界通过；N0旧阶段6/0/0，新增动画及最长正文N1实际7/0/0（均含init/cleanup），0截图，五入口重开/暂停/重播/离页计时器销毁通过。共享GUI4/0/0、主页面8张和动画5张逐图检查通过，截图两轮预算耗尽；共享数值11/0/0、本地9项静态检查退出0。用户尚未验收。

首个候选`财税工资_借款利息候选_20261014_01`健康检查0，但打包漏读原清单auxiliaryFiles中的匿名示例，安装验证65，原候选和失败证据保留。打包阶段检查点 `checkpoint/20261014-loan-interest-package`，仅修复打包/记录，运行源码保持a79。第二个独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_借款利息候选_20261014_02/START.cmd`，健康/安装均0、5529文件运行后复核无差异；manifest SHA256 `0ebdf3730ae7e5d994b501411aeb1ae6704c910656ca41dcc88d8186fbde4c72`。真实启动B01已有主窗/响应，但插件枚举失败1、程序退出码未捕获；B02待独立时段。统一运行包与Runtime仍按下节。源码与交付记录分别绑定，打包脚本验证运行源码至交付提交的应用源码无差异。

两份报销模板与统一包旧manifest的差异继续披露，新包不覆盖旧包、不修改旧清单掩盖差异。源码回退另建worktree取11d；运行回退仍用下述20261010_02整目录。远端三个CI为FAILURE：账户支付/额度使作业未启动。下一步完成B02实际插件检查并交用户试用，验收须绑定候选包、运行源码与PR head；执行者不合并。详见本模块证据。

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
