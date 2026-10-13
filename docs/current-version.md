# 当前版本与下次续做


<!-- integration-20261013-begin -->
## 本轮合并执行状态（2026-10-13）

用户已确认本轮模块全部验收通过并授权合并，见 [父任务授权记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。本轮合并不含客户发布、部署或清理。

- 本步骤检查点 `checkpoint/20261013-integrate-pr105`；起点／源码回退 `f240cc01a0cfd425924b0a983811627a40d2ed85`，固定批次起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。
- 本步骤合入 PR105 固定交接 `3c92852e8154714cda523127b60d4b950f0abd2b`，保留原提交与阶段标签；共享冲突按场景保留两方意图。
- 整合工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`，本地 `codex/module-integration-20261013`；完成整合验证后推送约定整合分支并更新 PR103。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；已验收统一 `_02` 完整包及 manifest／EXE 原身份不变。当前步骤尚未构建新的整合包，未把模块验证当成整合验证。
- 下一步继续固定模块 head 合入，完成整合源码编译、全部受影响模块回归及独立完整候选验证，再核对远端 PR103／标签／checks 后按授权合主线。
<!-- integration-20261013-end -->

## 当前唯一答案

用户于 **2026-10-10 验收通过**财税／年度工资／批量工资统一内部包；[独立验收凭证](ui-redesign/evidence/integrated-financial-payroll-user-acceptance.json)只记录其结论，不推断具体测试。2026-10-12 本轮完善协调恢复入口，模块按各 Issue 的最新用户答复和认领继续；本协调文档阶段没有新程序构建、业务改动或产品发布，独立模块候选不替换统一包。

- 源码仓库：`jmgim6276-arch/tax_consult.app-available`；需求与验收在 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，仍 OPEN，后续评审／合并待办保留。
- [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)目标 `main`，截至本轮核对仍 OPEN／Draft、未合并。验收不构成主线合并、部署、客户发行或清理授权。
- **本批固定源码基线（复用）**：`checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本地标签、远端 peeled tag、PR103 head 与统一源码目录一致；核定时该 head 三个 Source checks 均 SUCCESS。本批不追随浮动 PR head／`main`，也不重建同义基线标签。
- 本轮文档检查点：`checkpoint/20261012-coordination-scope-recovery`；起点／文档回退 `eba68df730edc2a1e93f6502527f05707eefbfa8`／`checkpoint/20261012-coordination-routing`，Runtime 保持未变。文档继续在独立 `slick-emu` 分支的 [PR104](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/104)提交，目标 `codex/integrated-financial-payroll-20261010`；新 head／标签及实际 checks 在该 PR 和 Issue 单独核对，不将文档提交当作模块起点。
- 本机统一源码目录：`C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`，分支 `codex/integrated-financial-payroll-20261010`。本轮文档目录为 `C:/Users/10255/.paseo/worktrees/1j4cssp1/slick-emu`，文档分支的业务源码仍继承固定基线。旧 `lawful-alpacka` 和其他工作树保留，各模块另用独立工作树。

## 本批依赖与 PR 路由

- 核定时远端 `main` 为 `fdef13c0a298ecf482fdf48739023ed418e01e12`，尚未包含统一基线；[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103) OPEN／Draft、未合入，是本批明确的统一源码依赖。
- 财税 [PR101](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/101)（`190c643306df2e7e76e39b00cec85b029f3e1de3`）、批量 [PR102](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/102)（`6c3a2708d46a7eabdc5fe21d34222f114c4addae`）及年度 [PR98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)（`b85382391e43cfd63a8863673fb4f4a207b03021`）均未合并，但 Git 祖先核对确认其源码已在固定基线内，不重复合入或挑选提交。PR101 的三个历史 checks 仍 FAILURE；PR98／PR102 各三个 SUCCESS，不能混写为所有来源 PR 已绿。
- 本批默认路由：各模块任务 PR → `codex/integrated-financial-payroll-20261010`；PR103 → `main`。用户于 2026-10-13 已授权本轮合并；按约定先整合验证再合主线，不另建第二条永久主线。客户发布、部署和清理未授权。
- 本会话承担本批基线记录与共享文件协调入口；`mainwindow`、构建／资源清单、全局样式及统一 `docs/current-version.md` 由整合负责人协调。各模块的目标、路径及验收以对应 Issue 的最新需求／认领确认和模块 PR 为准；模块阶段不得覆盖统一交付结论。模块 Agent 按 [启动说明](module-agent-start-20261011.md)补齐记录，字段不明确时只暂停受影响的实现。

## 直接协调与本轮队列核对

- 当前整合会话为 **Codex**，threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，工作树 `slick-emu`。本机 Paseo Agent 列表没有该会话的登记；不要把该 ID 当作 Paseo Agent ID，也不要因找不到同名项继续等待。更换整合会话时更新本文和 Issue #52 的联系方式。
- 模块把精确场景／函数／路径、消费者和验证写入 Issue 后，使用当前 Codex 的 `codex_tui.send_message_to_thread` 直接通知上述 threadId，消息提供 Issue／范围链接即可。**只写 GitHub 评论不会自动唤醒整合会话**；不要用模块目录名猜通信服务。
- 整合会话每次收到认领申请或模块交接时，先批量检查本批模块 Issue 的最新评论，处理范围已明确的待认领项；确认完成后写回模块 Issue／父 #52 并直接通知模块。缺少业务目标、验收或路径时列明具体缺口，不把它混写成“只等整合负责人批准”。这一处理约定不表示后台轮询或自动文件锁。
- 本批认领及候选交接以 [父 Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)和各模块 Issue／PR 的最新评论为准，不在本文冻结单模块进度。早先 #57／#59／#60 缺目标的记录已被后续明确目标、答复和认领取代，#61 也已有具体任务；不能沿用旧“待澄清／等待协调”句子暂停已确认工作。用户的新答复在原范围内直接实施，Issue 正文／标题及时同步；只有实质扩展共享路径、消费者或业务口径才协调差异。
- 本任务范围内的私有图、日志、来源凭证及同类证据可以继续归档，不为每个文件名重复申请；保留匿名化、原失败和约定的视觉预算。已认领场景内保护原合同的必要生命周期修正写回 Issue 后继续。独立候选的源码、包身份、实际验证与用户验收在模块 Issue／PR 分别记录，不替换统一 `_02` 入口。

## 已验收完整运行包

- 唯一入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`／`checkpoint/20261010-integrated-package-staging`。文档与非执行性注释变动没有生成新 EXE，运行源码 SHA 不改。
- manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE SHA256 `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。交付清单保留装包当时待验字段，后续验收由独立凭证承接，不改写原清单。
- 资源基线 manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，追加工资两份外置数据。包含 5521 个运行文件、2 个辅助文件、149 篇文库、1506 项合同及 Qt／PDFium／workers／原 PPT 环境。
- 统一配置 Qt 5.9／MinGW 5.3 i686 `business_engine` Release `-O2`，全局不添加 `-ffloat-store`，沿用既有注销报告单文件规则。历史编译、工资 56 Pass／0 Fail／1 按需截图 Skip、真实 Controller、状态／阅读、匿名票据与四类导出范围见 [整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)及 [包级证据](ui-redesign/evidence/integrated-financial-payroll-package.json)，不作为本轮重新运行的业务测试。
- 未验干净 Windows、生产账号、全部原版报告等价和客户发行；分享及票据其他三页仍缺接口。本轮不新增视觉证据。
- 此前基线阶段已核验 manifest 的 5521 个运行文件及 2 个辅助文件长度／SHA256，两份工资外置配置与源码一致；三份原模块回退包仅核对入口、manifest 和 EXE 身份。结果及核定时依赖状态见 [基线核对凭证](ui-redesign/evidence/module-baseline-20261011.json)。本协调文档阶段仅复核 manifest／EXE 身份，不重做逐件或业务运行，不推定完整回退包校验。

## 新 Agent 恢复入口

1. 核对源码仓库和 PR103 实际状态，取得本批固定标签并解析为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；对照 Git、远端标签与当前文档，保留不一致或未提交工作。不要仅按目录时间、版本号、浮动 `main`、PR103 新 head 或 PR102 选择基线。
2. 在独立工作树读取 `AGENTS.md`、本文、[模块工作流](module-development-workflow.md)和 [任务模板](module-task-template.md)；按变更类型读取领域、代码概览及报告规范。旧工作树未包含这些现役规则时先更正基线，不把聊天记忆当作替代。
3. 使用 [可复制启动说明](module-agent-start-20261011.md)，将模块目标、允许路径、共享文件认领及验收步骤写入该模块 Issue，并按上述联系方式直接通知整合会话。本批共享装配与统一版本入口按场景块协调；已确认范围内继续实现，不为同一项认领重复停工。尚未收到具体模块任务时只核对、补任务正文，不自行选择新功能。
4. 模块 PR 统一指向上述整合分支并声明 PR103 依赖。依赖变化或合入后重新核对差异与测试，本批起点仍保留；下一批才选择新的已验证检查点。按各模块最新目标推进候选和用户验收；合并和清理另等明确授权。

## 回退与保留现场

- 本轮协调文档回退：`checkpoint/20261012-coordination-routing`／`eba68df730edc2a1e93f6502527f05707eefbfa8`；直接联系入口的原交接：`checkpoint/20261011-module-baseline-handoff`／`aecb7f40d4834595a08abcb1613aca821f959bc0`；启动基线文档回退：`checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；此前知识文档回退：`checkpoint/20261010-module-workflow`／`701deef16f1091dde9c7b571c70b24007f59b1f1`；整合前源码回退：`checkpoint/20261010-financial-review-source`／`190c643306df2e7e76e39b00cec85b029f3e1de3`。恢复源码使用另一个独立工作树，保留当前现场。
- 新模块运行候选回退到当前已验收 `_02` **整目录**。如需回到整合前，财税入口为 `C:/Users/10255/Documents/财税分析工具验收/财税体检_改版_20261010/START.cmd`；年度／批量入口位于 `C:/Users/10255/.paseo/worktrees/1j4cssp1/ignorant-racoon/build/annual-planning-worktree/build/annual-preview-20261010/START.cmd` 和同层 `batch-preview-20261010/START.cmd`。这些是分模块历史回退，不是另一套统一产品；具体身份见基线核对凭证，不能只覆盖 EXE。首次无 `_02` 后缀的失败暂存仍不可用。
- 清理预览及事实面状态见 [知识收尾凭证](knowledge-closeout-20261011.md)。未删除分支、工作树、测试输出或旧包，不修改全局记忆；其他工作树不因本次收尾被认定安全可删。
- [历史版本记录](current-version-history.md)保留原阶段叙事、检查点和证据；其中旧“当前”与待验描述不覆盖本文。

## Issue #56 模块阶段（2026-10-12，decent-turkey）

此段仅记录个税测算模块开发阶段，不改写上方统一交付结论。[模块 Issue](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56) / [共享认领确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56#issuecomment-6116691855) / [模块说明](ui-redesign/SALARY_MEASUREMENT_QT.md) / [实际证据](ui-redesign/evidence/salary-measurement-20261012.json)。

- 本批固定基线 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，不追随 main、PR103 新 head 或 PR104 文档交接提交。工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/decent-turkey`，分支 `decent-turkey`；本阶段检查点 `checkpoint/20261012-salary-measurement`。模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 OPEN/Draft、未合入的 PR103；实际远端 head/checks 在模块 Issue 与 PR 核对记录，不沿用依赖 checks。
- 已实现三块工资／奖金／合并测算、社保及扣除弹窗复用、同参数累计月表及结果失效；年薪仅修字段尾部、图标、两框可见提示及单社保空公积金。公共税率、引擎、构建／资源清单未改。
- 本轮实际测试：私有原生组件 50 Pass / 0 Fail；主窗口定向回归修正后 14 Pass / 0 Fail，最终受影响槽复跑 9 Pass / 0 Fail；9 项静态检查通过。首轮年薪尾部断言曾失败 5 px，修正并保留失败日志。完整业务 Release 编译退出 0，EXE SHA256 `4704bd02265858b55085de22e2c56b51969a84ef8db8f796fefee0cb36809470`，仅本机构建产物，尚未装为完整候选包或跑包级验证；Qt／MinGW、-O2 及原单文件规则不变。
- 统一 Runtime 仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，入口仍为上方已验收 `_02/START.cmd`，manifest／EXE 哈希及资源基线不变。没有替换已验收包；本次编译不构成新统一交付或客户发行。
- 用户追加确认“输出”是页面内三个结果区。新样例图片不存在，最终内容次序、换行与视觉核对待图；本阶段截图预算 0/2，不声明视觉或模块整体验收。干净 Windows、生产账号及全报告等价仍未验，模块 Issue OPEN、PR Draft。
- 回退本模块源码：以固定基线另建 worktree，保留本分支；运行回退使用已验收 `_02` 整目录，不能只换 EXE。下一步先核对本标签／PR head 和未提交证据，再根据重新附上的输出样例完成三块编排及批量视觉核对。测试产物 `sample-contracts.json`、`scenario-registry.json` 原地保留，未纳入源码。

## Issue #56 输出编排续做（2026-10-12，decent-turkey）

上个模块阶段的“待样例”现已解除：原引用路径漏了子目录，实际找到 `C:/Users/10255/Pictures/Screenshots/年终奖规划/屏幕截图 2026-10-12 102337.png` 并读图，SHA256 `0b2e6faa65703390f059c46d6a2b63b11ba209a417f8f68924febcd49fb2bb46`。无需用户重新上传。此段仍只记录模块阶段，不改写统一交付结论。

- 本批任务起点继续为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；续做起点为本模块 `00596b231c0457e01f70a24c2fd0f5732edb4018` / `checkpoint/20261012-salary-measurement`，新阶段标签 `checkpoint/20261012-salary-output-layout`。同分支／同 [Draft PR105](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/105)，目标及未合入 PR103 依赖不变，不追随浮动版本。
- 私有三块 formatter 按样例恢复各三行及合并相加公式、两方向节税和相等提示；统一蓝白配色保留。裁掉的工资输入不猜参数，不声明工资逐数字等价。共享主窗口测试仅补本任务的文字／恢复几何及捕获时序；私有测试引用既有 resources.qrc，未改全局资源清单或公共引擎。
- 本轮原生组件51 Pass / 0 Fail / 0 Skip，主窗口受影响槽6 Pass / 0 Fail / 0 Skip，9项静态检查通过，测试与业务Release增量编译退出0。业务EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`，仍仅构建产物，没有完整新候选包／包级验证。
- 两轮各14张真实Qt主窗口图及finish review：第1轮整批未过（1360空态残留31px月份行空间）；只修捕获等待和新增恢复断言，第2轮14张通过本范围检查，无遗留重大／次要问题。两个尺寸下三行内容、固定位置、图标及年薪空公积金完整；截图预算2/2，不能自动再拍。证据见[模块记录](ui-redesign/SALARY_MEASUREMENT_QT.md)和[证据](ui-redesign/evidence/salary-measurement-20261012.json)。仅测试程序视觉检查，不是正式EXE部署或用户验收。
- 统一Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；上方已验收 `_02/START.cmd`、清单／EXE哈希与资源基线保留。未合并、发布、清理或覆盖其他Agent目录。干净Windows、生产账号、全报告等价及模块用户验收未完成，Issue OPEN、PR Draft。
- 回退源码用本批固定基线另建worktree；仅撤本轮输出续做可从上个模块检查点另建。运行回退使用已验收 `_02` 整目录。下一步核对本标签／PR head及实际checks，审阅输出和证据，再由用户及整合负责人安排模块验收／完整候选包验证。

## Issue #56 独立试用包交接（2026-10-12，decent-turkey）

用户明确指出前两阶段缺可直接打开的试用包，本阶段补齐内部独立候选；此前“没有新完整候选包”的结论限于当时源码阶段。统一已验收版本及上方正文保留，不改写统一交付结论。

- 本批固定起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本阶段源码／运行起点 `ebb12b166d6c29c16930669b6b9c00f27b634caf` / `checkpoint/20261012-salary-output-layout`，无新业务代码，沿用其已实际编译的业务EXE；构建核对 `mingw32-make -C build/salary-business -j2` 退出0、目标已最新。交接检查点 `checkpoint/20261012-salary-package-handoff`，同Draft PR105／未合入PR103依赖，远端head及新checks交接时另核对，不沿用旧成功。
- 独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/decent-turkey/build/salary-measurement-preview-20261012_01/START.cmd`。双击后进入 **智能算税 → 工资个税规划 → 个税测算**。本包Runtime `verified:ebb12b166d6c29c16930669b6b9c00f27b634caf`；manifest SHA256 `a6ee37a07ce449e229b8c9d59361efa2beb99896c6bd8c7c86274d673dbbdd50`，EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`。文档交接提交不改变实际运行源码SHA。
- 从已验收 `_02` 清单复制完整依赖，5520个program文件＋START共5521个运行项、3个辅助文件（原匿名示例／说明及新模块说明）；5524项逐件长度／哈希全通过，program无未声明文件。Qt／PDFium／workers／149篇文库／1506合同／原PPT及两份工资配置保留，资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。没有取PR106源码或包作基线。
- 本轮包内实际EXE `--update-health-check 0.2.0.914` 退出0，去掉开发Qt路径，检查包内workers、模板及Python/PPT依赖；用包内Qt DLL／plugins和主窗口的文库／工资JSON复跑组件51／主窗口6通过，共 **57 Pass / 0 Fail / 1按需截图Skip**。组件部分规则夹具仍读相同SHA源JSON，主窗口配置来自候选包；单独Qt5Test.dll仅在核验工具目录，不加入运行包。没有追加截图轮次（仍2/2）。
- 统一Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；已验收 `_02` 清单和EXE哈希再次复核未变。本包只作本模块内部试用，未用户验收；未重跑install verification／四类报告导出、干净Windows、生产账号、全报告等价或客户发行。未合并、清理或覆盖其他Agent目录。
- [模块说明](ui-redesign/SALARY_MEASUREMENT_QT.md)及[包证据](ui-redesign/evidence/salary-measurement-20261012.json)记录入口、清单、真实退出码及未验范围。下一步用户试用三个结果区及年薪空公积金／尾部；源码回退固定起点另建worktree，运行回退使用已验收 `_02` 整目录，不能只换EXE。
