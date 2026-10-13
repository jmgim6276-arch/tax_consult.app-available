# 当前版本与下次续做










<!-- integration-20261013-begin -->
## 本轮合并执行状态（2026-10-13）

用户已确认本轮模块全部验收通过并授权合并，见 [父任务授权记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。本轮合并不含客户发布、部署或清理。

- 本步骤检查点 `checkpoint/20261013-integrate-pr113`；起点／源码回退 `e7425a43211d2295ff7ff9862b243c1491f1ee64`，固定批次起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。
- 本步骤合入 PR113 固定交接 `4ad0d53fa2f938cdc86dc99ea3c6250c4bcbad44`，保留原提交与阶段标签；共享冲突按场景保留两方意图。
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

## Issue #54 模块阶段：老板领收入（2026-10-12）

本段仅是 chatty-bumblebee 分支的模块续做记录；不覆盖上方统一已验收包或本批固定起点。共享接入已由 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54#issuecomment-6117352246)。

- 起点保持 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；分支 `chatty-bumblebee`，模块 PR 目标 `codex/integrated-financial-payroll-20261010`，声明 PR103 OPEN/Draft、未合入依赖。
- 源码检查点 `checkpoint/20261012-boss-income-ui` → `fa0412eff37604d3c49e315cacee8837ea6fb1d8`；本次包级文档交接检查点 `checkpoint/20261012-boss-income-package-handoff`。按用户截图恢复蓝白单列、利润口径、企业单选、五篇真实资料；结果显示原 worker 全文、自动增高且无内部滚动条，底部四篇缺正文保留禁用并常驻说明。公式、原默认值和保存正文未改。
- 实际 Qt 回归 57 Pass / 0 Fail / 1 按需批量截图 Skip；保留 414 个 worker oracle，其中 boss 54 例；完整 business_engine Release -O2 编译通过。两轮本页原生视觉核对，第二轮确认三项修正已解决；用户验收仍待做。
- 当前统一 Runtime 仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`。本模块另有已核验内部候选：`C:/Users/10255/.paseo/worktrees/1j4cssp1/chatty-bumblebee/build/boss-income-preview-20261012_01/START.cmd`，Runtime `fa0412eff37604d3c49e315cacee8837ea6fb1d8`；manifest `02897af97bfdfbea65481b53ecdf8a317bdb179cb65f817860618b3d0f19f514`，EXE `425240bb92dbcdf532afc7c79fa1e0cf58ad009128bac160748316ae55a0f26e`。5521 个清单项（5520 program + START）逐件长度／哈希及包内实际健康进程退出 0；未重跑包内 install verification 或四类导出。
- [模块记录](ui-redesign/BOSS_INCOME_QT.md)与[实际证据](ui-redesign/evidence/boss-income-20261012.json)保存失败、跳过、两轮截图及验证边界。源码回退固定起点另建 worktree；运行回退 `_02` 整目录。
- [PR106](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/106) 已提交，保持 OPEN/Draft；远端 head／新标签／checks 在交接时重新核对，不能沿用基线成功。下一步：用户进入“工资个税规划 → 老板领收入”试用。未合并、未客户发行、未清理；其他并行模块和统一交付结论保留。

### 整页同屏修订（历史阶段，见下方空态修复）

2026-10-12 用户追加要求：本页不允许任何内外滚动／滑动效果，可压缩输入和结果排版；覆盖首轮“全文由外层页面承载”的口径。[slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54#issuecomment-6118629526)本页认领继续有效。上文 `_01` 和两轮截图仅是首轮历史，不是新同屏要求通过凭证。

- 固定统一起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；本轮续做起点 `efe0b813d997256a581fbbda5c1e70ef7b1a2c04`，源码检查点 `checkpoint/20261012-boss-income-single-screen`。同一分支及 Draft PR106，目标整合分支，PR103 OPEN/Draft 未合入依赖保留。
- 仅压缩 boss 输入组、区域留白及完整结果段距；正文基准 15px、原说明行内字 14px、标题 16px，不删段／裁切或摘要。完整原 worker 文本和保存 HTML 不变，结果直接出现。没有改 mainwindow、公共滚动策略、其他场景、公式／默认值或构建配置。
- 本轮实际 Qt 专项 3 Pass / 0 Fail / 0 Skip；全套 57 Pass / 0 Fail / 1 按需批量截图 Skip，含 414 个原 worker 对照。1248×828／1360×860、DPR 1，真实外层 viewport 1058×788／1170×820；原全文文档高 231、结果 viewport 高 233，同屏检查要求内外 maximum=0，并确认末段、四缺件入口及原因完整可见。复现图参数到手仍 324403.52 元；另验三类企业、500 万搜索上限／20 人、失败、清空、切页／恢复及原资料权限。
- `business_engine` Release Qt 5.9／MinGW 5.3 i686 实际编译通过，`-O2`、无全局 `-ffloat-store`、原单文件规则保留。新原始 EXE SHA256 `f47ad4822892df1ad545e7a5d63f5bf437d8af0a53675705cb2300c5f93f4b41`；尚未装为新完整候选时不更改实际运行源码。统一 Runtime 仍 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，已有 `_01` Runtime 仍 `fa0412eff37604d3c49e315cacee8837ea6fb1d8`。
- 新版截图核验待用户批准额外一轮；前两轮预算已用完，未擅自新增捕获。旧视觉仅适用旧版，机械扫描空列表只属静态证据。模块记录及 JSON 追加新阶段并保留旧证据、测试失败日志；用户视觉验收、干净 Windows、生产账号、全报告等价仍未验。
- 源码提交时新完整候选待装包，随后已完成下列包级核验；不覆盖 `_01` 或统一 `_02`。源码回退本批固定起点另建 worktree，运行回退统一 `_02` 完整目录。无合并、客户发行、清理。

- 包级交接检查点 `checkpoint/20261012-boss-income-single-screen-handoff`；仅追加本轮装包／验证事实，不改变 Runtime。新独立内部试用入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/chatty-bumblebee/build/boss-income-preview-20261012_02/START.cmd`，运行源码 `e75b249ac377ab411ee779f3385330e68723c225`／`checkpoint/20261012-boss-income-single-screen`；manifest SHA256 `6d0f41b53a4eeb8cade15c01cbceea0e08b47eb857d5840597e3a78d59f5291c`，EXE SHA256 `f47ad4822892df1ad545e7a5d63f5bf437d8af0a53675705cb2300c5f93f4b41`。5521 项（5520 program + START）逐件长度／哈希及依赖集合验证通过，新包实际进程健康检查退出 0。旧 `_01`／统一 `_02` manifest 和 EXE 本轮再核对未变，资源基线不变；新包 install verification／四报告导出未重跑。
- PR106 本轮源码提交远端 head 和 peeled tag 均核对为 `e75b249ac377ab411ee779f3385330e68723c225`；当时三个 Source checks IN_PROGRESS，不继承旧 head SUCCESS。包级交接后按新 head 重新核对并在 PR／Issue 记录实际 checks。下一步：用户从本模块新 `_02` 进入“工资个税规划 → 老板领收入”，按追加截图参数核对整页同屏；新截图核验仍待额外一轮批准，用户视觉验收未完成，Issue 保持开放。统一 Runtime 不变；无合并、发行或清理。

### 空态完整性与结果标题修复（当前模块阶段）

用户于 2026-10-12 15:10／15:11 提供两张 `_02` 图：认可结果的同屏布局，明确起始页公积金／专项扣除被遮，要求结果不显示“原版计算过程与说明”。这里只记录结果布局部分认可；整个页面／模块尚未验收。整合负责人确认空态几何及 UI 包装标题属于既有 boss 专属范围；固定祖先、PR 路由及统一验收结论保留。

- 起点 `16a2701b01917394fd81ce0af4c08ec317e45c04`，固定统一祖先仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；本轮源码标签 `checkpoint/20261012-boss-income-empty-state`。仅修 boss 场景布局完成后的几何更新，排队回调检查当前场景，快速切页不会应用到别页；不改变公共策略、公式、worker、默认值、构建或其他模块。
- 新回归先复现旧版十次裁切：两种窗口从 salary／annual／bonus／batch 点击老板页签、返回首页再进入，输入 panel 提前固定223px、真实 form viewport只有180px，而字段布局后的 sizeHint为264px。原“滚动范围0”断言未能发现这类裁切。延后到本页新控件布局完成再更新后 panel307px／viewport264px，五个文本输入全部完整可见。探针已从源码／测试移除，失败和测量日志保留。
- 仅删除 Qt 预览中的指定 h3 包装标题；计算各段、数字、颜色、段距和保存原HTML保留。用户图利润3004000元、一般25%、9人、扣除1000／500／2000，最终到手仍2735970.00元；原其他算例继续全文对照，只排除用户明确要求隐藏的标题。
- 实际两专项合跑4 Pass／0 Fail／0 Skip，全套 **58 Pass／0 Fail／1 按需批量截图 Skip**，414个原 worker oracle（boss54）预期未改。覆盖1248×828／1360×860、DPR1的首次显示、真实页签点击、首页返回、计算后清空、快速离开／返回；所有输入完整矩形在form viewport内，底部入口及原因在页面viewport内，内外横纵滚动范围0。新结果文档高202px、viewport204px，正文基准15px／原说明14px，去标题后完整正文仍可见。
- 实际 Qt5.9／MinGW5.3 i686 business_engine Release -O2 编译通过，无全局 -ffloat-store，原单文件规则保留。新原始EXE SHA256 a3b2cf3740e3d931413c2c9ab3c12e6c776deaadd0380fb9a15230d4a2214b76；新候选 `_03` 待装包核验，实际统一Runtime与已保存模块 `_01`／`_02` 此时不变。后续文档不重标运行源码。
- 本轮未新增自动截图；旧两轮预算与额外批准待答状态保留，用户原图为反馈而非新增自动核验。新版用户视觉验收、干净Windows、生产账号、全部报告等价未验；新包 install verification／四报告导出待实际范围，不继承旧包证据。下一步另建并核验完整 `_03`，保存包级检查点、核对PR新head／远端标签／checks，再请用户核对初始页和结果标题。源码回退本批固定SHA另建worktree，运行回退统一 `_02` 完整目录；无合并、发行、清理或旧包覆盖。

- 包级交接检查点 `checkpoint/20261012-boss-income-empty-state-handoff`；仅更新装包事实和续做记录，不改变 Runtime。新内部候选入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/chatty-bumblebee/build/boss-income-preview-20261012_03/START.cmd`，Runtime／源码 `e3f75b6437121270b53fc3199df63eb17c008c92`／`checkpoint/20261012-boss-income-empty-state`；manifest SHA256 `3eeefe4a9903d013488597e9363429751f61f88e101c2077a07c58b490a9e136`，EXE SHA256 `a3b2cf3740e3d931413c2c9ab3c12e6c776deaadd0380fb9a15230d4a2214b76`。实际5521项（5520 program＋START）长度／哈希／依赖集合核对通过，包内健康进程退出0；旧模块 `_01`／`_02`和统一 `_02` 的清单及EXE再次核对未变，资源基线保留。未重跑该候选install verification／四报告导出。
- 源码阶段远端PR head／peeled tag实查均为e3f75b6的完整SHA，三个Source checks SUCCESS；交接文档新head另核对并写回PR／Issue，不继承旧结论。下一步用户打开新 `_03`，先核对初始页及从工资各页返回时五输入完整显示，再用3004000／25%／9人／1000／500／2000测算，确认无包装标题、到手2735970.00元；新画面验收仍待用户反馈。未新增自动截图、未合并、客户发行或清理。

## Issue #53 模块阶段 — 2026-10-12 年终奖规划源码

- 执行者 stoic-baboon，[共享范围已由 slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/53#issuecomment-6117153789)。本段仅模块阶段，统一已验收正文和 `_02` 入口保持。
- 固定起点 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；本阶段检查点 `checkpoint/20261012-bonus-planning-source`，分支 `stoic-baboon`，PR 目标 `codex/integrated-financial-payroll-20261010`；依赖 PR103 OPEN/Draft、未合入，未追随新文档提交。#56/PR105 的共享插入冲突由 slick-emu 后续整合。
- 已接入六行对齐表单、三下限模式、外置最低工资表和年薪同款社保/专项弹窗，结果原说明完整展示；计算算法不变，专项仅月度合计。最低工资是2026-10-12用户截图参考值，未核现行适用期。
- 实际完整 business_engine Release 构建退出0；专属12 Pass/0 Fail/1按需截图Skip，原共享56 Pass/0 Fail/1按需截图Skip；Round3 12图视觉复核通过。全部当前证据、先前失败与限界见[模块说明](ui-redesign/BONUS_PLANNING_QT.md)和[机器记录](ui-redesign/evidence/bonus-planning-20261012.json)。统一 `-O2`、无全局float-store、单文件规则未变。
- 统一 Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。模块候选 `pending:checkpoint/20261012-bonus-planning-source`，另行暂存于本工作树 `build/bonus-planning-preview-20261012`，包级验证未完成；不覆盖 `_02`。
- 回退：模块源码在固定7edebb标签另建worktree；候选运行回退 `_02` 整目录。源码阶段待办已由下述独立候选验证记录承接；下一步以候选记录为准。干净Windows、生产账号、全报告等价和用户模块验收未完成；未合并、未发布、未清理。

### Issue #53 候选验证文档阶段

- 文档检查点 `checkpoint/20261012-bonus-planning-candidate`；源码/候选Runtime `d91fd4982c6e109a1ef487b7c21c05e7d33304db` / `checkpoint/20261012-bonus-planning-source`。[Draft PR107](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/107)目标和固定起点不变。源码阶段远端head/tag已相符、三个Source SUCCESS；文档阶段head/checks须按实际新提交核对。
- 本机内部候选唯一入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/stoic-baboon/build/bonus-planning-preview-20261012/START.cmd`；manifest `abfc9865955b7d06f9b4e03177ab95df99d555e0a97fbf642e72f578093dfb2b`，EXE `9837705b00c5872da70511144e438cedb1d037a6a38fcf3097ea0fa7b0c2400d`。5522运行文件+3辅助文件逐件校验，保留可变日志；Qt5.9/MinGW5.3 i686 business_engine Release -O2配置及资源基础未变。文档提交不改变候选Runtime。
- 候选实际EXE健康/安装检查均退出0，149篇文库/1506项合同与包内PPT环境通过，财务/税务HTML/PPTX四类生成/结构验证通过；不是全报告原版等价。证据、文件hash、测试失败修复与3/3视觉范围见模块说明/JSON。
- 统一 `_02` 入口、Runtime a69e2da8…、manifest cf1072…和EXE 9aac3…完整保留；本段不新增统一验收结论。源码回退固定7edebb标签另建worktree，候选运行回退已验收 `_02` 整目录。
- 下一步：用户从独立候选验收Issue53操作；slick-emu协调PR105等共享插入冲突及组合验证。干净Windows、生产账号、全报告等价和用户模块验收未完成；未合并/发行/清理，保留现场。

### Issue #53 最小窗口反馈源码阶段 — 2026-10-12

- 当前源码检查点 `checkpoint/20261012-bonus-planning-minimum-source`；续做起点 `95d9bc3c33243cfb246a8f2be6c80f5b1c81cbbd`，共同固定基线7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9不变；PR107仍OPEN/Draft，目标 integrated 分支、PR103未合入依赖不变。仅本模块私有布局/测试与本段阶段记录修改。
- 根/标题/六行间距收紧，空结果224→200，正文14px及全文展开保留。真实Windows外框1248×828→客户区1232×789和原两客户区各4状态视觉复核通过；额外减少39px模块高度的三种结果页脚仍裁切（空态通过）。Round4一次16图13通过/3失败，不能称全批通过。旧基本几何15px余量不足以证明通过，已补所有祖先检查。
- 默认专属Qt实际13 Pass/1 Fail/1按需截图Skip；失败`extra-height-loss39`保留，实际`observed-client`通过，未削弱断言。原共享56 Pass/0 Fail/1按需截图Skip、九项本地源码检查通过；完整business_engine Release编译退出0，-O2/无全局float-store/单文件规则不变。证据见[模块说明](ui-redesign/BONUS_PLANNING_QT.md)及机器JSON。
- Runtime：统一a69e2da8…及旧模块候选d91fd498…和原hash保持；新候选 `pending:checkpoint/20261012-bonus-planning-minimum-source`，独立目录build/bonus-planning-preview-20261012_02仅资源暂存、未完成包级核验。本源码阶段不能把旧manifest当新包验证。
- 下一步：先完成用户实际最小窗口范围的候选包验证/交付核定；第五轮额外场景修正须等已提出问题的用户答复，具体未应用补丁/失败日志保留。回退本模块源码在固定7edebb标签另建worktree；运行回退统一已验收_02整目录，旧模块候选亦保留。干净Windows/生产账号/全报告等价和用户验收未完成；无合并/客户发行/清理。

### Issue #53 实际最小窗口候选验证阶段

- 文档检查点 `checkpoint/20261012-bonus-planning-minimum-candidate`；源码/候选Runtime `1039d9d7d19c74d80aa37c38b10b947a8f83d0e6` / minimum-source标签。PR107仍OPEN/Draft、目标/固定7edebb来源/PR103依赖不变。该源码stage三个Source checks实际SUCCESS，最终文档head另核。
- 本轮入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/stoic-baboon/build/bonus-planning-preview-20261012_02/START.cmd`；manifest `e0935fce305625e78e08b717d2109f3873fc4ec0689a8e94c38e3b06b5ac5f65`，EXE `36904fd0b74ee4754359640a1d69dd6bc9d7c5f23556b0dc6c5c040c7cb965b6`，5522运行文件+3辅助文件逐件校验，保留可变日志；新EXE健康/安装退出0、四类生成/结构检查通过。文档提交不改变Runtime；旧候选和统一_02不覆盖。
- 实际最小客户区1232×789及原两尺寸已通过，14px全文保留；额外39px的三结果图仍裁切。专属默认13 Pass/1 Fail/1按需截图Skip保留，不当全套通过；共享56 Pass/0 Fail/1按需截图Skip。Round4 13/16通过、3失败；第5轮仍待用户选择，无追加未授权截图。
- 下一步：用户验收新候选实际最小画面；追加授权后再修额外场景/复核。回退源模块可用上一95d9bc3候选标签或固定基线另建worktree；运行整目录回退统一_02/原模块候选。干净Windows、生产账号、全报告等价和用户验收待，无合并/发行/清理。

## Issue #55 模块阶段（涨薪规划，2026-10-12）

本段仅记录 light-squid 的独立模块阶段，范围已由 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/55#issuecomment-6118749932)，不更改上方统一交付结论。本批固定起点为 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，本工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/light-squid`，分支 `feat/qt-salary-raise-20261012`。本批说明及 Issue #52 覆盖上方旧“下一批尚未指定”提示，源码起点未迁移。

- 任务：[Issue #55](https://github.com/jmgim6276-arch/caishui-suiyue/issues/55)；PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 PR103 OPEN／Draft、未合入。后续共享冲突由 slick-emu 协调 PR105／106／107，各场景分支保留。
- 源码阶段检查点：`checkpoint/20261012-salary-raise-source`；candidate 检查点拟定 `checkpoint/20261012-salary-raise-candidate`。只修改涨薪私有组件／测试、获批场景接入和本模块文档，没有配置或算法修改。
- 实际专属 12 Pass／0 Fail／1 按需截图 Skip；44 条原版全文及呈现正文一致。两个实际截图批次各 3 Pass／0 Fail／0 Skip，原生视觉 reviewer 最终 ship（本页范围），预算 2/2。最终样式版共享完整回归 56 Pass／0 Fail／1 按需批量截图 Skip。Qt5.9／MinGW5.3 i686 business_engine Release -O2 完整编译通过，无全局 float-store，单文件规则保留。具体日志／哈希／失败修复见[模块证据](ui-redesign/SALARY_RAISE_QT.md)。
- 本源码阶段 Runtime `pending:checkpoint/20261012-salary-raise-candidate`；拟独立 `build/salary-raise-preview-20261012/START.cmd`，尚未装包或执行健康／安装验证时不称运行候选通过。统一 Runtime 仍 unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc；完整 `_02/START.cmd` 入口及其 manifest／EXE 身份保留。
- 回退：本模块源码用固定 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 另建 worktree；运行用已验收 `_02` 整目录，不只覆盖 EXE。未合并、未客户发行、未清理或覆盖旧包及现场。
- 下一步：保存源码提交／标签和 Draft PR；独立完整候选逐件核验，实际运行健康／安装验证，补模块候选阶段后交用户验收，再由 slick-emu 协调整合。干净 Windows、生产账号、全报告等价仍未验。

### Issue #55 候选交接阶段

- 交付检查点：`checkpoint/20261012-salary-raise-candidate`；本次仅文档／证据。源码父阶段与实际 Runtime：`d4b30473ac23a3605dceab01fe5b02ed27d5fe42`／`checkpoint/20261012-salary-raise-source`；本批固定祖先仍为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。
- [PR108](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/108) OPEN／Draft，目标 `codex/integrated-financial-payroll-20261010`，PR103 未合入依赖保留。最终提交／标签与远端 checks 在发布后于 PR／Issue 实际核对，不继承上一 head 的结果。
- 模块 Runtime `verified:d4b30473ac23a3605dceab01fe5b02ed27d5fe42`，独立入口 `build/salary-raise-preview-20261012/START.cmd`；manifest `d406583f66c26f6341b08eed5d5f8d7615f089b1fde545047f14215d86f14fe4`，EXE `61ff0ea3552c08ce138a1276adbfea991c06cd638c9394d086b1148aaa03f195`。5521 运行文件＋2 辅助，继承文件 5522 项哈希未变，运行后清单再次通过。完整配置 Qt5.9／MinGW5.3 i686 business_engine Release -O2、原单文件规则、无全局 float-store。
- 实际专属12 Pass／0 Fail／1按需截图Skip，共享56 Pass／0 Fail／1按需批量截图Skip；44全文oracle、两批原生视觉最终ship、完整编译、包内健康exit0和安装exit0通过。149文库、1506合同、匿名分析及四类HTML／PPTX输出通过；报告生成不证明全报告等价。[完整证据](ui-redesign/SALARY_RAISE_QT.md)。
- 统一入口及 Runtime 继续为上方已验收 `_02`，本模块候选未替换统一结论。源码回退固定基线另建worktree；运行回退 `_02` 整目录。未合并、客户发布、清理或覆盖旧包。
- 下一步：用户从独立候选验收涨薪页，随后 slick-emu 协调与PR105／106／107的共享分支并列整合并重新回归。续会话先读本页与Issue55，核对head／checkpoint／manifest。干净Windows、生产账号、全报告等价仍未验。

## Issue #58 模块阶段：多地领收入独立候选（2026-10-12）

- 本节仅terrible-dugong模块分支阶段，不改变上方统一验收结论、固定祖先或_02入口。共享认领已由slick-emu在[Issue #58](https://github.com/jmgim6276-arch/caishui-suiyue/issues/58#issuecomment-6120615592)确认。
- 固定起点 checkpoint/20261011-knowledge-closeout / 7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码/运行提交 eea874c56167ea1acca497200fb2b05592b952ca / checkpoint/20261012-multi-source-income-ui；交接检查点 checkpoint/20261012-multi-source-income-package-handoff，目标codex/integrated-financial-payroll-20261010，PR103仍OPEN/Draft未合入依赖。
- 本页三下限、32行第一档选择、两年薪弹窗和蓝色原文全文接入；主窗口1248×828/1360×860全文、末段和所有底部入口同屏，内外maximum=0。专属21 Pass/0 Fail/0 Skip，受影响既有39 Pass/0 Fail/0 Skip，18组实际主窗口原文，9静态检查；business_engine Release -O2构建exit0，无全局float-store，保留单文件规则。两轮本页视觉已用2/2，失败与修正在[模块证据](ui-redesign/evidence/multi-source-income-20261012.json)保留。
- [PR109](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/109) OPEN/Draft；独立内部候选入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_01/START.cmd`，Runtime verified:eea874c56167ea1acca497200fb2b05592b952ca，manifest 8d518fc404aacc94b9e577bd80df836f573a20cf0ede801e6df210bcaa96697e，EXE 730d20b053f28bae9e4312685822cb466dcb39f3d372d4d30b0afc4b2587f9df。本机健康/install exit0，5521运行项+3辅助项全哈希核对、5520原运行项不变；149文章/1506合同/两HTML和两PPTX生成，ZIP/XML结构通过；不是全报告等价或客户安装验收。它不替代已验收统一包。统一Runtime unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc、manifest cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5及EXE 9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4保持。
- 一篇底部资料缺明确正文，禁用并说明；原生单选未选轮廓较淡，留用户试用确认。用户验收、干净Windows、生产账号和全报告等价未验，无合并/客户发行/清理或旧包覆盖。
- 回退本模块源码使用固定7edebb标签另建worktree；运行回退用_02整目录，不能只换EXE。下一步推送交接检查点、核对远端head/tag及实际Source checks；用户试用候选本页并记录验收，后续获授权组合整合由slick-emu协调。文档交接不改变运行SHA。

## Issue #58 模块修订：去掉结果标题和报告入口（2026-10-12）

- 用户181311截图指定本页删除“原版计算过程与说明”标题、隐藏“打开完整报告”链接；已按原认领范围修订本页预览／可见性，原计算正文与导出保留，其他场景入口恢复。此节覆盖本模块前阶段关于这两项展示的约定，不改变统一验收正文。
- 修订起点2117c7cad1620c45b2123bcb18840ebd0c477ce8，固定祖先仍7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码检查点checkpoint/20261012-multi-source-income-trim，继续PR109目标codex/integrated-financial-payroll-20261010及PR103未合入依赖。
- 本轮专属20 Pass/0 Fail/1按需捕获Skip，18组引擎原SHA及去标题后全部正文逐字一致，空态/完成/清空/返回不显示报告链接，其他场景入口恢复；1248/1360结果282高、正文14px、高212，内外maximum=0。既有39/0/0、9静态exit0及business Release -O2构建exit0。两轮历史视觉2/2保留，本轮无新自动捕获或视觉验收声明。
- 当前模块新候选入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_02/START.cmd`；Runtime verified:8daa8ab0d3b619208fc1aaba32373d6a9d66e126 / checkpoint/20261012-multi-source-income-trim，交接检查点checkpoint/20261012-multi-source-income-trim-package；manifest ff66ec40707d2e144e59bbd4986d3cf58cd5a92e95b85910974a7f45c52458ec，EXE af8cd94ece383625a88e11e5b70e4a149874f451129bf2f1505a8cdc217d992e。健康/install exit0，5521运行+3辅助逐件核对，5520原运行项不变，149文章/1506合同和四报告生成/ZIP/XML结构通过。前模块_01、统一已验收_02及其a69e2da8 Runtime／manifest／EXE均保留，不覆盖或清理；文档交接不改变候选Runtime SHA。
- 回退本轮修订源码为checkpoint/20261012-multi-source-income-package-handoff；模块功能整体回退固定7edebb另建worktree，运行回退统一_02整目录。下一步核对PR109新head/远端标签/实际checks，用户从新_02试用并确认两处移除，后续整合仍由slick-emu协调。

## Issue #58 模块修订：单选轮廓与金额分组（2026-10-12）

- 用户185216/185341/185510明确反馈：未选模式不可辨认，自定义与金额框过远；已改本页局部16px蓝色空心／实心单选、不扩张分组、自定义紧邻110px输入及单位，当地确认金额旁增加编辑按钮。六项尾部对齐、32行第一档选择和既有去标题／报告链接保持；实际开着的是旧_01进程，现场保留。
- 起点e8e218bdeae994bf96bf308abbb8873c4456ac58，固定祖先仍7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码检查点checkpoint/20261012-multi-source-income-choices，目标与PR109/PR103未合入依赖不变，只私有组件／测试及本模块文档，无新共享认领。
- 本轮专属22/0/1按需捕获Skip，新增实际1248/1360分组及编辑确认／取消／单位／草稿隔离；18原计算输出／实际主窗全文一致，结果无标题／报告链接、内外maximum=0。既有定向39/0/0、9静态及局部detector exit0，business Release -O2构建exit0，单文件规则保持。首次增量旧对象、测试编译错误及回归运行条件遗漏均保留失败证据并修正，不隐藏失败或削弱期望。
- 独立新候选build/multi-source-income-preview-20261012_03已另建，健康和四报告实际生成exit0；Runtime pending:checkpoint/20261012-multi-source-income-choices，最终manifest在源码提交后核定。目前上一可核验模块Runtime仍8daa8ab0d3b619208fc1aaba32373d6a9d66e126（模块_02），统一验收a69e2da8 Runtime／_02入口及原manifest／EXE保持；前模块_01/_02均保留。
- 历史视觉2/2；已请求追加一轮，本轮尚无答复、不新增自动捕获，新画面及用户验收未核定；干净Windows／生产账号／全报告等价仍未验。回退本修订源码用checkpoint/20261012-multi-source-income-trim-package；模块整体回退固定7edebb另建worktree，运行回退统一_02整目录。下一步核定_03清单身份、推送源码及交接标签、更新PR109并核对新head/checks，再从新入口试用。无合并／发行／清理／覆盖旧包。

## Issue #58 当前模块候选 _03：单选与分组交接（2026-10-12）

- 当前模块独立入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_03/START.cmd`；源码/实际Runtime verified:b9d9ab5b69850990b01a28fd7775018d668c8018 / checkpoint/20261012-multi-source-income-choices，交接检查点checkpoint/20261012-multi-source-income-choices-package。本节覆盖上一源码核定前pending记录，文档交接不改变实际Runtime SHA。
- manifest SHA256 19a7dafa1a49eb7531f47f4c4c5fbcb469ecdad7c86af3e86536a48889dc9de8；EXE SHA256 ecfc2947c64ce4aa79de80e2069d8d5aba7b2cf6df4e1297d2a5c8093decdb8b。健康/install exit0、5521运行+3辅助全哈希、5520原依赖保持、无未列文件；149文章/1506合同及两HTML/两PPTX生成，40/107页ZIP/XML结构通过。日志和初次错cwd的测试产物在本模块ignored证据目录保留，不进入源码或候选，不清理旧包。
- 本轮实际专属22 Pass/0 Fail/1按需捕获Skip，既有39/0/0、9静态和局部detector exit0；business Release -O2构建和既有单文件规则通过。未选蓝色圆圈和已选填充由局部QSS定义，自定义与110px金额框间6px，当地确认金额与编辑入口紧邻；去原标题/报告链接和18原计算全文一致，1248/1360内外无滚动。完整证据和保留失败见模块说明/JSON。
- 两轮历史视觉仍2/2，本次额外一轮已请求、尚无答复，不作新画面或用户验收声明。新圆圈实际画面、干净Windows、生产账号及全报告等价未验。旧_01进程及输入、模块_01/_02、统一完整_02入口及a69e2da8 Runtime / cf1072e6 manifest / 9aac3b72 EXE保持。
- 固定祖先7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9，PR109仍OPEN/Draft目标codex/integrated-financial-payroll-20261010及PR103未合入依赖。远端最终head/peeled tag/新head实际checks推送后回执写入Issue58/PR109，不继承旧checks；PR101历史FAILURE保留。回退本次源码为checkpoint/20261012-multi-source-income-trim-package，模块整体回退固定7edebb另建worktree；运行回退统一_02整目录。下一步用户从_03试用确认三模式、两扣除弹窗和全文；额外视觉获准后按单轮批量执行，整合由slick-emu另按授权协调。无合并/客户发行/清理/旧包覆盖。

## Issue #58 最新交接：_03获准追加一轮核验（2026-10-12）

- 用户明确允许追加1轮；一批11图覆盖1248/1360空态/完整结果/当地模式/自定义及三弹窗，逐图核对未选圈可见、选中填充、自定义紧邻、当地金额与编辑、无原标题/完整报告链接、全文/底部同屏且内外无滚动。本轮23 Pass/0 Fail/0 Skip，既有39/0/0和包级证据保持。历史2轮+明确获准1轮=3/3，无更多自动捕获，无用户验收或像素等价声明。
- 最新交接checkpoint为checkpoint/20261012-multi-source-income-choices-visual，base为5b430e9c123028b5aa54f7dd4b992b4c953f6863；实际Runtime unchanged:b9d9ab5b69850990b01a28fd7775018d668c8018 / checkpoint/20261012-multi-source-income-choices，当前模块_03完整入口及manifest19a7dafa/EXEecfc2947完整SHA见上一候选节。本节只记核验及交接，不改候选/统一实际Runtime。
- Git HTTPS多次连接重置后，以gh REST上传本地完全相同Git对象，逐一断言commit/tree/blob/tag SHA，source b9d9ab5与package 5b430e9已发布，branch force:false快进，无历史改写或全局配置变更。最终新head/peeled tag/实际checks完成后回执记Issue58/PR109，不继承前head成功。
- 仍源于固定7edebb，PR109 OPEN/Draft及PR103未合入依赖保留；统一验收_02、模块旧_01/_02、旧进程输入均保留。干净Windows/生产账号/全报告等价/客户发行未验，缺正文资料禁用不替换。源码本修订回退trim-package或模块整体固定7edebb另建worktree，运行回退统一_02整目录。下一步用户从_03试用并反馈验收；获授权整合由slick-emu协调，不合并/发行/清理/旧包覆盖。

## 多人领收入 / Issue #59 模块阶段（2026-10-12）

本节仅记录 massive-beaver 的独立模块阶段；上文已验收统一完整包、固定基线及统一交付结论保留。任务与允许共享范围见 [Issue #59](https://github.com/jmgim6276-arch/caishui-suiyue/issues/59)及 [模块记录](ui-redesign/PEOPLE_PLANNING_20261012.md)。

- 工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/massive-beaver`，分支 `massive-beaver`；固定完整祖先 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` / `checkpoint/20261011-knowledge-closeout`。
- 本次源码检查点 `checkpoint/20261012-people-ui-source`。PR → `codex/integrated-financial-payroll-20261010`，提交链接与实际远端 checks 在后续候选交接阶段登记；PR103 → main 仍为未合入依赖。不追随新 head，不重复 cherry-pick PR101/102/98。
- 多人蓝白同屏展示、完整原版正文、五位置与输入汇总、数字尾部对齐、年薪弹窗复用；用户确认只回填原版每月固定扣除。原引擎公式及公共保存正文保持，退出多人恢复共用宿主属性。
- 实际 Qt 完整回归 66 Pass / 0 Fail / 1 按需截图 Skip，定向验证和最多两轮截图见 [源码证据](ui-redesign/evidence/people-planning-source.json)。Qt5.9/MinGW5.3 i686 business_engine Release -O2 编译通过，无全局 float-store；九项静态检查与运行结果分开。保留早期失败和修正说明，机械扫描的既有 DESIGN 漂移不改共享文件。
- 模块候选 Runtime `pending:checkpoint/20261012-people-ui-source`：独立完整目录另组装并实际验证后追加身份。此时统一 Runtime 仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，统一 `_02` 完整入口和 manifest/EXE 哈希均不变。
- 未验：用户验收、干净 Windows、生产账号、其他屏幕/DPI/缩放、全原版报告等价；无合并、客户发行、清理或旧包覆盖。
- 回退：模块源码在固定起点另建工作树；运行选择已验收 `_02` 整目录。下一步：从源码检查点组装并验证独立模块候选，提交 Draft PR，核对远端 head/peeled tags/checks 后交付 START.cmd 等待用户操作验收。

### 多人独立候选交接阶段（2026-10-12，内部开发）

- 源码与实际 Runtime：`1f6d9ef6a265c05633b970dc740795bbee0af727` / `checkpoint/20261012-people-ui-source`。本次只追加已发生的装包/验证记录，Runtime `unchanged:1f6d9ef6a265c05633b970dc740795bbee0af727`；交接检查点 `checkpoint/20261012-people-ui-package-handoff`。上一源码阶段的 pending 为当时状态，由本节和独立包级证据承接。
- 模块候选入口：`C:/Users/10255/Documents/财税分析工具验收/多人领收入_同屏完整版_20261012_01/START.cmd`。从 `_02` 完整资源基线另建目录，不替换上文唯一统一入口。
- manifest SHA256 `73bcfbd903c1d83233750c0abf6554aa99486a30148c784d162e4ec446b313b9`；EXE SHA256 `389444c7aab825f261957dbd6d45134c6dd0d38ae0dfbd005dbde79bdc5261ed`。5521运行文件、3辅助文件，149文库/1506合同及全部随包Qt/PDFium/workers/PPT和两份工资数据保留。装包字段中的 pending 保持原始清单，成功验证由 [独立包级证据](ui-redesign/evidence/people-planning-package.json)记录，不推断用户验收。
- 实际候选 EXE（PATH剔除开发工具、Windows Qt插件）：健康检查 exit0、财务/税务 HTML/PPTX 四类匿名示例导出 exit0；实际 START.cmd 启动至可响应主窗口，核对候选绝对路径/进程/版本，只关闭本次启动进程。启动最初仅观察到 splash，已在同一进程等待并补核对真实主窗口，没有新增截图。运行后再次验证候选5524文件和已验收 `_02` 5523文件长度/哈希全部通过。
- [Draft PR110](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/110) → `codex/integrated-financial-payroll-20261010`，OPEN/Draft未合并；PR103未合入依赖与固定祖先不变。源码 head `1f6d9ef6a265c05633b970dc740795bbee0af727` 三个 Source checks SUCCESS；本交接文档提交的最终 head/peeled tag/实际 checks 以 PR110 和 Issue #59 的最终核对记录为准，不沿用旧结果。
- 新运行证据只覆盖上述匿名安装/导出/启动。多人业务/原生布局来自同源码Qt测试与两轮截图，未对候选EXE重新截图。用户视觉/操作验收、干净Windows、生产账号、其他屏幕/DPI/字体及全部原报告等价仍未验。
- 回退与下一步：源码在共同固定起点另建工作树，运行回退 `_02` 整目录。先核对 PR110 head、交接标签、候选清单及 Issue59，再由用户从候选 START.cmd 验收多人页；未来共享整合和任何合并需整合负责人协调及明确授权。无清理、发布、合并或旧包覆盖。

### 用户追加：多人输入问号与编辑图标（2026-10-12）

- 用户新截图及明确答复：删除输入旁全部“？”，仅保留社保/专项弹窗编辑图标，靠近对应字段，金额及月数右对齐；[续做记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/59#issuecomment-6122886549)。标题处测算单操作/表格帮助保留其功能。
- 从本任务 `d4de9050d737ed1b753a15c8b82b1b32ceb69d89` 续做，共同固定祖先仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；PR110/目标分支/PR103未合入依赖不变。源码检查点 `checkpoint/20261012-people-fields-source`。
- 多人私有单位宽度/间距、输入帮助装配、月份只读右对齐、编辑图标DPR绘制修正；不修改年薪图标helper、公式或弹窗口径。[本阶段证据](ui-redesign/evidence/people-planning-fields-source.json)记录实际定向及共享回归，原完整Qt66/0/1明确为上一源码的历史运行。
- 本阶段候选 `pending:checkpoint/20261012-people-fields-source`，装包验证后另追加Runtime身份；当前已验证模块Runtime仍 `1f6d9ef6a265c05633b970dc740795bbee0af727`、候选_01保留，统一 `_02`及其Runtime/哈希/入口也保持。
- 历史截图预算2/2保留，本阶段依据用户现图和真实控件几何/功能检查，无新截图，不新增视觉验收通过结论。其他DPI/字体/屏幕、用户验收与生产/干净Windows未验。
- 下一步：按此源码另建字段精简完整候选并验证，更新PR110/Issue，核对新head/标签/checks，交用户验收。源码回退另建固定祖先worktree，运行回退统一 `_02` 整目录；不清理、合并或覆盖旧包。

### 字段精简完整候选交接（2026-10-12）

- 新字段源码/实际Runtime `fcf9a260d1ae4189111e99a0ce28dfbf6433561c` / `checkpoint/20261012-people-fields-source`；本次仅文档/验证凭证，Runtime `unchanged:fcf9a260d1ae4189111e99a0ce28dfbf6433561c`。交接检查点 `checkpoint/20261012-people-fields-handoff`，固定共同祖先7ed与未合入PR103依赖保持，PR110继续OPEN/Draft。
- 新模块入口 `C:/Users/10255/Documents/财税分析工具验收/多人领收入_字段精简_20261012_02/START.cmd`；manifest SHA256 `81959c985bc38499af2489c95cced521eda2843297f38eefd7d174e6537d46ea`，EXE SHA256 `bc5f2ab9c85e4d5bc26ad6e3635659a79971a3f75f73426ec6579c3d0748d3c4`。此目录是本模块字段精简候选，统一 `_02` 入口和旧模块_01保留。
- 本轮Qt定向13/0/0、共享回归18/0/0，实际business_engine Release -O2构建；候选5521运行+3辅助清单长度/哈希通过，Windows随包Qt/PPT健康exit0、财务/税务HTML/PPTX四匿名导出exit0、START打开可响应真实主窗口。验证/启动后再次核验新候选5524、旧模块5524及统一5523文件全部通过，见 [本轮包级证据](ui-redesign/evidence/people-planning-fields-package.json)。仅关闭本次启动的进程。
- 源码head fcf9a260三个实际Source checks SUCCESS；本交接文档head/远端peeled tag/实际checks在PR110和Issue59最终记录核对，不套用源head结果。共享源码/构建配置在此文档阶段未变。
- 无本轮新截图或新增视觉通过结论，历史预算2/2保留；最终外观待用户启动此包验收，其他DPI/字体/屏幕、干净Windows、生产账号和全报告等价未验。
- 下一步先核对最新Issue59/PR110/交接标签/候选manifest，用户检查输入旁无问号、金额/月数靠右、两编辑图标紧贴归属字段和弹窗行为；后续整合由负责人协调且不自行合并。源码回退固定祖先另建worktree，运行回退统一 `_02` 整目录。无覆盖、清理或发行。

### 用户更正：多人页全部问号入口及其内容（2026-10-12）

- 最新指示明确删除单人/多人标题处剩余两个“？”及其菜单/帮助内容，取代此前“标题菜单保留”的解释；[用户更正记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/59#issuecomment-6124202325)。本页不装配测算单操作菜单/表格填写帮助，不通过表头双击打开同一帮助，也不迁移为其他本页菜单。社保/专项编辑入口、原计算/完整结果/同步/增删清空保持。
- 从本任务 `0a28cc5ff370a505311eade573c1673481eddb11` 继续，共同固定祖先7ed、PR110目标分支与PR103未合入依赖保持。源码检查点 `checkpoint/20261012-people-no-help-source`；验证证据 [people-planning-no-help-source.json](ui-redesign/evidence/people-planning-no-help-source.json)。其他场景的操作菜单/填写帮助及公共复制/保存实现未改。
- 新候选 `pending:checkpoint/20261012-people-no-help-source`。当前已验证模块Runtime仍fcf9a260d1ae4189111e99a0ce28dfbf6433561c及字段精简_02；此前模块包和统一已验收_02完整保留。
- 本阶段不新增自动截图（历史2/2），按用户现图/实际控件不存在及无滚动/功能回归验证，实际business_engine构建后另建完整新包。最终视觉/操作、其他DPI/字体/屏幕、干净Windows、生产账号和全报告等价未验。
- 下一步组装验证独立无问号候选并更新PR/Issue，核对head/peeled标签/实际checks后交付。模块源码回退固定祖先另建worktree，运行回退统一_02整目录；无合并、发行、清理或旧包覆盖。

### 无问号完整候选交接（2026-10-12）

- 实际Runtime `26118f9e476939b64408c2f8646d259340e3ba4e` / `checkpoint/20261012-people-no-help-source`；本次文档交接标签 `checkpoint/20261012-people-no-help-handoff`，Runtime `unchanged:26118f9e476939b64408c2f8646d259340e3ba4e`。共同固定祖先7ed、PR110目标整合分支及PR103未合入依赖保持。
- 新独立完整入口 `C:/Users/10255/Documents/财税分析工具验收/多人领收入_无问号_20261012_03/START.cmd`；manifest SHA256 `e300a15fa47dfcbb0eb67b46e859d748a121fa6b945632628fdcad74922dc2df`；EXE SHA256 `42c179b5b67aa033efd68f2bea758e07681a645574ad6837fa895896deb802ca`。本页全部问号按钮及两个标题菜单/帮助内容移除，社保专项编辑和核心测算保留。
- 本轮Qt18/0/0、实际business_engine Release构建通过。新完整候选5521运行/3辅助文件，Windows随包Qt/PPT健康exit0、四匿名财务/税务HTML/PPTX导出exit0、START真实可响应主窗通过；操作后新5524、上版字段精简5524及统一5523文件全部长度/哈希再验通过，见 [无问号包级证据](ui-redesign/evidence/people-planning-no-help-package.json)。旧包均保留，仅关闭本次启动进程。
- 原git HTTPS推送多次reset/timeout，改用官方Git database API上传同一Git对象；源码blob/tree/完整commit/annotated tag object/peeled commit SHA核对一致，branch只快进、无force或历史改写，见 [源码发布凭证](ui-redesign/evidence/people-planning-no-help-publication-source.json)。最终交接head/peeled tag/实际checks以PR110/Issue59最后核对为准，不复用上一head结果。
- 无本轮新截图或新视觉通过声明，历史2/2保留；新包外观/操作待用户确认，其他DPI/字体/屏幕、干净Windows、生产账号及全部报告等价未验。
- 下一步用户从此新入口检查两个标题问号及内容均不存在、社保专项编辑/测算仍正常；共享整合另由负责人协调且不自行合并。源码回退固定祖先另建worktree，运行回退统一_02整目录。无覆盖、发行或清理。

## 多形式领收入 / Issue #57 模块阶段（2026-10-12）

这是 hellish-bobcat 独立模块阶段，按 [共享确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/57#issuecomment-6121463715)仅追加本段；统一验收结论及上方 `_02` 完整包入口不变。

- 固定起点：`checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，不追随 main/PR103/交接文档新 head。
- 本模块源码检查点预定 `checkpoint/20261012-income-forms-source`；分支 `hellish-bobcat`，模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖未合入 PR103；源码 SHA 通过标签解析，PR/新 head checks 在提交后核对。
- 已实现四卡原段落全文、数字右对齐、无本页滚动/揭示动画、同年薪社保/专项窗口（专项仅月度回填），年薪状态隔离。定向先红后绿；完整 Qt 58 Pass/0 Fail/1按需批量截图Skip，9静态和真实 business_engine Release -O2 编译通过。首轮本页六图已检查；Qt1.25/1.5回归不能代替系统缩放验收。
- 模块 Runtime `pending:checkpoint/20261012-income-forms-source`；业务 EXE `6678652b9cbd69a357025f0f4b54b95fcb4150abf645733fc5ad64474c719f80`，尚未装入候选验证。拟新目录 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_01/START.cmd`；不得覆盖统一 `_02` 或其他 Agent。
- [本页记录](modules/income-forms-20261012.md)说明实际验证、失败尝试和原文资料缺口；本轮不改公式/引擎/保存 HTML，不增加全报告、生产、干净 Windows、客户发行或合并声明。
- 本模块源码回退固定祖先另建 worktree，运行回退 `_02` 整目录；下一步提交源码检查点/Draft PR，验证独立完整候选和远端 head/tag/checks，再补实际运行身份和交接。

### 本模块状态防护续做

以上源码阶段后，新增并复现“计算期间配置更新”缺返回阶段校验，补 `income-forms` 私有结果返回校验；重新完整 Qt 58/0/1、九项静态及业务编译通过，第二轮本页六图已检查（视觉预算2/2）。当前源码标签预定 `checkpoint/20261012-income-forms-state-guard`，阶段起点 `2de3f5ef0e1960fd568dadc571ecb3715146f698`，固定祖先/统一运行入口保留。模块 [Draft PR111](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/111)目标不变。

最终业务 EXE `00ba40ecfdc6f9e1133f860a404df316a89ba39b782f0cdaa32c6a881a5af8c1`；模块 Runtime `pending:checkpoint/20261012-income-forms-state-guard`，最终候选拟 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_02/START.cmd`。模块 `_01` 只保存前一阶段，不作最终交付，不覆盖/删除。原始编译日志保留，归档尾空格规范化后的 diff check 通过。下一步对新源码实际装包/健康/安装/START 验证，补运行 SHA/manifest、最终远端 head/tag/checks和用户试用说明；回退仍为固定祖先及统一 `_02` 整目录。

### 本模块最终候选交接

以上 pending 为先前阶段记录。本页当前唯一试用候选是 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_02/START.cmd`，**不替代上方统一已验收完整包**。

- 运行源码 `d76b257458a82da16a6eb7181cf2f9b9b97571c8` / `checkpoint/20261012-income-forms-state-guard`；manifest `51cec5353cbaf64d26a6991258d553b12b098865751d8cabf300d3368c3c815c`，EXE `00ba40ecfdc6f9e1133f860a404df316a89ba39b782f0cdaa32c6a881a5af8c1`。
- 5521运行+3辅助逐件长度/哈希通过，健康/安装四类实际导出 exit0、149文章/1506合同；实际 START 创建本候选主窗口并确认进程存活。最终源码 Qt58/0/1、9静态及Release编译通过；视觉2/2图来自同界面源码测试程序，非包内本页图。
- 本文档交接标签预定 `checkpoint/20261012-income-forms-package-handoff`，阶段起点上述运行源码；Runtime `unchanged:d76b257458a82da16a6eb7181cf2f9b9b97571c8`。PR111仍Draft，最终远端head/tag/new checks提交后核对，不沿用旧head成功。
- 三条原文资料缺口和原增值税文字/算式疑点保留于[本页说明](modules/income-forms-20261012.md)，未擅改公式、资料绑定或政策。未验真实Windows缩放/干净Windows/生产账号/全报告等价，用户本页试用待确认。统一入口/Runtime、固定祖先、其他模块、旧包和工作树均保留。
- 下一步用户试用本页并在Issue #57记录结论；整合负责人按授权评审，源码回退固定祖先另建worktree，运行回退统一 `_02` 整目录；不合并、发行或清理。

### 本模块用户试用续改：数字左对齐与去问号

最新用户指示取代本模块此前右对齐要求：本页问号不再构造，社保/专项编辑入口保留，七个数字字段左对齐，共同条件三个月度数字框等宽；gross/social左边及gross/fund尾部实际一致。[确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/57#issuecomment-6124358106)只更新本页两条问号旧断言，其余消费者原合同保留。定向Qt5/0/0、完整Qt58/0/1、九静态及真实Release-O2业务编译通过；无新截图（历史视觉预算2/2），用户新布局视觉验收待试用。

阶段起点 `a308fdb61f0b076a8fc93071e7b48f4968d106f4`，源码标签预定 `checkpoint/20261012-income-forms-input-alignment`，固定7ed祖先/PR111目标/未合入PR103不变。新EXE `544d0458a27399a494fea0c34323e0386ab46afb9e6c15600404045b04e0f0b7`，Runtime `pending:checkpoint/20261012-income-forms-input-alignment`，拟新模块 `_03/START.cmd`；此前模块 `_02` 是上一阶段候选、保留，统一完整包入口及运行身份不变。下一步验证 `_03` 实际包并核对新head/tag/checks；回退固定祖先另建worktree及统一 `_02` 整目录。没有合并/客户发行/清理。

### 本模块左对齐续改候选交接（当前模块入口）

上述源码阶段 pending 已完成实际装包验证。当前本模块试用入口为 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_03/START.cmd`；统一已验收 `_02` 及此前模块 `_01`、`_02` 均保留。本模块去问号/数字左对齐/输入框对齐已实现，编辑弹窗与月度专项模型、完整原结果保持；用户新布局验收待试用，无新自动截图或视觉通过声明。

- 运行源码 `0907c5555210fb8bb7197a14b4e4a15ecbcb69ff` / `checkpoint/20261012-income-forms-input-alignment`，EXE `544d0458a27399a494fea0c34323e0386ab46afb9e6c15600404045b04e0f0b7`，manifest `fea1c251264fcf863cc5a01f799ab8e37a85faf363d4816f879f46aa546f9d51`。5521运行+3辅助=5524项实际长度/SHA256全相符，0差异；上一模块 `_02` 及统一 `_02` manifest/EXE未变。
- 本轮原生Qt定向5/0/0、全量58/0/1、九静态、真实Release-O2编译通过；候选Windows健康/实际安装四报告exit0（149文章/1506合同），实际START创建匹配路径窗口PID26276并再次确认存活。系统DPI/干净Windows/生产账号/全报告等价未验。
- 文档交接标签预定 `checkpoint/20261012-income-forms-alignment-handoff`，阶段起点上述运行源码，Runtime `unchanged:0907c5555210fb8bb7197a14b4e4a15ecbcb69ff`。PR111仍OPEN/Draft，目标整合分支，PR103未合入依赖；远端新head/剥离标签/checks在此文档提交后核验并写回Issue57，不沿用旧head成功。
- 下一步用户只用新 `_03` START检查本页无问号、数字左对齐/框对齐、两编辑入口与完整结果；整合评审按授权。回退固定7ed祖先另建worktree或统一已验收 `_02` 整目录，不覆盖EXE。未合并/客户发行/清理。

## 补偿金测算模块阶段（2026-10-12）

- 本批用户启动说明及 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)固定起点为 `checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；不追随 main 或新的交接提交。以上“新 Agent 恢复入口”描述的是此前知识收尾阶段，本模块以本批已确认路由继续。
- [Issue #60](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60)；独立工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/shaggy-cheetah`／分支 `shaggy-cheetah`；源码阶段标签 `checkpoint/20261012-severance-source`。PR 目标 `codex/integrated-financial-payroll-20261010`，声明 PR103 OPEN／Draft、未合并依赖。共享文件已由 slick-emu 在 Issue 协调认领，本文只追加模块阶段。
- 已恢复蓝白三组离职选项、完整说明及原结果、32 地区工资无滚动弹窗；四个原材料 GIF 与两个原说明分步动画。地区月值只转换一次为原年值 API，计算方法及 oracle 未修改。模块记录与证据见 [SEVERANCE_QT_20261012.md](ui-redesign/SEVERANCE_QT_20261012.md)及 [severance-20261012.json](ui-redesign/evidence/severance-20261012.json)。
- 本轮 Qt 5.9／MinGW 5.3 i686 `business_engine` Release `-O2` 已构建；19 Pass／0 Fail／0 Skip 定向及相邻回归，九项静态另列。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261012_01/START.cmd`；实际 Runtime `ae34911cbd5976334d229857b9b2aef739181e63`／`checkpoint/20261012-severance-source`。候选 manifest SHA256 `1a6dd54133a73df7a4f2192c4b2ab94ea127954ca3942b78b474541107568700`、EXE SHA256 `e2a8acb687634befbd6a0f4c129bac91091207793c7ddf1aa744638ee0b66c24`；5526 个运行清单文件和 3 辅助文件全部哈希通过，health／install exit 0，真实四报告 ZIP／XML／五风格循环通过，149 文章／1506 合同／workers／PPT 完整。原统一 `_02` 入口、Runtime、哈希和验收结论保持不变。
- [模块 PR112](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/112) OPEN／Draft、目标约定整合分支。包级交接标签 `checkpoint/20261012-severance-handoff`；该阶段仅文档，不生成新 EXE，`Runtime: unchanged:ae34911cbd5976334d229857b9b2aef739181e63`。源码阶段远端 tag 已解析至该 SHA，两个 push／tag Source checks SUCCESS；交接 head 与最终 checks 必须再查 PR，不能沿用源码阶段结果。
- 两轮视觉预算用完，主布局／完整正文／工资表／两步骤演示获独立评审通过；页签键盘焦点边框对比不足、四个原 GIF 完整讲解帧视觉核验仍待补，额外轮用户答复待定。源码回退从固定起点另建工作树；候选运行回退使用 `_02` 整目录。下一步：先核对 PR112 远端 head／交接标签和本候选身份，按用户对额外轮的决定处理剩余项，随后本模块用户验收、整合负责人评审。未验干净 Windows、生产账号、全部报告等价；未合并、未发行、未清理或覆盖旧包。

## 补偿金测算用户反馈阶段（2026-10-13）

- 本模块最新源码阶段 `checkpoint/20261013-severance-feedback-source`，续做起点 `7ce60187b332786b10f91c83b12e8da2bdca68ce`；本批固定 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 祖先和 PR103 未合入依赖保持。独立 worktree／分支 `shaggy-cheetah`，继续同 Draft PR112 及约定整合目标。
- 按用户反馈删除地区工资输入行，32 地区自动取值；修复本页按钮文字区；移除结果右键菜单／Tooltip，两篇原资料放左侧导航下方。`mainwindow.cpp` 仅四行 severance 资料映射已由 slick-emu [认领确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137369972)，通用 sidebar／授权／其他映射不改。计算方法、原 oracle、全局样式和编译配置不变。记录见 [20261013 模块阶段](ui-redesign/SEVERANCE_QT_20261013.md)及 [证据](ui-redesign/evidence/severance-20261013.json)。
- 测试／完整 business_engine 实际重编译通过，21 Pass／0 Fail／0 Skip 定向及相邻回归，九项静态单列。32 地区×两单位、两窗口×七方式、按钮及资料真实文字区、无菜单／Tooltip及正确 PDF URL 均实际验证。本轮无新截图，旧 2／2及额外轮待答不重置，不称新视觉通过或用户验收。
- 本模块本轮入口 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261013_02/START.cmd`。实际 Runtime `8c786508129ed62e39e192bff6a16b1a0b2ec03d`／`checkpoint/20261013-severance-feedback-source`；manifest SHA256 `d1e282ca4ee6844a89b39abcef513e6d2d71856ef3bc9cf3b6ce6f5859eb8548`、EXE SHA256 `ac5750e1fc29e953fd92eb3370aad0007a044b327a7acc25fbfaa4f59b961380`。5526 运行清单文件＋3 辅助文件全哈希、包内 health／install exit 0、真实四 HTML／PPTX 导出及 ZIP／XML／五风格循环通过，完整资料与依赖保留。
- 包级交接标签 `checkpoint/20261013-severance-feedback-handoff` 仅文档，`Runtime: unchanged:8c786508129ed62e39e192bff6a16b1a0b2ec03d`。源码阶段 remote source tag／branch 已匹配该 SHA；最终交接 head／标签／checks 另按 PR112 实际核对，不沿用旧成功。旧模块 `_20261012_01` 的实际 Runtime `ae34911cbd5976334d229857b9b2aef739181e63` 与上文统一 `_02` 原身份保留，旧包未覆盖。
- 回退固定基线另建 worktree／统一 `_02` 整目录；前一模块源码和候选完整保留。下一步先核对 PR112 交接 head／标签／本候选身份，由用户试用本次三处整改，再整合负责人评审。未验旧视觉剩余项、干净 Windows、生产账号、全报告等价及系统 PDF 查看器；未合并、未发行、未清理。

## 补偿金／逐月真实页签修复阶段（2026-10-13）

- 从 `9504a6b71e2e00e9ac22cb8d6584260ad0733d62` 继续同 `shaggy-cheetah`／Draft PR112；固定批次祖先 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`、PR103 未合入依赖和约定目标分支不变。源码检查点 `checkpoint/20261013-severance-tab-source`；只改 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137967083)的 workspace 两导航连接槽、对应测试和补偿金私有 focus 边框，未新增 mainwindow／公共接口／公式／全局样式／配置改动。
- 原生鼠标红测复现“点击补偿金，最终逐月正文＋补偿资料”；此前直入测试漏测正常入口。修复后正文和侧栏统一通知，同 index 隐藏场景返回的延时回调有分类／ID／模块／detail／当前场景校验。实际完整回归 24 Pass／0 Fail／0 Skip，6297 oracle、54 场景合同、32 地区两单位及年度／批量／逐月／草稿仍通过；真实文本内容区追加 3 Pass。原红测、扩大回归首次 21 Pass／3 Fail 及修改前字体测量失败对照全部归档，没有削弱 oracle 或测试判定。
- 本阶段 QtTest／完整 business_engine 实际编译退出 0，九项静态另列。用户明确授权追加第 3 轮，同一源码一次批量 29 原生截图，实跑 5 Pass，评审复用本批；旧 2 轮不重置，不自动第 4 轮。原动画末帧税率文字与算式不一致及 libpng 警告保留为既有材料限制，不声称用户验收／法规核定。记录见 [真实页签阶段](ui-redesign/SEVERANCE_TAB_ROUTE_20261013.md)及 [证据](ui-redesign/evidence/severance-tab-route-20261013.json)。
- 本轮独立完整入口 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261013_03/START.cmd`。实际构建 Runtime `1f43f99cf8a5a9e7f846d0c8caf76c013c1674d6`／`checkpoint/20261013-severance-tab-source`；最终 manifest SHA256 `15f4723e30f405cce08077d623241d3291e84d3389ddcd166ee4c82667cc7a0b`、EXE SHA256 `6fed36c9ed7a61d8a64fa487d422778ba1ec93b46e950c7aca104394597cad3f`。装包基线 5523 清单全哈希／四原 GIF 仅签名恢复核对、新候选 5526 运行＋3 辅助文件全哈希、包内 health／install exit 0、真实四 HTML／PPTX／ZIP／XML／五风格循环通过；完整资料、workers／PPT／Qt／PDFium 保留。独立评审复用 29 图，补偿金布局／焦点／帮助完整帧及两页归属视觉通过；逐月邻页原有长下拉截断另列，未声称其整页布局验收。
- 包级文档检查点 `checkpoint/20261013-severance-tab-handoff` 不重编译，`Runtime: unchanged:1f43f99cf8a5a9e7f846d0c8caf76c013c1674d6`。源码阶段远端 branch／peeled source tag／PR head 已核对该 SHA且三项 Source checks SUCCESS；最终交接 head／peeled handoff tag／checks 提交后再核对，不沿用源码成功。统一已验收 `_02` 和模块旧两个候选均保留，旧统一 manifest／EXE 实际核对一致。
- 源码回退固定批次基线另建 worktree；运行回退统一 `_02` 整目录，不能单替 EXE。下一步核对 PR112 交接身份与本包，由用户按正常鼠标补偿金／逐月切页验收，交整合负责人评审。干净 Windows、生产账号、全报告等价、系统 PDF 查看器及用户验收仍未验；没有合并／发布／清理／旧包覆盖。

## 逐月测算 / Issue #61 模块阶段（2026-10-12）

本分支模块记录，已获slick-emu协调；不改变上方唯一已验收统一包结论。固定源码起点仍 `checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，worktree／分支 `maniacal-monkey`，模块PR目标 `codex/integrated-financial-payroll-20261010`，PR103 OPEN/Draft未合入依赖保留。用户截图与口径、共享路径和验收见[Issue61](https://github.com/jmgim6276-arch/caishui-suiyue/issues/61)及[模块说明](ui-redesign/MONTHLY_PAYROLL_20261012.md)。

预定源码检查点 `checkpoint/20261012-monthly-employee-ui-source`；新按人12列表、工资正算倒算、严格Excel导入、全员Excel导出及无滚动分页已实现。实际私有8/0/0、专属主窗6/0/0（含1248×828、1360×860、125%Qt）、全量56/0/1按需截图Skip；UI壳／business_engine均实际Release -O2构建，保留单文件规则；两轮视觉fix→ship只覆盖本页两项修正。失败和未验边界在模块说明保留。

Runtime候选 `pending:checkpoint/20261012-monthly-employee-ui-source`，拟独立完整入口 `C:/Users/10255/Documents/财税分析工具验收/逐月测算_蓝白同屏_20261012_01/START.cmd` 尚待装包；统一实际Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，_02入口及manifest／EXE哈希保持上方身份。未验真实扣缴端全部导出格式、用户验收、干净Windows／生产账号及全部原版报告等价。源码回退固定基线另建worktree，运行回退统一_02整目录；下一步提交源码检查点／Draft PR，再逐件核验独立包并实际启动交付，不合并／发行／清理。

模块交接更新：源码／候选Runtime `444d5378b3b4b48eb37972da854c79d3ee848255`／`checkpoint/20261012-monthly-employee-ui-source`；预定交接标签 `checkpoint/20261012-monthly-payroll-package-handoff`，后续仅本模块打包辅助文件处理与文档／日志／证据，不改应用源码或EXE。独立完整 `逐月测算_蓝白同屏_20261012_01/START.cmd` 已实际打开主窗并正常关闭；manifest SHA256 `086688d6be6bc1e8549738f9c03ab13630b0433af72f4403b4aac7323c0cf3cb`，EXE SHA256 `b71a1fa5caa88e8660f0c639ac2f98b5e5422fd1663afb537d6db95a275053b3`。5525条文件长度／哈希、包内健康及安装／匿名四类实际导出通过；详见[包证据](ui-redesign/evidence/monthly-payroll-package.json)。[PR113](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/113) OPEN/Draft，目标整合分支；源码head三个Source checks为SUCCESS，最终交接head另行核对，不能沿用旧head结果。当前本模块状态为独立候选待用户验收，统一已验收_02及本批固定起点不变。下一步用户从独立入口导入monthly-input.xlsx／匿名实际申报数据验证并把具体结果写入Issue61，之后按授权整合，不把独立候选当成新的统一交付。
