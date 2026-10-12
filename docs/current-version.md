# 当前版本与下次续做

## 当前唯一答案

用户于 **2026-10-10 验收通过**财税／年度工资／批量工资统一内部包；[独立验收凭证](ui-redesign/evidence/integrated-financial-payroll-user-acceptance.json)只记录其结论，不推断具体测试。2026-10-11 本轮仅做知识收尾，没有新程序构建、业务改动或产品发布。

- 源码仓库：`jmgim6276-arch/tax_consult.app-available`；需求与验收在 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，仍 OPEN，后续评审／合并待办保留。
- [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)目标 `main`，截至本轮核对仍 OPEN／Draft、未合并。验收不构成主线合并、部署、客户发行或清理授权。
- 当前知识收尾检查点：`checkpoint/20261011-knowledge-closeout`；起点 `701deef16f1091dde9c7b571c70b24007f59b1f1`／`checkpoint/20261010-module-workflow`。标签按 [检查点规范](agents/issue-tracker.md)保存并核对远端，具体新 head 和检查结果见 PR／Issue；不能沿用起点的三个 SUCCESS 作为新提交结果。
- 本机现役开发目录：`C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`，分支 `codex/integrated-financial-payroll-20261010`。当前聊天绑定的 `C:/Users/10255/.paseo/worktrees/1j4cssp1/lawful-alpacka` 是旧检查点 `d6e3fecde7b95fa7e40cc70e60adeb519d3414b0`，不是本次源码入口，不覆盖其文件。

## 已验收完整运行包

- 唯一入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`／`checkpoint/20261010-integrated-package-staging`。文档与非执行性注释变动没有生成新 EXE，运行源码 SHA 不改。
- manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE SHA256 `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。交付清单保留装包当时待验字段，后续验收由独立凭证承接，不改写原清单。
- 资源基线 manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，追加工资两份外置数据。包含 5521 个运行文件、2 个辅助文件、149 篇文库、1506 项合同及 Qt／PDFium／workers／原 PPT 环境。
- 统一配置 Qt 5.9／MinGW 5.3 i686 `business_engine` Release `-O2`，全局不添加 `-ffloat-store`，沿用既有注销报告单文件规则。历史编译、工资 56 Pass／0 Fail／1 按需截图 Skip、真实 Controller、状态／阅读、匿名票据与四类导出范围见 [整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)及 [包级证据](ui-redesign/evidence/integrated-financial-payroll-package.json)，不作为本轮重新运行的业务测试。
- 未验干净 Windows、生产账号、全部原版报告等价和客户发行；分享及票据其他三页仍缺接口。本轮不新增视觉证据。

## 新 Agent 恢复入口

1. 核对源码仓库和 PR103 实际状态，取得上述检查点标签，解析完整 SHA；对照 Git、标签与当前文档，保留不一致或未提交工作。不要仅按目录时间、版本号、浮动 `main` 或 PR102 选择基线。
2. 在独立工作树读取 `AGENTS.md`、本文、[模块工作流](module-development-workflow.md)和 [任务模板](module-task-template.md)；按变更类型读取领域、代码概览及报告规范。旧工作树未包含这些现役规则时先更正基线，不把聊天记忆当作替代。
3. **先指定整合负责人**：由其给出本轮固定基线、依赖、任务范围、共享文件归属和每个 PR 的目标分支。临时整合分支是可选方案，尚未为下一批实际创建，也未指定负责人或新模块任务。
4. PR103 未合入时，新任务若确需提前并行，统一基于固定整合检查点并声明依赖；主线包含该版本并核验后，下一批才选新主线检查点。用户下一步先确定优先模块与目标；合入主线另等明确授权。

## 回退与保留现场

- 本轮知识文档回退：`checkpoint/20261010-module-workflow`；此前源码整合回退：`checkpoint/20261010-financial-review-source`。
- 运行回退原财税或原年度／批量完整目录，不能只覆盖 EXE。首次无 `_02` 后缀的失败暂存仍标注不可用，不作为候选。
- 清理预览及事实面状态见 [知识收尾凭证](knowledge-closeout-20261011.md)。未删除分支、工作树、测试输出或旧包，不修改全局记忆；其他工作树不因本次收尾被认定安全可删。
- [历史版本记录](current-version-history.md)保留原阶段叙事、检查点和证据；其中旧“当前”与待验描述不覆盖本文。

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
