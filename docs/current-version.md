# 当前版本与下次续做

## 当前唯一答案

用户于 **2026-10-10 验收通过**财税／年度工资／批量工资统一内部包；[独立验收凭证](ui-redesign/evidence/integrated-financial-payroll-user-acceptance.json)只记录其结论，不推断具体测试。2026-10-11 本轮核定模块共同基线并交付启动说明，没有新程序构建、业务改动或产品发布。

- 源码仓库：`jmgim6276-arch/tax_consult.app-available`；需求与验收在 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，仍 OPEN，后续评审／合并待办保留。
- [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)目标 `main`，截至本轮核对仍 OPEN／Draft、未合并。验收不构成主线合并、部署、客户发行或清理授权。
- **本批固定源码基线（复用）**：`checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本地标签、远端 peeled tag、PR103 head 与统一源码目录一致；核定时该 head 三个 Source checks 均 SUCCESS。本批不追随浮动 PR head／`main`，也不重建同义基线标签。
- 本轮文档交接检查点：`checkpoint/20261011-module-baseline-handoff`；起点／回退是上述固定基线，Runtime 保持未变。文档在独立 `slick-emu` 分支提交 PR，目标 `codex/integrated-financial-payroll-20261010`；其 head／标签及实际检查结果以该文档 PR 和 Issue 为准，不将该新文档提交当作模块起点。
- 本机统一源码目录：`C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`，分支 `codex/integrated-financial-payroll-20261010`。本轮文档目录为 `C:/Users/10255/.paseo/worktrees/1j4cssp1/slick-emu`，起点与固定基线一致。旧 `lawful-alpacka` 和其他工作树保留，各模块另用独立工作树。

## 本批依赖与 PR 路由

- 核定时远端 `main` 为 `fdef13c0a298ecf482fdf48739023ed418e01e12`，尚未包含统一基线；[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103) OPEN／Draft、未合入，是本批明确的统一源码依赖。
- 财税 [PR101](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/101)（`190c643306df2e7e76e39b00cec85b029f3e1de3`）、批量 [PR102](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/102)（`6c3a2708d46a7eabdc5fe21d34222f114c4addae`）及年度 [PR98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)（`b85382391e43cfd63a8863673fb4f4a207b03021`）均未合并，但 Git 祖先核对确认其源码已在固定基线内，不重复合入或挑选提交。PR101 的三个历史 checks 仍 FAILURE；PR98／PR102 各三个 SUCCESS，不能混写为所有来源 PR 已绿。
- 本批默认路由：各模块任务 PR → `codex/integrated-financial-payroll-20261010`；PR103 → `main`。这是提交评审的目标，不是合并授权；不另建第二条永久主线，不执行任何 PR 合并。
- 本会话承担本批基线记录与共享文件协调入口；`mainwindow`、构建／资源清单、全局样式及统一 `docs/current-version.md` 由整合负责人协调。具体模块优先级、范围、路径与验收尚未分派；模块 Agent 先按 [启动说明](module-agent-start-20261011.md)补齐其 Issue，字段不明确时只暂停受影响的实现。

## 已验收完整运行包

- 唯一入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`／`checkpoint/20261010-integrated-package-staging`。文档与非执行性注释变动没有生成新 EXE，运行源码 SHA 不改。
- manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE SHA256 `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。交付清单保留装包当时待验字段，后续验收由独立凭证承接，不改写原清单。
- 资源基线 manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，追加工资两份外置数据。包含 5521 个运行文件、2 个辅助文件、149 篇文库、1506 项合同及 Qt／PDFium／workers／原 PPT 环境。
- 统一配置 Qt 5.9／MinGW 5.3 i686 `business_engine` Release `-O2`，全局不添加 `-ffloat-store`，沿用既有注销报告单文件规则。历史编译、工资 56 Pass／0 Fail／1 按需截图 Skip、真实 Controller、状态／阅读、匿名票据与四类导出范围见 [整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)及 [包级证据](ui-redesign/evidence/integrated-financial-payroll-package.json)，不作为本轮重新运行的业务测试。
- 未验干净 Windows、生产账号、全部原版报告等价和客户发行；分享及票据其他三页仍缺接口。本轮不新增视觉证据。
- 本轮实际重新核验 manifest 的 5521 个运行文件及 2 个辅助文件长度／SHA256，两份工资外置配置与源码一致；三份原模块回退包仅核对入口、manifest 和 EXE 身份。结果及核定时依赖状态见 [基线核对凭证](ui-redesign/evidence/module-baseline-20261011.json)，不作为新业务运行或完整回退包逐件核验。

## 新 Agent 恢复入口

1. 核对源码仓库和 PR103 实际状态，取得本批固定标签并解析为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；对照 Git、远端标签与当前文档，保留不一致或未提交工作。不要仅按目录时间、版本号、浮动 `main`、PR103 新 head 或 PR102 选择基线。
2. 在独立工作树读取 `AGENTS.md`、本文、[模块工作流](module-development-workflow.md)和 [任务模板](module-task-template.md)；按变更类型读取领域、代码概览及报告规范。旧工作树未包含这些现役规则时先更正基线，不把聊天记忆当作替代。
3. 使用 [可复制启动说明](module-agent-start-20261011.md)，将模块目标、允许路径、共享文件认领及验收步骤写入该模块 Issue；本批共享装配与统一版本入口通过本会话协调。尚未收到具体模块任务时只核对、补任务正文，不自行选择新功能。
4. 模块 PR 统一指向上述整合分支并声明 PR103 依赖。依赖变化或合入后重新核对差异与测试，本批起点仍保留；下一批才选择新的已验证检查点。用户下一步给出优先模块与目标；合并和清理另等明确授权。

## 回退与保留现场

- 本轮启动文档回退：`checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；此前知识文档回退：`checkpoint/20261010-module-workflow`／`701deef16f1091dde9c7b571c70b24007f59b1f1`；整合前源码回退：`checkpoint/20261010-financial-review-source`／`190c643306df2e7e76e39b00cec85b029f3e1de3`。恢复源码使用另一个独立工作树，保留当前现场。
- 新模块运行候选回退到当前已验收 `_02` **整目录**。如需回到整合前，财税入口为 `C:/Users/10255/Documents/财税分析工具验收/财税体检_改版_20261010/START.cmd`；年度／批量入口位于 `C:/Users/10255/.paseo/worktrees/1j4cssp1/ignorant-racoon/build/annual-planning-worktree/build/annual-preview-20261010/START.cmd` 和同层 `batch-preview-20261010/START.cmd`。这些是分模块历史回退，不是另一套统一产品；具体身份见基线核对凭证，不能只覆盖 EXE。首次无 `_02` 后缀的失败暂存仍不可用。
- 清理预览及事实面状态见 [知识收尾凭证](knowledge-closeout-20261011.md)。未删除分支、工作树、测试输出或旧包，不修改全局记忆；其他工作树不因本次收尾被认定安全可删。
- [历史版本记录](current-version-history.md)保留原阶段叙事、检查点和证据；其中旧“当前”与待验描述不覆盖本文。
