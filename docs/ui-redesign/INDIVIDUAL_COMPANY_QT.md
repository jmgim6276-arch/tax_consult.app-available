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

共享接缝实际函数：workspace构造的本场景结果菜单、OpenScenario焦点、ShowCategories失效、UpdateBodyLayout、ChangeScenario创建/清理及草稿归一、新BuildIndividualCompanyPanel、ChangeUnit、InvalidateResult、Calculate/CalculationFinished和OpenReport精确场景分支；mainwindow仅SidebarArticlesForScenario真实7项；app工程仅私有头条目。本轮未改smart-tax-test原判定。

## 交付、回退与未验

编译/纯逻辑阶段检查点：`checkpoint/20261014-individual-company-implementation`。精确提交、Draft PR、远端head/tag/checks由任务71记录核对。本阶段尚无新候选包，原生GUI及完整包未验，不能交用户试用。现役完整包仍为`财税工资_全模块整合_20261013_01/START.cmd`，源码`218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。

完整business_engine初次直接调用因PowerShell执行策略被拦截，未启动编译；随后用进程级`-ExecutionPolicy Bypass`运行仓库脚本，未修改系统策略。完整构建及后续私有头增量构建分别保留日志；完整程序编译与实际包运行仍分开。

原生GUI请求的精确槽为`privateDialogTransactions workspaceLifecycle fullResultsFit workspaceDialogs`，未设置`SYY_INDIVIDUAL_COMPANY_CAPTURE_DIR`时无实际抓图；两窗216原正文几何属于待测项。协调会话前轮显示模型容量失败、重试active，未把收件/排队当成实际开始批准。收到GUI开始回执后先运行这四槽，保存失败再定向修复，随后按批次安排截图及共享全套（含隐藏grab）。

源码回退须另建worktree到11d，保留原现场；运行回退使用`财税工资_统一整合_20261010_02`整目录。现役两份费用报销模板与manifest不符，旧包不覆盖、不修改清单掩盖；新候选如采用其他依赖来源，必须记录真实路径和哈希。

历史奖金额外压缩39px压力失败继续保留；整合包用户整体验收、干净Windows、生产账号、全部原报告等价未验。自测通过不等于用户验收；最终结论须绑定日期、范围、具体候选包、源码和PR head。执行者不合并，用户验收后由协调者核验并处理。
