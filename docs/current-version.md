# 当前版本与下次续做

Integration stage Issue86: checkpoint/20261016-integrate-issue86; accepted source 1953ca5f53f6a0a788e62de1256d062740cd1ba1; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue84: checkpoint/20261016-integrate-issue84; accepted source 2041f9426b5869cc44ac2f6ac4b6933afa48c18e; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue80: checkpoint/20261016-integrate-issue80; accepted source d94f9bd22d512565b9459e3fbb948f1e49fb2717; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue85: checkpoint/20261016-integrate-issue85; accepted source 372db69350e0cba7ec43f5b0c7749f6ac0c51089; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue81: checkpoint/20261016-integrate-issue81; accepted source 886663b9840a87b08dd03f9c4f89cda109821b4f; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue77: checkpoint/20261016-integrate-issue77; accepted source f6d734e607b6b6181659805912011e606c77715b; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue76: checkpoint/20261016-integrate-issue76; accepted source 412a2d987a2d04a62db63ab3ad6c4d104e8a353a; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue74: checkpoint/20261016-integrate-issue74; accepted source 3527544f223bae9d4a3aaf133e48dc568a494865; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue79: checkpoint/20261016-integrate-issue79; accepted source 9e7c6faeaf5f21380dd736c4b6a9dc041ed44319; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue75: checkpoint/20261016-integrate-issue75; accepted source 2295d7aa3dd4c6de5fbd3c2b2f75dcb5465b9cf7; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue71: checkpoint/20261016-integrate-issue71; accepted source e54d8449246db21543e9d1f979132a6dbb92534a; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue73: checkpoint/20261016-integrate-issue73; accepted source 467bba07ea819b204088805b17de3e529c52aeca; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue70: checkpoint/20261016-integrate-issue70; accepted source bb4875622e8c7f546b4ccb5df620e76cfb4fb67c; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue69: checkpoint/20261016-integrate-issue69; accepted source 324c9c3f138c73cc8cfc74c0465f943defb2e60e; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue67: checkpoint/20261016-integrate-issue67; accepted source 9146eccecc66c55e4a1fd8741a5e35aeab073eba; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue68: checkpoint/20261016-integrate-issue68; accepted source df082cf96953a6261908822afeabd1f1bddd129f; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

Integration stage Issue65: checkpoint/20261016-integrate-issue65; accepted source 24427ed1becd636301f182641fe1ce673cc819cd; combined runtime pending build; rollback a2dc605d79697dafbbfc7f84bc75ce638ddb7157. Next: integrate remaining heads and run combined regression.

## 2026-10-16 已验收20模块整合（进行中）

用户以最终合并资料验收并授权其中20模块合并。整合起点为远端main `a2dc605d79697dafbbfc7f84bc75ce638ddb7157`，共同业务起点仍为11d；整合分支 `codex/next-module-integration-20261016`，PR目标main。本阶段检查点 `checkpoint/20261016-next-integration-entry`。Runtime仍为下方218e及20261013_01统一包，新增整合候选待构建；回退保留a2dc605与旧完整目录。下一步逐项整合已验收源码并重新构建、回归，见[整合记录](ui-redesign/NEXT_MODULE_INTEGRATION_20261016.md)。未发布、部署或清理。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 唯一现役检查点与运行包

