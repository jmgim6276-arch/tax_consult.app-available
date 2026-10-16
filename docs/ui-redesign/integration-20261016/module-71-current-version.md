# 当前版本与下次续做

## Issue71：2026-10-15 独立候选包验证与待用户验收

文档检查点 `checkpoint/20261015-individual-company-package`，起点/文档回退 `9168713a3e26ce56243eb49c768e4a8b73d9d63a`；本次只记录包级实际结果，不变更应用源码与运行包。Runtime仍为同提交 / `checkpoint/20261015-individual-company-button-fit`。现役统一218e包未替换，旧包全部保留。

新独立内部候选入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_个体公司对比_20261015_02/START.cmd`。manifest SHA256 `3495df465bd9ad54acfad8fd1ac7a378982412cfebfd54ef92b0e48e1a4f4e38`，EXE SHA256 `d5b016e2927a7b9b23b490f85d938d1e653029e87a9a2427d1653e442bb5e35b`。5527项声明文件在打包后及运行后均逐件长度/hash匹配。两份报销模板只在新包采用回退包匹配原清单的字节，来源见manifest；不改旧包。

已按独立ID串行运行且每批核父子进程释放：健康B01 exit0/11.27秒；REPORTS-B01 exit0/67.74秒，149文章、1506合同、包内PPT环境及财务/税务HTML和PPTX四产物通过；两PPTX的ZIP CRC及全部XML解析通过，仅结构证据。WINDOW-B01 exit0/3.71秒，本PID正式可见主窗响应WM_NULL、WM_CLOSE正常退出，四个Qt DLL均从新包加载且hash匹配。主窗探针直接启动包内同一EXE；START.cmd仅核字节，未把直接EXE启动冒充实际执行启动器。[包级凭证](ui-redesign/evidence/individual-company-20261015/package-stage.json)。

本轮新图0，视觉2/2耗尽；B03按钮/键盘/两个尺寸216全文及弹窗4P0F保留。退出按钮样式恢复仍只静态核对；最新完整共享/私有套件、用户验收、真实系统DPI、干净Windows、生产账号和全部原报告等价未完成。R1共享失败超时、R2失败及B01/B02失败不改记成功。

源码阶段PR124远端head/peeled tag已核9168713；该提交3项CI FAILURE逐项注释为账户付款/支出上限导致job未启动。本机9静态/B03/构建/包级结果独立，不把CI记通过。文档新head/tag/checks由远端读回及Issue71回执记录；PR保持Draft，未合并、未客户发行。

下一步：向用户提供上述候选入口，记录绑定该候选的实际验收；用户验收和共享回归限制单独处理，由协调者决定后续整合。本阶段不再自动截图或追加GUI验证。源码回退另建ad0b/11d工作树；运行回退20261010_02整目录。以下内容为保留历史阶段，待运行项已由本节更新。

## Issue71：2026-10-15 按钮防裁切与单选引导

本分支当前阶段为 `checkpoint/20261015-individual-company-button-fit`，起点/本次源码回退 `ad0b460d8b0587a6b959bbdc3f90ea30ae29ab59`；业务共同基线仍11d。关联 [Issue71](https://github.com/jmgim6276-arch/caishui-suiyue/issues/71) 和 [Draft PR124](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/124)。按用户转交，本轮执行会话为 `01a13f07-14db-7c52-80df-c04e5bb644e3`，协调者不变。

保留两组“按实际情况选择一项”引导及原三项语义；本页计算按钮允许横向布局分配，局部取消纵向内边距，保持32px高度、原字号和聚焦边框。修正测试从整窗口查找同名primaryButton的问题，限定当前面板且断言唯一；保留可见、父链裁切、键盘触发和216全文判定，补充普通/聚焦/悬停/按下状态文字包含。

实际 B01：普通窗口仍3P/1F，isVisible失败；B02：限定按钮后可见通过，文字内容矩形包含失败，3P/1F；非show测量证实全局padding使内容高度10px小于文字20px，局部修复后为30/28px。B03 `I71-NOCAP-20261015-B03`：4P/0F/0Skip，exit0，PID18100已释放，9.84秒；1248×828与1360×860、四态按钮、键盘计算、每尺寸216全文和弹窗槽通过。[本轮凭证](ui-redesign/evidence/individual-company-20261015/stage.json)。离场样式保存/恢复仅静态确认，不宣称新的跨场景运行验证。

R1私有11P/0F，8图；共享超时且intermediary失败，无最终总数。R2仅2张弹窗图、3P/1F，失败保留；视觉额度已2/2，本轮零新增截图，不补拍。完整私有/共享最新源码套件、完整候选运行、真实系统DPI及用户验收仍未完成；本次成功不能替代视觉验收。

Qt5.9/MinGW5.3 Release完整business_engine编译exit0（-O2，无新增全局-ffloat-store），独立EXE `build/business-engine/release/caishui-ui-shell-i71-20261015.exe` SHA256 `d5b016e2927a7b9b23b490f85d938d1e653029e87a9a2427d1653e442bb5e35b`；测试EXE `37fd21b66f5aa2db5f6a6fd24d0965f734a16ce85a0a7bd29662ea539a351b51`。运行状态 pending，本阶段不变更现役统一218e包。新完整候选另建目录并在随后包级记录绑定源码/manifest/入口；窗口及健康检查另申请槽。旧 `_01` 与运行回退 `财税工资_统一整合_20261010_02` 整目录保留。

下一步：提交检查点并核远端PR/head/tag/checks，独立打包、逐件核清单，再申请候选运行槽。未合并、未客户发行。以下2026-10-14内容为历史阶段记录，其中0/2截图及旧续做项已由本节取代。

## Issue71 个体/公司缴税对比：原生定向验证阶段

[任务71](https://github.com/jmgim6276-arch/caishui-suiyue/issues/71)从固定`11d49319e2e39cd6be86ecff55def5d5366aa50e`在`codex/next-71-individual-company`独立工作树实施，PR目标main。[协调范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/71#issuecomment-6164890962)仅批准精确`individual-company`页面及本场景共享接缝；其他个体户模式和居间费原worker不改。

本页已接入原字段单选布局、固定元及旧万元草稿归一、现有社保/专项弹窗、完整原文结果和退出恢复。专用、共享及完整business_engine编译退出0；9项静态退出0，共享无图引擎7/0/0（含3564函数、414完整worker输出），专用无图7/0/0。N0为5/1/0，216正文在1248×828及1360×860完整显示；默认专项测试期望错误保留。N1缺二次资格确认编排，中止exit -1、仅init pass。N2为4/1/0，两弹窗槽及准确Yes/No、默认8900/preview10500/全取消0/婴幼儿2000通过，新增按钮额外6px假设失败。N3以Qt真实文字矩形核验后3/0/0，12真实PDF目标、完整保存、清空/错误、ABA单位恢复、在途失效及权限拒绝通过。原失败/中止日志全部保留，不改记整套成功。正式视觉、完整私有/共享套件及完整包运行尚待，截图最多2轮、当前0/2。详见[本模块记录](ui-redesign/INDIVIDUAL_COMPANY_QT.md)。

统一现役包及其运行源码仍为下节218e，未替换；新模块用户验收为false。新独立候选`财税工资_个体公司对比_20261014_01/START.cmd`已校验5527文件；源码`7f77b66d102ea88c8dd73d845ae5b538f6b7487d`，EXE `6fe84a416916ab52f0325552a947ce10ebee8154433931d6325c3a8b4a1ac7f0`，manifest `9b3c298775ff8738ea3716d78295cfdd6e239751bac249b42dd6b29a50e9a08b`，实际运行尚待。2026-10-14复核现役两份费用报销模板（横版3行、竖版6行）与原manifest存在差异；新候选取回退包中匹配原清单的字节并单列来源，不改旧包或原清单。源码回退另建11d工作树，运行回退20261010_02整目录，历史失败/未验继续保留。

源码阶段检查点`checkpoint/20261014-individual-company-implementation` → `7f77b66d102ea88c8dd73d845ae5b538f6b7487d`，[Draft PR124](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/124)。本次测试/记录阶段拟用`checkpoint/20261014-individual-company-native`，app树仍`8118a882eed22e03c4b018d2061d4ef820b7d0bd`。专用EXE `9ccd37d8da2215650e2c3def01b23c8510a2140895cf8fd6d004d78c89228021`；共享EXE `e260d2948e7b82d094c7a55dcaf7df7c38bc0de5e508523761e5217b77ca4c66`仅迁移本页旧表单几何断言，完整运行待验。7f的三个远端regression-checks均FAILURE且无step启动，GitHub注释为账户付款失败或支出上限不足，需所有者处理后重跑；本阶段远端head/tag/checks在Issue71核对。Runtime现役218e未变，回退`11d49319e2e39cd6be86ecff55def5d5366aa50e`；本阶段不是完整交付。

下一步：取得新GUI实际开始编号后运行首轮private完整套件8图及shared完整套件（含内置grab），再验完整候选健康/四报告/自有窗口；通过后绑定源码与候选交用户试用。执行者不合并。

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
