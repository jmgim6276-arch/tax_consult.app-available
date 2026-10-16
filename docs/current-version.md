# 当前版本与下次续做

## Issue 82 / 82-R2 参考布局修订（2026-10-16，待用户试用）

本分支仅劳务报酬（互联网），沿 [PR136](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/136)；起点及本阶段源码回退 `f6fd138e11b605a6d16e385f45e36862af55e48a`，检查点 `checkpoint/20261016-internet-labor-reference-layout`。统一现役包仍为下文20261013整目录，未覆盖、未合并、未客户发布。

按10月16日用户新图改为三列逐月输入、快捷填入、按月预缴与年度汇算两段；原版逐月表及汇算两段正文直接显示，原公式不变，固定元，社保/专项弹窗，220ms结果反馈动画。年度保存保留完整原始HTML；仅计算月度时导出月表，避免输出未经扣除确认的年度结果。修复隐藏任职控件切页残留。

完整业务Release编译成功，EXE SHA256 `7d19052c22b9c16aaf21127230475f91003b7ce96d77312717f93e5b14dbbd1d`。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_劳务报酬候选_20261016_01/START.cmd`；源码及清单由包内manifest绑定本阶段提交，Runtime `checkpoint/20261016-internet-labor-reference-layout`，不替代统一现役包。

七业务槽原生回归中六槽通过，新机械槽发现输入裁切，修后定向通过3P/0F/0S；最终弹窗/保存及两尺寸截图批次3P/0F/0S。年度原始42样本×两尺寸全文与文档边界通过，ABA输入恢复和控件唯一性通过。不是最终冻结全七槽重复执行，也不证明动画每帧及全产品UI通过。引擎15P/0F/0S、九项静态检查通过。

用户追加的首轮四图：两个主页面视觉失败，两个弹窗完整；后续明确追加的两张主图已执行并通过本机核对，年度文字重叠、输入边框裁切及外层滚动已修复。图标20px上限曾把同行输入压到20px，改图标垂直居中后实际24px、内容22px，达到字体19px和最小23px要求；Qt段落行高改用百分比。全部失败日志保留；截图额度已用完，不自动再拍。

最终包依赖健康exit0、PID2660正常释放；5527运行文件和2辅助文件逐项核验通过。运行源码`74488c4800e99c7c39caf30f49988a4153006430`，manifest SHA256 `8c46602b34751584f8c3cc58b769436fc0a072db49ca73af69f31bbdd7eeb009`；health凭证绑定同一源码/清单/EXE。源tag远端peeled与PR136 head一致，OPEN Draft，三个checks均FAILURE且annotation确认因账户付款/额度原因未启动，不称CI通过。文档收尾检查点`checkpoint/20261016-internet-labor-reference-handoff`；文档提交不替代运行源码，下一步用户试用该候选，未授权合并。此前匿名安装验证exit0，149文库/1506合同及财税HTML/PPTX四报告生成通过，来源为前一UI构建，缺UTC起止，不冒充最终EXE重跑或视觉等价。用户试用待验；offscreen消息框崩溃、历史全套UI基线失败、干净Windows未验仍保留。详见 [模块修订记录](ui-redesign/INTERNET_LABOR_20261014.md)与 [阶段证据](ui-redesign/evidence/internet-labor-r2-20261016.json)。

## Issue 82 模块开发阶段（2026-10-15，待验）

仅本分支互联网劳务页面，检查点 `checkpoint/20261015-internet-labor-inline-draft`；业务起点／源码回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，PR 目标 main。统一现役包及下文验收结论不变。

本模块完成蓝白季度输入、固定元、社保及专项弹窗接入、内联结果宽度适配和旧结果缓存清理。当前完整业务 Release EXE SHA256 `47f0c3fd804688aa65ac0124c163ac9161ed111ec80042689f6da3f0434e2c4b`；候选暂存 `build/internet-labor-candidate-declared/START.cmd`。运行状态 `pending:checkpoint/20261015-internet-labor-inline-draft`，不得称为同屏可验收版。候选最终源码与manifest身份由包内清单记录。

本轮引擎定向15 Pass/0 Fail，正式字体/QSS无模态offscreen专属5 Pass/0 Fail；结构静态检查通过。完整包offscreen依赖健康、149文库/1506合同及匿名财税HTML/PPTX安装验证通过，不代表原生窗口或报告视觉等价。原生完整交互/固定尺寸测试待执行；offscreen弹窗崩溃、完整内容高度限制及基线5项失败保留。基础包两份报销模板hash历史差异已实核，未修改现役包。

下一步：核原生零截图结果，确认重复参数呈现选择，完成适用回归/完整候选后提交用户试用；不合并、不客户发布。详见 [本模块记录](ui-redesign/INTERNET_LABOR_20261014.md)及 [Issue82](https://github.com/jmgim6276-arch/caishui-suiyue/issues/82)。运行回退继续使用下文现役整目录。

包身份记录检查点 `checkpoint/20261015-internet-labor-package-record`，文档起点/文档回退与候选运行源码均为 `8cdc710878ec836d020e05f4fec50424129628f7`。实际独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/polite-ape/build/internet-labor-worktree/build/internet-labor-candidate-declared/START.cmd`；manifest SHA256 `4225eda997e916bdbde12611e21e058061310693cae0cd43126fa45c8b9d895d`，资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，5527运行文件及2辅助文件全量长度/hash匹配。原生B02被自动策略在启动前拒绝，无具体原因、无PID/结果；仍为待验开发包。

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