- 下一批固定基线（复用）：`checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`，起点为已合入且本机重新验证的主线 `d9677cca84f80dead0c98295f4bc3da38beeb213`。收尾短期分支 `codex/module-integration-closeout-20261013` 的文档PR目标main；最终head／标签／checks和合并状态由远端及Issue52核对。不要把附注标签对象SHA当成提交SHA。
- 本次文档链接修正检查点：`checkpoint/20261013-module-integration-closeout-links`，起点／文档回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`。恢复模块工作流和历史收尾指向本文的两个锚点；Runtime与下一批共同源码基线不变，下一步核对PR114新head/标签/checks后完成主线文档交接。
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

## 新 Agent 恢复入口

九模块及协调PR104–113均已合入原整合分支，并随PR103进入main；准确冻结SHA／最终远端状态见 [收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)。PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包括串页修复；旧9504及其包保留。旧PR98、PR101仍OPEN/Draft，PR102仍OPEN/Ready，目标为各自旧来源分支；其年度／财税／批量源码早已在7ed祖先内并已进入main，此次不重复合入或改动旧PR状态，它们不再是本批运行依赖。PR101历史三个FAILURE保留，不改写为成功。

本轮模块源码／PR103依赖已解除。本次文档收尾PR不增加业务或运行依赖，其最终状态核对远端和Issue52，不因旧待合入快照停工。新任务从上述固定收尾标签在独立worktree开短期分支，PR目标main，遵循 [模块工作流](module-development-workflow.md)，使用 [本轮可发给Agent的启动说明](module-agent-start-20261013.md)。原 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 与 [2026-10-11启动快照](module-agent-start-20261011.md)仅保留已完成批次，不再作为新批默认起点。

## 直接协调与本轮队列核对

协调入口仍为原slick-emu Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，当前整合核验工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。此ID不是Paseo Agent ID；模块登记Issue精确范围后用`codex_tui.send_message_to_thread`直接通知，GitHub评论不会自动唤醒会话。已确认范围内继续工作，仅协调实质差异，不沿用历史等待记录。

## 回退与现场

源码回退可在另一个独立worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed；仅回退本次文档使用主线整合标签 `checkpoint/20261013-module-integration-main` / `d9677cca84f80dead0c98295f4bc3da38beeb213`。保留现有目录和未提交工作，不重写main历史。

运行回退用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**，源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`未变。各模块候选、旧包、工作树、分支和测试输出全部保留，未清理；全局记忆／客户发行／部署不在范围。

交接时先核对本标签、远端PR/head/checks、Issue52与模块Issue，确认本轮已合入事实。后续新功能按其Issue与本固定基线另开任务；新整合包试用验收独立记录。全部历史快照见 [历史版本](current-version-history.md)。

## 个人代开发票模块阶段（Issue77，尚未完成）

- 本模块独立base 11d49319e2e39cd6be86ecff55def5d5366aa50e；分支 codex/next-77-personal-invoice；检查点 checkpoint/20261014-personal-invoice-foundation，Draft PR目标main。此为四区域基础接入，统一完整包入口及runtime218e不变。
- Qt定向测试工程实际编译、77 OFFSCREEN-N1无图功能6Pass/0Fail/0Skip；9组原正文/保存、月额与笔数、结果及旧回复隔离、模式/ABA/权限通过。offscreen字体目录warning保留，未验原生字体/画面；静态检查按实际凭证。
- Q3长正文滚动层级、原生弹窗与布局、完整共享回归、business_engine主程序与新完整包、用户验收均待完成。不能将本阶段称为最终交付。详见 [模块阶段](ui-redesign/PERSONAL_INVOICE_77_STAGE1.md) 与 [N1证据](ui-redesign/evidence/personal-invoice-n1-20261014.json)。
- 运行回退旧财税工资_统一整合_20261010_02整目录；源码回退另树11d。下一步先读取Issue77最新Q3裁决/协调回执，再核Git现场完成尚未验证的范围；本模块本轮截图0张、未启动视觉核验，历史预算不重置。两份报销模板漂移及统一未验限制保留。

### 2026-10-15 阶段测试包准备

