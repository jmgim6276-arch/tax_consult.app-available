# 当前版本与下次续做

## Issue70补充需求阶段（2026-10-15）

用户补充“原任务的补充，只修改下面几条，其余已确认要求继续保留”：[说明2.txt](file-not-checked-in) SHA256 `6f8a76394d53505d79043e7e9891daa998d61464e9cc8adba58d05acdc8e05d1`；参考裁图SHA256 `6c446c759f3ea048c469735875df03602f050947be040b35801f624ea05d2709`。明确要求删除图中整行控件，并在结果输出删去“原版计算过程与说明”。

- 本私有范围只改retirementpensionpanel和其专用测试；原始SmartTaxEngine HTML与原oracle不改。结果展示/复制/导出/保存HTML仅剔除此包装标题，其他正文、金额和保存的一致性继续测。
- 截图裁图内的整行原含基数输入、更新地区数据、更新设置、元/万元选择与数据状态，按用户回复“整行控件都删除”全部不显示。后台维护服务和地区年度缓存逻辑保留，基数仍由地区/日期选取的缓存数据参与计算。此行移除也意味着界面不再有手工更改计发基数、客户端触发更新或切换元/万元的入口；无数据年份仍会校验失败。用户本次明确以删除整行为准。
- GUI视觉额度原2/2已耗尽，不新增额度、不给旧GUI时段赋予新开始号、不截图；仅做非捕图离屏回归及构建。此前_02和tag/PR不覆盖、不改写。
- 当前worktree/branch沿Issue70原树继续：`C:/Users/10255/.paseo/worktrees/1j4cssp1/retirement-pension-70` / `codex/next-70-retirement-pension`；补充基点73a40514d6377208b2cf7e68cd53deb4c9c8956f，运行回退655b13f5d82e09b9aed5548492f79a4f759833b7 / checkpoint/20261014-retirement-pension-contrast。新源和候选待本阶段提交/验证。
- 已运行私有离屏11/0/1 exit0，新增加行隐藏与输出标题断言；完整business_engine Qt5.9/MinGW5.3 i686 Release -O2 编译exit0。1次首轮build调用路径错误，未完成编译；从测试构建目录重跑成功。离屏字体警告不是失败；无截图、新native GUI或额外Agent。
- 下一步：完成独立source checkpoint/push，另建_03候选不覆盖_02；以自有OFFSCREEN/无截图验证及声明清单hash审计交用户，PR122同步最新head。远端Source checks仍受GitHub账务限制且须按实际annotations记录；用户验收待处理。

## Issue70 2026-10-15 补充实现（候选待生成）

基于同一Issue70的用户补充需求；业务head base `73a40514d6377208b2cf7e68cd53deb4c9c8956f`，计划检查点 `checkpoint/20261015-retirement-pension-supplement`，源提交前待验证Runtime tag，回退完整源 `655b13f5d82e09b9aed5548492f79a4f759833b7`。私有范围只涉及retirementpensionpanel及专用测试：隐藏截图所示整行全部控件；只在结果/保存输出移除包装标题，原SmartTaxEngine oracle未改。用户原始新增文本/图片路径及hash见模块记录。

Qt5.9/MinGW5.3 i686 Release business_engine完整重编exit0；私有offscreen无截图11通过/0失败/1联网条件跳过，exit0，包含行可见性及输出保存断言。见 [本补充验证证据](ui-redesign/evidence/retirement-pension-supplement-20261015.json)。预算2/2已耗尽，不做新图或原生GUI。下次准备独立_03候选；_02与统一现役包未变，新行为用户验收pending。

## Issue70 退休年龄／养老金试用候选（2026-10-14）

