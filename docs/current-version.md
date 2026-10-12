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

## 逐月测算 / Issue #61 模块阶段（2026-10-12）

本分支模块记录，已获slick-emu协调；不改变上方唯一已验收统一包结论。固定源码起点仍 `checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，worktree／分支 `maniacal-monkey`，模块PR目标 `codex/integrated-financial-payroll-20261010`，PR103 OPEN/Draft未合入依赖保留。用户截图与口径、共享路径和验收见[Issue61](https://github.com/jmgim6276-arch/caishui-suiyue/issues/61)及[模块说明](ui-redesign/MONTHLY_PAYROLL_20261012.md)。

预定源码检查点 `checkpoint/20261012-monthly-employee-ui-source`；新按人12列表、工资正算倒算、严格Excel导入、全员Excel导出及无滚动分页已实现。实际私有8/0/0、专属主窗6/0/0（含1248×828、1360×860、125%Qt）、全量56/0/1按需截图Skip；UI壳／business_engine均实际Release -O2构建，保留单文件规则；两轮视觉fix→ship只覆盖本页两项修正。失败和未验边界在模块说明保留。

Runtime候选 `pending:checkpoint/20261012-monthly-employee-ui-source`，拟独立完整入口 `C:/Users/10255/Documents/财税分析工具验收/逐月测算_蓝白同屏_20261012_01/START.cmd` 尚待装包；统一实际Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，_02入口及manifest／EXE哈希保持上方身份。未验真实扣缴端全部导出格式、用户验收、干净Windows／生产账号及全部原版报告等价。源码回退固定基线另建worktree，运行回退统一_02整目录；下一步提交源码检查点／Draft PR，再逐件核验独立包并实际启动交付，不合并／发行／清理。

模块交接更新：源码／候选Runtime `444d5378b3b4b48eb37972da854c79d3ee848255`／`checkpoint/20261012-monthly-employee-ui-source`；预定交接标签 `checkpoint/20261012-monthly-payroll-package-handoff`，后续仅本模块打包辅助文件处理与文档／日志／证据，不改应用源码或EXE。独立完整 `逐月测算_蓝白同屏_20261012_01/START.cmd` 已实际打开主窗并正常关闭；manifest SHA256 `086688d6be6bc1e8549738f9c03ab13630b0433af72f4403b4aac7323c0cf3cb`，EXE SHA256 `b71a1fa5caa88e8660f0c639ac2f98b5e5422fd1663afb537d6db95a275053b3`。5525条文件长度／哈希、包内健康及安装／匿名四类实际导出通过；详见[包证据](ui-redesign/evidence/monthly-payroll-package.json)。[PR113](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/113) OPEN/Draft，目标整合分支；源码head三个Source checks为SUCCESS，最终交接head另行核对，不能沿用旧head结果。当前本模块状态为独立候选待用户验收，统一已验收_02及本批固定起点不变。下一步用户从独立入口导入monthly-input.xlsx／匿名实际申报数据验证并把具体结果写入Issue61，之后按授权整合，不把独立候选当成新的统一交付。
