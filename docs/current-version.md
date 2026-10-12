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
