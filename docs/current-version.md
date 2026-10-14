# 当前版本与下次续做

## Issue86 买车／卖车模块阶段（2026-10-14，待原生验证及用户试用）

- [任务86](https://github.com/jmgim6276-arch/caishui-suiyue/issues/86)，父Issue66；用户本轮需求文件明确授权实施和提交PR。[具体共享范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/86#issuecomment-6169578981)。执行者Codex/local codex_tui `01a1381e-d0d4-7371-b754-2c247e2eaca6`；本轮协调者 `01a13595-be84-7423-8a84-0296b2ee751e`，下文旧协调ID仅历史。
- 模块源码 `1780063194af6f645a2f82dd585d6516ef7d4349` / `checkpoint/20261014-vehicle-trade-source`；包身份补记检查点 `checkpoint/20261014-vehicle-trade-candidate-notes`。[Draft PR134](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/134)目标main；源码阶段remote head与peeled标签已核相同。固定业务base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，树 `C:/Users/10255/.codex/worktrees/caishui-next-86-vehicle-trade`，分支 `codex/next-86-vehicle-trade`；原naive-cougar准备树及输入保留。
- 买车、卖车上下同屏，共用企业属性／纳税人／地区，金额固定元；移除两场景的问号、分类及单位选择、额外报告按钮，完整原正文直接显示。私有面板持有两套输入／结果、独立清空和过期回复代次；SmartTaxEngine、历史公式、mainwindow和全局样式未改。
- 本轮实际：9项静态exit0；Qt5.9/MinGW5.3 i686 Release `-O2`定向测试和business_engine编译exit0，全局无`-ffloat-store`。正式样式offscreen定向7P/0F/0S，覆盖1296原数值、1728完整原文hash、保存／错误／权限／过期回复／发票重开、两窗口及10亿元输入、86→salary／vehicle-rental→86。完整原文oracle独立编译固定旧源码生成。证据见[模块记录](ui-redesign/evidence/vehicle-trade-20261014.json)。
- 保留失败：长文原少3px及增量构建遗漏新头文件依赖已修并重新qmake验证；共享15slots offscreen16P/1F/0S，失败在买车面板创建前工资页横向12px断言，待原生复核。离屏通过不代表原生画面通过。原生GUI、截图、用户验收尚未进行；旧U7预算耗尽，新增集中截图0/2单独保留。
- 两项底部注意事项的原动画正文／素材缺失，用户裁决待答；仅该依赖待定。发票入口当前为匿名金额示意，并非原票面完整复刻。候选新入口已生成：`C:/Users/10255/Documents/财税分析工具验收/买车卖车算税_候选_20261014_01/START.cmd`，Runtime源码为上列`1780063...`，EXE SHA256 `8af488241c4ab2f520a67348f971e285d65fc18bf97a7ab7dd5ed4458c1eeccc`，manifest SHA256 `530b16f7d5389fc797cb5c05ad98b37b99b5fe541d65198a4d2503d0f3ae2b9c`。5527运行文件及1辅助文件逐项length/hash通过；包内health实际exit0、install证据passed/complete，149文库/1506资料、财务/税务HTML/PPTX四报告、40/107页PPT ZIP CRC及全部XML通过。这是本机包级验证，原生页面/用户验收仍待定；统一现役包及Runtime仍为下文`218e2d...`，本候选不替换统一包。
- 源码阶段PR134三个Source checks实际FAILURE：GitHub annotations均说明账号付款失败或支出限额需调整，job未启动。账号负责人需恢复Billing & plans后再执行检查，不用本地静态通过冒充远端成功。原生队列freeze3指向固定源码1780063及定向EXE `65a7b20dc90d749934562ab67e075924217613ca33bd45abdd3f436ceb1026f3`，截至补记未收到唯一GUI开始ID，未进行原生show或截图。
- 旧包两报销模板（横版3行、竖版6行）与其manifest哈希不符仍保留，新组包脚本只接受已登记的两项精确差异并另列证据，不覆盖旧包或改旧清单。奖金额外39px压力历史失败、干净Windows／生产账号／全部原报告等价未验以及统一整合包用户验收待记继续有效。
- 下一步：核远端PR/head/peeled标签和checks，按协调唯一GUI ID验证正式Windows两尺寸及ABA，生成并校验独立完整候选，用户在原会话验收具体候选／源码／PR head后由协调者整合。源码回退另建11d工作树，运行回退用下述20261010_02整目录；保留原现场。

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
