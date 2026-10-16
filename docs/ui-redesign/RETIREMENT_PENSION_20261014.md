# 退休年龄／养老金：同屏、地区数据与原文结果

[Issue70](https://github.com/jmgim6276-arch/caishui-suiyue/issues/70)，后台[Issue72](https://github.com/jmgim6276-arch/caishui-suiyue/issues/72)。固定base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，分支 `codex/next-70-retirement-pension`；本阶段检查点 `checkpoint/20261014-retirement-pension-source`。原统一Runtime218e未变。当前应用655b与_02候选见文末；以下首阶段验证和_01包记录为历史，不代表当前排程。用户验收待记。

## 用户要求与已确认修订

需求文件 `退休年龄养老金.txt` SHA256 `c9b93720a9e4483612dab2938e0debc475bc641ddaa7a1589637870d6bfa7bdf`，图2仅布局/交互/文案/位置；保留当前蓝白、微软雅黑、算法与金额。原完整计算正文直接放结果区，清空保留输入，移除本页问号；窗口1248×828和1360×860，无滚动/裁切，结果字体16→14px按高度适配。

R7社保确认回填所选地区最低socialMin，元/万元转换一次，取消不变，可手动改为实际个人值；复用既有SocialContributionDialog并保持公共实现不动。

R8录屏SHA256 `4783eca063b01d327b08bd9a2ef02bbd88981024bae62882ea58d443240423e2`，按华北/东北/华东/华南/华中/西南/西北37地区分组，包括辽宁、吉林、湖北细分。用户选择现有后台维护、客户端点击更新、离线沿用数据，取代早先“仅手填”；缺年仍可手填。

R9用户明确2025年所有地区均2025元：年度和金额独立保存，来源为用户于2026-10-14核对原版显示，非官方时效核验。初始版本0，37条2025/2025.00元每月；不复用离职补偿平均工资表。源种子hash `a44ef87b3b67c1cefe048c5693f91b4f45d56a3c1263e2a3e18ec6f6699306e3`，客户端payload hash `a2ba026be47583c49a235ddcde9ef2d79c0708b7952a6b6a40eb8c5522a4f9ad`。

原动画页11个相关入口缺实际素材，未编造正文或空动画。本轮参考排除无关入口，保留该来源缺口，不声明原版所有动画恢复。

## 实现与消费者

| 私有文件 | 职责 |
| --- | --- |
| retirementpensionpanel.h | 同屏输入、社保包装、日期年度/单位、结果适配、按钮、状态和更新回填 |
| retirementregions.h | 37地区选择窗、稳定ID、选择/取消/重开 |
| retirementpensiondata.h | payload原UTF8指纹、合同验证、初始数据/原子缓存、版本规则 |
| pensiondatatransport.h | 只读WinHTTP GET、正常TLS、HTTPS或回环HTTP、禁重定向/凭证、超时/大小限制 |

共享只改SmartTaxWorkspace两场景创建/进入退出、草稿/单位/计算/失效/异步/权限/保存/布局委派，工程私有头与win32 -lwinhttp，以及current-version本模块条目。算法、mainwindow、AccountTransport、公共社保窗、全局样式/编译配置不变。回执：[70](https://github.com/jmgim6276-arch/caishui-suiyue/issues/70#issuecomment-6163986495)、[72接缝](https://github.com/jmgim6276-arch/caishui-suiyue/issues/72#issuecomment-6164893661)。既有retirementDateRegression只把隐藏primaryButton换为活动retirementCalculateAge；原日期/错误/结果和无条件grab保留。

年龄请求不要求养老金字段；养老金请求保留原retirementType、birthYear、birthMonth、asOfDate、insuredYears、contributionBase、localBase，元/万元依原引擎归一。地区只替换原结果“所填地区”占位，原数字/叙述逐字保持；显示CSS与保存原文分开。保存报告另记计发数据版本/hash或手填来源。

首个ABA为退休/养老金→工资→返回；本页两按钮和首页往返清旧结果、保留输入/单位，离页或修改使运行中的计算失效，授权失效拒绝结果。后台更新也携带本页修订号；离页、参数变化或权限失效后回复不应用。

## 更新与缓存

接口 `GET /api/v1/pension/latest/`，公开参数，不发送许可/客户数据；后台任务[PR121](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/121)，源码 `079fa46db04b01d59ec6e62939b8537979a7084c`。schemaVersion1 / dataset pension-calculation-base / 单调version / publishedAt / CNY/month / entries；envelope的sha256针对payload字符串原UTF8字节。数值以两位小数字符串存储，固定地区ID/名称、年度、来源需有效，地区年度不得重复。

初始 `program/pension-data/initial.json`；缓存 `QStandardPaths::AppLocalDataLocation/retirement-pension/published.json`。默认无生产地址：用户“更新设置”写QSettings `pensionData/origin`，候选可以提供程序目录 `pension-data/source.json` 根地址。坏包/版本回退/同版异文/写失败保持旧缓存及内存；同一有效版本允许修复损坏缓存。精确按地区和测算日期上年度匹配，不填0或借年。手填发生后在报告明确记录。生产上线不属本任务。

## 首个源码阶段实际验证（历史，后续结果见文末）

- Qt5.9/MinGW5.3 i686 Release私有测试编译；最后离屏日志 `build/retirement-pension-test/mechanical-final-05.txt`：11通过/0失败/1跳过。联网项仅在Django LiveServer指定隔离地址时运行，另由后台实际测试通过。
- 原年龄288/养老金36，共324样本，双单位648请求；同输入原HTML/source hash/inputsInYuan完整比较，原文、单位及数值未放宽。包括37地区2025自动回填、缺年、手填、清空、错误、社保确认取消重开、完整保存、ABA、旧回复/授权失效。
- 文件被Windows句柄占用时更新保存失败，旧缓存可重读；坏hash、重复/不符地区、金额/单位/来源、降版/同版异文及损坏缓存回退均有实测。
- 共享核心10/0/0，6297原函数/完整原输出、54场景/单位/边界及presentation合同。扩大离屏批分别在deductionDialogState、batchPlanningWorkflow的QMessageBox::buttonClicked崩溃0xc0000005；原整合基线两函数同样复现。指定系统字体仍复现第一项，未改产品或原断言；日志保留，原生复验待串行槽。
- 完整business_engine Release -O2编译通过，无全局-ffloat-store；8项相关静态检查通过（Adapter、头语法、输入、Python引用、报告资源、输出路径、期间、UI接线）。这不是用户验收或完整报告等价。
- 后台真实config+账号回归56通过/0失败/5环境跳过；养老金含实际Qt/WinHTTP与无头Edge11/0/0。后台另有自身证据，不合并成客户端GUI通过数。
- 原生机械/视觉/包级验证待下一阶段，截图当前0/2轮。计划第一批双尺寸两模式结果、地区/社保弹窗、既有日期图共7张；按协调GUI槽串行，不自动追加。

测试初始化与main的Fusion/微软雅黑UI10/原qss/图标/高DPI一致；离屏字体和平台警告保留，不把离屏几何作为原生视觉证据。

## 交付与恢复

新完整候选不得覆盖统一包或旧目录。现役20261013_01的两报销模板hash漂移单列，新候选可从20261010_02已核对文件恢复，但旧manifest/旧包保持原状。新moduleUserAccepted=false，旧九模块验收独立记录。

用户自测结论须绑定源码、候选manifest/EXE及PR head。源码回退另建11d树；运行回退财税工资_统一整合_20261010_02整目录。奖金额外39px历史压力失败、整合包用户待验、干净Windows/生产账号/全部报告等价未验保留。阶段交接提交/标签/PR/checks在Issue最新评论补齐，用户验收后仅协调者按授权合并。

## _01包级阶段记录（历史）

本节是_01历史包阶段；其后R1原生机械已完成，但视觉低对比未通过。_01及首轮图保留，不交作完成自测版本。最新源码修正见文末。

- 源码[Draft PR122](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/122)，运行源码 `bc1018f3e8f3aa184bd6da393116872b6bc6822e` / `checkpoint/20261014-retirement-pension-source`。远端分支/head、附注标签peeled已核一致，5个Source checks SUCCESS。后台PR121/079fa46三检查SUCCESS。
- 独立候选 `C:/Users/10255/Documents/财税分析工具验收/财税工资_退休养老金_20261014_01/START.cmd`；EXE `4422bd96eada87099c139984ca540529fcb65f16af8851f329c98586cb291887`，manifest `07f9fb4665f5f813bcfbbbe53bd63a69e23518ebfc59703ecb53f295afb8ec66`。5529运行+75辅助文件长度/hash全部通过，含冻结后台源及本机前台启动器；不包含真实库/凭证。
- 仅在新包从20261010_02恢复两报销模板到原expected hash；旧包两漂移文件和旧manifest未修改。候选中的旧说明明确标为历史，旧九模块验收与本任务moduleUserAccepted=false分开。
- 真实完整包使用Qt offscreen运行健康与安装均exit0；149文章、1506合同、Excel/PDF workers和包内PPT环境已检验，财务/税务HTML及PPTX实生成，UTF8可读、ZIP CRC与全部XML/rels通过。PPT可见页由presentation.xml计数为17/21；物理slide部件40/107含模板残留，不作为可见页数。
- [包级证据](evidence/retirement-pension-package-20261014.json)，原日志留工作树build；重现脚本 `tests/stage-retirement-package.py`（只新目录、核源文件hash）及 `tests/verify-retirement-package.py`。候选仍是**原生未验**状态，不能当完成自测交付。新包主窗口、无图相邻回归、集中7图及用户验收尚待。
- GUI已回具体两EXE指纹、状态、目录与时长，协调者排在68实际结束后。68已发布槽释放凭证，已转发协调者申请开始通知，尚未收到本槽开始回执；未自行按时间接手。没有后台轮询/新Agent，截图仍0/2。可转发请求：请协调thread `01a13595-be84-7423-8a84-0296b2ee751e` 确认70原生槽开始，回邮 `01a135a0-94d5-7a20-bff1-e434b16f6bc3`；按已登记约10分钟原生机械/相邻回归→第一批7图，结束立即释放。

## 原生R1与显示配色修正

协调者已发GUI-70-R1开始回执，实际执行并释放：私有全套11通过/0失败/1联网条件跳过；共享30个定向slot连同init/cleanup共32通过/0失败/0跳过，exit0。deductionDialogState与batchPlanningWorkflow在原生平台均通过，offscreen原失败不抹除。原生首图私有geometry与原retirementDateRegression分别3/0/0，7张全部查看；尺寸/全文/地区与社保窗正常，但原包裹div颜色`#F0F0F0`与`#050f28`使部分正文低对比，视觉判失败。

[R1图与指纹](evidence/retirement-pension-round1.json)，图片在同目录retirement-pension-round1，预算1/2已用。此缺陷只涉及显示CSS，保存HTML和原始计算均保持；补充324原样本双单位中实际QTextDocument文本片段与白底对比度≥4.5断言，连同原文/source hash/数字比较继续通过。私有离屏11/0/1、完整business_engine及共享测试重编通过。截图下一批改用真实地区切换回填的2025.00种子作画面输入，原数值oracle仍逐字保留。

修正检查点 `checkpoint/20261014-retirement-pension-contrast`，基点1a469e；新EXE `482246fe8796ade4af1d9e377813139bf3ffa494a2d038790b7742325784916e`。下一步从新冻结源码打_02候选，申请R2原生无图/7图及候选主窗口验证；等待协调排在71/73之后的开始通知，不超2轮、不覆盖_01。

## _02最终试用交接（2026-10-14）

当前 [Draft PR122](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/122) → main；本次交接文档/验证脚本检查点 `checkpoint/20261014-retirement-pension-handoff`，base与本阶段回退 `655b13f5d82e09b9aed5548492f79a4f759833b7`，应用树不再变化。运行源码655b / `checkpoint/20261014-retirement-pension-contrast`；后台独立PR121/079fa46，3 checks SUCCESS，冻结源已放候选，生产未部署。

GUI-70-R2收到新的开始回执后实际执行并已结束释放：当前源码私有原生11通过/0失败/1联网条件跳过，exit0；联网真实Qt/WinHTTP由后台LiveServer覆盖。两截图slot各3/0/0 exit0，七图逐张查看，两个尺寸下结果正文完整、白底文字清晰，地区37条与社保窗完整。实际2025.00种子显示正确。预算累计2/2，不重置或追加；首轮低对比失败证据保留。

_02完整包实际自有PID49112创建版本0.2.0.914窗口、响应WM_NULL、WM_CLOSE正常exit0，无截图。首个probe调用被默认PowerShell脚本执行策略阻止，程序尚未启动；相同已检查脚本以单进程ExecutionPolicy Bypass执行通过，未修改系统设置。脚本只认自身PID与标题、超时只清自身进程。保留该首个调用失败，不误报产品崩溃。

- 入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_退休养老金_20261014_02/START.cmd`。
- 应用源码：`655b13f5d82e09b9aed5548492f79a4f759833b7`，EXE `482246fe8796ade4af1d9e377813139bf3ffa494a2d038790b7742325784916e`。
- manifest：`10159bb689532fb081703b89c827e9d574c00b75d1abb9963111a1392bbd10c7`；5529运行+75辅助=5604文件长度/hash最终全核通过，资源基线c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38。
- [运行后审计](evidence/retirement-pension-postrun-audit-20261014.json)：声明文件表未变，5604文件0缺失/0差异，无pyc漂移；新增未声明program/syylog/20261014_bsyycw.log（52字节）保留并登记。manifest仅runtimeVerification元数据变化，还原pending及原CRLF能复现旧c29hash，不靠改文件表掩盖运行漂移。
- 本包健康exit0；安装JSON complete/passed，四财税HTML/PPTX实生成、中文UTF8与PPT ZIP CRC/所有XML/rels通过，可见PPT17/21页。原安装shell退出码回执未保留，单列未核，不由JSON推断exit0，也未为补退出码重跑成功的四报告。
- [R2证据](evidence/retirement-pension-round2.json)、[包证据](evidence/retirement-pension-package-02-20261014.json)、[R1/R2原日志包](evidence/retirement-pension-handoff-20261014.zip)，日志包SHA256 `ec42be658152181c929fa54682cbbf74b4b2ca84ae93088a5414704212a449fc`。首阶段更早日志与原失败另存execution归档。
- PR122/655b三项Source checks为FAILURE，三条annotations均称GitHub付款失败/支出限额导致job未开始、steps=[]。这是远端未执行的基础设施阻塞，本地通过数不能代替；最终交接head的远端状态在Issue登记。由账号负责人处理账务后协调者核新head安排检查；本Agent不改账号、不盲重跑。

本机后台双击同目录PENSION_BACKEND.cmd，浏览器访问http://127.0.0.1:18772/admin/；按窗口显示的位置读取随机试用凭证，37初始条目为未发布草稿，核对后发布完整版本，客户端点击“更新地区数据”。后台窗口前台运行，Ctrl+C正常停止并保留试用数据。依赖此电脑已有锁定Python环境，不代表干净Windows可用；不接入现有真实数据库或生产凭证。

用户验收当前pending，日期/范围/结论尚无，moduleUserAccepted=false。请用户核对退休年龄、养老金完整原文、地区/社保选择回填、元/万元、清空/保存、返回恢复，以及后台编辑→发布→客户端更新→断网保留；验收绑定本候选manifest、运行源655b与Issue所列最终PR head。原11动画素材缺口、奖金39px历史压力失败、统一整合包整体用户验收、干净Windows/生产账号/全部原报告等价未验不被本局部通过覆盖。

源码恢复另建11d worktree；运行回退20261010_02整目录（manifest cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5，EXE9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4）。现役20261013_01的manifest c5ed和EXE3b1e、回退包manifest/EXE再次核实未变；_01视觉失败候选和所有工作树/失败证据保留。本地后台试用状态由其隔离目录保留，不自动删库。下一步用户试用并记录实际结论，协调者在验收及适用checks/依赖核对后合并；执行Agent不合并、不发布、不清理。

## 用户补充：移除整行基数控件及输出包装标题（2026-10-15）

用户说明“这是原任务的补充，只修改下面几条，其余已确认要求继续保留”。需求文件 `C:/Users/10255/Desktop/模块增改说明/退休年龄养老金/2.txt` SHA256 `6f8a76394d53505d79043e7e9891daa998d61464e9cc8adba58d05acdc8e05d1`；图 `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-15 141453.png` SHA256 `6c446c759f3ea048c469735875df03602f050947be040b35801f624ea05d2709`。

确认删除截图裁图所示整行全部控件：计发基数标签/输入、更新地区数据/设置、金额单位组合框与数据状态。用户直接回复“整行控件都删除”。退休地区和日期输入留存；已缓存地区/年度计发基数继续自动参与养老金计算，数据层与后台代码未删除。相应代价是本UI没有手工改基数、客户端手动更新数据、元/万元切换入口；缺失年度继续经既有校验阻止计算。按用户这次明确的界面裁决记录，不另添未授权替代控件。

结果HTML仅在retirement/pension展示和对应报告输出剔除开头包装标题“原版计算过程与说明”；SmartTaxEngine计算输出、原始HTML oracle/hash及其所有其他计算正文与金额不改。保存文件仍与当前报告输出逐字一致。

实际补充验证：私有测试 Qt 5.9/MinGW5.3 i686 Release编译成功；`build/retirement-pension-test/issue-supplement-01.txt`为11通过/0失败/1联网条件跳过、exit0。该现有测试增加了行控件全隐藏、地区/社保控件保留、显示和保存输出不含标题，而原oracle及计算结果仍逐字比较。无截图、无原生GUI，不用2/2旧预算声称视觉验收。完整business_engine Release -O2重编exit0；构建改动仅对应共享编排文件对私有panel header的依赖编译，不修改共享源码。

候选阶段、离屏包级/健康检查及新的PR head/check状态将记录在本节追加条目。既有_02仍精确绑定655b/manifest10159/EXE4822；不可把新head或UI行为冒充已经在_02运行。用户验收仍pending。
## 补充阶段_03候选交接（2026-10-15）

- 应用源 `035b7e0b15d78d1a731c113e43ccf8ec0e6e4f93` / `checkpoint/20261015-retirement-pension-supplement`。目标仍Issue70 / Draft PR122；文档交接检查点 `checkpoint/20261015-retirement-pension-supplement-handoff`，基于source035b；应用运行源仍035b。
- 用户裁决行完全移除：基数标签/输入、数据更新/设置按钮、元/万元选择、状态行均隐藏，退休地区选择和社保弹窗保留；后台和数据缓存代码仍在，缓存值参与计算。客户端当前无手工输入此值、触发更新或切换单位的控制；这是该明确界面改动的限制，新结果需要用户按此范围验收。
- 结果只在retirement/pension展示和另存输出去掉开头标题；计算引擎原始结果、324×双单位648例oracle/哈希原值未改。保留同一个新期望逐字检查其余输出；清空、保存、ABA与年龄计算仍测。
- 新包 `C:/Users/10255/Documents/财税分析工具验收/财税工资_退休养老金_20261015_03/START.cmd`；source035b，EXE `e47ed0883b92a0c5e804a132ecc63afdfeadca4cbe877c6ae555c74ac9bc3b6e`，manifest `063cf7f07a7457d77bb1678160649ae61f46e84489cec20475108094270ec3c6`。与此绑定的_02/source655b与失败视觉历史保留，不覆盖。
- [补充代码测试证据](evidence/retirement-pension-supplement-20261015.json)：Qt5.9/MinGW5.3 Release private offscreen11/0/1 exit0；完整business_engine Release -O2重编exit0。无截图、无原生GUI，也不再使用已耗尽的2/2预算。健康0、安装0、四匿名报告生成通过、PPT可见17/21页和全部XML/rels/CRC有效。
- [候选完整包验证](evidence/retirement-pension-package-03-20261015.json)与[运行后审计](evidence/retirement-pension-postrun-audit-03-20261015.json)：5604文件声明0缺失/0差异；新增未声明52字节运行日志已保留并报告。manifest仅运行验证metadata更新，初始hash可复现；不会用调整清单消除差异。用户验收false/pending。
- PR122/补充源035b三checks仍FAILURE，逐项annotation系GitHub计费导致job未启动、steps空；本地pass和远端失败分别记录，不重试账户计费。PR/current-version/Issue同步准确候选和续做。既有新整合包整体验收、生产/干净Windows、完整报告等未验事实保持可见。
