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


## Issue #58 模块阶段：多地领收入独立候选（2026-10-12）

- 本节仅terrible-dugong模块分支阶段，不改变上方统一验收结论、固定祖先或_02入口。共享认领已由slick-emu在[Issue #58](https://github.com/jmgim6276-arch/caishui-suiyue/issues/58#issuecomment-6120615592)确认。
- 固定起点 checkpoint/20261011-knowledge-closeout / 7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码/运行提交 eea874c56167ea1acca497200fb2b05592b952ca / checkpoint/20261012-multi-source-income-ui；交接检查点 checkpoint/20261012-multi-source-income-package-handoff，目标codex/integrated-financial-payroll-20261010，PR103仍OPEN/Draft未合入依赖。
- 本页三下限、32行第一档选择、两年薪弹窗和蓝色原文全文接入；主窗口1248×828/1360×860全文、末段和所有底部入口同屏，内外maximum=0。专属21 Pass/0 Fail/0 Skip，受影响既有39 Pass/0 Fail/0 Skip，18组实际主窗口原文，9静态检查；business_engine Release -O2构建exit0，无全局float-store，保留单文件规则。两轮本页视觉已用2/2，失败与修正在[模块证据](ui-redesign/evidence/multi-source-income-20261012.json)保留。
- [PR109](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/109) OPEN/Draft；独立内部候选入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_01/START.cmd`，Runtime verified:eea874c56167ea1acca497200fb2b05592b952ca，manifest 8d518fc404aacc94b9e577bd80df836f573a20cf0ede801e6df210bcaa96697e，EXE 730d20b053f28bae9e4312685822cb466dcb39f3d372d4d30b0afc4b2587f9df。本机健康/install exit0，5521运行项+3辅助项全哈希核对、5520原运行项不变；149文章/1506合同/两HTML和两PPTX生成，ZIP/XML结构通过；不是全报告等价或客户安装验收。它不替代已验收统一包。统一Runtime unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc、manifest cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5及EXE 9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4保持。
- 一篇底部资料缺明确正文，禁用并说明；原生单选未选轮廓较淡，留用户试用确认。用户验收、干净Windows、生产账号和全报告等价未验，无合并/客户发行/清理或旧包覆盖。
- 回退本模块源码使用固定7edebb标签另建worktree；运行回退用_02整目录，不能只换EXE。下一步推送交接检查点、核对远端head/tag及实际Source checks；用户试用候选本页并记录验收，后续获授权组合整合由slick-emu协调。文档交接不改变运行SHA。


## Issue #58 模块修订：去掉结果标题和报告入口（2026-10-12）

- 用户181311截图指定本页删除“原版计算过程与说明”标题、隐藏“打开完整报告”链接；已按原认领范围修订本页预览／可见性，原计算正文与导出保留，其他场景入口恢复。此节覆盖本模块前阶段关于这两项展示的约定，不改变统一验收正文。
- 修订起点2117c7cad1620c45b2123bcb18840ebd0c477ce8，固定祖先仍7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码检查点checkpoint/20261012-multi-source-income-trim，继续PR109目标codex/integrated-financial-payroll-20261010及PR103未合入依赖。
- 本轮专属20 Pass/0 Fail/1按需捕获Skip，18组引擎原SHA及去标题后全部正文逐字一致，空态/完成/清空/返回不显示报告链接，其他场景入口恢复；1248/1360结果282高、正文14px、高212，内外maximum=0。既有39/0/0、9静态exit0及business Release -O2构建exit0。两轮历史视觉2/2保留，本轮无新自动捕获或视觉验收声明。
- 当前模块新候选入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_02/START.cmd`；Runtime verified:8daa8ab0d3b619208fc1aaba32373d6a9d66e126 / checkpoint/20261012-multi-source-income-trim，交接检查点checkpoint/20261012-multi-source-income-trim-package；manifest ff66ec40707d2e144e59bbd4986d3cf58cd5a92e95b85910974a7f45c52458ec，EXE af8cd94ece383625a88e11e5b70e4a149874f451129bf2f1505a8cdc217d992e。健康/install exit0，5521运行+3辅助逐件核对，5520原运行项不变，149文章/1506合同和四报告生成/ZIP/XML结构通过。前模块_01、统一已验收_02及其a69e2da8 Runtime／manifest／EXE均保留，不覆盖或清理；文档交接不改变候选Runtime SHA。
- 回退本轮修订源码为checkpoint/20261012-multi-source-income-package-handoff；模块功能整体回退固定7edebb另建worktree，运行回退统一_02整目录。下一步核对PR109新head/远端标签/实际checks，用户从新_02试用并确认两处移除，后续整合仍由slick-emu协调。


## Issue #58 模块修订：单选轮廓与金额分组（2026-10-12）

- 用户185216/185341/185510明确反馈：未选模式不可辨认，自定义与金额框过远；已改本页局部16px蓝色空心／实心单选、不扩张分组、自定义紧邻110px输入及单位，当地确认金额旁增加编辑按钮。六项尾部对齐、32行第一档选择和既有去标题／报告链接保持；实际开着的是旧_01进程，现场保留。
- 起点e8e218bdeae994bf96bf308abbb8873c4456ac58，固定祖先仍7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9；源码检查点checkpoint/20261012-multi-source-income-choices，目标与PR109/PR103未合入依赖不变，只私有组件／测试及本模块文档，无新共享认领。
- 本轮专属22/0/1按需捕获Skip，新增实际1248/1360分组及编辑确认／取消／单位／草稿隔离；18原计算输出／实际主窗全文一致，结果无标题／报告链接、内外maximum=0。既有定向39/0/0、9静态及局部detector exit0，business Release -O2构建exit0，单文件规则保持。首次增量旧对象、测试编译错误及回归运行条件遗漏均保留失败证据并修正，不隐藏失败或削弱期望。
- 独立新候选build/multi-source-income-preview-20261012_03已另建，健康和四报告实际生成exit0；Runtime pending:checkpoint/20261012-multi-source-income-choices，最终manifest在源码提交后核定。目前上一可核验模块Runtime仍8daa8ab0d3b619208fc1aaba32373d6a9d66e126（模块_02），统一验收a69e2da8 Runtime／_02入口及原manifest／EXE保持；前模块_01/_02均保留。
- 历史视觉2/2；已请求追加一轮，本轮尚无答复、不新增自动捕获，新画面及用户验收未核定；干净Windows／生产账号／全报告等价仍未验。回退本修订源码用checkpoint/20261012-multi-source-income-trim-package；模块整体回退固定7edebb另建worktree，运行回退统一_02整目录。下一步核定_03清单身份、推送源码及交接标签、更新PR109并核对新head/checks，再从新入口试用。无合并／发行／清理／覆盖旧包。


## Issue #58 当前模块候选 _03：单选与分组交接（2026-10-12）

- 当前模块独立入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_03/START.cmd`；源码/实际Runtime verified:b9d9ab5b69850990b01a28fd7775018d668c8018 / checkpoint/20261012-multi-source-income-choices，交接检查点checkpoint/20261012-multi-source-income-choices-package。本节覆盖上一源码核定前pending记录，文档交接不改变实际Runtime SHA。
- manifest SHA256 19a7dafa1a49eb7531f47f4c4c5fbcb469ecdad7c86af3e86536a48889dc9de8；EXE SHA256 ecfc2947c64ce4aa79de80e2069d8d5aba7b2cf6df4e1297d2a5c8093decdb8b。健康/install exit0、5521运行+3辅助全哈希、5520原依赖保持、无未列文件；149文章/1506合同及两HTML/两PPTX生成，40/107页ZIP/XML结构通过。日志和初次错cwd的测试产物在本模块ignored证据目录保留，不进入源码或候选，不清理旧包。
- 本轮实际专属22 Pass/0 Fail/1按需捕获Skip，既有39/0/0、9静态和局部detector exit0；business Release -O2构建和既有单文件规则通过。未选蓝色圆圈和已选填充由局部QSS定义，自定义与110px金额框间6px，当地确认金额与编辑入口紧邻；去原标题/报告链接和18原计算全文一致，1248/1360内外无滚动。完整证据和保留失败见模块说明/JSON。
- 两轮历史视觉仍2/2，本次额外一轮已请求、尚无答复，不作新画面或用户验收声明。新圆圈实际画面、干净Windows、生产账号及全报告等价未验。旧_01进程及输入、模块_01/_02、统一完整_02入口及a69e2da8 Runtime / cf1072e6 manifest / 9aac3b72 EXE保持。
- 固定祖先7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9，PR109仍OPEN/Draft目标codex/integrated-financial-payroll-20261010及PR103未合入依赖。远端最终head/peeled tag/新head实际checks推送后回执写入Issue58/PR109，不继承旧checks；PR101历史FAILURE保留。回退本次源码为checkpoint/20261012-multi-source-income-trim-package，模块整体回退固定7edebb另建worktree；运行回退统一_02整目录。下一步用户从_03试用确认三模式、两扣除弹窗和全文；额外视觉获准后按单轮批量执行，整合由slick-emu另按授权协调。无合并/客户发行/清理/旧包覆盖。


## Issue #58 最新交接：_03获准追加一轮核验（2026-10-12）

- 用户明确允许追加1轮；一批11图覆盖1248/1360空态/完整结果/当地模式/自定义及三弹窗，逐图核对未选圈可见、选中填充、自定义紧邻、当地金额与编辑、无原标题/完整报告链接、全文/底部同屏且内外无滚动。本轮23 Pass/0 Fail/0 Skip，既有39/0/0和包级证据保持。历史2轮+明确获准1轮=3/3，无更多自动捕获，无用户验收或像素等价声明。
- 最新交接checkpoint为checkpoint/20261012-multi-source-income-choices-visual，base为5b430e9c123028b5aa54f7dd4b992b4c953f6863；实际Runtime unchanged:b9d9ab5b69850990b01a28fd7775018d668c8018 / checkpoint/20261012-multi-source-income-choices，当前模块_03完整入口及manifest19a7dafa/EXEecfc2947完整SHA见上一候选节。本节只记核验及交接，不改候选/统一实际Runtime。
- Git HTTPS多次连接重置后，以gh REST上传本地完全相同Git对象，逐一断言commit/tree/blob/tag SHA，source b9d9ab5与package 5b430e9已发布，branch force:false快进，无历史改写或全局配置变更。最终新head/peeled tag/实际checks完成后回执记Issue58/PR109，不继承前head成功。
- 仍源于固定7edebb，PR109 OPEN/Draft及PR103未合入依赖保留；统一验收_02、模块旧_01/_02、旧进程输入均保留。干净Windows/生产账号/全报告等价/客户发行未验，缺正文资料禁用不替换。源码本修订回退trim-package或模块整体固定7edebb另建worktree，运行回退统一_02整目录。下一步用户从_03试用并反馈验收；获授权整合由slick-emu协调，不合并/发行/清理/旧包覆盖。
