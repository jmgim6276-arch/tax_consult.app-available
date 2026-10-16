# 当前版本与下次续做

## Issue81 工资弹窗定向补证完成（2026-10-16）

用户明确“允许”额外仅工资弹窗1轮1张，记录于[Issue81](https://github.com/jmgim6276-arch/caishui-suiyue/issues/81#issuecomment-6207068391)。原2/2轮和R2白窗失败保留，本新增额度1/1已用完。仅新增私有测试captureWageDialog：等待原生窗口exposed/active及输入/按钮可见、重绘并处理事件后单次截取弹窗frame；runner用正常可见启动替代Hidden。本轮构建exit0、原生3Pass/0Fail/0Skip、exit0、PID9832退出，恰1张；已看图确认四输入/确定取消完整、无问号、无白区或遮挡，弹窗视觉补证通过。[截图和日志](ui-redesign/evidence/vehicle-rental-81-wage-r3-20261016/wage-dialog.png)。这不重写旧白窗失败，也不推定用户验收。

检查点 `checkpoint/20261016-vehicle-rental-wage-evidence`；base/本阶段回退 `8924a121e19a9d8f3a23bf4358d505c0bb7b35ec`。应用与候选程序未变，运行源码仍0de2058，包入口及EXE/manifest哈希沿用下节；统一Runtime不变，未合并/发布。本轮未运行候选启动或重做安装验证，原tax-pptx/running仍未完成。下一步按独立串行安排完成候选启动/安装验证后交用户整体验收；不再申请弹窗重拍。

## Issue81 R2 续验检查点（2026-10-15）

检查点 `checkpoint/20261015-vehicle-rental-button-verification`，起点及文档回退 `0de205806831dfd5c6d6f8042283ef4904cd84c1`；应用源码未改。原生私有回归6/0/0、共享两槽4/0/0均实际exit0，进程已退出。最后第2/2轮capture程序3/0/0、6图；逐图确认五张主页面测算文字完整、结果及错误可见，但工资弹窗03图客户区空白，不能认定弹窗视觉通过。预算已耗尽，不自动重拍；下一步需用户明确允许后，仅对弹窗绘制就绪和原生捕图做定向补证。[本轮证据](ui-redesign/evidence/vehicle-rental-81-resume-20261015/summary.json)。

候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_租车租金_20261015_01/START.cmd`；运行源码0de2058，EXE SHA256 `cb3727c8b25c00173767d9ed4572e18e44a0b62f5e7df0420d91764de2c170cd`，manifest `658cdaf845a12b8a25d9c583d38a8df42a62d485a7221e23761ccf126024a25f`。本轮5531声明文件长度/hash全部一致，仅新增运行日志；候选原生启动待验，旧安装验证停在tax-pptx/running不记通过。统一Runtime及旧包保持，未用户验收、未合并或发布。PR130保持Draft；此前3项Source checks因GitHub付款/额度未启动而FAILURE，最终文档head检查须重新核对。

## Issue81 租车租金算税独立候选（进行中）

R2（2026-10-15用户补充）按钮文字上下裁切已定位：固定32px按钮继承上下10px padding，实际文字区10px小于19px字体。仅BuildVehicleRentalPanel局部padding改为0，正常/悬停/按下/禁用文字区30px、聚焦28px；同测试由2/1/0转3/0/0，切房租页样式恢复通过。完整business_engine与私有测试编译exit0；没有改字号、全局样式、公式或原文。检查点`checkpoint/20261015-vehicle-rental-button-padding`，base86c546，Runtime pending本检查点；旧03/02/01包与旧失败保留，下一候选另建20261015_01。B05未启动撤回；原生GUI及最终6图待新串行ID，视觉仍1/2，用户验收未发生。详见[按钮回归证据](ui-redesign/evidence/vehicle-rental-81-button-20261015.json)。

第三源码阶段`checkpoint/20261014-vehicle-rental-dialog-icons`补齐“去问号”：独立Qt5.9无show探针确认QDialog默认带WindowContextHelpButtonHint，故私有工资弹窗明确清除此hint，并添加原生运行断言；最终6图中的弹窗图将包含原生标题栏。业务/私有测试重新编译通过，尚未执行新GUI批次，视觉仍1/2。B04未启动撤回，01/02包保留，最终03候选另建；不以旧截图或旧退出记录覆盖新源码。

第二源码阶段 `checkpoint/20261014-vehicle-rental-contract-entry` 修正首轮视觉发现的合同入口绑定：使用索引明确关联本场景的原版 `doc-22fa5d5d8e1b6bb6/templates/租车协议.docx`，结果栏标题对齐“结果”；新增实际点击目标测试。仅此显示/绑定差异，完整业务和私有测试编译通过，最终原生复验待执行。下述第一源码阶段及01候选均保留，后续02候选另建，不能沿用01截图覆盖新行为。

第一源码 `ef51569040a69d96f4940c85e2ba7c2efa2d1c86` 的B03原生私有4/0/0、共享4/0/0、首轮6图3/0/0已经完成，视觉1/2；Hidden真实主窗口路径/响应/关闭和进程退出已证，ExitCode未捕获(null)，原20秒探针失败保留。01包5531声明hash/bytes、健康/安装和四类实际导出检查通过（财务17页、税务21页）。PR130已OPEN/Draft，远端源码head/tag一致；三项Source checks因GitHub账号付款/额度未启动而FAILURE，需仓库所有者恢复，不改写为代码检查通过。最终02原生/视觉/用户验收仍待。

[Issue81](https://github.com/jmgim6276-arch/caishui-suiyue/issues/81) 从固定业务基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e` 独立推进，分支 `codex/next-81-vehicle-rental`，Draft PR目标main。本源码阶段检查点 `checkpoint/20261014-vehicle-rental-ui-source` 仅记录构建/数值验证，界面阶段未完成。只改本场景布局、固定元、协议/员工控件和完整原文结果显示；公式和原文oracle不变，未修改MainWindow。共享范围已有父Issue66协调回执，详见 [模块记录](ui-redesign/VEHICLE_RENTAL_81.md)。

最新源码非界面回归10/0/0，完整business_engine Release及私有/共享测试编译exit0，UI结构静态检查通过；原生首批3/1/0（弹窗按钮可见性失败，正文及ABA通过），保留原失败断言，新增显示前置屏障后待复验。B02未启动即撤回；B03新增返回首页失效、弹窗切页销毁保护和独立原文/滚动断言，等待串行许可。尚无用户验收结论，Runtime为pending本检查点；下方统一包入口和身份继续有效，不能用本次编译产物替代统一完整包。旧包两份费用报销XLS与清单哈希不符的已知事实保持，后续新候选若从回退包恢复原哈希，单列来源，不修改旧包。

源码回退另建11d工作树；运行回退使用 `财税工资_统一整合_20261010_02` 整目录，保留当前树和旧包。下一步：完成弹窗原生复验、视觉核对、新完整候选及独立Draft PR，交本会话用户试用；合并由协调者按用户验收结论执行。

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
