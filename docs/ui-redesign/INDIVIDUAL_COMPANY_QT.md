# 个体/公司缴税对比：本轮实施记录

任务：<https://github.com/jmgim6276-arch/caishui-suiyue/issues/71>；父任务66。需求、授权、后续修订以任务Issue及用户原会话为准。

## 固定起点与联系

- 业务起点：`checkpoint/20261013-module-integration-closeout` → `11d49319e2e39cd6be86ecff55def5d5366aa50e`；PR目标main。
- 文档快照：`checkpoint/20261013-next-round-launch-kit` → `acb29b26a1fcd561842793abad6f16bb71a9064e`。读取文档不改变业务起点；PR115/116仅文档依赖。
- 独立分支：`codex/next-71-individual-company`；工作树：`C:/Users/10255/.paseo/worktrees/1j4cssp1/weak-koala/build/individual-company-worktree`。原weak-koala工作树保留。
- 执行者Codex/codex_tui：`01a135a1-2007-7943-b246-88509ead30f1`。
- 协调者Codex/codex_tui：`01a13595-be84-7423-8a84-0296b2ee751e`。共享范围与GUI排程单独核验回执；工具投递不等于批准。
- SCOPE-71最终直接回执已收并回告，关联[精确范围](https://github.com/jmgim6276-arch/caishui-suiyue/issues/71#issuecomment-6164890962)。已据此接线，无需重复申请；GUI仍按串行开始回执执行。
- 需求TXT SHA256：`ac1913bf7cf72ad1c4f0b3f29aa0b02d338be56a365da2113274209b8719b943`。明确授权实施、新候选包、自测后交用户试用及提交/推送/PR；未授权额外Agent、执行者合并、发布或旧现场清理。

## 布局与合同

参考图2的控件布局、文案和编辑图标位置，保留蓝白主题、Microsoft YaHei UI及原计算逻辑。图2实际路径为`C:/Users/10255/Pictures/Screenshots/个体公司缴税对比/屏幕截图 2026-10-14 161928.png`，SHA256 `cdb15626f6b251485198677dfaabef3e8d720ee2b5fd06b755f8e31b8ddb7474`。路径移动不改变参考版本。

输入仍为gross/cost/region/payment/individualSocial/companySalary/salary/bonus/social/fund/special。两组单选保留原枚举0/1/2，固定元。社保/公积金与专项扣除使用现有弹窗，仅确认回填；取消不改，重开保留，手填撤销对应配置快照。确认前后核对页面权限和revision，过期回复丢弃。页面结果复用HistoricalSmartTaxWorkers::IndividualCompany完整段落，不复制算法。

可见结果仅移除通用包装标题“原版计算过程与说明”并转换原深色背景下的文字色；每个原段落、数值、标点必须保留。完整保存内容仍沿用原HTML合同。禁止通过缩短正文、放宽数字oracle或字号无限缩小达标。

最小主窗口沿用1248×828，另验1360×860。页面、输入及结果不滚动，正文13–14px；验证实际控件边界、可见结果文档高度和横向范围。若原文无法容纳须报告具体冲突。

## 验证安排与当前证据

- 专用工程：`tests/individual-company-panel-test.pro`。Qt5.9/MinGW5.3 i686 Release -O2编译；全局无-ffloat-store，历史worker局部设置保持。
- 原worker-oracle中216个本场景完整输出SHA256逐一核对；两种预览字号逐字保留原结果正文。元/万元等金额、原有错误、工资低于/等于社保公积金、总收入低于/等于工资奖金、零/负/超范围/非法枚举均检查。
- 首次专用测试因把通用包装标题误算为预览正文而失败；失败日志保留。测试明确要求原文以该固定标题开头，仅除去该标题后全文比较，原哈希断言不变。
- 当前无图逻辑执行：6 passed / 0 failed / 0 skipped；含QtTest初始化/清理项。包括共用控件父宿主、尺寸、布局占比、样式、文档样式及滚动策略恢复。offscreen字体目录警告保留，此结果不证明原生GUI外观。首次失败和阶段通过日志位于[evidence/individual-company-20261014](evidence/individual-company-20261014)。
- 原生待验：未确认、选中、确认、取消、重开、手填失效、配置过期、切页过期确认、权限拒绝；实际测算、清空、错误及ABA恢复（individual-company→individual-books→individual-company，另验annual-planning独立弹窗状态）。共享回归与GUI按协调串行安排。
- 用户授权最多两轮集中截图；当前0/2。正式截图必须加载应用Fusion/字体/styles.qss；同一批覆盖两窗口、空结果/实算全文和两个弹窗。Qt QWidget无适用网页DOM/CSS检测器，不将离屏逻辑测试算视觉通过。

接线后增加旧万元草稿归一验证，专用无图7/0/0；共享`scenarioContracts calculationExamples sourceOracle restoredWorkerOracle boundaryAndValidation`为7/0/0（3564原函数与414完整worker），9项仓库静态检查退出0。两个测试工程均重新qmake并编译，Makefile已记录私有头依赖。

共享接缝实际函数：workspace构造的本场景结果菜单、OpenScenario焦点、ShowCategories失效、UpdateBodyLayout、ChangeScenario创建/清理及草稿归一、新BuildIndividualCompanyPanel、ChangeUnit、InvalidateResult、Calculate/CalculationFinished和OpenReport精确场景分支；mainwindow仅SidebarArticlesForScenario真实7项；app工程仅私有头条目。共享测试`uiLifecycleAndCapture`仅将本页原容器几何判定迁移至活跃私有面板，明确检查原输入/六单选/固定元/隐藏报告；其他场景和金额、完整保存、滚动判定保留，应用代码未因此修改。新共享EXE `e260d2948e7b82d094c7a55dcaf7df7c38bc0de5e508523761e5217b77ca4c66`编译exit0，完整运行尚待。

## 交付、回退与未验

编译/纯逻辑阶段检查点：`checkpoint/20261014-individual-company-implementation`，提交及远端peeled标签`7f77b66d102ea88c8dd73d845ae5b538f6b7487d`；[Draft PR124](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/124)目标main。Git HTTPS三次连接reset后，经Git Database API原样发布并核对全部对象SHA；不是Git push成功。该head的三个远端regression-checks均FAILURE，job没有开始任何step；GitHub注释为账户付款失败或支出上限不足，需所有者处理后重跑。

独立候选`财税工资_个体公司对比_20261014_01/START.cmd`已生成并核对5527项长度/hash；源码7f77b66d，EXE SHA256 `6fe84a416916ab52f0325552a947ce10ebee8154433931d6325c3a8b4a1ac7f0`，manifest SHA256 `9b3c298775ff8738ea3716d78295cfdd6e239751bac249b42dd6b29a50e9a08b`。两份报销模板只在新候选中取回退包内匹配原清单的字节，真实来源及原包漂移写入新manifest。包内实际运行及用户试用尚待。

现役完整包仍为`财税工资_全模块整合_20261013_01/START.cmd`，源码`218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。

完整business_engine初次直接调用因PowerShell执行策略被拦截，未启动编译；随后用进程级`-ExecutionPolicy Bypass`运行仓库脚本，未修改系统策略。完整构建及后续私有头增量构建分别保留日志；完整程序编译与实际包运行仍分开。

GUI-71-N0取得协调实际开始回执后运行`privateDialogTransactions workspaceLifecycle fullResultsFit workspaceDialogs`，exit1，5 passed / 1 failed / 0 skipped，21244ms；不设置任何捕图变量，截图仍0/2。workspace生命周期/ABA/保存/过期回复、两个尺寸全部216正文完整显示、页面现有弹窗通过。唯一失败是测试将公共专项弹窗默认勾选误当未选，实际8900元与期望0不符；保留[native-preflight.txt](evidence/individual-company-20261014/native-preflight.txt)。测试已明确先核默认monthlySpecial8900及preview10500，再取消全部选项核0、仅婴幼儿核2000；公共算法和默认未改。补充12条资料链接的实际文件目标及文字宽度核验，新测试EXE SHA256 `2f12a1ef18e74778203942e7a999b3a9d7da869bfce1d9cf1c1de80c78a0e18a`，请求N1短槽复验。N0时段已释放，后续须另收开始回执。

GUI-71-N1在实际开始回执后运行2f12测试，进入专项二次确认时未完成；测试未编排原有“扣除资格复核”操作。按完整EXE路径核对后只终止自身PID45884，进程exit -1；日志只有init pass，不记功能通过，workspaceLifecycle未执行。保留[native-corrected-inputs-aborted.txt](evidence/individual-company-20261014/native-corrected-inputs-aborted.txt)，时段已释放、截图仍0/2。核对公共弹窗工作文件blob等于HEAD `d50f3f1bdf78edb00e57286c28aa323d8136d4d0`，并非本轮新增业务流程。

现专用测试显式匹配父Dialog、标题/完整正文、Yes/No按钮角色及默认No，并分别验Yes回填、No后取消不回填；2秒未匹配必须失败并关闭，不统一接受警告。新专用EXE SHA256 `9f700f89274175fa0e5bd29c5fab52efcb9e826778c5c926eeac41bd90c0dc75`，编译exit0；请求N2运行`privateDialogTransactions workspaceLifecycle workspaceDialogs`，收到新的实际开始回执前不运行。N0和N1原证据继续保留，N0未编排二次确认的部分待本轮明确重验。

源码回退须另建worktree到11d，保留原现场；运行回退使用`财税工资_统一整合_20261010_02`整目录。现役两份费用报销模板与manifest不符，旧包不覆盖、不修改清单掩盖；新候选如采用其他依赖来源，必须记录真实路径和哈希。

历史奖金额外压缩39px压力失败继续保留；整合包用户整体验收、干净Windows、生产账号、全部原报告等价未验。自测通过不等于用户验收；最终结论须绑定日期、范围、具体候选包、源码和PR head。执行者不合并，用户验收后由协调者核验并处理。

### N2实际复验与N3完成

GUI-71-N2已实际执行并释放，日志见[evidence/individual-company-20261014/native-exact-confirmation.txt](evidence/individual-company-20261014/native-exact-confirmation.txt)。exit1，4/1/0，4214ms，零截图；privateDialogTransactions、workspaceDialogs通过，准确二次Yes/No、默认8900/preview10500/全取消0/婴幼儿2000均实测。workspaceLifecycle在底部“个体户和公司的区别”按钮额外6px宽度假设处失败，后续步骤本次未执行。

原footer样式水平padding为0、border为0，额外6px没有合同来源。新断言改为Qt SE_PushButtonContents与itemTextRect真实内容/文字矩形完整包含，逐12链接输出几何并保留目标PDF、完整保存及ABA判定，不改产品。新private EXE `9ccd37d8da2215650e2c3def01b23c8510a2140895cf8fd6d004d78c89228021`编译exit0，GUI-71-N3获实际开始编号后运行workspaceLifecycle，exit0、3/0/0、1946ms，零图且已释放。全部12真实PDF目标、文字完整包含、HTML逐字保存、清空/错误、ABA单位恢复、在途失效及权限拒绝通过；首footer内容/文字矩形均为QRect(0,2 117x19)。见[native-material-geometry.txt](evidence/individual-company-20261014/native-material-geometry.txt)。

本次测试/记录阶段检查点拟用`checkpoint/20261014-individual-company-native`，app树仍`8118a882eed22e03c4b018d2061d4ef820b7d0bd`，运行源码仍7f，现役统一包218e未替换。阶段凭证见[native-stage.json](evidence/individual-company-20261014/native-stage.json)。旧失败和中止保留；截图0/2、完整私有/共享套件、完整包运行、用户验收仍待。首轮请求为私有全套8图加共享完整套件内置grab，须另收实际开始编号，不复用N3。

## 2026-10-15 接手与按钮修复

本分支当前阶段为 `checkpoint/20261015-individual-company-button-fit`，起点/本次源码回退 `ad0b460d8b0587a6b959bbdc3f90ea30ae29ab59`；业务共同基线仍11d。关联 [Issue71](https://github.com/jmgim6276-arch/caishui-suiyue/issues/71) 和 [Draft PR124](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/124)。按用户转交，本轮执行会话为 `01a13f07-14db-7c52-80df-c04e5bb644e3`，协调者不变。

保留两组“按实际情况选择一项”引导及原三项语义；本页计算按钮允许横向布局分配，局部取消纵向内边距，保持32px高度、原字号和聚焦边框。修正测试从整窗口查找同名primaryButton的问题，限定当前面板且断言唯一；保留可见、父链裁切、键盘触发和216全文判定，补充普通/聚焦/悬停/按下状态文字包含。

实际 B01：普通窗口仍3P/1F，isVisible失败；B02：限定按钮后可见通过，文字内容矩形包含失败，3P/1F；非show测量证实全局padding使内容高度10px小于文字20px，局部修复后为30/28px。B03 `I71-NOCAP-20261015-B03`：4P/0F/0Skip，exit0，PID18100已释放，9.84秒；1248×828与1360×860、四态按钮、键盘计算、每尺寸216全文和弹窗槽通过。[本轮凭证](evidence/individual-company-20261015/stage.json)。离场样式保存/恢复仅静态确认，不宣称新的跨场景运行验证。

R1私有11P/0F，8图；共享超时且intermediary失败，无最终总数。R2仅2张弹窗图、3P/1F，失败保留；视觉额度已2/2，本轮零新增截图，不补拍。完整私有/共享最新源码套件、完整候选运行、真实系统DPI及用户验收仍未完成；本次成功不能替代视觉验收。

Qt5.9/MinGW5.3 Release完整business_engine编译exit0（-O2，无新增全局-ffloat-store），独立EXE `build/business-engine/release/caishui-ui-shell-i71-20261015.exe` SHA256 `d5b016e2927a7b9b23b490f85d938d1e653029e87a9a2427d1653e442bb5e35b`；测试EXE `37fd21b66f5aa2db5f6a6fd24d0965f734a16ce85a0a7bd29662ea539a351b51`。运行状态 pending，本阶段不变更现役统一218e包。新完整候选另建目录并在随后包级记录绑定源码/manifest/入口；窗口及健康检查另申请槽。旧 `_01` 与运行回退 `财税工资_统一整合_20261010_02` 整目录保留。

下一步：提交检查点并核远端PR/head/tag/checks，独立打包、逐件核清单，再申请候选运行槽。未合并、未客户发行。以下2026-10-14内容为历史阶段记录，其中0/2截图及旧续做项已由本节取代。



## Issue71：2026-10-15 独立候选包验证与待用户验收

文档检查点 `checkpoint/20261015-individual-company-package`，起点/文档回退 `9168713a3e26ce56243eb49c768e4a8b73d9d63a`；本次只记录包级实际结果，不变更应用源码与运行包。Runtime仍为同提交 / `checkpoint/20261015-individual-company-button-fit`。现役统一218e包未替换，旧包全部保留。

新独立内部候选入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_个体公司对比_20261015_02/START.cmd`。manifest SHA256 `3495df465bd9ad54acfad8fd1ac7a378982412cfebfd54ef92b0e48e1a4f4e38`，EXE SHA256 `d5b016e2927a7b9b23b490f85d938d1e653029e87a9a2427d1653e442bb5e35b`。5527项声明文件在打包后及运行后均逐件长度/hash匹配。两份报销模板只在新包采用回退包匹配原清单的字节，来源见manifest；不改旧包。

已按独立ID串行运行且每批核父子进程释放：健康B01 exit0/11.27秒；REPORTS-B01 exit0/67.74秒，149文章、1506合同、包内PPT环境及财务/税务HTML和PPTX四产物通过；两PPTX的ZIP CRC及全部XML解析通过，仅结构证据。WINDOW-B01 exit0/3.71秒，本PID正式可见主窗响应WM_NULL、WM_CLOSE正常退出，四个Qt DLL均从新包加载且hash匹配。主窗探针直接启动包内同一EXE；START.cmd仅核字节，未把直接EXE启动冒充实际执行启动器。[包级凭证](evidence/individual-company-20261015/package-stage.json)。

本轮新图0，视觉2/2耗尽；B03按钮/键盘/两个尺寸216全文及弹窗4P0F保留。退出按钮样式恢复仍只静态核对；最新完整共享/私有套件、用户验收、真实系统DPI、干净Windows、生产账号和全部原报告等价未完成。R1共享失败超时、R2失败及B01/B02失败不改记成功。

源码阶段PR124远端head/peeled tag已核9168713；该提交3项CI FAILURE逐项注释为账户付款/支出上限导致job未启动。本机9静态/B03/构建/包级结果独立，不把CI记通过。文档新head/tag/checks由远端读回及Issue71回执记录；PR保持Draft，未合并、未客户发行。

下一步：向用户提供上述候选入口，记录绑定该候选的实际验收；用户验收和共享回归限制单独处理，由协调者决定后续整合。本阶段不再自动截图或追加GUI验证。源码回退另建ad0b/11d工作树；运行回退20261010_02整目录。以下内容为保留历史阶段，待运行项已由本节更新。
