# 当前版本与下次续做

## 居间费输入完整显示与社保入口（2026-10-16）

继续 Issue 67 / Draft PR119，起点 `9a8529deb7dd2f21c0ca0af3930244afd375178f`，运行源码 `22f6d1b904dfc902e58259cb2cb40da0b229cd68` / `checkpoint/20261016-intermediary-social-inputs-67`。用户截图显示两行输入框被裁切：新容器未匹配原紧凑样式，继承全局34px最小高度但行高仅26px。本轮仅在居间费容器恢复匹配行高的尺寸样式；每月社保后增加编辑图标，复用社保公积金弹窗，以独立状态保存选择，取消不改值，确认按最低基数回填个人每月社保、公积金并使旧结果失效。保留无问号、内联有效条件、蓝白布局及原计算规则。源码提交前的本条写入因换行匹配未生效，本证据提交补记，不改写源码提交历史。

Qt 5.9 / MinGW 5.3 i686 Release测试及business_engine编译退出0，diff检查通过。无截图批 `I67-NOCAP-20261016-B01`，PID37612，UTC02:50:01.398–02:50:35.508，真实退出0、无超时、进程及子进程检查已释放；7槽加初始化/清理 **9 PASS / 0 FAIL / 0 SKIP**。覆盖输入框聚焦边界、社保取消/确认/切页恢复/旧结果失效、原报告全文、六模式、专项扣除、对比几何及414组原worker输出。日志SHA256 `30ca5bce10a2deae7c3e8bca103929e0146b849a973290128a3e08683a9aa46b`。未重跑全套；既有多来源收入视口失败未改判定。

本次文档检查点拟为 `checkpoint/20261016-intermediary-social-evidence-67`，基点和文档回退均为22f6d1b。新 `_20261016_05` 完整候选已生成，入口 `C:/Users/10255/Documents/财税分析工具验收/居间费算税_内部候选_20261016_05/START.cmd`；manifest `cd4fab1b773ea13201d18b2cfb9d7219016a52d224e0d4d83798d987337e9991`，EXE `26aec2dd01a1c01629a76df10762894513ade2b3db30c182e7011e080bb8a59b`。5556文件运行前后哈希通过。健康批 `I67-CANDIDATE05-HEALTH-20261016-B01` PID9116 UTC02:55:31.522–02:55:39.514真实exit0；隔离开发环境，包路径进程及子进程已退出。此批只验证健康入口，05主窗口独立探针和四报告未重跑，04证据不冒充05；现有 `_20261015_04`（运行源码997abe4，manifest c9005575…）保留作运行回退。未新增截图；用户视觉验收、报告滚动裁决仍待确认，不把几何断言当截图验收。下一步：核对远端本证据检查点及PR head，用户试用05候选；截图复核待另行授权。源码22f6d1b远端PR head已一致，三检查FAILURE，GitHub注释账单/额度阻止启动。证据见 `docs/ui-redesign/evidence/intermediary-social-inputs-20261016.json`。

## 居间费输入区补充修订（2026-10-15，源码已提交、候选待验）

沿用 Issue 67 / Draft PR119，恢复起点 `46f952d14f6ba1abbc8c5cedc4e8051ee1d4a408`。源码检查点 `checkpoint/20261015-intermediary-inline-conditions-67` / `997abe447c6f28c1e67199ab2752a9b4a9936df9` 已核对远端 PR head 和附注标签；本轮只调整居间费输入布局、移除问号、取消补充条件弹窗，将影响结果的条件按适用模式直接显示并保留隐藏值。蓝白风格、专项扣除编辑、计算与报告原文保持。发放方式位于标题旁，金额／地区／社保模式同行，工资等奖扣输入在下一行。本次证据文档检查点为 `checkpoint/20261015-intermediary-inline-evidence-67`，基点／文档回退为上述运行源码提交，不改变 EXE。

本轮测试与完整 `business_engine` Release 编译退出 0，`git diff --check` 通过。无截图批 `I67-NOCAP-20261015-B01`：原报告契约、六模式全文／报告／帮助／切页、专项扣除、原默认值、worker oracle 五槽加初始化／清理合计 **7 PASS / 0 FAIL / 0 SKIP**，逐项比较 414 组原计算输出。PID 39028 于 UTC 11:55:45–11:56:04 正常退出 0，无超时；源码 `app/smarttaxworkspace.cpp` SHA256 `da04d1769de59d9359d76cb4970948d817983cb7faa7cf3a7523d83947f8bf00`。本地原日志保存在 `build/resume-I67-NOCAP-20261015-B01/`。

此前测试缺少报告插图的问题已定位为测试 release 目录缺 `intermediary-assets`；本批显式使用下方 `_03` 的原素材，25 项与清单哈希全部相同，缺件报错及原 oracle 未放宽。旧绝对 Y 测试按新布局改验六框对齐、不重叠、边界与内容不裁切，其他场景坐标不变；旧外部报告入口断言改为既有内置报告弹窗全文核对。独立几何批 `I67-GEOMETRY-NOCAP-20261015-B01` 为 **3 PASS / 1 FAIL / 0 SKIP**：对比几何槽通过；跨模块视口槽在进入居间费前因多来源收入按钮 Y=428、要求439±10失败，原断言保留，不推定该失败是历史。PID23912真实退出1并释放；不能宣称全套通过。

