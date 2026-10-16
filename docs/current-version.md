# 当前版本与下次续做

## Issue79 税负率控制测算候选阶段（未合并、未用户验收）

候选03启动补验已完成（2026-10-16，协调ID `I79-CANDIDATE03-STARTUP-20261016-B01`）：UTC03:49:15.370–03:49:21.470，launcher12776/app39204，主窗响应、WM_CLOSE后双方实际exit0，无强制回收，CIM精确路径/PID/直接子进程剩余0。日志SHA256 `5bd5464500fea9d0e8b560f063f0e8cbde22b2491c20f7fe730237de6d3561a4`。仅验证启动/响应/关闭，不替代修复后用户页面验收；截图/输入/保存0，manifest中的pending保留为生成时状态，后验事实见独立日志。源码与包哈希不变，文档交接检查点`checkpoint/20261016-tax-burden-input-candidate`。

最新输入框修复候选入口：`C:/Users/10255/Documents/财税分析工具验收/税负率控制_20261016_03/START.cmd`。运行源码`e95f911a6baa7feef4c3129fcadf122b36188951`，检查点`checkpoint/20261016-tax-burden-input-frame`，5530项清单大小/SHA全匹配、无缺失/多余项；manifest `060bd5ec66008aa4a0fbd7c4db1c188ee708addbe6db358045c0904b6c963d35`，EXE `bf4c85bc04e9c81152b2a15cfc424a655c2c9e9b127941c3364a4034aedeb32e`。私有7/0/0、共享VAT3/0/0；远端e95f911三个checks均FAILURE，逐项annotation确认账户付款/额度导致job未启动。PR129仍OPEN/Draft，head和peeled标签匹配。候选启动及用户验收分别待记。旧_02、现役统一包与历史失败不变。后续记录检查点`checkpoint/20261016-tax-burden-input-candidate`。

2026-10-16 输入框裁切补充：在41f569c之后，仅对vat-sales/vat-credit五个数字输入控件局部覆盖`min-height:0px`，保留26px外框高度和公共样式；无金额算法或行业弹窗变化。原源码样式尺寸回归6通过/24失败，修复后私有7/0/0（两尺寸、正常/焦点/错误、完整可见区域、文字空间、原金额、零滚动及ABA），完整business_engine Release编译成功。初始visibleRegion探针未复现，日志虽名red实际通过，不能作为失败证据；最终改用区域差集验证完整覆盖。截图预算2/2，新增截图0。检查点`checkpoint/20261016-tax-burden-input-frame`，新候选_03待独立生成；旧_02与统一现役包保留。用户对修复后的实际界面验收待记。

2026-10-16 推送恢复：通过单次 Git 命令使用现有系统代理，源码远端 `available` 已接收 `a13fccfede4e6b9fb1c496d9d7fde69eb5efe6a3` 及五个阶段标签，peeled 标签逐项匹配。该head的CI实际FAILURE，annotation为账户付款/支出额度导致job未启动，不是测试通过。当前文档收尾检查点拟为 `checkpoint/20261016-tax-burden-remote-handoff`；运行源码仍为9dde，候选manifest/EXE不变。最终head与checks记入PR129和Issue79。

