# 当前版本与下次续做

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

## Issue78 企业减资算税模块阶段（2026-10-15 重建）

本节和模块记录据Git基线、Issue78、冻结源码身份及实际日志重建。原未提交文档全NUL，后一次管道恢复又使中文变成问号；两类失败原件均已备份。本记录不是原文恢复，未留存原措辞未知。以上基线正文按Git原字节保留，历史联系人与包验证结论不代表本轮状态。

- 任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/78 。分支 codex/next-78-capital-reduction，固定基线11d49319e2e39cd6be86ecff55def5d5366aa50e，PR目标main，未合并。
- 拟检查点 checkpoint/20261015-capital-reduction-ui-impl 尚未创建。Runtime pending；尚无新完整包入口，不把业务EXE当完整交付包。
- 当前协调者 Codex/codex_tui 01a13595-be84-7423-8a84-0296b2ee751e；执行者 01a135a7-15ca-79e3-86f9-51c735b000c6。
- 冻结源码树摘要 ab1b87f9d88876a864b516c984df601f945258c100831be457b5949a1ff02f1f；完整业务Release EXE摘要 efd2f7862d9d33265a9e4024cdc90ef8f596b229a1918a4d9267e83f938323eb。Qt5.9/MinGW5.3 i686 business_engine Release -O2，全局无-ffloat-store。
- B06无捕图和R2原生定向槽均3P/0F/0S。R2标识I78-VISUAL-20261015-R2-B01，PID25352，UTC10:43:10至10:43:19，exit0，两张图片；进程已退出，协调者确认槽释放。1248×828和1360×860图片由协调者核对。视觉预算2/2用尽，不自动追加截图。
- 36组减资快照和924组原表oracle在较早二进制通过；最后SetActive私有状态修复后未重跑该组非GUI测试，不冒充当前全套通过。当前定向槽涵盖表内滚动、CSV/HTML、比例错误与成功及ABA结果失效。
- 已知限制：旧包两份费用报销模板与manifest不符，2026-10-14复核仍存在；奖金额外压缩39px历史失败；新整合包用户验收待记；干净Windows、生产账号、全部原报告等价未验。
- 源码回退另建worktree使用固定11d基线，运行回退使用财税工资_统一整合_20261010_02整目录；旧包与原现场保留。
- 下一步：完成文档校验，提交检查点并推送Draft PR；构建独立完整内部包，核声明文件、manifest、EXE。实际启动验包须协调者另给0图ID；用户验收待记，不合并、不客户发布。

模块记录：[企业减资算税](ui-redesign/CAPITAL_REDUCTION_QT.md)。
### Issue78 完整内部候选验证（2026-10-15）

本段更新上方“待构建/待启动”状态，不改历史失败或统一包验收结论。

- 文档交接拟检查点：checkpoint/20261015-capital-reduction-package；运行源码保持58c019eceacb71cdf61d09c42ae1425900dd1e32 / checkpoint/20261015-capital-reduction-ui-impl。本提交仅记录交付证据，不改变运行源码。
- 新内部候选入口：C:/Users/10255/Documents/财税分析工具验收/企业减资算税_20261015_01/START.cmd。
- manifest SHA256：667fefb2bcbb94b86a8bfb389ca6e792a3364a1eb9b6c091d1cd7c3e15c0266e；EXE SHA256：efd2f7862d9d33265a9e4024cdc90ef8f596b229a1918a4d9267e83f938323eb。5528个声明文件长度/哈希全部核对，新目录不覆盖旧包；两报销模板继承实际文件及旧清单差异显式记录。
- 健康接口 --update-health-check 0.2.0.914 实际exit0，包内依赖检查通过。可见启动验证 I78-CANDIDATE-VISIBLE-20261015-B01：PID12924，UTC12:16:10至12:16:13，正式标题/响应、6个包内Qt模块路径与hash通过，正常关闭，exit0，进程已退出，0截图、无导航。
- 此次直接执行EXE；START.cmd仅静态确认切换到program并启动同一EXE，不宣称实际执行START。原Hidden探针超时、诊断强停记录保留；诊断证实隐藏正式窗口存在但Process.MainWindowHandle为0，后续独立可见验证通过，不改写旧失败。
- 用户试用验收待记；不是其他本轮模块的新整合包，不合并、不客户发布。干净Windows、生产账号、全部原报告等价未验，奖金39px历史压力失败及两模板差异继续可见。
- 证据：[完整包验证](ui-redesign/evidence/capital-reduction-package-20261015.json)。远端推送此前多次连接重置/超时，最新成功查询分支404，Draft PR尚未提交；最终以远端核验为准。
- 下一步：重试推送两个检查点和分支、提交Draft PR并核远端head/checks；将此候选交用户试用。源码回退另建11d基线worktree，运行回退仍为20261010_02整目录。