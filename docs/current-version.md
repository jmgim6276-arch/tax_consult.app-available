# 当前版本与下次续做

<!-- integration-20261013-begin -->
## 本轮合并执行状态（2026-10-13）

用户已确认本轮模块全部验收通过并授权合并，见 [父任务授权记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。本轮合并不含客户发布、部署或清理。

- 本步骤检查点 `checkpoint/20261013-integrate-pr104`；起点／源码回退 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，固定批次起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。
- 本步骤合入 PR104 固定交接 `a02d26d60346596fbd14ed463392dbf7fd38a7b9`，保留原提交与阶段标签；共享冲突按场景保留两方意图。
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