新内部候选入口：`C:/Users/10255/Documents/财税分析工具验收/居间费算税_内部候选_20261015_04/START.cmd`。运行源码 `997abe447c6f28c1e67199ab2752a9b4a9936df9`；manifest `c9005575ca5ea6454864c729a40630b45fdff4b684cf084b5fba76267cbbf900`；EXE `0afd60f17084bc6fa11bc70f13dece0174d5eb46184d9c49c1d8b201350eac31`。5,556 文件长度／哈希全部一致。独立健康批 `I67-CANDIDATE-HEALTH-20261015-B01` 隔离开发PATH、使用包内Qt，PID5608正常退出0；该批只证明健康入口。另批 I67-CANDIDATE-REPORTS-20261015-B01 的安装／四报告实际生成通过，PID22080于UTC13:34:46–13:35:52正常退出0；149篇文库／1506合同、包内qwindows加载、四独立输出、PPTX CRC及全部XML通过，已观察子进程退出。未捕图或新增报告等价声明。当前完整证据见 [本轮核验](ui-redesign/evidence/intermediary-inline-20261015.json)。

Git HTTPS两次连接重置后，使用既有Git对象API逐blob/tree/commit/tag核对相同SHA并非强制快进提交。PR仍Draft/OPEN，三个Source checks显示FAILURE；已取GitHub注释说明账户付款／支出限额阻止任务启动，不当CI通过。新截图授权待用户，旧截图轮数争议与失败记录保留；本轮未新截图。本包主窗口单独探针尚未执行。统一完整包入口不变，旧 `_03` 整目录保留作为回退。下一步核对证据提交的远端head／标签，在新增截图授权后安排界面复核；用户试用、详细报告滚动裁决及截图验收仍独立待记。

## 居间费算税独立阶段（Issue 67，本机候选已验、用户待验）

[Issue 67](https://github.com/jmgim6276-arch/caishui-suiyue/issues/67)从固定业务基线 `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e` 在独立工作树 `caishui-next-67-intermediary`、分支 `codex/next-67-intermediary`推进，Draft [PR119](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/119) 目标 `main`。业务检查点为 `checkpoint/20261014-intermediary-module-67`，本次候选包级核验记录拟固定为 `checkpoint/20261014-intermediary-candidate-verified-67`；检查点不代表用户验收、主线合并或新运行包已获准替换。

改动限居间费的六模式完整结果、原版详细报告与原版说明素材入口；现有计算规则、其他模块及统一包结论不因本阶段改变。Qt 5.9 / MinGW 5.3 i686 `business_engine` Release `-O2`、全局无 `-ffloat-store` 的源码构建、定向原生 Qt 和原报告同输入 oracle 已通过；测试原始失败、修正及未验范围另见 Issue。完整候选包的实际身份及独立运行验证如下，不能用源码构建或普通 UI 壳代替该包。

打包工具路径校验修正使用独立检查点 `checkpoint/20261014-intermediary-package-tool-67`，只改候选打包脚本及本记录；前一检查点的业务代码和已验结果不变。该检查点本身不代表包级验证或用户验收。

首个独立候选 `居间费算税_内部候选_20261014_01` 未经包级验证，清单沿袭旧九模块的 `moduleUserAccepted=true`，易误指新居间费模块已获验收，故保留该目录作为失败证据、不交用户试用。`checkpoint/20261014-intermediary-package-metadata-67` 将旧九模块结论单列为 `baseModuleUserAccepted=true`，新候选的 `moduleUserAccepted=false` 与 `intermediaryUserAccepted=false`；随后 `_02` 已生成。业务代码和编译输出未因这一清单修正改变。

候选 `_02` 的文件哈希全部吻合，但脱离开发工具链运行健康检查返回 `0xC0000135`：报告打印功能新增的 Qt 5.9 `Qt5PrintSupport.dll` 未随旧包提供，故 `_02` 保留为失败证据，也不交试用。`checkpoint/20261014-intermediary-qtprint-67` 将这份经版本及 SHA256 核验的 i686 DLL 加入 `_03` 清单，业务 EXE 字节未因打包工具修正改变。

本机已验完整候选入口：`C:/Users/10255/Documents/财税分析工具验收/居间费算税_内部候选_20261014_03/START.cmd`；运行源码 `0f9d3eaf41f5865f1c86d3965a578e4badfe1878`，manifest SHA256 `2cecf49dda8e97bdc2751270f246690ce5d01d91a9105cf7dde9e923db7abeaa`，EXE SHA256 `bc5b1c41dd8b2de51b708682e1c48fef879895db60078e54112d43f5a6d51fe7`。5553 运行文件及 3 辅助文件二次哈希全部吻合；隔离开发 Qt/Python PATH 的 Windows `qwindows.dll` 实际加载，健康检查退出 0，匿名样本的财务／税务 HTML 与 PPTX 四报告均实际生成且验证退出 0，文库 149 篇、合同 1506 项。原始本机证据在 `build/intermediary-package-03-evidence/result.json`、同目录 `reports.json` 和 `health.log`；任务交接见 Issue 67。干净 Windows、生产账号、所有原报告逐一等价及用户居间费视觉／试用尚未验；这仍是内部候选，不替换下方现役统一包。

统一现役运行包仍为下方 `财税工资_全模块整合_20261013_01/START.cmd`，运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。运行回退使用 `财税工资_统一整合_20261010_02` 整目录；源码回退另建工作树于固定基线，保留原现场。下一步：在候选 `_03` 上请用户验居间费页面、原报告和辅助说明，并裁决详细报告滚动范围与新截图预算；结果应绑定候选、PR head 及日期，之后由协调者决定合并。用户明确验收前不能算本任务完成。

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
