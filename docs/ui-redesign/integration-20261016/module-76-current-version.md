# 当前版本与下次续做

## 房屋出租 R11/R12 补充修正（2026-10-16）

检查点 `checkpoint/20261016-property-rental-receipt-button`；起点/源码回退 `4233cbaa5d08130df717177ec5ae0760110a89f1`；Issue76补充参考为133825/133837/133845三图。原要求无冲突，R10零租金校验保留。
恢复收据选项完整文案“不含税1000元以下直接用收据入账”，666元勾选后隐藏开票条件并生成原收据正文；原阈值/公式不变。计算按钮仅本页上下padding归零，原字体/尺寸/颜色不变，切页借用状态还原。
新定向离屏测试6/0/0：收据勾选/取消、13.32元结果、五状态按钮内容区、切页样式还原及R10/lifecycle。旧红测2失败保留；本次原生截图尚未运行，预算仍1/2，GUI时段待用户安排。
Runtime pending:checkpoint/20261016-property-rental-receipt-button。计划新入口 `C:/Users/10255/Documents/财税分析工具验收/房屋出租算税_验收包_20261016_02/START.cmd`，实际manifest/EXE及包级结果另记Issue76；包生成前不宣称交付成功。
上一验收包20261016_01运行源码4233cbaa，manifest 2b4734b0e2184785f979a17b214619237fcbb918d3c6d72734693c3d0381b15e、EXE fb6ea33b23096da2573e1fbe01b19679e0a2ed3505b14be33139c6d9fe91fa5f，完整业务/5529文件/健康和四报告通过，新包不覆盖旧包。下一步：完成02包验证并交用户验收；原生窗口专项/用户验收不推定通过。统一现役入口不变，执行者不合并。

## 房屋出租 R10 输入校验阶段（2026-10-16）

用户裁决零租金需要输入月租金，见 Issue76 comment-6208391156。空值或数值零提示“请输入月租金”，不启动计算并清除旧结果；正值、负值和非法输入仍走原计算/校验，仅本页修改。
检查点 `checkpoint/20261016-property-rental-required-rent`；Base/源码回退 `b7058da9e71fce90b5ae606643db77d1a19b5040`；Runtime unchanged:218e2d329171f54a4b756b75c89b1cad48f9b402。旧c08候选未重建，不含本次校验。
本轮Qt5.9/MinGW5.3 Release私有测试编译成功；offscreen requiredMonthlyRent + lifecycle 共4/0/0，exit0，覆盖空/零/-0/0.01/负数及错误恢复、旧结果清除和切页。不是原生视觉或用户验收。
旧候选本轮可见主窗口/PID/EXE身份通过，但已加载qwindows模块校验失败，响应/正常关闭未验，guard终止自启进程、0截图、槽已释放。B01及本次失败保留，证据见 evidence/property-rental-r10-20261016。
下一步：重建包含R10的新完整候选；补充插件枚举诊断后按串行时段验证响应及正常关闭，再交用户试用。执行者不合并。下方为原阶段记录，R10待裁决状态由本段取代。

## 房屋出租算税模块阶段（2026-10-14，用户验收待定）

Issue [76](https://github.com/jmgim6276-arch/caishui-suiyue/issues/76)，检查点 `checkpoint/20261014-property-rental-page-source`；固定base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，业务分支 `codex/next-76-property-rental`，PR目标main。执行/协调联系及精确SCOPE-76回执见[本模块记录](ui-redesign/PROPERTY_RENTAL_20261014.md)。
本次原生视觉证据文档提交拟标记 checkpoint/20261014-property-rental-native-visual；Runtime unchanged:218e2d329171f54a4b756b75c89b1cad48f9b402；代码仍为PR #127 head c08edd0。

本阶段恢复参考布局、固定元、原计算正文同屏及真实文章映射；原计算公式不改。原数值8745组含出租3168组、54场景契约/边界、3168组原源全文对照通过；完整business_engine Release -O2编译通过。私有UI离屏用例5/0/0；原生GUI-76-R1-20261014-2019预检与视觉各5/0/0、exit0，1248×828/1360×860全正文可见，首轮截图预算1/2（私测EXE，不是候选包窗口验收）。证据及PNG见模块记录。合同自动填写/完税证明/代开发票或收据及缺源动画按用户裁决单列，暂不可用。尚无用户试用验收。

Runtime `pending:checkpoint/20261014-property-rental-page-source`：新候选尚未完成验证。下方统一完整包入口、运行源码与旧包保持原状；两份费用报销模板旧包漂移仍存在，新候选仅可从已核验回退资源恢复并记来源。回退使用下方20261010_02整目录；源码在11d另建工作树。完整候选offscreen健康和匿名财务/税务HTML/PPTX生成已通过，5529项manifest声明文件核对通过；候选manifest/EXE身份见模块记录。候选自身PID窗口/正常WM_CLOSE、R10零租金裁决及用户试用验收仍待完成；运行源码未变。执行者不合并。

## 统一现役包（本模块候选不替换）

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


