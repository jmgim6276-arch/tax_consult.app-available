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

## Issue #56 模块阶段（2026-10-12，decent-turkey）

此段仅记录个税测算模块开发阶段，不改写上方统一交付结论。[模块 Issue](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56) / [共享认领确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56#issuecomment-6116691855) / [模块说明](ui-redesign/SALARY_MEASUREMENT_QT.md) / [实际证据](ui-redesign/evidence/salary-measurement-20261012.json)。

- 本批固定基线 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，不追随 main、PR103 新 head 或 PR104 文档交接提交。工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/decent-turkey`，分支 `decent-turkey`；本阶段检查点 `checkpoint/20261012-salary-measurement`。模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 OPEN/Draft、未合入的 PR103；实际远端 head/checks 在模块 Issue 与 PR 核对记录，不沿用依赖 checks。
- 已实现三块工资／奖金／合并测算、社保及扣除弹窗复用、同参数累计月表及结果失效；年薪仅修字段尾部、图标、两框可见提示及单社保空公积金。公共税率、引擎、构建／资源清单未改。
- 本轮实际测试：私有原生组件 50 Pass / 0 Fail；主窗口定向回归修正后 14 Pass / 0 Fail，最终受影响槽复跑 9 Pass / 0 Fail；9 项静态检查通过。首轮年薪尾部断言曾失败 5 px，修正并保留失败日志。完整业务 Release 编译退出 0，EXE SHA256 `4704bd02265858b55085de22e2c56b51969a84ef8db8f796fefee0cb36809470`，仅本机构建产物，尚未装为完整候选包或跑包级验证；Qt／MinGW、-O2 及原单文件规则不变。
- 统一 Runtime 仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，入口仍为上方已验收 `_02/START.cmd`，manifest／EXE 哈希及资源基线不变。没有替换已验收包；本次编译不构成新统一交付或客户发行。
- 用户追加确认“输出”是页面内三个结果区。新样例图片不存在，最终内容次序、换行与视觉核对待图；本阶段截图预算 0/2，不声明视觉或模块整体验收。干净 Windows、生产账号及全报告等价仍未验，模块 Issue OPEN、PR Draft。
- 回退本模块源码：以固定基线另建 worktree，保留本分支；运行回退使用已验收 `_02` 整目录，不能只换 EXE。下一步先核对本标签／PR head 和未提交证据，再根据重新附上的输出样例完成三块编排及批量视觉核对。测试产物 `sample-contracts.json`、`scenario-registry.json` 原地保留，未纳入源码。
