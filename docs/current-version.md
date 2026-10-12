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