[Issue79](https://github.com/jmgim6276-arch/caishui-suiyue/issues/79)，独立分支 `codex/next-79-tax-burden`，固定base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，PR目标main；前阶段检查点 `checkpoint/20261014-tax-burden-inline-source`，行业参考检查点 `checkpoint/20261015-tax-burden-industry-reference`，R1修复与R2视觉复核检查点 `checkpoint/20261015-tax-burden-help-layout`。runner记录已标注 `checkpoint/20261016-tax-burden-startup-guard`；B02/B03候选启动阶段已标注 `checkpoint/20261016-tax-burden-candidate-smoke`。范围包括vat-sales/vat-credit双场景展示、VAT历史行业参考选择、草稿索引及两场景专属帮助行生命周期，不改引擎或金额算法；价税合计说明按79-R1改乘法。用户委托续做裁定与来源/交互边界见[Issue79评论](https://github.com/jmgim6276-arch/caishui-suiyue/issues/79#issuecomment-6191635286)。协调者Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`，执行者 `01a135a7-d4bd-75e0-ba34-f8a4b46e5d2b`。

最终VAT参考弹窗版offscreen私有N12 7/0/0、共享定向N9 3/0/0，业务版Release -O2编译成功。完整共享槽N13 offscreen在月薪分页处仍因垂直滚动最大值1px失败（日志保留），不是本轮VAT场景；旧N1原生年规划外层9px失败也保持可见。N2固定11d基线及原布局当前版分别3/0/0原生通过、年规划outer=0，未复现N1现象，不覆盖旧证据，也不推断所有环境无差异。视觉预算2/2已用完：R1原始15图发现帮助GIF早期白帧及帮助链接叠影；按协调批准范围修复容器生命周期，加入唯一实例/几何断言，并用帧变化信号等到GIF末帧采图。R2冻结修复版15图原生运行exit0/released，人工复核目标场景通过；两轮原图均保留。完整业务EXE编译 `57a7248e…` 通过（引用基础包既有parser/PDFium）。另行生成独立候选 `C:/Users/10255/Documents/财税分析工具验收/税负率控制_20261015_02/START.cmd`：源码commit `9dde146b8efd042bb02960abab788283ef10b33d`，manifest `ae34597af6b8df0fd7de3491c059a59b74fca4896c12348ad116635e99fddb2e`，EXE `57a7248eb303ea1c56311e0980956c6d30f2b693b5bde6eb0859325ce2547e0c`；5530条manifest记录全匹配，无缺失或未登记文件。协调启动ID `I79-CANDIDATE-STARTUP-20261016-B01`唯一尝试在预检发现另一目录的同名EXE PID31688，故拒绝启动候选，退出1；未碰该进程、未产生截图/输入/保存，不能宣称候选运行验证通过。完整失败记录见[预检证据](ui-redesign/evidence/tax-burden-20261014/candidate-02-preflight-collision.txt)；B03随后按新runner通过限定启动/关闭探测。候选完整包验证、用户验收未完成；候选_01仍绑定旧源码355。详见[本模块记录](ui-redesign/TAX_BURDEN_20261014.md)。

候选_02运行验证为部分通过：启动、可见主窗响应与正常关闭已验证（B03日志SHA `448ce8e7c851b95eea67b153c0ddbc3cf8c1c06d8d18976d84a076cdbbdf262c`）；完整包交互/报告回归与用户验收仍未完成。B01在预检发现同名PID31688属于另一包，因此没有启动或操作该进程；新runner `scripts/run-tax-burden-package-smoke.py` SHA256 `1712f0485263afdff478fca573b2ba39e8410946c21b852ac3431009db9c339c`改为逐个检查精确路径，将别处同名进程列为excluded，仅目标目录同路径进程阻止启动，无法核路径时安全拒绝。B02因协调ACK manifest哈希数字颠倒在身份预检退出1，候选未启动。B03按协调者核验的命令完成一次候选启动/正常关闭探测：应用PID39144、启动器PID23488、主窗WM_NULL响应、WM_CLOSE后app exit0，forced_reap=false，应用与启动器均释放；CIM确认候选路径、PID及启动器子进程无残留。证据日志SHA256 `448ce8e7c851b95eea67b153c0ddbc3cf8c1c06d8d18976d84a076cdbbdf262c`；本证据不验证计算页面或用户验收。完整命令文件及B01/B02预检失败分别留档。下方统一现役218e完整包入口和身份不变，新候选`moduleUserAccepted=false`，不继承上一轮验收。源码回退另树11d，运行回退下方20261010_02整目录；旧包两份报销模板漂移及历史未验保留。下一步：按最新交接检查点核对PR129远端head与checks；CI账户限制解除后补跑检查，并由用户验收Issue79目标操作。执行Agent不自行合并。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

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