- 检查点 checkpoint/20261015-personal-invoice-stage-package，base ad0fd8e8e67bef8ede81424a622ac843f8ed3b65；PR128继续Draft。业务代码仍为ad0；统一包入口不变。
- N6原生Windows弹窗测试实际4Pass/0Fail/0Skip、exit0、0截图。仅修正测试输入为年度证书，保留monthlySpecial为0断言。N2–N5 offscreen崩溃及B01失败均保留。
- 新阶段完整包：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_01/START.cmd；runtime源码ad0fd8e8e67bef8ede81424a622ac843f8ed3b65，manifest3a81f06377e3f76e927378b200cb12f6845e184a363e2305050da417f6a034a8，EXEae48df10cb682b0b0d7fe8d890d6c1a87aa3a384d7889f7bdf4d292c4c325b10。Qt5.9/MinGW5.3 i686 business_engine Release -O2，版本0.2.0.1015；5529声明文件匹配，依赖health exit0；原生正式主窗实际有响应并正常关闭exit0，但自动启动门槛因严格标题不符/插件未核实及52.9秒超预算失败（0截图、不重试）。长正文滚动/布局、资料链接/复制、完整共享回归及用户验收未完成。
- 新目录两份费用模板仅从固定回退包验证恢复，旧包保留；回退用统一整合20261010_02整目录。下一步交用户START.cmd做阶段检查；无滚动要求及完整验收继续待办。

### 2026-10-15 复制与资料入口续做

- 检查点 checkpoint/20261015-personal-invoice-copy-materials；base/源码回退 b51be62754893ed90b8ee0768f8c58962b291ca3。四区新增完整HTML/纯文本复制，清空后禁用；宿主刷新本场景资料并转接原权限/缺件检查，切页重建链接。
- 定向offscreen实跑8Pass/0Fail/0Skip、exit0；九项静态检查通过；完整business_engine增量编译exit0。证据见 ui-redesign/evidence/personal-invoice-copy-materials-20261015.json。本次未运行原生GUI或捕图；完整共享回归、长结果布局和最终验收未完成。
- Runtime暂保持原阶段包ad0/manifest3a81/EXEae48；新候选待打包验证。PR128继续Draft，远端检查因账号付款/额度而未启动，不是通过。
- 下一步：核新包身份与共享回归；用户明确结果框无滚动但整页可滚动，或整页无滚动并分页的选择后完成布局。原B01启动脚本标题/插件/总deadline修正仍待办；统一入口和旧包保留。

### 2026-10-15 第二阶段包与原计算回归

- 证据检查点 checkpoint/20261015-personal-invoice-package-02；base/文档回退 a3781db736696ba013cce10fbf512a0cb99a02d0；应用源码仍a3781db736696ba013cce10fbf512a0cb99a02d0。
- 新入口 C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_02/START.cmd。manifest 3b4094ddc6a9b86dfb9ce6d926293a6585e11bf44befa9a82b5ed9373d6a2a8f；EXE 6a3533fb6cac79760e5d13f0dc53fd03e464803de954ef0f050ba6f183f8ee75；5529声明文件匹配；包内offscreen health实际exit0。旧01及统一包保留；02仅阶段检查，非最终验收。
- 共享原计算/正文/54场景/边界/保存草稿选定15槽加init/cleanup，17Pass/0Fail/0Skip，exit0；含3564+8745原数值案例、1307原对话框正文、414优化器、924行业表、88工资表、269股权注销报告。不是完整共享UI套件通过。证据 ui-redesign/evidence/personal-invoice-package-02-20261015.json。
- retirementDateRegression无条件生成1张offscreen退休日期截图，虽已设置SYY_SKIP_CAPTURE仍产生；只归档为共享测试副产物，不作为77视觉证据。本模块截图0，未原生启动新包，B01历史失败保留。
- 下一步先核用户长结果滚动层级裁决，再完成布局、底部指定资料、原生启动runner及完整UI回归；用户未验收，PR128仍Draft，远端额度失败不能由本地成功替代。

### 2026-10-16 新参考图与底部资料链接

