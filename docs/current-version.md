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
