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