- checkpoint/20261016-personal-invoice-reference-links；base/源码回退42b9b823c305cefd956bd89252447bc93aa791be。新有效图105109.png SHA256 58012475762ff02e92fd9ab4a4fdaa9fda2dd0498a51ed01f9c32b542486c070；Issue77 R1.2评论6207015034记录。
- 按图接入六个底部入口：劳务合同、工资劳务差异、省税比较、如何开票、缺发票处理、8项证据链。资料缺失禁用，沿用宿主打开和权限检查；重复进入不重复连接，离开页面不响应。原配色和公式不变。
- 本轮Qt测试编译exit0；定向offscreen 8Pass/0Fail/0Skip，exit0；git diff --check通过。检测器仅提示原有3px圆角和#B4233F颜色，沿用当前主题不扩范围。未GUI/未捕图/未构建新的完整业务包；Runtime保持02包a3781db。
- 新图结果为紧凑正文，旧R3要求整份正文：已询问用户是否按图展示紧凑正文、保存与复制仍保留完整测算单；待答后继续结果/几何调整，尚未宣称布局完成。旧原生B01门槛与完整共享UI回归待办保持。
- 旧42b9b82及package-02标签已推送恢复；本阶段仍Draft。下一步核用户结果范围选择，完成其余布局与原生校验后交新候选。源码可另树回退42b9；02及旧包保留。

### 2026-10-16 紧凑结果与原生布局

- checkpoint/20261016-personal-invoice-compact-results；base/源码回退928a59aa6cf16f38bbd79bfb04e2a153c78c1b8c。用户已确认R3.1：结果栏显示参考图紧凑计算正文，保存/复制保留完整测算单；不再等待这项选择。
- 四区预览与完整HTML分离；经营所得/倒算复用原正文，预缴/汇算排列现有结果字段，税率档位元数据复用原GetLWBC_yjse，不增加政策阈值。完整保存字节、原正文9例、结果隔离保留。结果框按实际文档高度布局、正文14px；顶部说明伸展、汇算标签列加宽，底部资料菜单与六个直达链接同排。
- Windows原生全私有套件11Pass/0Fail/0Skip，exit0；含两弹窗及两个真实主窗尺寸1248×828、1360×860的整页滚动范围0/正文不裁切断言。business_engine Release编译exit0；本轮原生视觉第1轮2张已核看，无需第二轮修正。证据ui-redesign/evidence/personal-invoice-compact-20261016.json。初始布局失败日志和测试前提修正均保留，不放宽断言。
- 新候选待打包及实际启动，旧02包和统一入口保留，Runtime暂不冒充已更新。新增模块私有check-personal-invoice-start.py验证版本后缀、Toolhelp32/32位插件和总deadline包含退出，不使用旧无版本严格标题。
- 下一步按本检查点生成财税工资_个人代开发票紧凑结果测试_20261016_01，实跑health和原生启动，核manifest/EXE/head/tag后交用户试用。旧B01失败保留；当前自测不代表用户验收、全共享套件或客户发行。

### 2026-10-16 紧凑结果候选交付

- 交付证据检查点 checkpoint/20261016-personal-invoice-compact-package；base/文档回退 b53fe66895610072763a0d0c40cf63ee33f2299d；runtime应用源码仍 b53fe66895610072763a0d0c40cf63ee33f2299d / checkpoint/20261016-personal-invoice-compact-results。
- 本模块当前试用入口：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票紧凑结果测试_20261016_01/START.cmd。EXE 98aef6e907d5fe3d7aab29f642e6c2af03f294bc3fa61f279ee3a19f3da3d6cd；最终manifest a7adc95b1914069bef2600fd2c1f9a235acfa134d4f97e48c5480819f57c25ce（写入本机验证记录后重算）。统一整合包入口不变，旧01/02整目录全部保留。
- 5529文件长度/hash匹配；包内health exit0；原生启动主窗有响应、版本后缀匹配、Toolhelp确认包内qwindows.dll路径及hash，正常退出exit0，总4.406秒含退出。运行脚本直接启动START对应同一EXE与工作目录；未把cmd外层退出当应用退出。原B01失败保留。
- 本轮原生私有11/0/0与两窗口布局/正文/截图核验通过；选定共享14槽+init/cleanup实跑16/0/0，含12309原数值及54场景，未重跑无条件截图的retirementDateRegression，不称全共享套件通过。九项静态通过。实际证据ui-redesign/evidence/personal-invoice-compact-package-20261016.json。
- 用户尚未验收；PR128保持Draft，不合并/发行/清理。下一步用户打开新入口检查紧凑正文与六资料链接；按反馈续改，源码回退可另树928a59a，运行回退用旧02或统一整合20261010_02整目录。
