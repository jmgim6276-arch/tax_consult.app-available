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