- [Issue70](https://github.com/jmgim6276-arch/caishui-suiyue/issues/70) / [Draft PR122](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/122) → main；独立树retirement-pension-70，分支codex/next-70-retirement-pension。固定业务base `11d49319e2e39cd6be86ecff55def5d5366aa50e`。本次交接检查点 `checkpoint/20261014-retirement-pension-handoff`，提交基点/仅本阶段回退 `655b13f5d82e09b9aed5548492f79a4f759833b7`。
- 应用运行源码 `655b13f5d82e09b9aed5548492f79a4f759833b7` / `checkpoint/20261014-retirement-pension-contrast`。候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_退休养老金_20261014_02/START.cmd`；EXE `482246fe8796ade4af1d9e377813139bf3ffa494a2d038790b7742325784916e`；当前manifest `10159bb689532fb081703b89c827e9d574c00b75d1abb9963111a1392bbd10c7`（已冻结）。完整Qt5.9/MinGW5.3 i686 business_engine Release -O2，无全局-ffloat-store，资源基线c0bc275b。下述统一现役包218e/c5ed/3b1e保持原状。
- 功能：同屏退休/养老金、完整原结果与保存、社保最低基数回填、37地区选择、2025年度2025.00元/月用户核对初始数据、主动更新/离线缓存。数据来源不是官方时效核验；原算法与数值未改。后台独立 [Issue72 / PR121](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/121)，源码 `079fa46db04b01d59ec6e62939b8537979a7084c` / `checkpoint/20261014-pension-data-source`，3 checks SUCCESS。候选包含其冻结源码与本机前台PENSION_BACKEND.cmd；未部署生产。
- 实际验证：本源码私有离屏11/0/1、648双单位原样本及逐片段文本对比度≥4.5；联网条件Skip由后台真实Qt/WinHTTP另验。完整业务及两测试工程编译通过，8项相关静态通过。原生R1在bc1018f上私有11/0/1、共享32/0/0均exit0，后续app差异仅私有显示颜色适配；两个offscreen崩溃原生均通过，历史错误留存。R2在当前655b上原生11/0/1 exit0；两截图slot各3/0/0 exit0，7图逐张通过。
- _02包5604声明文件长度/hash通过，offscreen健康exit0，安装JSON complete/passed、四实际财税HTML/PPTX生成、UTF8/ZIP CRC/全部XML通过，可见PPT17/21页；该安装shell退出码回执未保留，单列未核。只在新候选恢复两报销模板至旧回退包已核hash，现役差异仍保留。
- R1七图全部查看但原结果wrapper配色低对比失败，_01与图证保留；修正仅DisplayHtml，保存原文不变。R2同七图已按一次性GUI-70-R2许可执行并释放，预算2/2，不追加图。_02自有PID49112实际响应窗口消息并WM_CLOSE正常exit0；初次脚本被默认执行策略阻止的记录保留，程序当时未启动。[R2图证](ui-redesign/evidence/retirement-pension-round2.json)与[包级证据](ui-redesign/evidence/retirement-pension-package-02-20261014.json)已归档。用户尚未验收，不推定模块完成或整包接受。
- PR122/655b三项Source checks实际FAILURE：GitHub annotations均注明付款/支出限额导致job未启动，steps=[]；本地结果与远端阻塞分别报告，旧成功checks不沿用。账号负责人处理账务后，协调者核对最新head再安排checks；本Agent不修改账户或合并。
- 协调Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`；执行回邮 `01a135a0-94d5-7a20-bff1-e434b16f6bc3`。70/72具体共享回执已收。R2结束/释放已直接回传，后续GUI需另行安排；[模块记录](ui-redesign/RETIREMENT_PENSION_20261014.md)含合同与原证据。
- 下一步：用户从_02 START试用并在本会话给实际结论；账号负责人处理GitHub计费阻塞，协调者核对最终PR head/依赖及适用checks后安排合并。交接head、远端peeled标签与实际checks同步到Issue最新评论。用户结论须绑定候选/source/最终PR head，验收后仅协调者合并。
- 恢复：源码另建11d worktree，运行回退 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` 整目录，hash身份见下文。旧包、失败日志、工作树均保留。原11动画素材缺口、奖金39px压力失败、统一整合包用户验收、干净Windows/生产账号/全部原报告等价未验仍可见。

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
