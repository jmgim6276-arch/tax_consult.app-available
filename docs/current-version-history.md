# 当前版本历史记录

> 2026-10-11 知识收尾时保留的阶段原文。旧“当前”、待验、预定标签和入口均表示当时状态，不作为新任务基线；现役答案只看 [当前版本与下次续做](current-version.md)。其中 `checkpoint/20261010-module-workflow` 已保存为 `701deef16f1091dde9c7b571c70b24007f59b1f1`，下文原“预定”措辞保留历史，不删除阶段证据。

## 2026-10-10 流程阶段整合入口

**用户验收通过（2026-10-10）**：用户明确回复“好的，验收通过。”，[验收凭证](ui-redesign/evidence/integrated-financial-payroll-user-acceptance.json)只记录结论，不推断具体测试。当前完整内部包为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。[Draft PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)／[Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)尚未合并；验收不构成合并、部署、客户发行或清理授权。

- 当前文档阶段检查点预定 `checkpoint/20261010-module-workflow`，起点 `ef21a6a074045cc997d9897e9cc63e955859c255`／`checkpoint/20261010-integrated-package-handoff`。本轮仅落地流程、模板及验收记录，不改程序、不重编。Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；实际运行检查点 `checkpoint/20261010-integrated-package-staging`。
- manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE SHA256 `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。交付清单不改写，其中待验字段代表装包当时状态，后续验收使用独立凭证。资源基线 manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，补入工资两份外置数据；5521 个运行文件与 2 个辅助文件历史逐件核验通过，149 篇文库、1506 项合同及 Qt／PDFium／workers／PPT 环境保留。
- 历史运行证据见 [包级结果](ui-redesign/evidence/integrated-financial-payroll-package.json)及 [整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)：Release `-O2`、无 `-ffloat-store`，实际业务构建、工资 56 Pass／0 Fail／1 按需截图 Skip、财税 Controller、状态／阅读、匿名票据数据、九项静态检查、包内健康与实际四类导出通过；PPT ZIP/XML 与按展示顺序五风格循环通过。它们不是本次文档阶段重新执行的运行测试。起点 `ef21a6a` 的三个远程 Source checks 均 SUCCESS；新文档 head 的检查状态在 PR 中另行核对。
- 未验干净 Windows、生产账号、全报告等价、客户发行；分享缺接口，本次不新增财税截图。原两个完整目录不变，首次无 `_02` 后缀暂存目录保留且标注不可使用。
- 本轮文档回退 `checkpoint/20261010-integrated-package-handoff`；历史整合源码回退 `checkpoint/20261010-financial-review-source`；运行回退原财税或原批量整目录。
- **下一步**：评审 PR103 并由用户明确是否授权合并统一主线。新模块按 [正式工作流](module-development-workflow.md)和 [任务模板](module-task-template.md)建任务；合入前如需并行，先声明依赖并采用同一个固定整合检查点，不从不同旧分支各自开工。没有创建看板、移动模块或修改全局记忆。

## 以下为历史阶段记录

下文“待验”与旧入口是各阶段当时的记录，不覆盖上述当前入口和验收结论。

> **整合装包续做：**源码整合已保存为 `3d0b42874d51a3452e66e092881884ac387623f1`／`checkpoint/20261010-financial-payroll-integrated-source`，提交 [Draft PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)。首次装包发现地区数据源实际位于 `app/assets/social-contribution/regions.json`，已修正源路径并增加复制前检查；业务代码、工资参数和数据内容不变。装包修正预定检查点 `checkpoint/20261010-integrated-package-staging`，起点上述整合 SHA；运行状态 `pending:checkpoint/20261010-integrated-package-staging`。下文待验状态保留为阶段记录。下一步重新装配新独立目录、实际验证四类导出与票据数据并记录清单；回退仍为两个原整目录，不把首次不完整暂存当成可试用包。

> **2026-10-10 统一整合候选（待验证）：**关联 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，在独立工作树 `C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`，由财税改版 `190c643306df2e7e76e39b00cec85b029f3e1de3` 合入年度／批量规划 `6c3a2708d46a7eabdc5fe21d34222f114c4addae`，保留两条历史及现有文库／合同／票据。预定检查点 `checkpoint/20261010-financial-payroll-integrated-source`，运行状态 `pending:checkpoint/20261010-financial-payroll-integrated-source`。按用户明确选择使用 Qt 5.9 / MinGW 5.3 `business_engine` Release、不添加 `-ffloat-store`；不改工资算法及财税规则。下文均为原分支历史记录，不作为统一候选的运行入口或验证结论。源码回退财税改版检查点；运行回退原财税目录或原批量目录整包。下一步运行统一配置回归和四份实际报告，再制作独立完整包。后续模块开发建议见 [单仓模块工作流](module-development-workflow.md)，当前不移动模块文件、不新增通用税务公式、不合并远程原 PR 或客户发布。

## 统一源码验证（2026-10-10）

整合源码已完成 Qt 业务 Release 实际编译；`Makefile.Release` 的 `CXXFLAGS` 使用 `-O2`、无 `-ffloat-store`。完整 Smart Tax 回归 56 Pass／0 Fail／1 Skip（仅按需批量截图）；真实匿名财税 Controller 3 Pass／0 Fail；阅读 10 Pass／0 Fail；工作区状态、结果页和九项静态检查退出 0。整合时旧测试仍要求财税双文件位／页面标题可见，已更新为单导入按钮、隐藏旧文件位、八指标和票据原合同；CI 的旧测试源码词条也同步到已确认新企业预设，不改业务逻辑。首次错误工作目录的样本失败及旧断言失败保留在本地 build，不算通过。财税来源 PR101 的历史 CI 因旧词条失败，本整合已修正并本机复测，远程整合 CI 将单独记录。完整包、包内实际四类导出与用户整合验收尚待完成。详见 [统一整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)。

## 财税分支整合前记录

> **2026-10-10 财税改版源码检查点：**用户确认与 PR98／PR102 整合，并指定沿用工资阶段 Release 配置、不添加 `-ffloat-store`。本次先独立保存已验证财税改版，预定标签 `checkpoint/20261010-financial-review-source`，源码起点 `2af84a331fce2e5677e1de0eb1712e490b9c6a45`，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45) 与 [整合 Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。下述未提交候选描述为交付时的历史状态，既有候选及其清单保留不改；它使用 `-ffloat-store`，不能作为新整合配置的验证证据。运行状态 `pending:checkpoint/20261010-financial-review-source` 指本次提交尚未独立重编，既有工作树候选的功能证据见 [改版记录](ui-redesign/FINANCIAL_REVIEW_20261010.md)。源码回退上述起点；运行回退 `_23` 整目录。下一步在独立工作树合入工资 HEAD `6c3a2708d46a7eabdc5fe21d34222f114c4addae`，重新编译并验证完整内部包，不合并远程原 PR、不客户发布。

> **2026-10-10 本机未提交改版候选：**用户已确认财税体检参考图方案，在独立财务工作树实现导入即时填值／一次入场动效、四组预设改参隔离、唯一入口直达完整正文与真实缩略图选择。双击 `C:/Users/10255/Documents/财税分析工具验收/财税体检_改版_20261010/START.cmd`；本地图片见同目录“效果预览.html”。Qt 业务编译、真实工作簿 Controller、阅读／状态回归、包内运行环境及四类实际报告输出通过；两批原生截图后的 `ship` 仅覆盖六项细节修复。源码在 `C:/Users/10255/AppData/Local/Temp/caishui-financial-73a038a`，HEAD `2af84a331fce2e5677e1de0eb1712e490b9c6a45` 加未提交修改；无新提交／PR，旧 `lawful-alpacka` 工作树与 `_23` 整目录保留。详见 [改版范围、证据与限制](ui-redesign/FINANCIAL_REVIEW_20261010.md)。关联 Issue #45。此候选仍待用户试用，不替代以下已提交检查点，不代表客户发布；下一步先核对动效和两页体验，再决定是否提交。

> **当前完整内部测试候选 `_23`：**财税体检主工作区总览已按原录屏安排八指标、三个比率环图、四组既有参数及底部居中报告按钮。可双击 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_23\START.cmd`。应用源码 `6a0be4d78917e42f1c91d621eeb80e2c357f039e`，manifest SHA256 `b5dc960717f4fc123421e1026f5fac2e19caeb2fc0f58d61498ebc45d28dfe89`，基线 `_22` manifest SHA256 `32cb8f19307762cf2a0c56e96c5f9b6add50d77a03b580dcf9d93b69da10acbb`。关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)；本证据提交预定 `checkpoint/20261009-financial-overview-package`，源码检查点 `checkpoint/20261009-financial-overview-source`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；[财税总览范围和局限](ui-redesign/FINANCIAL_OVERVIEW.md)及[包级 JSON](ui-redesign/evidence/u4-financial-overview-package-result.json)分别记录原生主窗、匿名真实数据、5519 个文件逐件哈希、Windows Qt 启动和四份匿名报告实物。包内 149 篇文库、1506 份合同。截图来自同源码测试程序，**不是 `_23` 包内 EXE 直接抓图**。本机检查不代表干净 Windows、生产账号或原版报告逐项等价；录屏的导入后自动填充、完整报告独立界面和缺接口票据页仍待完成。运行状态 `verified:6a0be4d78917e42f1c91d621eeb80e2c357f039e`；源码回退 `checkpoint/20261009-resource-recording-package`，运行回退 `_22` **整目录**。下一步在真实用户数据脱敏前提下对比报告交互及票据缺接口状态；PR 保持 Draft，不合并、部署或客户发布。

## 财税体检主总览 `_23` 独立完整内部候选

2026-10-09，从 `73a038ab822d1cba48954e928e756997e40e3515` / `checkpoint/20261009-resource-recording-package` 开始；源码检查点 `6a0be4d78917e42f1c91d621eeb80e2c357f039e` / `checkpoint/20261009-financial-overview-source`。业务 EXE SHA256 `d859bfb1e77beddb679b94a2c3cd9f35281e84096ce6d19fd369db37dcb2ac7`；`_23` manifest SHA256 `b5dc960717f4fc123421e1026f5fac2e19caeb2fc0f58d61498ebc45d28dfe89`。[Qt 编译](ui-redesign/logs/u4-338-financial-overview-business-final.log)、[请求与参数状态](ui-redesign/logs/u4-327-financial-state-after-layout.log)、[窗口几何](ui-redesign/logs/u4-336-financial-button-geometry.log)、[真实匿名数据](ui-redesign/logs/u4-340-financial-realdata-smoke.log)、[装包](ui-redesign/logs/u4-342-financial-package-stage.log)及[包级验证](ui-redesign/logs/u4-343-financial-package-verify.log)均通过。测试开发中更窄工作区出现的 8 像素滚动已按 1248×828 主窗目标修正并复测。四报告产物检查不等于原版报告严格等价。[获准的财税空态与匿名结果态截图](ui-redesign/FINANCIAL_OVERVIEW.md)已提交。此候选仅供内部测试。

## 文库／合同原帧资料视图 `_22` 独立完整内部候选

2026-10-09，关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46) 与 [Draft PR #100](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/100)。从应用源码 `4a0c143800d3c18c9124f35ec1dc9ba3da63a744` / `checkpoint/20261009-resource-recording-source` 的**干净独立检出**重编；本证据提交预定检查点 `checkpoint/20261009-resource-recording-package`。当前可双击的内部入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_22\START.cmd`；manifest SHA256 `32cb8f19307762cf2a0c56e96c5f9b6add50d77a03b580dcf9d93b69da10acbb`，包内业务 EXE SHA256 `3ef5173085c427bd4ae4d91200b4da69fbee7afee52cb3b39a1b26ecba5304db`，资源基线 `_21` manifest SHA256 `5657a19189bd01de227aadd30244cb29dde0ffc40bdeb531e8e4faa7f5743e3f`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget，清单 5519 文件含 149 篇 PDF、1506 项合同、Excel/PDF workers、PDFium 和 PPT 环境。[资料结构、修正后截图与局限](ui-redesign/RESOURCE_RECORDING.md)、[包级结果 JSON](ui-redesign/evidence/u5-resource-package-result.json)及对应日志记录干净 Qt 编译、16 项资料回归、5 Pass 原生非截图几何、包内资源测试、Windows Qt 启动和四份匿名财税 HTML/PPTX 实物生成。截图来自同源码测试程序，**不是 `_22` 包内 EXE 直接抓图**；录屏全文搜索／工具栏、财税体检主总览、无接口票据三页等仍未完成，不能称七板块原样验收。运行状态 `verified:4a0c143800d3c18c9124f35ec1dc9ba3da63a744`；源码回退 `checkpoint/20261009-secondary-realdata-package`，运行回退 `_21` **整目录**。下一步继续逐模块核对剩余真实接口与原帧，先查课程／账号现有资源和财税主总览位置；PR 保持 Draft，不合并、部署或客户发布。

## 文库原文与合同缩略图源码候选

2026-10-09，关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)，从 `cb57b38b1a76fcb53ff7253c129ab8357269671b` / `checkpoint/20261009-secondary-realdata-package` 继续；本次预定源码检查点 `checkpoint/20261009-resource-recording-source`。将既有 149 篇本地 PDF 放入文库左目录、右原文双栏，动态使用交付包既有 PDFium 显示原文并翻页；合同以 1307 个已有缩略图及明确“无预览”占位组成五列两行分页。保留原打开、另存及授权逻辑；[录屏与现状差异](ui-redesign/RESOURCE_RECORDING.md)如实列出全文检索与原版工具栏缺口。Qt 增量业务编译、资料完整性与 16 项回归、1248×828 非截图窗口几何已通过；第三轮修正后截图来自同源码测试程序，**正式独立干净重编译和完整包尚待完成**。当前运行包仍是 `_21`，应用源码 `0b5f35585e4ddd05621bb540050e3ec9edcd0a30`，manifest SHA256 `5657a19189bd01de227aadd30244cb29dde0ffc40bdeb531e8e4faa7f5743e3f`，资源基线 `_19` manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`；新源码运行状态 `pending:checkpoint/20261009-resource-recording-source`。源码回退 `checkpoint/20261009-secondary-realdata-package`，运行回退 `_21` **整目录**。下一步以干净检出构建完整业务 EXE、资料与 Qt 回归并制作 `_22` 候选；原版全文搜索、阅读工具与其它场景仍待后续。PR 保持 Draft，不合并、部署或客户发布。

## 财税真实数据 `_21` 独立完整内部候选

2026-10-09，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45) 和 [Draft PR #99](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/99)。从源码 `0b5f35585e4ddd05621bb540050e3ec9edcd0a30` / `checkpoint/20261009-secondary-realdata-source` 的**干净独立检出**编译并装配；本证据提交预定检查点 `checkpoint/20261009-secondary-realdata-package`。可双击的内部测试入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_21\START.cmd`；manifest SHA256 `5657a19189bd01de227aadd30244cb29dde0ffc40bdeb531e8e4faa7f5743e3f`，包内业务 EXE SHA256 `d58b28ec8b463afd16f544408dbfceea5a97520d8bd00919a9ad847e682cc1a0`，资源基线 `_19` manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5519 个清单文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 与 PPT 环境。[独立构建、真实数据与局限](ui-redesign/SECONDARY_DATA.md)和[包级 JSON](ui-redesign/evidence/u4-realdata-package-result.json)记录 Windows Qt 启动、真实匿名 Excel 数据、四份报告实物与 1248×828 非截图几何。原版录屏总览页、完整报告页、缺接口票据页、文库与合同视图仍未对齐，**不是七板块视觉验收或客户发布**。运行状态 `verified:0b5f35585e4ddd05621bb540050e3ec9edcd0a30`；源码回退 `checkpoint/20261009-secondary-modules-package-evidence`，运行回退 `_19` **整目录**。下一步处理文库／合同资料视图的原帧布局，另跟进缺接口能力；PR 保持 Draft，不合并、部署或客户发布。

## 财税真实指标与进销项真实明细源码候选

2026-10-09，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)，从 `4b4e978e07355ac016bc5081077fd83cfec0e95b` / `checkpoint/20261009-secondary-modules-package-evidence` 继续；本次预定源码检查点 `checkpoint/20261009-secondary-realdata-source`。在独立工作树中将原 `AnalysisReportComposer` 的本期数值与现有比率传至财税结果页八卡，原 `InvoiceImportController` 校验通过后的真实进／销项行传至上下双表；每表三行分页，只预览前 1000 行并明确提示，完整报告仍使用原全部记录。未修改解析公式、税率、税务规则、授权或字段本义；对不确定的发票税率仅显示解析后的原数值，不自行改写成百分数。[范围与局限](ui-redesign/SECONDARY_DATA.md)区分已接数据和未完成的原帧排版。匿名合成 Excel 的财税／发票端到端数据检查、请求失效回归、结果页单元流程及 1248×828 零滚动几何均通过；一次额外获准的同源码 Qt 第三轮空态截图显示文件名裁切和财税顶部留白已修正，但财税指标入口与原报告页仍不等价。此处源码的正式干净重编译及完整包打包**待完成**。

**当前可测试完整包仍是 `_19`**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`，应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-secondary-realdata-source`。源码回退 `checkpoint/20261009-secondary-modules-package-evidence`，运行回退 `_19` 或 `_18` **整目录**。下一步从此检查点干净编译、执行真实匿名数据回归、制作并验证 `_20` 完整包，随后处理文库和合同原帧布局。PR 保持 Draft，不合并、部署或客户发布。
## 年度／批量分支整合前记录

> **原分支历史入口：**批量规划试用入口为桌面 `批量规划_蓝白_内部试用.lnk`，指向原工作树 `build/batch-preview-20261010` 独立完整目录。原年薪蓝白试用入口保留，供运行回退。`_19` 是继承的完整资源基线，不代表本机所有工作流的最新版本。此段不作为统一整合候选入口。

## 批量规划：十列浅蓝表与 Excel（2026-10-10）

关联 [Issue #51](https://github.com/jmgim6276-arch/caishui-suiyue/issues/51)、[PR #102](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/102)。实际开发树 `build/annual-planning-worktree`，分支 `feat/qt-batch-planning-20261010`，从 `b85382391e43cfd63a8863673fb4f4a207b03021` / `checkpoint/20261010-annual-knowledge-closeout` 出发。PR #102 目标分支为年薪 `feat/qt-annual-planning-v11-20261009`，明确依赖 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。

**用户验收通过：**2026-10-10 用户明确回复“ok验收通过”，适用于本阶段十列浅蓝批量规划及已交付内部试用。验收记录见 [凭证](ui-redesign/evidence/u8-batch-user-acceptance.json)；Issue #51 按完成关闭，PR #102 转为待评审 OPEN。前序交接提交 `3cc828b13bc38e25ffdfadb6b22c1e8581cc8476` 的远端 Source checks 已全部 SUCCESS；本次验收文档提交的 CI 状态在 PR 中单独核对。

| 项 | 当前事实 |
| --- | --- |
| 应用源码／运行源码 | `f5a09047bf6c36f0fbc1eba975c12eba7bac72c7` / `checkpoint/20261010-batch-planning-bluewhite` |
| 本轮验收记录检查点 | `checkpoint/20261010-batch-accepted`，Base 为 `3cc828b13bc38e25ffdfadb6b22c1e8581cc8476`；Runtime `unchanged:f5a09047bf6c36f0fbc1eba975c12eba7bac72c7`，仅同步验收文档 |
| 前序运行交接检查点 | `checkpoint/20261010-batch-preview-handoff` / `3cc828b13bc38e25ffdfadb6b22c1e8581cc8476` |
| 当前试用入口 | `build/batch-preview-20261010/START.cmd`；桌面 `批量规划_蓝白_内部试用.lnk` 指向包内 EXE，工作目录为包内 `program`；打开智能算税 → 工资个税规划 → 批量规划 |
| 试用 manifest SHA256 | `c4a1c40707c96fa4dd1d11b82951d403dfa77a0e3f78895a2cb75e7a8508b5b6` |
| 试用 EXE SHA256 | `a370d380dc6350bc598d620fe5f6deebe4c878839833fa8e403d22b41112935c`，与本检查点完整业务版产物一致 |
| 完整资源基线 | 年薪 `build/annual-preview-20261010`，manifest `00f6923a6e299c7d02b92ff1c2ee17be1006d3f7845381369a0dc804be562bef`；最终继承 `_19`，详见下一节 |
| 实际新编译 | Qt 5.9 / MinGW 5.3 i686 Release `business_engine`、`-O2`；没有 `-ffloat-store` |
| 源码／运行回退 | `checkpoint/20261010-annual-knowledge-closeout`；`build/annual-preview-20261010` 整目录和 `_19` 整包保留 |

用户确认十列同表、所有输入输出格浅蓝，前五列填写、后五列只读；最多 200 人，固定 12 个月和固定月社保／公积金。结果文字 300ms 同时淡入，企业税负比较不纳入。真实 XLSX 模板／导出可再次导入；XLS/XLSX/CSV 读取继续支持。失败或过期导入不覆盖当前方案，修改输入清除旧结果。详见 [批量规划合同与证据](ui-redesign/BATCH_PLANNING_QT.md)。

最终完整原生回归 54 Pass、0 Fail、1 Skip（按需捕图另执行）；原生及 125% Qt 布局各 3 Pass、0 Fail，实际最小逻辑窗口 1248×828，页面无纵向滚动、代表性 200 人表格无横向滚动。测试及完整业务版编译退出 0。不宣称 1120 窗口、干净 Windows 或新报告等价验收通过。

[完整包身份凭证](ui-redesign/evidence/u8-batch-preview-identity.json)：5521 个清单文件逐件核验，5520 个继承文件哈希不变，仅替换 EXE；社保／扣除规则与源码一致，START 与原入口一致。文库、Excel/PDF worker、PDFium、PPT Python 和模板均继承；未因此宣称报告等价通过。[包内启动凭证](ui-redesign/evidence/u8-batch-runtime-startup.json)：以 Hidden 方式启动的测试进程在 95 秒仍存活，全尺寸 Qt 原生窗口响应 WM_NULL，快捷方式目标正确；仅结束本次测试进程。首次 Get-Process 检查因隐藏窗口句柄为 0 没有通过，随后以 EnumWindows 复核；不把该后台探针作为可见窗口抓屏证据。

下一步：评审 PR #102 时先核对验收标签、远端 head、包清单和依赖 PR #98；批量功能用户验收已完成。旧快捷方式、原始模板、失败日志、其他工作树和宿主记忆均未清理。

## 年薪规划：保留入口与运行回退（2026-10-10）

关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)、[Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。本轮只校正文档与运行身份，不改代码、不重编译、不重新做报告验收。

| 项 | 当前事实 |
| --- | --- |
| 实际开发工作树 | `C:\Users\10255\.paseo\worktrees\1j4cssp1\ignorant-racoon\build\annual-planning-worktree`，分支 `feat/qt-annual-planning-v11-20261009`；外层检出不是本阶段代码权威 |
| 应用代码／运行源码 | `5dd7e76a2874600808a00beac5176cdf30407085` / `checkpoint/20261010-annual-same-page-bluewhite` |
| 本轮文档检查点 | `checkpoint/20261010-annual-knowledge-closeout`；Base 为上述代码提交；Runtime `unchanged:5dd7e76a2874600808a00beac5176cdf30407085` |
| 当前年薪试用入口 | `build/annual-preview-20261010/START.cmd`；桌面 `年薪规划_蓝白同屏_内部试用.lnk` 指向其中 `program/caishui-ui-shell.exe` |
| 试用目录 manifest SHA256 | `00f6923a6e299c7d02b92ff1c2ee17be1006d3f7845381369a0dc804be562bef`；本轮补写身份清单，未覆盖程序文件 |
| 试用 EXE SHA256 | `59b46883b3bd4b651a2acebb8e9547fd24471f0b9647289b07090a1d392d9728`；与 `build/business-engine/release` 新编译产物一致 |
| 实际构建参数 | Qt 5.9 / MinGW 5.3 i686，Release `business_engine`、`-O2`；当前 Makefile 与编译日志均**没有** `-ffloat-store`。此前 PR 中的该参数说法已更正；不能继承 `_19` 的报告编译等价结论 |
| 完整资源基线／运行回退 | `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba` |
| 更早资源来源 | U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；通过 `_19` 继承，未变更原目录 |
| 本轮源码回退 | `checkpoint/20261010-annual-same-page-bluewhite`，仅回退本轮知识修正；回退年薪功能本身用 `checkpoint/20261009-deduction-qt-app-integration` |

### 用户已确认的年薪合同

深色截图只作排列参考，**保留原 App 蓝白配色**。主页只显示年收入、个人社保、个人公积金、专项扣除和发薪月份五行。两个互斥模式均触发社保配置，取消恢复原模式与方案；确定才交付版本化地区整组规则。社保必选且金额只读，单社保联动时公积金手填，双联动时公积金自动回填。必选计算字段复用未配置／已配置／已计算样式。专项扣除可选，手填入口保留。

结果出现时标题与表单用 240ms 动画上移，完整主结果、说明、三类企业表格和页底链接同屏。税率、搜索及导出 HTML 未改。右上“查看逐月缴税情况”只打开独立 `monthly-payroll` 场景，需要另填各月工资；同方案月表仍待实现。详细状态只在 [A01–A27 台账](ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)维护。

### 当前证据与边界

- [本轮知识收尾检查](ui-redesign/logs/u8-annual-knowledge-closeout.log)：改动文档的本地链接、UTF-8/换行、A01–A27 唯一行及规则引用检查通过；属于静态/文件核验，不是新业务回归。
- [运行身份凭证](ui-redesign/evidence/u8-annual-preview-identity.json)：5518 个继承文件逐件哈希一致，1 个新 EXE 与 2 个规则文件共形成 5521 条清单；`START.cmd` 与基线一致。文库、Excel/PDF worker、PDFium、PPT Python 与模板在目录中；存在不等于本轮报告生成／等价验收通过。
- 本轮查到该试用 EXE 的活跃进程与正确桌面目标。旧 `年薪规划_社保配置_内部试用.lnk` 仍指向 `build/business-engine/deploy/release`。旧部署曾因锁定 DLL 中断，EXE 仍是上一扣除阶段；相对完整基线缺 2532 个文件、没有 PPT Python／模板，不作为本轮入口，保留待用户复核。
- 前序[主窗口原生回归](ui-redesign/logs/u8-annual-same-page-smart-native.log) 51 Pass、0 Fail、1 Skip（Excel worker 路径未配置）；最终补丁后[定向复测](ui-redesign/logs/u8-annual-same-page-final-smoke.log) 5 Pass、0 Fail；[独立年薪](ui-redesign/logs/u8-annual-same-page-qgzch-native.log) 7 Pass、0 Fail；[125% Qt 缩放](ui-redesign/logs/u8-annual-same-page-scale125.log) 3 Pass、0 Fail。1248×828 下外层、表单、结果区滚动最大值均为 0。[截图](ui-redesign/screenshots/annual-planning-qt-same-page-bluewhite-1248.png)来自 Qt 测试程序。[业务编译日志](ui-redesign/logs/u8-annual-same-page-business-build.log)退出 0；不是干净 Windows 或另一机器的系统 DPI 验收。
- `pending`：地区政策适用期、原版 A→B／黑龙江等同参数数字、同方案月表、缺源动态说明、四类报告逐格式对照与客户发行。PR 保持 Draft OPEN；未合并、未向客户分发。具体远端提交与检查状态在 PR 和本轮交接中核对。

### 知识事实面与保留现场

| 事实面 | 状态 | 处理与范围 |
| --- | --- | --- |
| 代码 | verified-current | 核对当前提交、模式/规则调用及原生回归；未修改源码 |
| 运行态 | changed-and-verified | 补试用 manifest，核对全部清单哈希、活跃进程和快捷方式；没有停止进程 |
| 文档 | changed-and-verified | 更新年薪台账、两份接入记录与设计/历史入口；通过定向链接和静态检查 |
| 规则 | verified-current | 本工作树和直接上级 `AGENTS.md` 内容一致；规则引用存在，无 CLAUDE/override 冲突；遵守 Issue/PR/检查点流程 |
| 记忆 | out-of-scope | 未发现本项目可维护记忆文件；宿主生成记忆保持只读，未创建记忆副本 |
| 工作区 | pending | 会话残留已盘点；当前 worktree/分支、运行目录、构建与测试工程全部保留，未执行清场 |

只读清场预览：7 个历史截图目录共 74 文件、约 7.36 MiB（`build/annual-final-capture*`、`build/annual-test-capture`、`build/test-capture-social*`）；`build` 顶层单次日志、提交/PR草稿和盘点脚本，以及根目录 `build-annual-current.log`、`build-annual-final.log`。其中失败尝试先保留为复现现场，不因已提交通过证据而立即删。旧社保试用快捷方式也是退役候选，目标目录与依赖须另行确认；不把整个 `business-engine` 目录列为可直接删除项。

`out-of-scope`：外层旧检出、其他 worktree 的内容与宿主记忆。本轮另观察到 `_23` 候选进程（manifest 源码 `6a0be4d78917e42f1c91d621eeb80e2c357f039e`），它属于另一工作流，本轮未作内容/报告审计，也未改动。**复核现场仍保留，等待用户确认后清场。**

下一步：用户从蓝白同屏入口复试弹窗取消/确认和实际收入；继续 Issue #50 的政策适用期及原版同参验收。若用户在本次汇报后确认清场，再逐项清理获准的历史捕图/草稿/旧快捷方式，保留当前试用、源码与回退点。

## 历史阶段记录

以下为各日期当时的源码、运行入口和验证结论；其中“现役”“待实现”和快捷方式名称均指该阶段，不覆盖上面的现役答案。更早 `_13`—`_15` 根目录 `START.cmd` 路径已证实不存在，其他七板块差异见[台账](ui-redesign/MODULE_PARITY_AUDIT.md)。

## 年薪规划：扣除项弹窗接入实际 Qt App

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 和 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。从 `0ddbbbe3597e9faefea47dac3a99f8a4aa9adf70` / `checkpoint/20261009-social-dialog-layout-fix` 出发，本阶段检查点为 `checkpoint/20261009-deduction-qt-app-integration`。年薪主页和独立年薪窗口均可打开 838×724 原生 Qt“扣除项”窗；八组项目、只读／可编辑字段、住房互斥、实时预览、取消不改方案和确认后当前方案保存均已接入。规则位于 EXE 旁版本化 `deduction-items/rules.json`，确认时复核版本与内容指纹；旧请求不得回填。窗口月均预览默认 `10500.00`、参考末态 `9843.67` 均由规则计算。年薪引擎收到分项规则：逐月扣除按发薪月数、证书和大病医疗按年一次；大病医疗只进年度口径，手填旧路径保留。完整实现和局限见 [Qt 接入记录](ui-redesign/DEDUCTION_ITEMS_QT.md)。

[年薪及 88 组原工资回归](ui-redesign/logs/u8-deduction-final-smart-regression.log) 11 Pass、0 Fail；[独立年薪窗口回归](ui-redesign/logs/u8-deduction-qgzch-test.log) 4 Pass、0 Fail；[125% 缩放测试](ui-redesign/logs/u8-deduction-scale125.log) 3 Pass、0 Fail。[838×724](ui-redesign/screenshots/deduction-qt-838x724.png)与 [125%](ui-redesign/screenshots/deduction-qt-125pct.png)截图来自 Qt 测试程序，非部署 EXE 直接抓屏。`git diff --check` 与规则 JSON 语法检查通过；[完整业务版独立构建](ui-redesign/logs/u8-deduction-business-final-build.log)退出 0。内部部署位于 `build/business-engine/deploy/release`；EXE SHA256 `2fd5bd25c5f839941b370506bd7e47722bc67b64b533ab874f2093e67f0aff05`，随包规则 JSON SHA256 `d00dba56f51105e400b89e6ebeff4beb4d238ac01211cc2c4c7358cfb6711d5e` 与源码一致，社保源、Excel/PDF worker、PDFium 和文库目录均在；从该部署路径启动 5 秒仍运行，之后仅结束本次测试进程。

**现役完整包仍为 `_19`，并未替换：**`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；本次内部构建为 Qt 5.9/MinGW 32 位 Release 业务构建；2026-10-10 按构建日志复核更正：该阶段并无 `-ffloat-store` 参数。桌面 `年薪规划_扣除项_内部试用.lnk` 只指向本次内部部署目录。新源码运行状态 `pending:checkpoint/20261009-deduction-qt-app-integration`；源码回退 `checkpoint/20261009-social-dialog-layout-fix`，运行回退 `_19` 整目录。下一步核对政策资格、真实项目适用月份与用户在实际 App 中的试用；当前逐月项目暂按方案全部发薪月份适用，需人工资格复核。PR 保持 Draft，不合并、不向客户分发。

## 年薪规划：社保配置弹窗布局与拖动修正

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 与 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。从 `c1cee9babead58ec0107a7a2f395ceb722256bb4` / `checkpoint/20261009-social-qt-app-integration` 出发，本阶段预定检查点 `checkpoint/20261009-social-dialog-layout-fix`。用户实际试用发现弹窗内容缺失、错乱且不能移动；重现检查确认主页面样式把 22 像素基数字段撑到 36 像素，固定坐标因此重叠，同时无边框标题栏没有拖动处理。修正后分别以年薪主页面和独立工资综合计税窗口为父级，检查地区、基数、缴费项与操作按钮边界及控件高度；标题栏拖动测试通过。使用 App 样式与真实父级抓取的[修正截图](ui-redesign/screenshots/social-contribution-qt-app-style-fixed.png)为 831×719；仍由 Qt 测试程序取得，并非部署 EXE 直接抓屏。

修正后的 Qt 针对性回归为 6 Pass、0 Fail，独立年薪对话框回归为 6 Pass、0 Fail；`scripts/build-ui-shell.ps1 -Configuration release -Deploy -EnableBusinessEngine` [业务版构建](ui-redesign/logs/u8-social-dialog-layout-fix-build.log)退出 0。单独内部构建位于 `build/business-engine/deploy/release`，EXE SHA256 `c5cf8d54d9c96f00f6001b30538450776bc591e04e6ac45bf7836a9468a08de8`，地区 JSON SHA256 `77b1d85ee9f5136cc95643cfb396102fc7a59b336d4694689625418695b4166f`；文库索引、Excel/PDF worker、PDFium 均存在，启动后窗口响应。桌面试用快捷方式仍指向此内部构建。现役完整包 `_19` 保持原样（manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`）；运行回退为 `_19` 整目录，源码回退为 `checkpoint/20261009-social-qt-app-integration`。下一步由用户在实际 App 中复试两处弹窗，再处理仍可复现的布局差异；地区政策适用期、公司成本口径与完整报告验收仍未完成。PR 保持 Draft，不合并、不向客户分发。

## 年薪规划：社保配置窗接入实际 Qt App

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 与 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。从 `7d63358464d046b7f5e174d215a36f65c715e409` / `checkpoint/20261009-social-contribution-prototype` 出发，本阶段预定检查点 `checkpoint/20261009-social-qt-app-integration`。年薪主页面社保编辑图标与独立 `QGZCHDlg` 均打开原生 Qt 配置窗，38 地区、基数、七项个人／单位比例与金额、默认配置及确认／取消均已接入。配置源是 EXE 旁版本化 `social-contribution/regions.json`；App 不需 8766 Python 服务。旧版本确认、测算和默认比例导入受校验；联动方案每个候选月工资按地区上下限和逐项分位金额计算，最终金额回填。与旧合计浮点算法的差异已先记入 Issue，历史固定／手填路径及税率／搜索未变。完整证据、单位成本口径边界和后续见 [Qt 接入记录](ui-redesign/SOCIAL_CONTRIBUTION_QT.md)。

[Qt 年薪相关回归](ui-redesign/logs/u8-social-qt-final-test.log)为 13 Pass、0 Fail、0 Skip；[对话框回归](ui-redesign/logs/u8-social-qgzch-regression.log)为 4 Pass；[三种原模式](ui-redesign/logs/u8-social-qgzch-original-modes.log)为 3 Pass；[88 个原工资基准](ui-redesign/logs/u8-social-payroll-oracle.log)为 3 Pass；原型 Python 单测 5 Pass。[完整业务版部署构建](ui-redesign/logs/u8-social-qt-business-build.log)退出 0，单独内部构建 EXE SHA256 `83e7009aab1ece9afd744c102dd956d927e34b350b316c8eb0034fd6986dd4da`，随包地区 JSON SHA256 `77b1d85ee9f5136cc95643cfb396102fc7a59b336d4694689625418695b4166f`，直接启动后 4 秒进程仍在运行。[831×719 Qt 截图](ui-redesign/screenshots/social-contribution-qt-831x719.png)来自同一控件的测试程序，非部署 EXE 直接抓屏；原图橙色微调箭头仍有外观差异。地区适用期未核，A→B 同参数录屏数字、勾选模式自动弹窗、真实单位成本入结果及完整报告／客户包未验。

现役完整包仍为 `_19`：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW 32 位 Release、`-ffloat-store` 业务构建。源码回退 `checkpoint/20261009-social-contribution-prototype`，运行回退仍为 `_19` 整目录。下一步取得并核实地区参数政策适用期和原版 A→B／黑龙江同条件录屏数值，再决定是否改单位成本口径及模式自动弹窗；专项扣除另阶段实施。PR 继续 Draft，不合并、不向客户分发。

## 年薪规划：社保配置窗截图原型阶段

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 与 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。从 `53cdaeab51d3942efb132a645e7d091aa4045965` / `checkpoint/20261009-annual-v11-independent-audit` 出发，本阶段预定 `checkpoint/20261009-social-contribution-prototype`。用户新提供的 831×719 原图为字段与布局依据；只读复用 ChatGPT 项目镜像中的 38 地区录屏转录和后台原型，在本仓库新增 [独立社保配置窗口原型](../prototypes/social-contribution/README.md)。前台不设工资输入，黄色字段由后台计算接口返回，白色缴费比例可调整；“确定”只产生待 Qt 接线的配置快照，不把原型称作已嵌入的年薪功能。镜像原文件及其 8765 服务未修改。

本阶段 `python -m unittest discover -s prototypes/social-contribution -p 'test_*.py' -v` 为 4 Pass、0 Fail；`node --check`、Python 编译检查通过。Edge 无头运行并按原图核对了 [831×719](../prototypes/social-contribution/evidence/front-831x719.png) 和 [1000×800](../prototypes/social-contribution/evidence/front-1000x800.png) 页面，字段和上海示例数值相符；默认配置图标仍有小幅外观差异。浏览器点击/输入自动操作、Qt 接线和完整业务 EXE 未在本阶段实测。38 地区参数来自录屏，适用期未核实，不是生产政策数据。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-social-contribution-prototype`；源码回退到 `checkpoint/20261009-annual-v11-independent-audit`，运行回退仍为 `_19` 整目录。下一步按用户提供的专项扣除原图核对该窗口的字段与数据来源，再决定独立实现范围；社保原型进入 Qt 年薪页需另作接线和验收。本阶段不合并、不部署、不向客户发布。

## 年薪规划 v1.1：可独立完成项与缺源审计

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 和 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)，从 `e05052cf851940b7d075d7e7c2cd5041c739da44` / `checkpoint/20261009-annual-empty-state-source` 继续；本阶段预定 `checkpoint/20261009-annual-v11-independent-audit`。修正年薪完整结果展开后外层滚动容器仍按旧高度计算的缺陷；样例 C 的十个关键金额、底部链接可达和 11 页签点击已分别验证。原样板测试中“年薪全文始终在首屏”的旧断言按新需求改为滚动可达，无截图模式不再抓样板图片。[A01–A27 逐项状态及缺源边界](ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)区分真实完成、待原版画面对照和受阻项目。

Qt 5.9/MinGW `smart-tax-test` Release [最终定向回归](ui-redesign/logs/u8-annual-v11-final-test.log)为 12 Pass、0 Fail、0 Skip；[125% 缩放](ui-redesign/logs/u8-annual-scale125-final.log) 4 Pass，[150% 缩放](ui-redesign/logs/u8-annual-scale150-final.log) 3 Pass。[完整业务 EXE 编译](ui-redesign/logs/u8-annual-business-final-build.log)退出 0，产物 SHA256 `c825d3a54cd8e5c3a3002ad6b7f47a2106387e49d1f040a8318ea849b64b2f73`。这些测试程序使用 `_19` 文库目录；没有本轮新完整包的资料清单、包内运行或 A/B/D 的同配置原版数值对照。首次样板回归的旧首屏断言失败，以及高度修正前的外层滚动失败，已定位并重跑通过；不把失败尝试计入通过数。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-annual-v11-independent-audit`；源码回退到 `checkpoint/20261009-annual-empty-state-source`，运行回退仍为 `_19` 整目录。下一步收到用户后续方案时核实 `QSBGJJDlg`／地区数据、`QZXFJKCDlg`、`QGZMonthDlg`、`QDHDlg` 和五主题原件，再接真实配置、月表和说明；A01–A27 的受阻项不得因本次独立源码阶段被关闭。此阶段不合并、不部署、不向客户发布。

## 年薪规划 v1.1：空态与隐藏入口源码阶段

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)，从 `8a103de8a290b02220a8f7552a5db191aa4ba4ee` / `checkpoint/20261009-annual-field-icons-source` 继续；本阶段预定 `checkpoint/20261009-annual-empty-state-source`。年薪结果区在未测算、参数失效、清空后不再绘制原版没有的空态说明，但保留可访问描述与原有错误反馈。年薪结果区不再提供右键复制／保存／完整报告等本板块多余入口；切换到其他场景恢复其已有右键菜单和空态行为。内部完整结果及保存能力未删除。

Qt 5.9/MinGW `smart-tax-test` Release 实际编译通过；[年薪空态、图标、联动回填、结果、链接和既有几何定向测试](ui-redesign/logs/u8-annual-empty-state.log)为 7 Pass、0 Fail、0 Skip。测试检查空白结果区实际像素、可访问状态、年薪右键策略及其他页面策略恢复。本阶段未新增自动截图，也未作原录屏视觉等价声明；未编译完整业务 EXE。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-annual-empty-state-source`；源码回退到 `checkpoint/20261009-annual-field-icons-source`，运行回退仍为 `_19` 整目录。下一步完成 A01–A27 状态审计与全业务编译，确认可用资源和真正缺源的边界。此阶段不合并、不部署、不向客户发布。

## 年薪规划 v1.1：字段图标语义源码阶段

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)，从 `f42bbc57f879b1a7c870c2209bd60a1518562444` / `checkpoint/20261009-annual-adjusted-deductions-source` 继续；本阶段预定 `checkpoint/20261009-annual-field-icons-source`。年薪页五行输入只显示年收入帮助、社保编辑、专项扣除编辑三个语义图标；公积金、月份和隐藏模式字段不再创建通用问号。三个缺原版资源的入口明确禁用并标出待恢复，不再触发错误的通用帮助窗口。此禁用状态不等于入口功能验收；原版帮助、地区配置和八组专项扣除仍等待真实代码／资源。缩小图标并调整年薪标签宽度，避免遮住右侧边界；其他场景原帮助逻辑不变。

Qt 5.9/MinGW `smart-tax-test` Release 实际编译通过；[字段图标、联动金额、完整结果、链接及现有页面几何定向测试](ui-redesign/logs/u8-annual-field-icons.log)为 7 Pass、0 Fail、0 Skip。字段测试核对三个图标的语义、缺源状态、缺席的多余图标及可见边界；年度页面 1248×828 无表单滚动。两次自动截图观察发现原 30px 按钮挤出边界，最终 20px 图标和 164px 标签由几何断言验证，未追加第三轮自动截图；未作原录屏视觉等价声明。本阶段未编译完整业务 EXE。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-annual-field-icons-source`；源码回退到 `checkpoint/20261009-annual-adjusted-deductions-source`，运行回退仍为 `_19` 整目录。下一步审计 A01–A27 的非缺源项，补足有真实数据支持的状态与回归，再尝试完整业务编译。此阶段不合并、不部署、不向客户发布。

## 年薪规划 v1.1：联动结果金额回填源码阶段

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)，从 `a0cb6f9343683cb02610255a8d5602f6f3657838` / `checkpoint/20261009-annual-inline-result-source` 继续；本阶段预定 `checkpoint/20261009-annual-adjusted-deductions-source`。联动计算成功且请求仍有效时，直接读取现有引擎的 `adjustedSocial` / `adjustedFund` 结果行回填年薪表单；仅社保模式只更新社保，双联动更新两项。回填以信号阻断避免把已完成方案误判为输入改动；固定模式维持输入。算法、初始默认值与导出的完整 HTML 不变。

Qt 5.9/MinGW `smart-tax-test` Release 实际编译通过；[联动金额、内联结果、资料链接及现有页面几何定向测试](ui-redesign/logs/u8-annual-adjusted-deductions.log)为 6 Pass、0 Fail、0 Skip。联动测试使用原有 30 万元／12 个月样本的基数与比例，验证两种模式的引擎返回值、回填字段、旧结果失效；未获得录屏 A/B/D 的真实地区配置，故不声称数值等价。本阶段未抓新截图，未编译完整业务 EXE。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-annual-adjusted-deductions-source`；源码回退到 `checkpoint/20261009-annual-inline-result-source`，运行回退仍为 `_19` 整目录。下一步修正年薪页字段图标及缺源入口的可见状态，再按 A01–A27 审计剩余可独立实现项。此阶段不合并、不部署、不向客户发布。

## 年薪规划 v1.1：完整结果内联源码阶段

2026-10-09，关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)，从 `4b4e978e07355ac016bc5081077fd83cfec0e95b` / `checkpoint/20261009-secondary-modules-package-evidence` 的隔离工作树继续；本阶段预定 `checkpoint/20261009-annual-inline-result-source`。年薪规划页直接显示现有引擎的完整说明和三类企业六列表，按当前页面宽度扩展结果高度与外层滚动；仅此页隐藏原版没有的“打开完整报告”，其他场景预览与保存的 HTML 字节不改。窗口宽度变化时重新计算正文高度，参数变化或清空时恢复初始结果框。原表头只在此页呈现层换为录屏文案，不改引擎值或计算规则。

Qt 5.9/MinGW `smart-tax-test` Release 实际编译通过；[年薪内联、底部链接和既有结果动画定向测试](ui-redesign/logs/u8-annual-inline-result.log)为 5 Pass、0 Fail、0 Skip，覆盖 1248×828 初始页、1120×720／1360×860 完整正文可达、失效清空、非年薪页既有几何与动画。测试使用 `_19` 的文库目录，未抓新截图；这不证明录屏视觉、原版数值样例 A/B/D、完整业务 EXE 编译或包内运行。最初未传文库路径时底部链接断言失败，设置跳过动画时动画断言失败；按真实依赖与正常动画设置重跑通过，均保留为测试环境说明。

本机现役完整包仍为 `_19`，入口 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，包内应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261009-annual-inline-result-source`；源码回退到 `checkpoint/20261009-secondary-modules-package-evidence`，运行回退仍为 `_19` 整目录。下一步在本分支完成无需缺失原版类的字段入口与配置状态接线，再按任务书 A01–A27 区分已验证和缺源项。此阶段不合并、不部署、不向客户发布。

## 财税体检／票据处理独立构建与 `_19` 内部候选

2026-10-09，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45) 和 [Draft PR #95](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/95)。从 `7944a8974811ff822a1ef1af70c6bce97e817d45` / `checkpoint/20261009-secondary-modules-compact-source` 的**干净独立检出**构建，本文档预定检查点 `checkpoint/20261009-secondary-modules-package-evidence`。当前可双击的内部测试入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`；manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，业务 EXE SHA256 `2b2072d40cacdd3856cd7812978116d76b534b9122e6e206e10305927e247c83`，应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5519 个清单文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。

[独立测试构建](ui-redesign/logs/u4-288-secondary-isolated-qt-build.log)、[独立业务编译](ui-redesign/logs/u4-289-secondary-isolated-business-build.log)均退出 0；Windows Qt [财税／票据无滚动及既有算税几何](ui-redesign/logs/u4-290-secondary-isolated-geometry.log) 4 Pass、0 Fail，[算税结果单项回归](ui-redesign/logs/u4-291-secondary-isolated-result.log) 3 Pass、0 Fail，[财税请求状态](ui-redesign/logs/u4-292-secondary-isolated-state.log)通过。[包级校验](ui-redesign/logs/u4-293-secondary-package-verify.log)、[结果 JSON](ui-redesign/evidence/u4-secondary-package-result.json)证实逐件哈希、Windows Qt 启动和匿名财务／税务 HTML/PPTX 四份实际输出。首次算税**组合**回归中报告按钮断言失败，见[原始日志](ui-redesign/logs/u4-295-secondary-initial-test-failure.log)；该单项在编译任务结束后独立重跑通过，暂记时序疑点而非略去失败。一次原生 Qt 测试程序[截图批次](ui-redesign/logs/u4-294-secondary-shell-capture.log)为 3 Pass、0 Fail；[财税体检](ui-redesign/screenshots/u4-secondary-financial-1248.png)、[进销项](ui-redesign/screenshots/u4-secondary-invoice-analysis-1248.png)、[批量页](ui-redesign/screenshots/u4-secondary-invoice-batch-1248.png)来自同一隔离源码的 Qt 测试程序，不是 `_19` 包内 EXE 直接抓图。原帧比较显示仍有重大结构差异，详见[证据](ui-redesign/SECONDARY_PACKAGE.md)；此包是可测试候选，**不是录屏原样验收或客户发布**。

源码回退 `checkpoint/20261009-u7-approved-u18-visual`，运行回退 `_18` **整目录**及其 `START.cmd`；不混用 EXE 与资料。下一步优先用现有财报解析值建立真实指标总览、让进销项解析明细进入原帧上下双表，再处理财税文库／合同资料视图；票据三个缺接口页和课程缺资源继续如实标明。新截图比较继续遵守 impeccable 对每个界面最多两轮自动核验的要求。PR 保持 Draft，不合并、部署或客户发布。

## 一级板块遗漏复核与财税／票据紧凑源码候选

2026-10-09，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)，从 `7dffb14c9b4fdc63c2d63e3ff726bfb98a0ce7c6` / `checkpoint/20261009-u7-approved-u18-visual` 继续；本次源码预定检查点 `checkpoint/20261009-secondary-modules-compact-source`。上一轮 U7 只核验智能算税的六张图；U4/U5 有功能接线，却未达到其余一级板块的录屏视觉等价。[七板块差异台账](ui-redesign/MODULE_PARITY_AUDIT.md)列明原帧、真实能力及缺口。本次源码将财税体检、票据处理的可见标题与录屏统一，压缩文件区，票据四页签前置，并给缺接口的批量处理页补六列表结构和四组不可执行的能力分区。Qt 5.9/MinGW [测试构建](ui-redesign/logs/u4-282-secondary-qt-build.log)、[1248×828 非截图几何](ui-redesign/logs/u4-283-secondary-geometry.log)和[状态回归](ui-redesign/logs/u4-284-secondary-state.log)通过；[现有算税页面非截图回归](ui-redesign/logs/u4-285-secondary-nocapture.log)为 5 Pass、0 Fail；[完整业务 EXE 编译](ui-redesign/logs/u4-286-secondary-business-build.log)退出 0，[静态检查](ui-redesign/logs/u4-287-secondary-static.log)通过。这些结果不证明原帧视觉、三项缺接口能力或财税指标总览完成。共享工作区另有未提交课程文件，未纳入此检查点；这些构建日志属于共享工作区，后续需在隔离源码状态重新构建、核验后才能打包。

**当前用户运行包不变：**`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_18\START.cmd`，应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362`，manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、raster QWidget。新源码运行状态 `pending:checkpoint/20261009-secondary-modules-compact-source`。源码回退 `checkpoint/20261009-u7-approved-u18-visual`，运行回退 `_18` 或 `_17` **整目录**。下一步用干净源码重跑 Qt 回归与业务编译，并制作独立完整候选；新视觉截图须遵守已用完的 impeccable 额外轮次许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 获准 `_18` 同界面源码六图对照（运行包不变）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `ff47490c787fbc1d8037eb74027024541146e6b0` / `checkpoint/20261009-u7-ui-shell-build-boundary` 继续，本次证据检查点预定 `checkpoint/20261009-u7-approved-u18-visual`。用户批准额外一轮现役 `_18` 原生 Qt 截图；[一次批量日志](ui-redesign/logs/u7-281-approved-u18-visual.log)为 4 Pass、0 Fail、0 Skip。[六张画面及原帧差异](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴聊天并归档。四形式和居间费在 1248×828 内卡片、按钮、结果和资料同屏且所测状态零滚动；多地收入虽同屏实算，但录屏左栏八条、底部五条资料及最低月工资单选排版仍未复刻。截图由同界面源码的 Qt 测试程序生成，非 `_18` 包内 EXE 直接截图；本次没有改应用源码或运行包。

运行入口仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_18\START.cmd`，应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362`，manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、raster QWidget；运行状态 `unchanged:06df256915b9f083640aa9d4ba26a27f3417d362`。源码回退 `checkpoint/20261009-u7-ui-shell-build-boundary`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步核对多地收入资料目标和模式交互后修正可证明差异；新增视觉核验需重新获准。PR 保持 Draft，全部场景逐页原样尚未验收。

## U7 共享报告编译规则的独立 UI 壳边界复核

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `5d4ae7bcdf2a64709311a0811aa3c59ca9f4f44f` / `checkpoint/20261009-u7-library-qt-integration` 继续，本次证据文档预定检查点 `checkpoint/20261009-u7-ui-shell-build-boundary`。按 `app/README.md` 对独立 Qt UI 壳执行本机 Qt 5.9/MinGW Release 编译，[构建日志](ui-redesign/logs/u7-279-ui-shell-build.log)退出 0，27 条 C++ 编译命令中无业务版单文件 `-fno-float-store` 覆盖；EXE SHA256 `d5bb01cb5e2a49e7310672b6dfee84528ade3dc0c5e7223aa1678986a1674c5f`。[短时启动冒烟](ui-redesign/logs/u7-280-ui-shell-smoke.log)确认该 UI 壳进程在 4 秒后仍存活，只结束本次测试 PID；未检查窗口内容或事件循环响应。此壳不含 `business_engine`，因此不提供完整财税报告、资料包或 `--update-health-check` 分支；两次误用该参数启动的本次测试进程均已按完整路径和 PID 精确结束，不能记作健康检查通过。该结果只证明独立 UI 壳可编译并短时启动，**不是完整产品或用户运行包**。

用户仍启动 `_18\START.cmd`，包内应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362`、manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、raster QWidget；运行状态 `unchanged:06df256915b9f083640aa9d4ba26a27f3417d362`。源码回退 `checkpoint/20261009-u7-library-qt-integration`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步等待已提出的额外视觉许可答复，核对现役四形式、居间费及多地收入原生空态／实算并直接贴聊天；PR 保持 Draft。

## U6／U7 文库原生 Qt 入口复核（运行包不变）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `483b7a6a120c33c243a047d60368fbd296a883f5` / `checkpoint/20261009-u7-resource-skip-audit` 继续，本源码预定检查点 `checkpoint/20261009-u7-library-qt-integration`。既有 `materialLinksAndLibraryNavigation` Qt 测试增加 `SYY_SKIP_CAPTURE=1` 路径，默认抓图行为不变；并核对实际目录 149 篇文章、1506 份合同和文库页 149 条列表。Windows Qt 5.9/MinGW [测试编译](ui-redesign/logs/u7-275-library-navigation-qt-build.log)退出 0，测试 EXE SHA256 `704d2deae09d4d07c04573603a59cb1cb11ead8a956611ece41773335e24b77c`。分别指向 U7 `_18` [文库功能日志](ui-redesign/logs/u7-276-library-navigation-qt-test.log)与 U6 `_2` [文库功能日志](ui-redesign/logs/u7-277-u6-library-navigation-qt-test.log)时各 3 Pass、0 Fail、0 Skip，验证资料打开请求指向真实文件、合同模块往返和 149 条文库列表；[截图清点](ui-redesign/logs/u7-278-library-no-capture-inventory.log)为 0 PNG。外部 PDF 阅读器未在这项测试中实际打开。此为同源码 Qt 测试加载两套真实资料目录的功能回归，不能代替从两个包内 EXE 直接抓图；用户此前已在正确 U6 `_2` 窗口确认 149 篇。

运行包仍为 `_18\START.cmd`，应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362`、manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、raster QWidget；运行状态 `unchanged:06df256915b9f083640aa9d4ba26a27f3417d362`。源码回退 `checkpoint/20261009-u7-resource-skip-audit`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步待额外视觉许可答复后抓现役同 UI 源码四形式、居间费和多地收入空态／实算图并直接贴聊天；PR 保持 Draft。

## U7 缺件入口与执行包跳过范围复核

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `548222aedf3f76529527eff7d154747f0f0b3048` / `checkpoint/20261009-u7-report-compiler-seam-package` 继续，本次文档检查点预定 `checkpoint/20261009-u7-resource-skip-audit`。按执行包 P2–P5 和现役 `_18` 资源索引做只读复核：[逐条结果](ui-redesign/U7_RESOURCE_AUDIT.md)确认结果区 8 条、年薪另 3 条资料标题在全部 1655 个索引项中没有精确同名目标；原始算税源码目录和 `_18/program` 未找到所需动画／视频文件，问卷题目与评分契约亦未在现有材料中取得。保留这些入口的缺件说明，继续按用户指示跳过不可证明的正文、动画、课程及问卷；没有改程序或生成新截图。此检查不代表原版软件没有这些内容。

运行包仍为 `_18\START.cmd`，应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362`、manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`、U6 `_2` 资料基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、raster QWidget；运行状态 `unchanged:06df256915b9f083640aa9d4ba26a27f3417d362`。源码回退 `checkpoint/20261009-u7-report-compiler-seam-package`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步等已提出的额外视觉许可答复后批量核对现役四形式、居间费及多地收入空态/实算，并直接贴聊天；PR 保持 Draft，不合并、部署或客户发布。

## U7 原版股权／注销报告编译边界完整内部候选 `_18`

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `06df256915b9f083640aa9d4ba26a27f3417d362` / `checkpoint/20261009-u7-report-compiler-seam-source` 独立打包，本文档预定检查点 `checkpoint/20261009-u7-report-compiler-seam-package`。**现在可双击测试的入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_18\START.cmd`。manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，业务 EXE SHA256 `73cfc9e501d3b4085da9e7c9760dc1e0cecfa4e9dbf9130d3f92b96918d6ef4d`，启动器 SHA256 `f73d1ac6191df15591f2c23561e313f94bd1c646d3ad7d93b6aad2a4528ec4d9`；U6 `_2` 资料/依赖基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、全局 `-ffloat-store` 且仅历史注销报告源单独 `-fno-float-store`、raster QWidget；5519 个清单文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。

[打包](ui-redesign/logs/u7-271-report-seam-package-stage.log)和[包级校验](ui-redesign/logs/u7-272-report-seam-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-report-seam-package-result.json)记录全部文件哈希、Windows Qt 健康和四份匿名合成财务/税务 HTML/PPTX 实物输出。[启动器冒烟](ui-redesign/logs/u7-273-report-seam-launcher-smoke.log)从真实 `START.cmd` 拉起包内 EXE，只结束该次新进程。源码级股权／注销报告严格对照见下一节；包级四报告生成不等于包内股权／注销报告的独立同输入对照，更不等于其它格式原版等价。`_18` 与 `_17` 的用户界面源码相同，仅修正上述报告编译边界；尚无 `_18` 或 `_17` 获准修正后截图，不能宣称逐页录屏视觉完成。生产账号、断网、干净 Windows、真实 Windows 125%/150% 仍未验。运行状态 `verified:06df256915b9f083640aa9d4ba26a27f3417d362`；源码回退 `checkpoint/20261009-u7-report-compiler-seam-source`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步取得已申请的额外视觉许可后，对现役同 UI 源码的四形式、居间费、多地收入空态/实算原生 Qt 画面抓图并直接贴聊天；PR 保持 Draft，不合并、部署或客户发布。

## U7 原版股权／注销报告编译边界源码检查点（打包前记录）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `98212eaa3b93518f2a2c3f2da674b21d3a523f01` / `checkpoint/20261009-u7-current-report-source-oracle` 继续，本源码预定检查点 `checkpoint/20261009-u7-report-compiler-seam-source`。完整业务版的全局 `-ffloat-store` 使原版注销报告少数示例的浮点转字符串路径与独立原版基线不一致；局部 qmake 编译规则只对 `historicalclosuresource.cpp` 增加 `-fno-float-store`，其它业务源码继续使用原参数。没有改税率、公式、授权、字段语义或原版模板。原版四个报告文件 SHA256 与固定来源一致；原版环境出现的 Windows native-digit 字形问题只在隔离取证辅助程序的格式化边界处理，业务代码未因此改动。

[新 Qt 测试编译](ui-redesign/logs/u7-266-seam-qt-test-build.log)和[业务版编译](ui-redesign/logs/u7-270-report-seam-business-build.log)均退出 0；业务构建日志中恰有一条 `-fno-float-store` 编译行，其余 130 条正常 C++ 编译行保留全局参数。Qt [269 组独立原版源指纹](ui-redesign/logs/u7-267-seam-report-source-oracle.log)通过；[展开 HTML／ECharts／Edge 离线浏览器检查](ui-redesign/logs/u7-268-seam-expanded-browser.log)覆盖 267 份有效报告、116 个图表，HTML 差异、选项差异、浏览器错误及外部请求均为 0；[54 场景及十页无截图回归](ui-redesign/logs/u7-269-seam-calculation-layout-regression.log) 7 Pass、0 Fail、0 Skip。所有本轮检查均设 `SYY_SKIP_CAPTURE=1`，未新增 PNG。编译出的业务 EXE SHA256 `73cfc9e501d3b4085da9e7c9760dc1e0cecfa4e9dbf9130d3f92b96918d6ef4d`，**尚未进入完整包**；上述严格等价只覆盖被测股权／注销 HTML 输入和参数，不扩张至财务、税务、PPTX 或全部业务输入。详细取证见 [U7 布局及报告证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

用户当前仍启动 `_17\START.cmd`，其应用源码 `ebd58570b888b1e18c03252f38217aae578cbf95`、manifest SHA256 `e48e3daadbf6b4d12d344e345bdf268a3494d9cf927ed77949b6b0f97719bdc0`、U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW Release、raster QWidget；新源码运行状态 `pending:checkpoint/20261009-u7-report-compiler-seam-source`。源码回退 `checkpoint/20261009-u7-current-report-source-oracle`，运行回退 `_17` 或 U6 `_2` **整目录**。下一步独立打包并核对 `_18` 的资源清单、Windows Qt 启动及四份匿名合成财税输出；`_17` 额外视觉截图许可仍待答复，PR 保持 Draft。

## U7 `_17` 包股权／注销报告原版指纹复核

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `a84e892495e99eb41983ba217eae6d2118d2c4b7` 继续，本次证据检查点为 `checkpoint/20261009-u7-current-report-source-oracle`；应用与完整包不变，仍用下节 `_17`，运行源码 `ebd58570b888b1e18c03252f38217aae578cbf95`、manifest SHA256 `e48e3daadbf6b4d12d344e345bdf268a3494d9cf927ed77949b6b0f97719bdc0`。与该应用源码一起编译的 Windows Qt 测试程序，在 `SYY_SKIP_CAPTURE=1` 下复跑独立原版 [269 组股权／注销报告源指纹](ui-redesign/logs/u7-245-current-report-source-oracle.log)：3 Pass、0 Fail、0 Skip；269 份图表/展开数据 JSON 与 267 份实际计算报告 HTML 已在 `build/smart-tax-test/report-oracle-output/` 生成。基准输入 `cases.json` SHA256 `7aa79f5f48b7573f2f2d0a226c7955036d4f8b1cbd330636ae6c61ac6d4f8`，独立原版指纹 `oracle.json` SHA256 `dbac1d52825bfafe6598289ad19927e123202495e6f88f84418d304f91e6361f`，测试 EXE SHA256 `5895235aeaa341390b39e75ec56131fce3dd751c103b2c37965a8bfcdd0c15e7`。该槽比较原模板正文及图表程序哈希；**未**完成展开 HTML/图表选项逐值、浏览器渲染或其它报告类型的严格等价。当前工作树无 `build/smart-tax-reports/original-output/`、Playwright 和 Acorn 本地依赖，故没有运行会额外抓图的浏览器检查器。`_17` 原生界面视觉许可仍待答复；源码回退 `checkpoint/20261009-u7-multisource-height-package`，运行回退 `_16` 或 U6 `_2` 整目录。下一步获准后抓 `_17` 四形式、居间费及多地收入原生空态/实算图，直接贴聊天。

## U7 多地收入按钮布局独立完整内部候选 `_17`

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从已编译与回归的应用源码 `ebd58570b888b1e18c03252f38217aae578cbf95` / `checkpoint/20261009-u7-multisource-height-source` 独立打包，本文档预定检查点 `checkpoint/20261009-u7-multisource-height-package`。**当前可双击测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_17\START.cmd`。manifest SHA256 `e48e3daadbf6b4d12d344e345bdf268a3494d9cf927ed77949b6b0f97719bdc0`，业务 EXE SHA256 `52545f5e71df92f754b73bba05cb3bbb4631ad20652baf708a4e035d8b94a3fb`，启动器 SHA256 `f73d1ac6191df15591f2c23561e313f94bd1c646d3ad7d93b6aad2a4528ec4d9`；U6 `_2` 资料/依赖基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5519 个清单文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[打包](ui-redesign/logs/u7-242-multisource-package-stage.log)与[包级验证](ui-redesign/logs/u7-243-multisource-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-multisource-package-result.json)记录逐件哈希、Windows Qt 启动及匿名合成财务/税务 HTML/PPTX 四份文件输出。[启动器冒烟](ui-redesign/logs/u7-244-multisource-launcher-smoke.log)实际用 `START.cmd` 启动包内 EXE，且只结束该次测试进程。匿名工作簿由 `tests/u4-financial-fixture.py` 生成，SHA256 `fb6ec7313d4f9266489a67828afc06f3eba96b096dfd04e276bdfd7e6dc288b8`。

`_17` 包含下节多地收入按钮纵坐标修正，100%/Qt 1.5 十页与 Qt 1.5 的 54 场景无截图原生回归已在同应用源码通过。四报告产物检查**不等于**原版同输入同参数严格等价；尚无 `_17` 获准新截图，真实 Windows 高 DPI、生产账号、断网和干净 Windows 未验。运行状态 `verified:ebd58570b888b1e18c03252f38217aae578cbf95`；源码回退 `checkpoint/20261009-u7-multisource-height-source`，运行回退 `_16` 或 U6 `_2` **整目录**。下一步等视觉核验许可后对 `_17` 四形式、居间费与多地收入原生画面批量抓图并直接贴聊天，PR 保持 Draft，不合并、部署或客户发布。

## U7 多地收入按钮纵坐标修正源码候选（待独立打包）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `7f51fd9aab81bd8c6ea2ab451acfe0cd13bb50e3` / `checkpoint/20261009-u7-qt-scale-targeted` 继续，本源码预定检查点 `checkpoint/20261009-u7-multisource-height-source`。既有十页原生 Qt 回归增加 `SYY_SKIP_CAPTURE=1` 路径，默认截图行为不变；在 Qt 缩放因子 1.5 下首先发现多地收入测算按钮 y=421，原帧约 y=439，超过原测试 ±10 容差。最小字段组高度调至 226 后，100% 按钮 y=435、1.5 下 y=432，结果框 y=484 均不变。[失败与修正后日志](ui-redesign/U7_LAYOUT_EVIDENCE.md)记录实际坐标；[Qt 编译](ui-redesign/logs/u7-236-multisource-final-qt-build.log)退出 0，100% 与 1.5 的十页同屏/实算/结果渐显各 3 Pass、0 Fail，1.5 下 54 场景实算零滚动亦 3 Pass、0 Fail、55 个合成 HTML、0 PNG。[业务版编译](ui-redesign/logs/u7-240-multisource-business-build.log)退出 0，EXE SHA256 `52545f5e71df92f754b73bba05cb3bbb4631ad20652baf708a4e035d8b94a3fb`。没有改字段值、计算引擎、税率、授权或报告正文。Qt 缩放覆盖参数仍不能代替真实 Windows 125%/150% 显示设置或获准截图视觉验收。

当前**完整可启动包仍是** `_16\START.cmd`，manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`，打包源码 `8e1cff29d84b94068ad748e3a7d5a17fc39555db`、业务 EXE 源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。新源码运行状态 `pending:checkpoint/20261009-u7-multisource-height-source`，源码回退 `checkpoint/20261009-u7-qt-scale-targeted`，运行回退 U6 `_2` 整目录。下一步从本源码检查点独立打包 `_17` 并运行包级验证；新原生截图仍须获准，PR 保持 Draft。

## U7 两个对照页在 Qt 缩放因子下的定向回归

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `71089e67321d77e994491bb564020615285bfc39` / `checkpoint/20261009-u7-qt-scale-probe` 继续，本次文档检查点预定为 `checkpoint/20261009-u7-qt-scale-targeted`。使用该检查点已构建的 Windows Qt 测试 EXE，在 `QT_SCALE_FACTOR=1.25` 和 `1.5` 下分别执行 `recordingComparisonGeometry`、`recordingIncomeFormsSocialOption`、`recordingIntermediaryOriginalDefaults`，不设 `SYY_CAPTURE`。[1.25 日志](ui-redesign/logs/u7-233-qt-scale-125-targeted.log)和[1.5 日志](ui-redesign/logs/u7-234-qt-scale-150-targeted.log)各为 5 Pass、0 Fail，目录均 0 PNG；断言覆盖四形式/居间费的字段原文和单位、默认值、选项、关键输入文字宽度、蓝框几何、实算与零滚动。这比上一检查点的 54 场景结构回归更具体，但依然是 Qt 覆盖参数和非截图断言，不能证明真实 Windows 显示缩放或录屏视觉完全一致。

业务运行包仍为 `_16\START.cmd`，manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`；打包源码 `8e1cff29d84b94068ad748e3a7d5a17fc39555db`、业务 EXE 源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。运行状态 `unchanged:8e1cff29d84b94068ad748e3a7d5a17fc39555db`；源码回退 `checkpoint/20261009-u7-qt-scale-probe`，运行回退 U6 `_2` 整目录。下一步仍是获准后直接贴当前四形式/居间费原生 Qt 画面，并在真实 Windows 高 DPI 环境核对；PR 保持 Draft。

## U7 Qt 缩放因子无截图回归与真实 DPI 边界

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `bbca968cb885d7acc6737fed360a2190571404f7` / `checkpoint/20261009-u7-current-54-no-capture` 继续，本检查点预定为 `checkpoint/20261009-u7-qt-scale-probe`。只在既有 54 场景无截图 Qt 测试中记录屏幕逻辑 DPI、像素比例、窗口字体高度与可用屏幕；[构建](ui-redesign/logs/u7-227-qt-scale-probe-build.log)退出 0。[100%](ui-redesign/logs/u7-228-qt-scale-100-no-capture.log)、[Qt 缩放因子 1.25](ui-redesign/logs/u7-229-qt-scale-125-no-capture.log)和[1.5](ui-redesign/logs/u7-230-qt-scale-150-no-capture.log)各自 3 Pass、0 Fail；[清点](ui-redesign/logs/u7-231-qt-scale-no-capture-inventory.log)显示每轮 54 个场景、55 个合成 HTML、0 张 PNG。1.25/1.5 的像素比例确实改变，而逻辑 DPI 仍为 96。另以 `QT_FONT_DPI=144` [运行](ui-redesign/logs/u7-232-qt-font-dpi-144-no-capture.log)同样通过，但探针显示逻辑 DPI、像素比例和字体高度与 100% 相同，**该环境变量在此进程未形成有效字体 DPI 测试**。这些结果只证明当前源码在所述 Qt 覆盖参数下的实算及被测可见区域零滚动；仍须在真实 Windows 125%/150% 显示设置下核对文字裁切和原帧布局，也须等待额外自动视觉核验许可。

运行包保持 `_16\START.cmd`，manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`；打包源码 `8e1cff29d84b94068ad748e3a7d5a17fc39555db`，业务 EXE 源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。运行状态 `unchanged:8e1cff29d84b94068ad748e3a7d5a17fc39555db`；源码回退 `checkpoint/20261009-u7-current-54-no-capture`，运行回退 U6 `_2` 整目录。下一步获准后抓当前 Qt 四形式/居间费空态与实算图直接贴聊天，同时安排真实 Windows 高 DPI 环境验收；PR 保持 Draft。

## 当前 54 场景无截图 Qt 同屏与实算回归

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `b7ad5c2fb9def0b0ebc715494ec999acbc451a83` / `checkpoint/20261009-u7-status-handoff` 继续，本检查点预定为 `checkpoint/20261009-u7-current-54-no-capture`。只给既有 `uiLifecycleAndCapture` 回归增加 `SYY_SKIP_CAPTURE=1` 路径，默认截图行为保持原状；此次运行设置该变量，**没有调用截图保存**。[Qt 构建](ui-redesign/logs/u7-224-current-54-no-capture-qt-build.log)退出 0；[原生 Qt 回归](ui-redesign/logs/u7-225-current-54-no-capture-qt-test.log) 3 Pass、0 Fail，唯一业务测试槽逐一打开 54 场景、填入合成输入、调用原引擎、保存结果并检查可见滚动区；[输出清点](ui-redesign/logs/u7-226-current-54-no-capture-inventory.log)确认 54 个不同场景、55 个合成 HTML、0 张 PNG。此证据补强**当前源码**的 1248×828 同屏、零滚动与实算，不证明与录屏逐页原样一致，也不替代 125%/150% DPI 或严格报告同输入等价。

运行包未变：仍使用 `_16\START.cmd`，manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`，打包源码 `8e1cff29d84b94068ad748e3a7d5a17fc39555db`、业务 EXE 源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。运行状态 `unchanged:8e1cff29d84b94068ad748e3a7d5a17fc39555db`，源码回退 `checkpoint/20261009-u7-status-handoff`，运行回退 U6 `_2` **整目录**。下一步仍须等额外自动视觉核验许可，获准后抓同源 Qt 四形式/居间费空态与实算；PR 保持 Draft，不合并、部署或客户发布。

## U7/U6 现役事实交接（文档检查点）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `89f7abfee12a97bd97f1c4c288bfa73749f90d9f` / `checkpoint/20261009-u7-internal-launcher-package` 继续，本次文档检查点预定为 `checkpoint/20261009-u7-status-handoff`；仅新增[一页现役状态](ui-redesign/U7_STATUS.md)，并为历史日志加现役指针，不更改程序、资料或用户包。运行状态 `unchanged:8e1cff29d84b94068ad748e3a7d5a17fc39555db`：仍用 `_16\START.cmd`，manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。状态页的 11 个相对链接、根规则引用和当前包入口已核对；历史 `_13`—`_15` 文档中的无效启动路径已标明为当时错误。源码回退 `checkpoint/20261009-u7-internal-launcher-package`，运行回退 U6 `_2` **整目录**。下一步等用户答复本轮额外视觉核验许可，获准后对与 `_16` 同应用源码的 Qt 空态/实算图作原帧对照；未获准前继续非截图核对。PR 保持 Draft，不合并、部署或客户发布。

## U7 带已验启动器的独立完整内部候选 `_16`

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从打包源码 `8e1cff29d84b94068ad748e3a7d5a17fc39555db` / `checkpoint/20261009-u7-internal-launcher-source` 独立打包，包中业务 EXE 对应已验应用源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`，本文档预定检查点 `checkpoint/20261009-u7-internal-launcher-package`。**当前可双击测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_16\START.cmd`。manifest SHA256 `661c39fa398f60b85c129b8bbfaec974c7e4a9c2e1b93b3fcb57f77b3e3323ee`，业务 EXE SHA256 `cc71044542ae3e031be51c494ec4da67fbca01ffd095be1bbfe968e67519372a`，启动器 SHA256 `f73d1ac6191df15591f2c23561e313f94bd1c646d3ad7d93b6aad2a4528ec4d9`，U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5519 个文件含清单内启动器、149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[打包](ui-redesign/logs/u7-221-launcher-package-stage.log)和[包级验证](ui-redesign/logs/u7-222-launcher-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-launcher-package-result.json)记录全部哈希、Windows Qt 启动及四份匿名合成财报财务/税务 HTML/PPTX 通过。[真实启动器冒烟](ui-redesign/logs/u7-223-launcher-smoke.log)另以 `START.cmd` 启动包内 EXE，确认出现且只结束该次新进程。

`_16` 修复 `_13`—`_15` 根目录启动器遗漏，业务 UI 和 EXE 与 `_15` 完全相同，包含居间费原帧文字/单位、原程序缺省输入及四形式文字宽度修正。原生 Windows Qt [无截图回归](ui-redesign/logs/u7-216-intermediary-units-qt-tests.log) 8 Pass、0 Fail；**`_16` 没有获准修正后原生截图**，最近获准四图是 `_12` 旧源码，不能称逐页视觉完成。其它场景按钮/排版、8 条资料原文、严格报告同输入等价、125%/150% DPI、生产账号、断网及干净 Windows 未验；P2/P4/P5 缺媒体或契约暂跳过。源码回退 `checkpoint/20261009-u7-internal-launcher-source`，运行回退 U6 `_2` **整目录**；`_15` 可直接运行其 `program/caishui-ui-shell.exe`，但没有根目录启动器。下一步在新的视觉许可下对与 `_16` 同应用源码的 Qt 空态/实算页面抓图对照；PR 保持 Draft，不合并、部署或客户发布。

## U7 内部包启动器遗漏修正源码候选（待独立打包）

2026-10-09，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0cf90398995745d89b9f3bb906959d430bd9f6d6` / `checkpoint/20261008-u7-intermediary-original-units-package` 继续，本源码预定检查点 `checkpoint/20261009-u7-internal-launcher-source`。核对实际 `_15` 目录发现 **`START.cmd` 缺失**：原打包脚本只取 manifest 的 `program/` 文件，原 U6 `_2` 根目录启动器不在该清单；因此上节写的 `_15\START.cmd` 实际不存在，`_14`、`_13` 同样缺失。此前 5518 哈希、Windows Qt 直接执行健康检查与四份报告仍成立，但不能证明用户能按文档双击启动。现让打包脚本生成确定内容的根目录启动器并将其 SHA256 纳入新清单，验证脚本要求该文件在清单中且只启动包内 Qt EXE。Python 语法检查退出 0；[旧 `_15` 包负例](ui-redesign/logs/u7-220-launcher-old-package-rejection.log)被新校验明确拒绝。

最新**直接可执行**的业务程序为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_15\program\caishui-ui-shell.exe`，但 `_15` 根目录双击入口无效；有已核实 `START.cmd` 的完整回退包是 U6 `_2`，其 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。`_15` manifest SHA256 `2af849ad582079d5594829216e750efe4378d95106d9f1210427a2798fdb0c9d`，包内源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3`、EXE SHA256 `cc71044542ae3e031be51c494ec4da67fbca01ffd095be1bbfe968e67519372a`；新运行状态 `pending:checkpoint/20261009-u7-internal-launcher-source`。下一步制作并验证 `_16` 完整候选，再更新真实启动入口；源码回退 `checkpoint/20261008-u7-intermediary-original-units-package`，运行回退 U6 `_2` **整目录**。最近获准截图仍为 `_12` 旧源码，后续自动视觉核验须另获 impeccable 许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 居间费原帧文字与单位独立完整内部候选 `_15`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `cd560a639887e71b0e8eaec4646420ef3fe123d3` / `checkpoint/20261008-u7-intermediary-original-units-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-intermediary-original-units-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_15\START.cmd`。manifest SHA256 `2af849ad582079d5594829216e750efe4378d95106d9f1210427a2798fdb0c9d`，业务 EXE SHA256 `cc71044542ae3e031be51c494ec4da67fbca01ffd095be1bbfe968e67519372a`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 个文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-217-intermediary-units-business-build.log)、[打包](ui-redesign/logs/u7-218-intermediary-units-package-stage.log)和[包级验证](ui-redesign/logs/u7-219-intermediary-units-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-intermediary-units-package-result.json)记录全部清单哈希、Windows Qt 启动和同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_15` 纳入居间费页面原帧标题单位、六处字段独立单位及长成本字段原文，并包含 `_14` 原程序缺省输入和 `_13` 四形式文字宽度修正。原生 Windows Qt [无截图回归](ui-redesign/logs/u7-216-intermediary-units-qt-tests.log) 8 Pass、0 Fail，验证标题/标签/单位、卡内控件边界、默认数字完整可见、两页零滚动、居间费/四形式实算及 54 场景契约。**`_15` 没有获准修正后原生截图**；最近获准四图为 `_12` 旧状态，因此视觉逐页一致性仍未验收。其它场景排版/按钮、8 条资料原文、严格原版报告同输入等价、125%/150% DPI、生产账号、断网及干净 Windows 开放；P2/P4/P5 缺媒体或契约暂跳过。源码回退 `checkpoint/20261008-u7-intermediary-original-units-source`，运行回退 `_14` 或 U6 `_2` **整目录**。下一步在新的视觉许可下对 `_15` 原生空态/实算截图和原帧复核，再按缺口修正；PR 保持 Draft，不合并、部署或客户发布。

## U7 居间费原帧字段名称与独立单位源码候选（待独立打包）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `8411c349a53738c837ec3c1fc269d3ea00b78801` / `checkpoint/20261008-u7-intermediary-original-defaults-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-intermediary-original-units-source`。对照原录屏 `build/recording-reference/full-140.png` 和原 `qjjfdlg.cpp`（SHA256 `2bc8cf9d15e0cd9143f7546f4a7f5e777bcbde5d69ad3904b5aef6ace942d6d6`），补回居间费页面标题“单位：元”、卡片字段原文“个税免税额度”“一年能取得的有效成本费用”以及六处 `%`、`元/月`、`元` 独立单位；原有输入、帮助、计算和报告入口保留。针对长标签调整卡头同排宽度，没有修改公式、税率、授权、字段值或业务口径。[Qt 构建](ui-redesign/logs/u7-215-intermediary-units-qt-build.log)、[业务构建](ui-redesign/logs/u7-217-intermediary-units-business-build.log)退出 0；[Windows Qt 非截图回归](ui-redesign/logs/u7-216-intermediary-units-qt-tests.log) 8 Pass、0 Fail，验证原文与单位、输入及单位均在卡内、两页零滚动、居间费/四形式实算和 54 场景契约。业务 EXE SHA256 `cc71044542ae3e031be51c494ec4da67fbca01ffd095be1bbfe968e67519372a`。impeccable 静态探测有 1 条警告、16 条建议，均位于本次未改动的旧行；没有新增截图。

最新完整可测试包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_14\START.cmd`，包内旧源码 `5a95f32808a84df854f454294680ba088cd4de79`、manifest SHA256 `a56f27b673b769ee282223aed346064b8bddfa4d0c3dead144520987fc138925`；U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-intermediary-original-units-source`；下一步独立打包和包级验证。源码回退 `checkpoint/20261008-u7-intermediary-original-defaults-package`，运行回退 `_14` 或 U6 `_2` **整目录**。获准的最近原生四图仍是 `_12` 旧状态；新自动截图须再获 impeccable 许可。其它场景逐页原帧对齐、8 条资料原文、严格报告等价、DPI/生产环境仍开放；P2/P4/P5 缺资源暂跳过。PR 保持 Draft，不合并、部署或客户发布。

## U7 居间费原程序缺省输入独立完整内部候选 `_14`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `5a95f32808a84df854f454294680ba088cd4de79` / `checkpoint/20261008-u7-intermediary-original-defaults-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-intermediary-original-defaults-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_14\START.cmd`。manifest SHA256 `a56f27b673b769ee282223aed346064b8bddfa4d0c3dead144520987fc138925`，业务 EXE SHA256 `c62c9cad84ea7ef45d9f5feef9c524839615f282a48fe03293ba34f7db3df0d9`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 个文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-212-intermediary-defaults-business-build.log)、[打包](ui-redesign/logs/u7-213-intermediary-defaults-package-stage.log)和[包级验证](ui-redesign/logs/u7-214-intermediary-defaults-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-intermediary-defaults-package-result.json)记录全部清单哈希、Windows Qt 启动及同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_14` 恢复居间费原程序初次进入的收入空白、社保方式第一项、月免税额 `20000.00`，同时保留 `_13` 四形式输入宽度修复。原生 Windows Qt [无截图回归](ui-redesign/logs/u7-211-intermediary-defaults-qt-tests.log) 8 Pass、0 Fail，验证空收入不计算、录入后实算、更改免税额失效重算、切页保留、默认数字全文容纳、两页零滚动及 54 场景契约。**`_14` 没有获准修正后截图**，最近获准四图为 `_12` 旧状态；不能称视觉完全验收。居间费部分原帧单位后缀、其它场景逐页布局/按钮、8 条资料原文仍开放；严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验；P2/P4/P5 缺媒体或契约暂跳过。源码回退 `checkpoint/20261008-u7-intermediary-original-defaults-source`，运行回退 `_13` 或 U6 `_2` **整目录**。下一步逐项核对居间费原帧单位与文字，修正后原生自动截图须再获 impeccable 许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 居间费原程序缺省输入源码候选（待独立打包）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `4947a8a570ed18e84222e826f6b6da6567a11f6e` / `checkpoint/20261008-u7-exempt-input-width-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-intermediary-original-defaults-source`。居间费首次进入时改为收入空白、社保方式第一项、月免税额 `20000.00`，对应原程序缺省配置和执行规格；用户填入收入后仍调用原计算引擎，改值会使旧结果失效。没有修改公式、税率、授权和字段语义。[Qt 构建](ui-redesign/logs/u7-210-intermediary-defaults-qt-build.log)、[业务构建](ui-redesign/logs/u7-212-intermediary-defaults-business-build.log)退出 0；[原生 Windows Qt 非截图回归](ui-redesign/logs/u7-211-intermediary-defaults-qt-tests.log) 8 Pass、0 Fail，涵盖缺省输入及文本宽度、空收入不计算、录入后实算、改值重新计算、切页保留、两页零滚动、资料入口及 54 场景契约。业务 EXE SHA256 `c62c9cad84ea7ef45d9f5feef9c524839615f282a48fe03293ba34f7db3df0d9`。

最新完整可测试包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_13\START.cmd`，包内旧源码 `edc309f9e10f9a36d88a32b075a5fe177704a929`、manifest SHA256 `c762526e6af853c56bff7d3f1ce4dba212c63126c1a995fb4b1b061d3883c019`；U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-intermediary-original-defaults-source`，须独立打包和包级验收。源码回退 `checkpoint/20261008-u7-exempt-input-width-package`，运行回退 `_13` 或 U6 `_2` **整目录**。下一步制作并校验 `_14` 内部候选；`_12` 是最新获准原生截图，`_13` 和本源码没有修正后截图，后续自动视觉核验须重新取得 impeccable 许可。逐页原帧文字、单位和按钮、8 条资料原文、严格报告同输入等价、125%/150% DPI、生产账号及干净 Windows 仍开放；P2/P4/P5 缺资源暂跳过。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式月免税额输入宽度独立完整内部候选 `_13`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `edc309f9e10f9a36d88a32b075a5fe177704a929` / `checkpoint/20261008-u7-exempt-input-width-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-exempt-input-width-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_13\START.cmd`。manifest SHA256 `c762526e6af853c56bff7d3f1ce4dba212c63126c1a995fb4b1b061d3883c019`，业务 EXE SHA256 `b99b253b3fd3f6781bf75a12d0883dec2a4f4e9a51f8d98e9d8a14cd944e8c96`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 个文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-207-exempt-width-business-build.log)、[打包](ui-redesign/logs/u7-208-exempt-width-package-stage.log)和[包级验证](ui-redesign/logs/u7-209-exempt-width-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-exempt-width-package-result.json)记录全部清单哈希、Windows Qt 启动及同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_13` 修复 `_12` 截图暴露的四形式 `20000.00` 输入文字裁切，将原帮助按钮移到卡片标题旁，仍能查看帮助；没有改变字段值、计算请求、公式、税率、授权或报告正文。[源码非截图回归](ui-redesign/logs/u7-206-exempt-width-qt-tests.log) 6 Pass、0 Fail，确认默认全文所需宽度、帮助按钮位置、两页零滚动和 54 场景契约。**`_13` 尚无获准修正后原生截图**；[`_12` 四图](ui-redesign/U7_LAYOUT_EVIDENCE.md)是裁切前画面。居间费默认月免税额仍与原源码不符，部分原帧单位后缀缺失；其它逐页差异及 8 条资料原文开放。严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验；P2/P4/P5 缺媒体或契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-exempt-input-width-source`，运行回退 `_12` 或 U6 `_2` **整目录**。下一步单独校正居间费缺省输入并回归；修正后自动截图须再获 impeccable 许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式月免税额裁切修正源码候选（待独立打包）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `69293fbd29be75775e763f4ddd3918fa867e2d17` / `checkpoint/20261008-u7-u12-approved-visual` 继续，本源码预定检查点 `checkpoint/20261008-u7-exempt-input-width-source`。获准 `_12` 原生截图揭示四形式核定个体户“个税免税额度”默认 `20000.00` 在输入框只显示“000.00”。现将它原有的帮助按钮移到该结果卡标题旁，保留按钮和帮助锚点，释放输入框宽度；字段值、请求单位、公式、税率、授权和报告输出不变。[Qt 编译](ui-redesign/logs/u7-205-exempt-width-qt-build.log)、[业务编译](ui-redesign/logs/u7-207-exempt-width-business-build.log)退出 0；[非截图 Qt 测试](ui-redesign/logs/u7-206-exempt-width-qt-tests.log) 6 Pass、0 Fail，断言 `20000.00` 文本所需宽度、帮助按钮可见且位于卡头、两页零滚动、四/六卡实算与 54 场景契约。

最新完整可测试包仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_12\START.cmd`，包内旧源码 `56e5783290e23c812341d6e52c525053a8d20f96`，manifest SHA256 `3f1d50929eae4529ff4de46ebd4f54cec0a76e21cf3b37e17411e2444af5cad1`，U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-exempt-input-width-source`，业务 EXE SHA256 `b99b253b3fd3f6781bf75a12d0883dec2a4f4e9a51f8d98e9d8a14cd944e8c96`；尚未独立打包或获准新截图。源码回退 `checkpoint/20261008-u7-u12-approved-visual`，运行回退 `_12` 或 U6 `_2` **整目录**。下一步独立打包验证，再单独校正居间费原源码确认的缺省月免税额；修正后自动视觉轮次须再获 impeccable 许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 `_12` 获准原生画面对照（运行包不变）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `36927d896e33010c19bc5df3401677287a689823` / `checkpoint/20261008-u7-fourforms-unit-report-package` 继续，本证据文档预定检查点 `checkpoint/20261008-u7-u12-approved-visual`。用户批准的一轮 `_12` 四形式与居间费空态/实算原生 Qt 截图已一次批量完成，[日志](ui-redesign/logs/u7-204-approved-u12-visual.log) 3 Pass、0 Fail，1248×828 / 96 DPI；[四图及原帧对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴在聊天。截图来自与 `_12` 包同源码的 Qt 测试程序，**不是从包内 EXE 直接抓取**。四形式七处单位和原版复选框可见，额外报告链接不再挤进底部资料行，四形式/居间费结果区、表单及整页零滚动；但四形式默认月免税额度输入文字受宽度裁切，仅显“000.00”，原值为 20000.00。居间费默认月免税额度显示 0.00，而原 `qjjfdlg.cpp::ReadIni` 缺省配置时写入 20000；部分原帧单位仍未显示。故 `_12` 不可宣称两页视觉完全验收。

最新完整包仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_12\START.cmd`，包内源码 `56e5783290e23c812341d6e52c525053a8d20f96`，manifest SHA256 `3f1d50929eae4529ff4de46ebd4f54cec0a76e21cf3b37e17411e2444af5cad1`；U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。本次没有修改可执行文件，运行状态 `unchanged:56e5783290e23c812341d6e52c525053a8d20f96`。源码和运行回退分别为 `checkpoint/20261008-u7-fourforms-unit-report-package` 与 `_11` 或 U6 `_2` **整目录**。下一步修复输入裁切并按原源码校正居间费默认值，再单独构建/验包；本轮视觉许可已用完，修正后自动抓图须另获 impeccable 许可。严格报告等价、125%/150% DPI、生产账号、干净 Windows 和全场景逐页视觉仍未验；PR 保持 Draft，不合并或客户发布。

## U7 四形式原版单位与报告入口独立完整内部候选 `_12`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `56e5783290e23c812341d6e52c525053a8d20f96` / `checkpoint/20261008-u7-fourforms-unit-report-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-fourforms-unit-report-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_12\START.cmd`。manifest SHA256 `3f1d50929eae4529ff4de46ebd4f54cec0a76e21cf3b37e17411e2444af5cad1`，业务 EXE SHA256 `b6c4d2a498fee9be3e61aee1acd92dfdb2f071925a9ddbb0604d3b32073d0009`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 个文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-201-original-units-business-build.log)、[打包](ui-redesign/logs/u7-202-original-units-package-stage.log)和[包级验证](ui-redesign/logs/u7-203-original-units-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-original-units-package-result.json)记录全部清单哈希、Windows Qt 启动及同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_12` 恢复四形式七处独立输入单位，不再把本页原源码没有的可见“打开完整报告”链接放到底部资料行；完整 HTML 仍通过结果区右键菜单在独立浏览器打开，居间费原版报告按钮保留。计算请求数值、公式、税率、授权和报告正文不变。[源码非截图 Qt 回归](ui-redesign/logs/u7-200-original-units-qt-tests.log) 6 Pass、0 Fail，含单位与输入框相对位置、报告入口、两页零滚动和 54 场景契约。**`_12` 尚无获准原生截图**；[`_8` 四图](ui-redesign/U7_LAYOUT_EVIDENCE.md)属于旧字段、旧复选框和旧报告链接，不能用于 `_12` 视觉验收。其他场景单位/按钮逐页对齐及 8 条资料原文仍开放；严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验。P2/P4/P5 缺媒体或真实契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-fourforms-unit-report-source`，运行回退 `_11` 或 U6 `_2` **整目录**。下一步核对居间费报告入口和其它场景单位/按钮；如需 `_12` 自动原生截图，须依据 impeccable 技能另获用户许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式原版输入单位与报告入口源码候选（待独立打包）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `52708aea0d556ca1dfe951a7f82305b5f112c69b` / `checkpoint/20261008-u7-fourforms-social-checkbox-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-fourforms-unit-report-source`。原录屏 `full-028.png` 将四形式 `gross/social/fund/special` 的“元”、核定税率的“%”、月免税额度的“元/月”、查账成本的“元”放在各输入框右侧；现恢复这七个独立可见单位，仅调整 Qt 输入行间距和月免税额度单元格宽度，不改数值或请求单位。原 `qgsdbcsdlg.cpp`（SHA256 `10aa8299ceb3ecb9d901c800e52b3973291748f1c04250783b1c62878220ae8f`）的四形式页面只有测算和清空按钮，故实算后不再往底部原四条资料行追加可见“打开完整报告”；原 Qt 完整 HTML 仍可通过结果框右键菜单在独立浏览器打开，报告正文与保存逻辑不变。居间费原 `qjjfdlg.cpp` 的实算后报告按钮保持可见。

[Qt 编译](ui-redesign/logs/u7-199-original-units-qt-build.log)和[业务编译](ui-redesign/logs/u7-201-original-units-business-build.log)退出 0；[非截图 Qt 回归](ui-redesign/logs/u7-200-original-units-qt-tests.log) 6 Pass、0 Fail，检查单位文本与输入框相对位置、底部报告按钮可见性与右键入口、两页零滚动、四/六卡实算、54 场景契约及计算样例。**最新完整可测试包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_11\START.cmd`，包内旧源码 `55d83c5c2f9dfb18b14cc69cf6604777e0734379`，manifest SHA256 `79e5d061fbf98f41157bc538774f222345ca0565ee84d2523a7b9495d4197d37`，U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-fourforms-unit-report-source`，业务 EXE SHA256 `b6c4d2a498fee9be3e61aee1acd92dfdb2f071925a9ddbb0604d3b32073d0009`；未独立打包或获准新截图。源码回退 `checkpoint/20261008-u7-fourforms-social-checkbox-package`，运行回退 `_11` 或 U6 `_2` **整目录**。下一步制作并验证 `_12`；后续逐页核对居间费结果单位和其余按钮位置。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式原版复选框独立完整内部候选 `_11`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `55d83c5c2f9dfb18b14cc69cf6604777e0734379` / `checkpoint/20261008-u7-fourforms-social-checkbox-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-fourforms-social-checkbox-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_11\START.cmd`。manifest SHA256 `79e5d061fbf98f41157bc538774f222345ca0565ee84d2523a7b9495d4197d37`，业务 EXE SHA256 `3f41de87b9a6c944dc8b18bcab3c2627a69001923130e83686cd492ee86714a0`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 个文件含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-196-fourforms-social-checkbox-business-build.log)、[打包](ui-redesign/logs/u7-197-fourforms-social-checkbox-package-stage.log)和[包级验证](ui-redesign/logs/u7-198-fourforms-social-checkbox-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-fourforms-social-checkbox-package-result.json)记录全部清单哈希、Windows Qt 启动及同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_11` 包含四形式第一卡原版单位社保复选框及原版缺省未选中，沿用 `extraSocial` 0/1；与 `_10` 的默认选中相比，默认计算结果会变化，公式、税率、授权及两种取值语义未改。[源码非截图回归](ui-redesign/logs/u7-195-fourforms-social-checkbox-tests.log) 6 Pass、0 Fail，含两种原引擎实算、切页状态、四形式/居间费零滚动和 54 场景契约。**`_11` 尚无获准原生截图**；[`_8` 四图](ui-redesign/U7_LAYOUT_EVIDENCE.md)属于旧控件与旧标签，不能用于宣称 `_11` 视觉验收。原帧独立金额单位、实算完整报告位置、其余场景逐页对齐、8 条资料原文仍开放；严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验。P2/P4/P5 缺媒体或真实契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-fourforms-social-checkbox-source`，运行回退 `_10` 或 U6 `_2` **整目录**。下一步核对原版单位与报告入口，再经用户批准的视觉轮次核对 `_11` 原生画面；PR 保持 Draft，不合并、部署或客户分发。

## U7 四形式单位社保选项源码候选（待独立打包）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `ed7f6c134aea348bfa2186e401d1a1131b7fabb2` / `checkpoint/20261008-u7-fourforms-original-label-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-fourforms-social-checkbox-source`。对照原 `qgsdbcsdlg.cpp`（SHA256 `10aa8299ceb3ecb9d901c800e52b3973291748f1c04250783b1c62878220ae8f`）的复选框、缺省未选中及 `CalcGZ` 分支，把四形式第一卡单位社保选项恢复为原文“单位额外还承担社保公积金单位方面的费用”的可见复选框；它仍映射原 `extraSocial` 0/1 请求字段。默认值从先前 Qt 的 1 恢复为原程序缺省 0，故**默认输入与默认计算结果会随之变化**；未改字段两种取值的含义、公式、税率、授权或报告正文。

[Qt 编译](ui-redesign/logs/u7-194-fourforms-social-checkbox-qt-build.log)、[业务编译](ui-redesign/logs/u7-196-fourforms-social-checkbox-business-build.log)退出 0；[非截图 Qt 回归](ui-redesign/logs/u7-195-fourforms-social-checkbox-tests.log) 6 Pass、0 Fail，核对缺省未选中、两种选择均走原引擎得不同实算结果、修改后结果失效、切页恢复、四形式与居间费零滚动、54 场景契约和计算样例。**最新完整可测试包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_10\START.cmd`，包内旧源码 `3007c3c1d5b9e35c37e85f2ebec935d0fb2fd250`，manifest SHA256 `9607ccec2240bd0dc2584a96e1ac5441dd3722f65e65e0a2db866bde78967660`；U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-fourforms-social-checkbox-source`；尚未独立打包或获准抓新图。源码回退 `checkpoint/20261008-u7-fourforms-original-label-package`，运行回退 `_10` 或 U6 `_2` **整目录**。下一步制作并验证 `_11`，继续核对独立单位标签和完整报告入口；新自动截图须依据 impeccable 技能另获许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式原名独立完整内部候选 `_10`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从应用源码 `3007c3c1d5b9e35c37e85f2ebec935d0fb2fd250` / `checkpoint/20261008-u7-fourforms-original-label-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-fourforms-original-label-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_10\START.cmd`。manifest SHA256 `9607ccec2240bd0dc2584a96e1ac5441dd3722f65e65e0a2db866bde78967660`，业务 EXE SHA256 `65873d70e10b9604b36378dfe7075a54f457b82b6f958a21bd3acedc8233f932`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 文件包括 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-191-fourforms-original-label-business-build.log)、[打包](ui-redesign/logs/u7-192-fourforms-original-label-package-stage.log)和[包级验证](ui-redesign/logs/u7-193-fourforms-original-label-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-fourforms-original-label-package-result.json)证明全清单哈希、Windows Qt 启动和同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_10` 含四形式原标题与七个可确认字段原名、居间费年度老板工资/成本标签、此前零滚动与空态修正；没有改变原请求字段、数值、税率、业务公式、授权或报告正文。[源码非截图 Qt 回归](ui-redesign/logs/u7-190-fourforms-original-label-tests.log) 5 Pass、0 Fail，标题/字段不截断、两页滚动为 0、四/六卡实算和 54 场景契约通过。**`_10` 尚无获准原生截图**；[`_8` 四图](ui-redesign/U7_LAYOUT_EVIDENCE.md)为文字修正前画面，不能用于宣称 `_10` 视觉验收。四形式原帧分离显示的“元/元每月”单位、第一卡社保选项控件、实算后完整报告入口、其它场景逐页对齐仍开放；严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验。P2/P4/P5 缺媒体或真实契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-fourforms-original-label-source`，运行回退 `_9` 或 U6 `_2` **整目录**。下一步继续核对录屏原版控件和完整报告行为；如需抓 `_10` 原生图，须按 impeccable 技能再获许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 四形式录屏标题与字段原名源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `2079223ca5eb32335d64ec76aa3518984fe66cb7` / `checkpoint/20261008-u7-intermediary-annual-input-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-fourforms-original-label-source`。对照原录屏 `full-028.png` 与原 `qgsdbcsdlg.cpp` 输入提示（SHA256 `10aa8299ceb3ecb9d901c800e52b3973291748f1c04250783b1c62878220ae8f`），把四形式页缩写的标题、税前年收入总额、个人每月承担社保/公积金、每月专项附加扣除金额、个税税率/免税额度及一年有效成本费用恢复为原帧文字。只调整对应 QLabel 的宽度与结果卡内字段宽度，保留同一字段 ID、输入值、计算请求、公式、税率、授权和报告正文。

[Qt 编译](ui-redesign/logs/u7-189-fourforms-original-label-qt-build.log)、[业务编译](ui-redesign/logs/u7-191-fourforms-original-label-business-build.log)退出 0；[非截图 Qt 回归](ui-redesign/logs/u7-190-fourforms-original-label-tests.log) 5 Pass、0 Fail，原标题及七个字段名完整、文字宽度足够，四形式/居间费整页表单零滚动，蓝框位置不变，四/六卡实算、54 场景契约及计算示例通过。**最新完整包仍为** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_9\START.cmd`，包内旧源码 `c1f584289214f0edb3e2e1ea10585d4b519471f2`、manifest SHA256 `0eb3795a2285798f048f08c34b942d7efb4f540129c4ddbff4871b5a0b418942`，U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-fourforms-original-label-source`；尚未打完整包，也无新获准截图。源码回退 `checkpoint/20261008-u7-intermediary-annual-input-package`，运行回退 `_9` 或 U6 `_2` 整目录。下一步独立打包验证，再核原版实算报告入口和剩余单位；新自动截图须另获 impeccable 许可。PR 保持 Draft，不合并、部署或客户分发。

## U7 居间费年度输入标签独立完整内部候选 `_9`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `c1f584289214f0edb3e2e1ea10585d4b519471f2` / `checkpoint/20261008-u7-intermediary-annual-input-source` 独立打包，本文档预定检查点 `checkpoint/20261008-u7-intermediary-annual-input-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_9\START.cmd`。包内应用源码 `c1f584289214f0edb3e2e1ea10585d4b519471f2`，manifest SHA256 `0eb3795a2285798f048f08c34b942d7efb4f540129c4ddbff4871b5a0b418942`，业务 EXE SHA256 `d7cf26b07d3fb8aa8fe26ae7c84731cdfbce157c5015501153acd293656672e6`。U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget。从已验基线逐件核哈希后复制 5518 文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务构建](ui-redesign/logs/u7-186-intermediary-annual-label-business-build.log)、[打包](ui-redesign/logs/u7-187-annual-input-package-stage.log)及[包级验证](ui-redesign/logs/u7-188-annual-input-package-verify.log)退出 0；[结果 JSON](ui-redesign/evidence/u7-annual-input-package-result.json)证明清单哈希、Windows Qt 启动和同一匿名合成财报财务/税务 HTML/PPTX 四实物通过。

`_9` 包含原源码证明的居间费“年老板工资”和成本年度标签更正，未改请求数值、计算公式、税率、授权或报告正文。[源码非截图 Qt 回归](ui-redesign/logs/u7-185-intermediary-annual-label-tests.log) 5 Pass、0 Fail，包括标签文本宽度、全年说明、四/六卡真实计算、两页滚动为 0 和 54 场景契约。**`_9` 没有获准修正后原生截图**；[上一轮 `_8` 四图](ui-redesign/U7_LAYOUT_EVIDENCE.md)只证明旧标签下的空态/实算与滚动修正。原录屏其它完整字段名、报告入口位置和全部逐页视觉仍需核对，严格报告等价、125%/150% DPI、生产账号、断网和干净 Windows 未验；P2/P4/P5 缺原媒体或契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-intermediary-annual-input-source`，运行回退 `_8` 或 U6 `_2` **整目录**。下一步核对四形式原名与单位、完整报告入口，并在有新 impeccable 视觉许可后核 `_9` 画面；PR 保持 Draft，不合并、部署或客户分发。

## U7 居间费年度输入标签修正源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `db87ae2ef647507f60852b424345a4f56b3baf6c` / `checkpoint/20261008-u7-comparison-u8-approved-visual` 继续，本源码预定检查点 `checkpoint/20261008-u7-intermediary-annual-input-source`。原 `qjjfdlg.cpp` 的老板工资提示明确为“一整年发放的工资和年终奖总金额”，原 `qjjfthread.cpp` 将该金额除以 12 计算月工资；两文件 SHA256 分别为 `2bc8cf9d15e0cd9143f7546f4a7f5e777bcbde5d69ad3904b5aef6ace942d6d6` 和 `22edb4803d7505bcc503f521d3bcfc4ca484ade3cd1e1d20d31ef9dcada269c0`。先前 Qt 把这一**全年金额**标成“老板月工资”，会诱导用户输入错误数量级。源码现改为录屏原名“年老板工资”，引擎字段说明写明全年工资与年终奖、0 自动优化；居间费成本字段也显示年度口径，恢复“所在地区”“个税税率”等原帧名称。计算请求数值、公式、税率、授权判断和报告输出逻辑均未改。

[Qt 构建](ui-redesign/logs/u7-184-intermediary-annual-label-qt-build.log)和[业务编译](ui-redesign/logs/u7-186-intermediary-annual-label-business-build.log)退出 0；[非截图 Qt 测试](ui-redesign/logs/u7-185-intermediary-annual-label-tests.log) 5 Pass、0 Fail，核对六个显示标题均完整、全年说明可访问、四形式/居间费整页与表单零滚动、四/六卡实算、54 场景契约及计算样例。**当前完整可测试包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`，内含旧应用源码 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe`，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，U6 `_2` 基线 SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；新源码运行状态 `pending:checkpoint/20261008-u7-intermediary-annual-input-source`，尚未独立打包或获准新截图。源码回退 `checkpoint/20261008-u7-comparison-u8-approved-visual`，运行回退 `_8` 或 U6 `_2` 整目录。下一步独立打包验证此源码，再继续核对四形式标题/字段的原名及报告按钮；新自动视觉核验须按 impeccable 技能获新许可。PR 保持 Draft，不合并、部署或客户分发。

## U7 `_8` 获准原生视觉核验

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `dbce572457782b3eec61e3080be6e34bb74e6bde` / `checkpoint/20261008-u7-comparison-scroll-state-package` 续做，本文档及测试抓图名称预定检查点 `checkpoint/20261008-u7-comparison-u8-approved-visual`。用户批准的一轮 `_8` 原生 Qt 四形式、居间费空态和实算图已完成，[四张图及对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)直接贴在聊天，[构建](ui-redesign/logs/u7-183-approved-u8-build.log)退出 0、[截图/功能日志](ui-redesign/logs/u7-183-approved-u8-visual.log) 3 Pass、0 Fail。**图片来自与 `_8` 包相同应用源码的 Qt 测试程序，不是直接从包内 EXE 抓取。**1248×828/96 DPI 下四形式输入区滚动条消失，居间费六卡首次均为“尚未测算”；两页实际结果在深蓝框内可读，整页/表单/卡片纵向滚动值为 0。蓝框几何与原帧接近，但部分字段标题较原录屏缩短，实算后完整报告入口与最后一条底部资料相挤；不能称为逐页完全一致。本次获准的自动视觉轮次已用完。

**可测试入口仍为** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`；包内应用源码 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe`，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，业务 EXE SHA256 `f5a710e96713b6113bd5d709c0322d0534903ea7ca063696811543c3a8d18b59`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。运行不变 `unchanged:8dbb4c413a162024c9e0ab5ee7f598d550137cfe`；源码回退 `checkpoint/20261008-u7-comparison-scroll-state-package`，运行回退 `_7` 或 U6 `_2` 整目录。下一步按原录屏和旧源码核对字段标题、单位与报告入口，先做非截图功能验证；若需要额外自动视觉核验，按 impeccable 技能再获用户许可。PR 保持 Draft，未合并、部署或客户发布。严格报告等价、125%/150% DPI、生产账号、断网及干净 Windows 仍未验，P2/P4/P5 缺原媒体或契约按用户要求暂跳过。

## U7 细滚动与空态修正独立完整内部候选 `_8`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe` / `checkpoint/20261008-u7-comparison-scroll-state-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-comparison-scroll-state-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`。包内 `sourceCommit` 为上述 SHA，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，业务 EXE SHA256 `f5a710e96713b6113bd5d709c0322d0534903ea7ca063696811543c3a8d18b59`。U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置；5518 文件包含 149 篇文库、1506 份合同及 Excel/PDF/PPT 运行资源。[业务构建](ui-redesign/logs/u7-179-comparison-business-build.log)、[打包](ui-redesign/logs/u7-181-scroll-state-package-stage.log)、[包级验证](ui-redesign/logs/u7-182-scroll-state-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-scroll-state-package-result.json)：全清单哈希、原生 Windows Qt 启动和同一匿名合成财报财务/税务 HTML 与 PPTX 四实物通过。仅为内部测试候选，不向客户分发。

`_8` 修正 `_7` 获准截图暴露的四形式 1 像素输入滚动和跨场景“参数已变更”假空态。[修正前四张图与对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴聊天；它们**只属于 `_7` 同源码 Qt 测试程序，不能证明 `_8` 的视觉**。`_8` 源码非截图 Qt 回归 8 Pass、0 Fail，1248×828/96 DPI 下四形式和居间费整页、表单、卡片滚动值均 0，首次进入“尚未测算”、实算后改参数提示失效、54 场景契约与计算示例通过；修正后**尚无获准新原生截图**。严格原版报告同输入等价、125%/150% DPI、生产账号、断网及干净 Windows 未验，录屏全部页面也未完成逐项视觉验收；P2/P4/P5 缺原媒体或真实契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-comparison-scroll-state-source`，运行回退 `_7` 或 U6 `_2` **整目录**。下一步如获新的 impeccable 视觉轮次许可，抓 `_8` 四形式、居间费空态和实算图直接贴聊天，再继续有证据的逐页差异；PR 保持 Draft，不合并、部署或客户发布。

## U7 `_7` 获准截图后的细滚动与跨场景空态修正源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `9ccc081f94b471ad69fedf3cca45832fed914f16` / `checkpoint/20261008-u7-comparison-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-comparison-scroll-state-source`。用户批准的一轮 `_7` 原生 Qt 截图已完成：[四形式与居间费各自空态、实算图](ui-redesign/U7_LAYOUT_EVIDENCE.md)直接贴在聊天，日志 3 Pass、0 Fail。图片来自**与 `_7` 包同应用源码的 Qt 测试程序，不是包内 EXE**。对照原帧发现四形式输入区 1 像素溢出导致可见竖向滚动条；从四形式实算切到居间费时，首次进入的六个空结果框误显示“参数已变更”。因此 `_7` 的逐页无滚动和空态视觉验收未通过。

源码仅把四形式共同条件的网格行距由 2 减至 1 像素，并在切换场景时清除上一场景结果标记；未改计算、税率、授权或字段含义。非截图 Qt 定向测试增加整页/表单/卡片零滚动、首次“尚未测算”、实算后改参数仍提示重新计算、真实四/六卡计算及 54 场景契约断言。[构建与功能记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)通过。**本修正尚未获准自动截图，不能把 `_7` 修正前四图当作修正后图。** 当前完整包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_7\START.cmd`，其包内源码仍是 `c67bb4042f59ba1f77fe6f08af1fdb662cebf8bb`、manifest SHA256 `54f9a565e87933ed65e8e7d8b1582f6aea91cc2b587b02e58fe2208837501f8f`；基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-comparison-scroll-state-source`，源码回退 `checkpoint/20261008-u7-comparison-package`，运行回退 `_7` 或 U6 `_2` 整目录。下一步独立打包并核验此源码；如需修正后原生图，须按 impeccable 技能另获视觉轮次许可。PR 保持 Draft，不合并或客户分发。

## U7 四形式与居间费结果卡独立完整内部候选 `_7`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `c67bb4042f59ba1f77fe6f08af1fdb662cebf8bb` / `checkpoint/20261008-u7-comparison-geometry-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-comparison-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_7\START.cmd`。包内 `sourceCommit` 为上述 SHA，manifest SHA256 `54f9a565e87933ed65e8e7d8b1582f6aea91cc2b587b02e58fe2208837501f8f`，业务 EXE SHA256 `52c9486a8db0e0e0c1927729ec67da966baca4473694cc756edb287c35b89b8a`。U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置。从已验基线逐件核哈希后复制 5518 个程序和资源文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-172-comparison-business-build.log)、[打包](ui-redesign/logs/u7-173-comparison-package-stage.log)、[包级验证](ui-redesign/logs/u7-174-comparison-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-comparison-package-result.json)：5518 哈希、Windows Qt 启动和同一匿名合成财报的财务/税务 HTML 与 PPTX 四实物通过。旧 `_6` 未覆盖本次结果卡收紧；本包仅供内部测试，不向客户分发。

`_7` 包内四形式、居间费结果卡采用录屏附近的输入高度、左右边距和居间费列宽；源码原生 Qt **非截图**回归 8 Pass、0 Fail，四形式首蓝框 y=321、居间费右蓝框 x=703，与原帧近似一致。**`_7` 修正后尚无获准截图**；[`_4` 修正前/后旧画面](ui-redesign/U7_LAYOUT_EVIDENCE.md)不能作为 `_7` 视觉验收。P2 无媒体、P4 无课程、P5 无真实问卷契约暂跳过，仍须逐页核对按钮/文字、完整报告位置和资料目标；严格原版报告等价、125%/150% DPI、生产账号、断网、干净 Windows 未验。源码回退 `checkpoint/20261008-u7-comparison-geometry-source`，运行回退使用 `_6` 或 U6 `_2` 整目录。下一步在获得新的 impeccable 视觉轮次许可后抓取 `_7` 四形式/居间费原生画面并直接贴聊天；继续按 [缺口](ui-redesign/GAPS.md) 处理有可靠来源的逐页差异。PR 保持 Draft，不合并、部署或客户发布。

## U7 多形式与居间费结果框录屏几何源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `159c9cd005b01ad4b3fe0d16c55dfb90fc48ab05` / `checkpoint/20261008-u7-people-footer-package` 继续，本次源码预定检查点 `checkpoint/20261008-u7-comparison-geometry-source`。对照原录屏 `full-028.png`、`full-140.png`，发现四形式及居间费结果卡内的 26 像素输入被全局 QSS `min-height:34px` 撑成 36 像素，导致蓝色结果框偏低。现仅对结果卡限定 26 像素输入，收紧卡片内边距；居间费两列改成与录屏接近的不等宽。[Qt 5.9 编译](ui-redesign/logs/u7-170-comparison-compact-qt-build.log)退出 0，[非截图 Qt 定向回归](ui-redesign/logs/u7-171-comparison-compact-qt-tests.log) 8 Pass、0 Fail：1248×828/96 DPI 下四形式首框蓝线上沿 y=321（原帧约 321），居间费右列 x=703（原帧约 703），六卡与四卡内部无滚动；资料入口、多人同步、54 场景引擎契约和计算示例通过。未改计算、税率、授权、字段语义或报告正文。**这是非截图几何和功能证据，修正后视觉尚未获准新自动抓图**。

最新**已验证完整包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_6\START.cmd`，包内源码 `0aeb36639dd8a636309668639014e33a4bd9934b`，manifest SHA256 `ff5bd5d73151d8397dc594a4280c01c1f43361bf2fa1de69c0e39151ced11dcf`，业务 EXE SHA256 `a54ddc5ea7e32c9ecbbae6d8772b33fbfbe22585621480eb7c39c5b40eaefe08`，资源基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 文件及 149 篇文库、1506 份合同、workers/PPT 的包级证据见下一节。`_6` **不含本次几何修正**，运行状态 `pending:checkpoint/20261008-u7-comparison-geometry-source`。源码回退 `checkpoint/20261008-u7-people-footer-package`，运行回退用 `_6` 或 U6 `_2` 整目录。下一步从本源码检查点独立编译和验证完整内部包，再核验获准的原生 Qt 画面；P2 缺动画媒体、P4 缺课程、P5 缺真实问卷契约按用户要求暂跳过，见 [缺口](ui-redesign/GAPS.md)。严格原版报告等价、125%/150% DPI、生产账号及干净 Windows 未验；PR 保持 Draft，不客户分发。

## U7 右下角资料入口独立完整内部候选 `_6`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `0aeb36639dd8a636309668639014e33a4bd9934b` / `checkpoint/20261008-u7-people-footer-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-people-footer-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_6\START.cmd`，包内 `sourceCommit` 为上述 SHA，manifest SHA256 `ff5bd5d73151d8397dc594a4280c01c1f43361bf2fa1de69c0e39151ced11dcf`，业务 EXE SHA256 `a54ddc5ea7e32c9ecbbae6d8772b33fbfbe22585621480eb7c39c5b40eaefe08`。U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置。先逐件验证基线，再复制 5518 个程序/资源文件，包含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-167-people-footer-business-build.log)、[打包](ui-redesign/logs/u7-168-people-footer-package-stage.log)、[包级验证](ui-redesign/logs/u7-169-people-footer-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-people-footer-package-result.json)记录哈希、原生 Windows Qt 启动及同一匿名合成财报四实物通过。旧 `_5` 和 U6 `_2` 未覆盖；这是内部测试候选，不是客户分发版。

`_6` 包内包含多人页同步一人、加入第二人实算，以及右下角“发工资的8个证据链”入口。后者链接到包内 `article-1-9`，本次 Qt 功能/几何回归 6 Pass、0 Fail，1248×828 下入口 x=1041/y=750、原帧约 x=1052/y=753。[`_5` 的获准原生图](ui-redesign/U7_LAYOUT_EVIDENCE.md)来自**修正前相同应用源码的 Qt 测试程序**，已直接贴聊天，不得用于宣称 `_6` 右下角修正的视觉通过。`_6` 尚无新原生截图；此前获准的一轮 `_5` 自动视觉核验已用完。剩余多形式/居间费结果位置、报告入口、8 条资料正文、税负缺同语义选填字段及逐页细节见 [缺口](ui-redesign/GAPS.md)；严格原版四报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验。源码回退 `checkpoint/20261008-u7-people-footer-source`，运行回退用 `_5` 或 U6 `_2` **整目录**。下一步在用户许可后对 `_6` 右下角做一次原生视觉核验，继续逐页消除明确的录屏差异；PR 保持 Draft，不合并、部署或客户分发。

## U7 `_5` 多人页获准视觉证据与右下角资料入口源码修正

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `68b25fdac1bb4ee4e94e6c80c883e0f49eed9b7e` / `checkpoint/20261008-u7-people-package-visual-evidence` 继续，本文和右下角入口源码预定检查点 `checkpoint/20261008-u7-people-footer-source`。用户允许的一轮 `_5` 原生 Qt 批量抓图已完成：[日志](ui-redesign/logs/u7-165-people-approved-visual.log) 5 Pass、0 Fail、0 Skip，含 54 场景实算与可见滚动检查；[多人未测算和两人实算图](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴聊天，实际 1248×828 / 96 DPI、该页零可见滚动。图来自与 `_5` 包相同应用源码的 Qt 测试程序，**不是直接从包内 EXE 截图**。原录屏的一人同步、五行表、双按钮高度基本对齐；录屏右下角“发工资的8个证据链”在 `_5` 图中缺失，左栏资料不能代替。记录的其他差异见 [缺口](ui-redesign/GAPS.md)。

本检查点源码已在多人页右下角加入录屏原名入口，链接到包内 `article-1-9`，并恢复录屏表格提示措辞；不改公式、税率、授权或字段语义。[Qt 编译](ui-redesign/logs/u7-166-people-footer-qt-build.log)退出 0；[定向回归](ui-redesign/logs/u7-166-people-footer-functional.log) 6 Pass、0 Fail，覆盖入口可见、目标资源、1248×828 下坐标 x=1041/y=750（原帧约 x=1052/y=753）、同步交互、54 场景契约与计算示例。**这是非截图几何与功能证据，右下角修正尚未视觉验收，也尚未进入完整运行包**。最新可测试完整包仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_5\START.cmd`，包内源码 `af31298acae49cb69f0b2022be5320ed28db17c1`，manifest SHA256 `08edb86a3bc4d20a54b33090980ce2bab41500bd7131d0bcc6585b88a681b63c`，资源基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release `-ffloat-store`，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`；包级证据见下一节。源码回退 `checkpoint/20261008-u7-people-package-visual-evidence`，运行回退使用 U6 `_2` 整目录。下一步从此源码检查点独立打包、验核右下角入口，再核对剩余录屏差异；额外自动视觉核验须依据 impeccable 技能另获用户许可。严格原版报告等价、125%/150% DPI、生产账号及干净 Windows 尚未验；PR 保持 Draft，内部开发版本不向客户分发。

## U7 多人同步独立完整内部候选 `_5` 与 `_4` 获准视觉复核

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `af31298acae49cb69f0b2022be5320ed28db17c1` / `checkpoint/20261008-u7-people-sync-source` 出发，独立包与视觉证据文档预定检查点 `checkpoint/20261008-u7-people-package-visual-evidence`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_5\START.cmd`。包内源码仍是 `af31298acae49cb69f0b2022be5320ed28db17c1`，manifest SHA256 `08edb86a3bc4d20a54b33090980ce2bab41500bd7131d0bcc6585b88a681b63c`，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`。U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release 用 `-ffloat-store`；从已验基线逐件核哈希后复制 5518 个程序/资源文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和原 PPT 环境。[打包](ui-redesign/logs/u7-163-people-package-stage.log)、[包级验证](ui-redesign/logs/u7-164-people-package-verify.log)及[结果 JSON](ui-redesign/evidence/u7-people-package-result.json)：Windows Qt 启动自检、5518 哈希和同一匿名合成财报的财务/税务 HTML 与 PPTX 四实物均通过。**这是内部测试候选，不是客户分发版**。旧 `_4`、`_3`、U6 `_2` 没有覆盖。

用户批准的 `_4` 修正后视觉轮次已在独立固定源码 `583c924508e214ec09b5de9f163d6577f26e78f8` / `checkpoint/20261008-u7-footer-visual-fix` 的 Qt 测试程序上一次批量完成；它与 `_4` 包源码相同，但**不是直接从包内 EXE 截图，更不含 `_5` 多人同步**。[构建记录](ui-redesign/logs/u7-162-postfix-visual-build.log)、[原生日志](ui-redesign/logs/u7-162-postfix-approved-visual.log)为 6 Pass、0 Fail、0 Skip：1248×828 / 96 DPI 下 54 场景原引擎实算与可见滚动检查、多形式/居间费/股权空态和实算、实际窗口尺寸。六张[修正后画面与录屏对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴在聊天：资料标题已横向分布，居间费长句完整换行，股权细滚动消失。仍有多形式蓝框约低 14 像素、居间费约低 5 像素及测算后完整报告入口位置差异；8 条资料缺唯一原正文。不能以 `_4` 图片宣称 `_5` 新同步控件视觉已验。

`_5` 的一人同步、两人实算、单位切换、草稿及五人上限已在前一源码检查点通过非截图功能回归；本节包级运行不等于新多人页视觉验收。严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 均未测试。源码回退用 `checkpoint/20261008-u7-people-sync-source`，运行回退用 U6 `_2` 整目录。下一步按用户确认的录屏继续核对剩余场景及资源；如需 `_5` 新自动截图，按 impeccable 技能另获明确许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 多人同步交互源码候选（功能已验，运行包与视觉待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `dd17cda03a252c7668753133e1237fe8c4e07ecd` / `checkpoint/20261008-u7-people-source-audit` 出发，预定源码检查点 `checkpoint/20261008-u7-people-sync-source`。Qt 多人页按原归档交互增加同步勾选：初始勾选且表格首行来自上方单人三项扣除；编辑上方数值会更新首行，取消勾选移除首行，重新勾选插入首行，清空人员在勾选时保留首行，至多 5 人，切换单位与场景会保持同步状态。**一人仍不能测算**，添加第二人后继续由未改动的原计算引擎实算。请求字段、税率、公式、授权与保存的完整报告均未改。

Qt 5.9/MinGW 测试程序编译退出 0，[定向功能回归](ui-redesign/logs/u7-158-people-sync-qt-tests.log) 5 Pass、0 Fail，含同步状态、一次一人拒绝、两人实算、单位转换、草稿恢复、满五人保护、54 场景引擎合同和算例。[UI 壳静态检查](ui-redesign/logs/u7-159-people-sync-ui-shell-static.log)通过，[`business_engine` Release `-ffloat-store` 编译](ui-redesign/logs/u7-161-people-sync-business-build.log)退出 0，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`。另试通用 `build-readiness.ps1` 时因当前环境 PATH 未包含 Qt/编译器、生成的 `caishui-version.h` 和 `account-endpoint.h` 不在源码根目录而失败，[原输出](ui-redesign/logs/u7-160-people-sync-build-readiness-failed.log)保留；它不能算通过，也不能推翻上述实际编译。此次未执行任何新的自动截图或完整包校验。

最新**已验可运行完整包仍是 U7 `_4`**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`，包内源码 `583c924508e214ec09b5de9f163d6577f26e78f8`，manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`；5518 文件含 149 篇文库、1506 份合同、workers/PPT 等，见下节包级证据。它**不含本次多人同步**；当前源码运行状态为 `pending:checkpoint/20261008-u7-people-sync-source`。源码回退用 `checkpoint/20261008-u7-people-source-audit`，运行回退用 U6 `_2` 整目录。下一步先按新源码独立打包并校验 U7 `_5`；用户明确批准新的 impeccable 自动视觉轮次后，再抓原生 Qt 修正后画面并贴在聊天中。PR 保持 Draft，不作客户分发。

## U7 多人页原版交互核实（文档检查点，运行包不变）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `790d77e2f83d8d9cc97b4197abb9b019eebcf8bc` / `checkpoint/20261008-u7-footer-postfix-package` 出发，本次只更正原版多人交互的证据解释；预定检查点 `checkpoint/20261008-u7-people-source-audit`。最新可测试包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`，包内源码 `583c924508e214ec09b5de9f163d6577f26e78f8`，manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`；5518 文件、149 篇文库、1506 份合同、workers/PPT 和 `business_engine -ffloat-store` 构建及包级证据沿用下一节。未重新构建或抓取 `_4` 修正后画面。

原录屏 `full-024.png` 的“当前人数：1 人”同时有**选中的同步勾选**，第一行的社保、公积金、专项扣除来自上方单人输入。原归档 `qgzchdrdlg.cpp` SHA256 `859fe49bd0aa53fe81301fed6fe62b8f5a397f95157541969903a80d5e9bb74e` 的 `on_checkBox_sync_clicked` 在勾选时把单人输入插为第一行、人数加一，取消时删第一行、人数减一；三个单人字段的 `textChanged` 会继续同步。`on_pushButton_calc_clicked` 则明确拒绝人数 ≤1。故录屏的一人**未测算态**与至少两人才可测算完全兼容；此前“无法显示一人而保持引擎实算”的判断过强，已在 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md) 和 [缺口](ui-redesign/GAPS.md) 更正。录屏人数可能取自 INI 保存值，不能据该帧推断原程序所有新安装默认人数。Qt 当前仍以两条实际记录起步且无同步控件，功能差异尚未修正。

文档核验仅使用已存原帧、原归档源码、当前 Qt 源码和现有引擎的至少两人校验；它不是新的自动视觉轮次或运行验收。运行回退继续用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-postfix-package`。下一步在用户明确批准 `_4` 新视觉轮次后批量核对修正后画面，再按上述真实交互完成多人同步与一人未测算态，单独构建和回归；PR 保持 Draft，不作客户分发。

## U7 资料字条修正独立完整内部候选 `_4`（包级已验，修正后视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `583c924508e214ec09b5de9f163d6577f26e78f8` / `checkpoint/20261008-u7-footer-visual-fix` 出发，本次只登记独立包与核验实物，文档检查点预定 `checkpoint/20261008-u7-footer-postfix-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`。manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`，EXE SHA256 `d7015d7c5cbc9e89825b9481eb736f486d607bf3d0833658494f4420af499471`。从 U6 已验基线按哈希复制 5518 文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 环境；Qt 5.9/MinGW `business_engine` Release 使用 `-ffloat-store`。[打包记录](ui-redesign/logs/u7-155-footer-postfix-package-stage.log)。

本机隔离开发 PATH 的 Windows Qt 子进程通过 5518 文件清单哈希、平台启动自检、同一匿名合成财报的财务/税务 HTML 和 PPTX 四实物生成；[包级日志](ui-redesign/logs/u7-156-footer-postfix-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-footer-postfix-package-result.json)。这是**内部测试候选**。上节六张截图是 `_3` **修正前**画面，`_4` 尚无自动截图；本轮获准视觉轮次已用完，不能把非截图回归称为修正后视觉通过。仍未做原版四报告严格同输入等价、125%/150% DPI、生产账号和干净 Windows。上一节“没有新完整包”是打包前状态，以本节 `_4` 为最新包。旧 `_3`、`_2` 和用户已确认显示 149 篇文库的 U6 `_2` 均未覆盖。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-visual-fix`。下一步若用户允许新的 impeccable 自动视觉轮次，再抓 `_4` 三页修正后画面；其后处理多人默认人数、居间费其它原版差异与税负业务契约缺口。PR 保持 Draft，不作客户分发。

## U7 `_3` 获准截图发现与资料字条修正（源码待独立打包及修正后视觉）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0a27582ff7670fc95c43a36fca020cc1356b56cd` / `checkpoint/20261008-u7-footer-package-candidate` 继续，本源码检查点预定标签 `checkpoint/20261008-u7-footer-visual-fix`。用户批准一轮 `_3` 原生 Qt 批量截图，测试程序覆盖多形式、居间费、股权空态与实算，另查窗口尺寸；[完整日志](ui-redesign/logs/u7-150-footer-approved-visual.log)为 4 Pass、2 Fail、0 Skip。画面见 [U7 对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)：底部标题已出现，但多形式/居间费字号小且集中左侧，居间费两处长行显示省略号；股权新增字条导致 3 像素表单滚动，并触发条件字段与按钮区域断言。截图来自与 `_3` 包**相同源码**的 Qt 测试程序，并非包内 EXE；失败不能宣称视觉通过。

据本轮画面把资料链接横向分配并放大字号，股权底部高度收紧，居间费卡片前四条真实叙述允许换行、缩短行距，不改变引擎计算或完整报告。修正后[Qt 非截图回归](ui-redesign/logs/u7-152-footer-postfix-qt-tests.log) 10 Pass、0 Fail、0 Skip：三页资料顺序/目标、算后标题宽度与位置、股权目标类型切换和实算后所有可见滚动区最大值 0、居间费六卡样本无自动省略号及内部滚动，另含 54 场景合同与计算样例。[静态检查](ui-redesign/logs/u7-153-footer-postfix-static.log)通过；独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `d7015d7c5cbc9e89825b9481eb736f486d607bf3d0833658494f4420af499471`，[构建摘要](ui-redesign/logs/u7-154-footer-postfix-business-build.log)。**修正后没有新的自动截图，也没有新完整包**；本轮批准的截图额度已用完。当前完整 U7 `_3` 内部包仍是上一节旧源码 `201eb8ca00095721b03896c2379ccf8938b64a19`，manifest SHA256 `2bd90f2ab5ed0d75563a1892d9094a41e0384ee650897ed18b79dc6d09b602a5`，不含上述修正。本源码运行状态 `pending:checkpoint/20261008-u7-footer-visual-fix`。下一步先独立制作并核验 `_4`，修正后若需截图须按 impeccable 技能另获许可；多人和税负的业务契约缺口仍在。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-package-candidate`，PR 保持 Draft。

## U7 底部资料入口独立完整内部候选 `_3`（包级已验，修正后视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `201eb8ca00095721b03896c2379ccf8938b64a19` / `checkpoint/20261008-u7-footer-articles` 出发，本次只登记独立包与核验实物，文档检查点预定 `checkpoint/20261008-u7-footer-package-candidate`。**新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_3\START.cmd`。manifest SHA256 `2bd90f2ab5ed0d75563a1892d9094a41e0384ee650897ed18b79dc6d09b602a5`，EXE SHA256 `c1c916133f96ecae620c92a988141ee4ff7bb4f99e84d57b20d91549f9eae3d1`。从 U6 已验包按清单复制，含 5518 文件、149 篇文库、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 运行环境；Qt 5.9/MinGW `business_engine` Release 使用 `-ffloat-store`。[打包记录](ui-redesign/logs/u7-148-footer-package-stage.log)。

本机隔离开发 PATH 的 Windows Qt 子进程通过清单哈希、平台启动自检、同一匿名合成财报的财务/税务 HTML 和 PPTX 四份实物生成；[包级日志](ui-redesign/logs/u7-149-footer-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-footer-package-result.json)。这是**内部测试候选**，尚未从包内 EXE 抓新画面，也未完成原版四报告严格同输入等价、125%/150% DPI、生产账号或干净 Windows 验收。上一节中“新源码未组成新完整包”描述的是打包前的源码检查点；现在以本节 `_3` 为最新包。U7 `_2` 和用户已确认文库 149 篇的 U6 `_2` 均未覆盖。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-articles`。下一步在**取得新的 impeccable 自动视觉轮次许可后**，从 `_3` 对照录屏核验底部字条，再处理多人、长结果、税负缺口；PR 保持 Draft，不合并或客户分发。

## U7 三页底部录屏资料字条（源码及构建已验，独立包待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `12b5205ebee3dd9383e0fb31bad245b635dcb072` / `checkpoint/20261008-u7-sidebar-visual-evidence` 继续，本源码检查点预定标签 `checkpoint/20261008-u7-footer-articles`。对照原录屏补回多形式 4 条、居间费 5 条、股权 3 条底部资料标题，保留测算后的完整报告入口。多形式两条、居间费合同一条、股权一条接到已有真实资料及授权路径；其余标题因原资料正文未确认而显示禁用说明。没有改变公式、税率、授权判断、请求字段或报告正文。

Qt 5.9/MinGW 非截图回归 10 Pass、0 Fail、0 Skip，覆盖三页字条的顺序、可见性、标题宽度、真实 PDF/合同路由、股权表单与整页零滚动，连同 54 场景合同及计算样例；[日志](ui-redesign/logs/u7-145-footer-qt-tests.log)。[UI 壳与业务 Adapter 静态检查](ui-redesign/logs/u7-146-footer-static.log)通过。独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `c1c916133f96ecae620c92a988141ee4ff7bb4f99e84d57b20d91549f9eae3d1`；[构建摘要](ui-redesign/logs/u7-147-footer-business-build.log)。**新源码未自动抓图，未组成和核验新完整包**；刚获准的一轮截图已用于上一检查点 U7 `_2`。运行回退仍使用 U6 `_2` 整目录。当前可运行的完整 U7 内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包内旧源码 `ec7779edd7da0ef1f361e355dec3669668e91730`、manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，**不含本次底部字条**。本源码检查点运行状态为 `pending:checkpoint/20261008-u7-footer-articles`。下一步先以 U6 已验资源做独立 U7 `_3` 包并核验；如需再自动截图，须按 impeccable 技能另获许可。多人默认人数/同步选项、居间费长结果省略、税负原选填字段和逐页文字坐标仍未完成，PR 保持 Draft，不作客户分发。

## U7 左栏修正后获准的原生 Qt 截图（整体逐页复刻仍待继续）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `c1c88053fb7fa76bd5a61d201ad733d2869f6e13` / `checkpoint/20261008-u7-sidebar-package-candidate` 继续，本证据检查点预定标签 `checkpoint/20261008-u7-sidebar-visual-evidence`，应用源码和独立包不变。用户批准一次修正后 Qt 批量截图，运行 `uiLifecycleAndCapture`、`recordingViewportAndResultReveal`、`recordingTaxBurdenDual`、`recordingEquityDrag`、`nativeWindowSizesAndDpi`，7 Pass、0 Fail、0 Skip；54 场景实算，所测可见滚动最大值为 0；Windows Qt 实际 1248×828 / 96 DPI。[日志](ui-redesign/logs/u7-143-sidebar-approved-visual.log)。年薪、多人、多形式和股权四页的左栏标题与次序已在原生 Qt 画面中出现，且均在单页范围内；[四页截图与录屏对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)。截图由与 U7 `_2` **相同源码**的 Qt 测试程序抓取，尚未从包内 EXE 单独抓取。

逐页对照仍发现：多人页录屏默认 1 人并有同步勾选，当前为 2 人且无该勾选；多形式页原版四结果框和底部资料字条与当前高度及“打开完整报告”位置不同；股权页原版结果框下方有三项资料，当前仍是空白。年薪页左栏与结果下方六标题均已出现，三项底部资料因缺来源禁用。**U7 整体视觉和功能尚未验收**；本次批准的自动视觉轮次已用完。新的可测试入口仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包内源码 `ec7779edd7da0ef1f361e355dec3669668e91730`，manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`；资源、构建和包级核验见下一节。源码回退用 `checkpoint/20261008-u7-sidebar-package-candidate`，运行回退用 U6 `_2` 整目录。下一步处理有录屏和资料依据的底部入口、长结果与多人交互；若要再次自动截图，须先取得新许可。PR 保持 Draft，不合并或客户分发。

## U7 左栏资料入口独立内部包（本机包级通过，视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码检查点 `ec7779edd7da0ef1f361e355dec3669668e91730` / `checkpoint/20261008-u7-context-article-rail` 出发，本次仅登记独立包及核验实物，预定文档检查点为 `checkpoint/20261008-u7-sidebar-package-candidate`；应用源码未再改。**新的可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包含年薪、多人、多形式和股权页的场景左栏资料入口。包内源码 `ec7779edd7da0ef1f361e355dec3669668e91730`，manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`，Qt 5.9/MinGW `business_engine` Release `-ffloat-store`，5518 个清单文件含 149 篇文章、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 环境。从 U6 已验包逐件核对哈希复制资源，并在隔离开发变量的 Windows Qt 子进程中完成平台启动自检及同一合成财报的财务/税务 HTML、PPTX 四实物生成，退出 0；见[打包](ui-redesign/logs/u7-141-sidebar-package-stage.log)、[包级校验](ui-redesign/logs/u7-142-sidebar-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-sidebar-package-result.json)。

这是**内部测试候选**。左栏新画面还没有修正后的自动 Qt 截图；此前允许的视觉轮次已用完，因此不能宣称四页与录屏逐像素一致。多形式“核定个体户如何计算个税”仍因候选正文不唯一而禁用；其他底部资料目标、多人默认人数、居间费长结果、税负选填字段仍有差异。原版四报告严格同输入等价、125%／150% DPI、生产账号和干净 Windows 尚未验收。旧 U7 `_1` 和用户已确认显示 149 篇文库的 U6 `_2` 均不覆盖；运行回退用 U6 `_2` **整个目录**，源码回退用 `checkpoint/20261008-u7-context-article-rail`。下一步在获准的自动视觉轮次中核对 `_2` 的左栏画面，再继续逐页处理原版入口、结果内容和布局；PR 保持 Draft，不合并、生产部署或客户分发。

## U7 录屏左栏文章入口（源码已验，独立包待重建）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `47e364aa5355c8648ecad81aa57f9abb2c24aaa3` / `checkpoint/20261008-u7-postfix-visual-evidence` 继续；本源码检查点预定标签 `checkpoint/20261008-u7-context-article-rail`。原录屏年薪、多人、多形式和股权页的左栏资料标题随场景改变，当前 Qt 原先只保留了导航，文章区空白。现按录屏四页的标题与顺序恢复场景左栏，接到现有文库 PDF 与授权检查；进入首页或其他模块即隐藏。年薪 8 条、多人 6 条、股权 2 条都有可核实 PDF；多形式 6 条中 5 条有对应正文，“核定个体户如何计算个税”对应多种不同核定方式，无法确认唯一目标，故可见但禁用。未更改税率、公式、授权判断和报告正文。

Qt 5.9 / MinGW 的非截图测试 9 Pass、0 Fail、0 Skip，覆盖链接顺序/ID、实际打开 PDF、长标题不截断、切页隐藏、54 场景合同和计算样例；左栏容器在 1248×828 窗口内为 y=484–794。[Qt 日志](ui-redesign/logs/u7-139-sidebar-qt-tests.log)、[静态回归](ui-redesign/logs/u7-138-sidebar-static.log)。独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`，[构建摘要](ui-redesign/logs/u7-140-sidebar-business-build.log)。**本源码修正尚未自动截图，也未组成新的完整运行包**；此前用户允许的一轮修正后截图已用完，不把非截图位置断言当作视觉验收。

当前仍可测试的完整 U7 内部包为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码仍为 `cd2d8299609931186ab6ab75834232e1fc7e3d65`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`；包含 5518 清单文件、149 篇文章、1506 份合同和 workers/PPT 运行环境。**它不含本次左栏修改。**本源码检查点的运行状态为 `pending:checkpoint/20261008-u7-context-article-rail`；下一步用独立目录制作并验核含本次修改的内部包，再按录屏核对左栏真实 Qt 画面。源码回退用 `checkpoint/20261008-u7-postfix-visual-evidence`，运行回退用 U6 `_2` 整目录。多形式底部资料、居间费长结果、多人默认人数及税负字段仍有明确差异；完整四报告原版等价、125%／150% DPI、生产账号和干净 Windows 未验，PR 保持 Draft。

## U7 年薪修正后原生截图检查点（逐页复刻仍未完成）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `d44e6eb7beeef5bb4d8280c20ee1b151b0c6e8ed` / `checkpoint/20261008-u7-annual-package-candidate` 继续；本文档与证据的预定检查点为 `checkpoint/20261008-u7-postfix-visual-evidence`，不修改应用源码。用户允许修正后再做一轮原生 Qt 截图：一次批量运行覆盖 54 场景实算和年薪等重点页，7 Pass、0 Fail、0 Skip，实际窗口 1248×828 / 96 DPI，所测整页及可见区域滚动最大值为 0。[年薪未测算图](ui-redesign/screenshots/u7-137-annual-postfix-empty-1248.png)、[年薪实算图](ui-redesign/screenshots/u7-137-annual-postfix-result-1248.png)、[本轮日志](ui-redesign/logs/u7-137-postfix-visual-round.log)均来自 `cd2d8299609931186ab6ab75834232e1fc7e3d65` 源码的测试程序，不是包内 EXE 截图。年薪底部六个原名资料入口在原录屏对应结果框下方出现，蓝色实算结果可读；与原视频仍有左侧资料列表缺失及资料目标缺口。多人页默认 2 名真实人员而原视频默认 1 名；居间费长输出会被省略；税负页原版选填字段及底部两篇资料缺少可靠业务映射或资源。其余页不能凭 54 场景零滚动声称逐项复刻完成。详见 [U7 对照](ui-redesign/U7_LAYOUT_EVIDENCE.md) 和 [缺口](ui-redesign/GAPS.md)。本轮允许的自动视觉核验已使用；下一步按原视频和现有引擎契约逐页处理这些已确认差异，并在需要新的自动视觉轮次时另行取得用户许可。

**运行候选未变**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码 `cd2d8299609931186ab6ab75834232e1fc7e3d65`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`，Qt 5.9 / MinGW Release `business_engine` 的 EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`；5518 清单文件含 149 篇文章、1506 份合同和 workers/PPT 运行环境，包级本机校验记录见下一节。源码回退用 `checkpoint/20261008-u7-annual-package-candidate`，运行回退使用 U6 `_2` **整个目录**。尚未做原版四报告严格同输入等价、125%／150% DPI、生产账号、干净 Windows 测试；PR 保持 Draft，不合并或客户分发。

## U7 年薪录屏资料字条与独立内部测试包（视觉待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `4dc88958d3249ee69c0d33b71db63c11333769f1` / `checkpoint/20261008-u7-library-deploy-guard` 继续，本提交预定标签 `checkpoint/20261008-u7-annual-recording-links`。经用户允许的一轮批量 Qt 截图覆盖 54 个实算场景与重点空态，1248×828、96 DPI 下五项测试合计 7 Pass，所测页面滚动断言为 0。与录屏 `full-008.png` 对照，年薪页结果下方六个资料标题缺失；现按原顺序恢复，签订劳动合同进入包内合同类别，两篇同名个税文章打开真实 PDF，另三项因资料包无对应正文而保持可见但不可打开。Qt 资料入口/坐标、54 场景合同、计算样例、展示契约和股权稀疏席位测试 7 Pass；静态回归通过。原始截图是修正前，修正后尚未获新自动视觉轮次，不能宣称年薪最终视觉验收；见 [U7 本轮证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权判断和字段语义未改。

独立 U7 内部测试包为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码 `cd2d8299609931186ab6ab75834232e1fc7e3d65` / `checkpoint/20261008-u7-annual-recording-links`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`，EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`。从 U6 已验资源逐件验哈希复制 5518 文件，包含 149 篇文章、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 运行环境。包级 Windows Qt 自检与同一合成财报的财务／税务 HTML、PPTX 四实物生成均退出 0；见[打包记录](ui-redesign/logs/u7-135-package-stage.log)、[包级校验](ui-redesign/logs/u7-136-package-verify.log)。这是**内部可运行测试候选**，修正后未再抓原生截图，也未做原版报告严格等价、125%／150% DPI、生产账号或干净 Windows 验收；U7 尚未完成视觉验收。包级自检在程序目录生成一个不在 manifest 的日志文件，不影响 5518 个清单文件的哈希；自动审批拒绝清理该日志，文件保留。

本段包级登记为单独的文档检查点，预定标签 `checkpoint/20261008-u7-annual-package-candidate`，起点源码提交 `cd2d8299609931186ab6ab75834232e1fc7e3d65`；程序仍由该源码构建，运行回退用 U6 `_2` 整目录。下一步先取得修正后原生画面的视觉核验许可，再处理剩余录屏差异。

旧 U7 进程曾占用原开发部署目录的 `qgif.dll`，因此未覆盖该目录，也未关闭用户打开的 U7/U6 窗口。**此前已验并由用户确认文库 149 篇的 U6 包仍是** `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。本次源码回退到 `checkpoint/20261008-u7-library-deploy-guard`，运行回退用 U6 整目录。下一步在获准的后续视觉轮次核对 U7 年薪修正后画面，再逐页处理录屏资料目标、专属控件和差异；PR 保持 Draft，不合并或客户分发。

## U7 业务部署文库防漏校验（源码候选，待逐页确认）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `af0d4b4519fba0a9fd0095fa67464e3f06747d25` / `checkpoint/20261008-u7-equity-sparse-slots` 继续，本提交预定标签 `checkpoint/20261008-u7-library-deploy-guard`。此前 U7 测试构建不带 `library` 却能生成可启动的业务部署目录，用户进入文库后看到空态。现在 `scripts/build-ui-shell.ps1 -EnableBusinessEngine -Deploy` 要求 `-LibraryPath` 或 `SYY_LIBRARY_PATH` 指向含 `index.json` 的资料目录；缺省时在编译和替换部署目录前失败。只编译源码、普通 UI 壳部署不受此限制。实测缺省拦截、两种资料路径通过该预检及 UI 壳静态回归，见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

已验完整运行包仍为 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，本轮复核 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`、149 篇文章和 1506 份合同不变；用户已确认 U6 窗口显示 149 篇。U7 内部测试候选仍是上一检查点的 `caishui-ui-shell-u7-next.exe`，SHA256 `2ebf6197ccde6efa91ee98ee90ad5e360130b73a8e87f3c2eeb22f8d9959e3ad`，本轮未重建或替换它。源码回退用 `checkpoint/20261008-u7-equity-sparse-slots`，运行回退用 U6 整目录。原 `qgqsjdlg.cpp` 可核验三个说明按钮回调，但未在给定源码、桌面执行包和 U6 包中找到对应股权动画媒体与所引 `qgqsmxdlg`/`qdhdlg` 文件；按用户要求跳过缺资源的动画实现。下一步继续逐页核对录屏原文字、按钮和资料目标，补全后才可打新的 U7 验收包；本检查点不代表新的完整包或客户发布。

## U7 股权任意席位与文库测试入口修复（源码候选，待逐页确认）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `52e354cee8058dfcd278e107fa1774b18e478144` / `checkpoint/20260924-qt-equity-ci-guard` 继续，本提交预定标签 `checkpoint/20261008-u7-equity-sparse-slots`。股权页现可把四类股东卡片放入十个席位中的任意空位、在空位间移动；已占位置拒绝移动碰撞。隐藏股东表按席位顺序生成请求和预览；切换场景后恢复占用位置。请求另传可见席位号给既有报告入口，稀疏席位的报告编号与画布一致；未带席位号的旧请求仍按原顺序编号。没有改税率、公式、授权或历史报告分析函数。Qt 交互、54 场景合同、269 组历史报告和 3564 组原函数对照的证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

用户反馈“U6 文库为空”后检查到当时正在运行的是 `build/business-engine/deploy/release/caishui-ui-shell.exe`（U7 测试构建），该目录因上次部署未传 `-LibraryPath` 而无 `library`；Qt 文库测试复现为 0 条。已从下述 U6 完整包复制资料到 U7 测试构建，149 篇文章、1506 份合同及 2962 个源文件/图片哈希核对通过；旧进程须重启才能重新加载目录。U6 完整包的 `program/library/index.json` 和 1655 个条目一直存在、清单与 EXE 哈希未变。用户已在实际 U6 窗口确认“显示 149 篇，已恢复”。U7 测试构建即使补齐资料，仍不等于完整验收包。

已验完整运行包仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。运行回退用 U6 整目录，源码回退用 `checkpoint/20260924-qt-equity-ci-guard`。桌面 `codex-spec.html` 与 `phase1-report.html` 是 2026-09-23 的旧阶段设想：其中 P6 结果渐显及 P3 基础拖放在当前 U7 源码已有实现；原 `qgqsjdlg.cpp` 现已找到，其单个“开始评估”入口调用现有历史股权报告函数，所谓“五种分析模式”不是五个可选择按钮。P2 缺动画/正文、P4 缺课程资源、P5 缺问卷契约，不能按文档旧状态宣称全部可实施。下一步继续核对股权嵌套图及三个动画按钮的原始资源，并逐页检查其余文字、按钮、文章目标；未获完整包与逐页确认前 PR 保持 Draft，不合并、生产部署或客户分发。

## U7 股权页 CI 静态词误报修正（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `6d804db4c4895633c9e3631c0eea1206b960725e` / `checkpoint/20260924-qt-equity-drag-board` 继续，本提交预定标签 `checkpoint/20260924-qt-equity-ci-guard`。股权页新增的悬停提示包含“切换企业”连续字样，被 `tests/ui-shell-regression.ps1` 判作企业管理工作台概念；实际控件仅切换本次股权评估的企业形式。悬停提示改为同义且更明确的“双击在有限公司与合伙企业之间切换”，界面、字段、计算和报告行为均不变。静态回归与上一个检查点的完整 Qt 回归/构建证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；本提交未重新打包。源码回退用 `checkpoint/20260924-qt-equity-drag-board`，运行回退用 U6 整目录。下一步仍需核对原文章目标与其他场景逐页位置、功能；Draft PR 不合并、部署或客户分发。

## U7 股权架构原版拖放席位（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `39adb0b7312d351ccd980557a4d880c3e3652a3c` / `checkpoint/20260924-qt-tax-burden-dual-panel` 继续，本提交预定标签 `checkpoint/20260924-qt-equity-drag-board`。对照原录屏 1:24 空态与 1:28 已放股东画面，恢复四张原程序内嵌的股东身份图、十个白线输入席位及连接线、居中双击切换的企业形式卡片、相同位置的“开始评估”“重置”按钮及下方蓝线结果；Qt 拖放、双击比例编辑、右键或拖出方框删除、真实引擎评估和独立 HTML 报告已接通。结果文字渐显，1248×828 首屏零可见滚动；31 项算税/Qt 回归、UI 壳和 `business_engine` Release 构建通过。截图、日志和逐项差异见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义及保存的 HTML 未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。本检查点仅为源码及 Qt 测试程序截图，并非新完整运行包。源码回退用 `checkpoint/20260924-qt-tax-burden-dual-panel`，运行回退用 U6 整目录。股权页仍缺任意空位拖放和可核实的底部说明文章目标；其他场景尚未全部逐页对齐。下一步核对原文章资源与余下各场景文字、按钮位置，在完整包和逐页确认前 PR 保持 Draft，不合并、部署或客户分发。

## U7 税负率双场景同屏（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `33ff2d314e4c8b46f3f2d4685fb428d8902ddaf6` / `checkpoint/20260924-qt-property-sale-recording-geometry` 继续，本提交预定标签 `checkpoint/20260924-qt-tax-burden-dual-panel`。原录屏的两种税负倒算已同屏显示：白线框可编辑、蓝线框只读；各自调用现有 `vat-sales` / `vat-credit` 引擎、独立测算和清空、结果渐显，完整报告各自另开。结果框 x=321；正向入口第一框上沿 y=423、第二框 y=693，与录屏主要坐标吻合。54 场景零可见滚动，30 项算税/Qt 回归和 UI 壳、`business_engine` release 构建通过；证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。引擎公式、税率、授权、字段语义、原 HTML 保存未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。此检查点是源码及测试程序 Qt 图，并非新完整包。源码回退用 `checkpoint/20260924-qt-property-sale-recording-geometry`，运行回退用 U6 整目录。录屏第一场景另有“可选进项不含税金额”字段，现有引擎合同只有进项税额；为遵守不改公式/字段语义，本轮未造新计算字段。下一步继续逐页核对股权设计拖拽、说明链接和标题文字位置；PR 保持 Draft，不合并、部署或客户分发。

## U7 个人卖房录屏坐标（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `8b980ec457b6ed08751ed85b6433a545d6e55860` / `checkpoint/20260924-qt-people-visible-five-rows` 继续，本提交预定标签 `checkpoint/20260924-qt-property-sale-recording-geometry`。按原视频修正个人卖房页的标题/字段区、测算与清空按钮、蓝线结果框：按钮左上 `(521,378)` 和 `(758,378)`、结果上沿 `430`，与录屏对应测量一致；结果左右边框也回到约 x=212/1199。保留原 Qt 可编辑字段和补充条件，实算蓝框使用原引擎输出，完整报告另开。54 场景零可见滚动及 29 项算税/Qt 回归、UI 壳和 `business_engine` release 构建见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义及保存 HTML 未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；此检查点是源码和测试程序 Qt 图，不是新完整包。源码回退用 `checkpoint/20260924-qt-people-visible-five-rows`，运行回退用 U6 整目录。下一步按完整录屏继续处理税负双场景、股权拖拽和各页原说明链接、文字与交互；PR 保持 Draft，不合并/部署/客户分发。

## U7 多人收入五行与汇总（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0e58557eff5bf0cb7abf25ec0e61a9bf74cad61c` / `checkpoint/20260924-qt-multi-source-single-panel` 继续，本提交预定标签 `checkpoint/20260924-qt-people-visible-five-rows`。按录屏在多人收入表中显示 1–5 行和底部汇总：前两行仍是现有实际参与计算的人，后续空行仅作可双击新增的输入位置，不进入请求；原引擎计算的每人输出与合计逐步显示在浅蓝只读列。Qt 表格与录屏均在约 y=485–715 区间，首屏无滚动。29 项算税/Qt 回归与 UI 壳、`business_engine` release 构建通过；原生空态/实算图和日志见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。引擎公式、税率、授权、字段语义和保存 HTML 未改。

已验完整运行包仍是 U6 `_2`，入口 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；本轮只是源码构建，不是新完整包。源码回退到 `checkpoint/20260924-qt-multi-source-single-panel`，运行回退用 U6 整目录。下一步核对个人卖房按钮/结果位置与其余录屏专属场景文字、链接和交互；PR 保持 Draft，不合并/部署/客户分发。

## U7 多地收入单页输入与结果（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0b41d050aee049fb380f8b01b37de2a1e3bdf10f` / `checkpoint/20260924-qt-recording-input-output-parity` 继续；本提交预定标签 `checkpoint/20260924-qt-multi-source-single-panel`。按原录屏把“多地领收入”的白框输入、测算/清空按钮、蓝框结果连续放在同一面板：按钮横坐标为 `(467,830)`，录屏约 `(467,831)`；结果上沿 `484`，录屏约 `476`。自定义最低工资分支显示附加字段时，自动压缩结果框以维持 1248×828 无滚动；计算结果来自原引擎并渐显，完整报告从独立本地 HTML 打开。修复连续场景切换时移动布局导致的崩溃。29 项算税/Qt 回归通过，54 场景的可见滚动最大值为 0；Qt UI 壳与 `business_engine` release 构建通过。实图、日志及仍存在的录屏差异见 [U7 本轮证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义、保存的 HTML 未改。

**完整运行包仍为 U6 `_2`，本轮没有重新打包**：入口 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，实际 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。源码回退用 `checkpoint/20260924-qt-recording-input-output-parity`，运行回退用 U6 整目录。下一步先按录屏补齐多人页空态五行与汇总、个人卖房按钮位置，再核对剩余专属结构和链接；PR 保持 Draft，未获逐页验收前不合并/部署/客户分发。

## U7 录屏输入、结果与页签排版（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `7dc3586e130ed4da4059f68868bd79db401d2110` / `checkpoint/20260924-qt-income-forms-quadrants` 继续；本提交预定标签 `checkpoint/20260924-qt-recording-input-output-parity`。按用户指定录屏保留工资页 11 个原名页签并去掉可见的多余尾项；原引擎额外三场景可经页签右键访问，打开后仍维持 11 个页签。年薪、多人、多地、多形式、居间费和个人卖房等可见页把共同输入、模式输入、按钮与独立结果框放回录屏对应区域。多人页恢复同表 10 列输入/真实结果，标题和按钮位置贴近录屏。白边输入保持可编辑，蓝边结果只展示原引擎真实输出，计算后约 0.8 秒逐步显现；完整 HTML 报告经默认浏览器另开，字节未改。记录表分页及精简结果使 54 场景在 1248×828 下的整页、表单、可见表格和结果区横纵滚动最大值为 0。Qt 原生空态、计算态、补充条件截图、构建和回归证据见 [U7 本次记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

**运行包仍未更新**：已验完整内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`，149 篇文库、1506 项合同及原 workers/PPT 环境未变。本检查点是源码和 Qt 测试画面，不是新的完整交付包；报告四格式等价、生产账号和 125%/150% DPI 未重验。源码回退到 `checkpoint/20260924-qt-income-forms-quadrants`；运行回退使用 U6 整目录。下一步按录屏继续补齐多人表空态固定行/汇总行、多地及个人卖房按钮与结果坐标，再逐页核对其余专属场景；用户逐页确认前 PR 保持 Draft，不合并、部署或客户分发。

## U7 续做：收入形式四象限（源码候选，待逐页视觉确认）

2026-09-24，仍关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。从 U7 首个源码检查点 `fd66abc50bc790f57947442b8a66d3a575139717` / `checkpoint/20260924-qt-recording-layout-results` 继续；本提交预定标签 `checkpoint/20260924-qt-income-forms-quadrants`。恢复 `income-forms` 录屏的上方共同条件与四象限结构，各区域显示原引擎对应的真实计算说明，字段和导出 HTML 未改。Qt 空态/实算截图、54 场景零整页/表单滚动、算税回归及最终源码构建见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。仍是源码候选，U6 完整运行包、manifest 和 149/1506 资料基线均未变；详细包身份见下一节。源码回退到 U7 首个标签，完整运行回退仍使用 U6 整目录。下一步请用户核对原生截图，再按录屏继续处理税负双场景、原股权拖拽及其他逐页视觉差异；Draft PR 不合并/部署/客户分发。

## U7 录屏尺寸、首屏布局与结果动效（源码候选，待用户确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。分支 `feat/qt-recording-layout-results-20260924` 从 U6 `0c2fb3e2b49fa63ae1ef416bc5fa9b3441b6586d` / `checkpoint/20260924-ui-redesign-u6-internal-acceptance` 出发；本次预定标签 `checkpoint/20260924-qt-recording-layout-results`。Windows Qt 主窗口初始及最小尺寸 1248×828，54 个真实算税场景的原引擎计算、Qt 保存、整页和表单零滚动断言均通过；年薪、居间费六卡、逐月工资和股权席位等页面的真实 Qt 截图、蓝底文字与约 0.8 秒展示动效见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。UI 壳和 `business_engine` release 编译退出 0；算税/Qt 29 Pass、0 Fail、0 Skip。引擎公式、税率、授权、字段语义和保存的业务 HTML 未改。

**运行包未更新**：当前可验的完整内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，实际 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`；本次改动仅存在于新源码构建和 Qt 测试画面，不能把 U6 包当成本次新画面。资料基线仍是该包的 149 篇文库、1506 项合同及原 workers/PPT 环境。源码回退至上述 U6 标签；运行回退使用 U6 **整个目录**。下一步先让用户在聊天中检查 U7 原生截图，再按录屏逐页标出剩余专属编组、插图和交互差异；PR 保持 Draft，不合并、部署或客户分发。125%／150% DPI、四报告严格同输入等价与 U6 的未完成项继续待验。

核对日期：2026-09-24。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物；全部版本限内部开发。

## U6 内部候选包与逐项验收检查点（部分完成，待用户确认）

关联 [Issue #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47)，依赖 [U5 Draft PR #92](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/92)。起点 `074b117969d80b6091c74a8ed62ac4d90838ba6f` / `checkpoint/20260924-ui-redesign-u5-resource-help`；预定标签 `checkpoint/20260924-ui-redesign-u6-internal-acceptance`。应用源码仍是 U5 SHA，本提交只加入内部候选整理脚本、Qt 尺寸/DPI 回归、实际截图和验收文档，不修改公式、税率、授权或报告正文。用 Qt 5.9.0 / MinGW 5.3 i686 `release business_engine -ffloat-store` 重建 EXE，并与已验 `_2` 完整包的 5517 个其他 manifest 文件组合为独立内部候选；Windows 包级脚本在开发候选和中文路径测试副本各自核验 5518 哈希、Qt 平台、149 文库/1506 合同和匿名财务/税务 HTML/PPTX 四份实物，退出 0。最终给用户的无运行日志副本在 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，EXE SHA256 `a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6`；它从已验同 manifest 的测试副本逐文件哈希复制，未在最终路径再启动以保持无日志。运行/复现见 [RUNBOOK](ui-redesign/RUNBOOK.md)。

U6 Qt 算税/界面 28 Pass、0 Fail、0 Skip，分析请求状态、匿名双表、票据实物回归退出 0；当前 Windows 屏幕 2560×1440 / Qt 96 DPI（100%），真实 Qt 主窗口 1248×828、1366×768、1920×1080 截图已核对。执行包 A01–F08 共 55 项：44 Pass、0 Fail、8 Blocked、2 NotApplicable、1 NotRun，详见 [FINAL_REPORT](ui-redesign/FINAL_REPORT.md) 与 [验收矩阵](ui-redesign/U6_ACCEPTANCE.md)。财务 PDF 正例、报告严格同输入/跨格式等价、生产账号、正文全文索引、三份原版动画及说明、全部长内容/键盘巡检和 125%/150% 系统缩放等仍待补齐；U3 逐页录屏与 U4 三票据接口缺口仍开放。此候选仅限内部，不是干净 Windows/客户发布版本。旧 `_2` 完整包原样保留：入口 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2\START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。U6 源码回退到 `checkpoint/20260924-ui-redesign-u5-resource-help`，运行回退使用旧 `_2` **整个目录**及其 START.cmd。下一步请用户核对真实 Qt 截图和 8 阻塞项，补来源/接口与环境并重验 U0–U6；在可用版本验收前不启动 U7、不合并/部署/客户分发。

## U5 资料与原版说明检查点（源码候选，缺资源明确）

关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)，依赖 [U4 Draft PR #91](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/91)。起点 `9fd99b27f3deb912afa25f445f1735be90e4780c` / `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`，预定标签 `checkpoint/20260924-ui-redesign-u5-resource-help`。文库和合同沿用既有 `LibraryCatalog`，界面明确“标题与分类”搜索、系统默认程序预览、真实文件副本与无权限/缺文件状态；没有正文全文索引不宣称全文搜索。课程缺素材与播放器均明示；普通壳“我的”明示缺账号服务，专用账号版继续使用原 `AccountWidget` 与授权，不产生假账号信息。五个原版说明入口按实际源码接入：两处有 16/11 条原文，三处只有缺失动画引用，窗口给出缺资源状态；十个其他弹窗只登记。原文/哈希、入口和未实现能力见 [U5 台账](ui-redesign/U5_LEDGER.md)。计算、税率、授权逻辑、字段语义和报告正文未改。

Qt 5.9 release UI 壳、业务源码及账号本地演练版编译退出 0；已验 `_2` 资料目录下资料测试 16 Pass、0 Fail、0 Skip，算税/Qt 27 Pass、0 Fail、0 Skip，原版说明搜索/关闭与 54 场景保持回归。实际命令、日志及原生 Qt 截图见 [实测记录](ui-redesign/TEST_RESULTS.md)。本分支仍不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，包内源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，149 篇文库、1506 项合同、Excel/PDF workers/PDFium 与原 PPT 环境不变。源码回退到 `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`；完整包回退按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步另建 U6 Issue，按执行包 ACCEPTANCE 逐项记录真实 Pass/Fail/Blocked/NotApplicable/NotRun；U3 逐页视觉、U4 缺接口和 U5 缺资源仍保持 Draft，U7 等 U0–U6 可用验收后再定。

## U4 财税体检与票据能力检查点（源码候选，缺接口明确）

关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)，依赖 [U3 Draft PR #90](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/90)。起点 `2611918a47bb21cfce348f8e49e74e072ca12c3b` / `checkpoint/20260924-ui-redesign-u3-layout-drafts`，预定标签 `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`。财税体检按导入—核对—分析—报告显示四阶段，现有参数、异步请求及报告选择不变；票据处理在 B 蓝白 Qt 页面保留四个录屏页签，只有真实进销项 Excel 分析可操作，其余三个页签说明当前缺失的 PDF/OFD 批量处理、电票开具和工资条接口。进销项文件表只显示所选文件真值；无实际 HTML 输出时保持错误状态和可重试操作。解析器、业务规则、税率、评分、授权与报告正文未改。具体能力见 [U4 台账](ui-redesign/U4_LEDGER.md)。

Qt 5.9 release UI 壳及业务源码构建退出 0；匿名双财务报表经 Calamine 生成财务/税务 HTML/PPTX 四份实物，跨期间输入被拒绝；匿名进销项 XLSX 经现有 worker 生成 HTML/PPTX，缺表头、冲突、损坏/缺文件及不可写输出被拒绝；Qt 状态回归通过，主窗口/算税回归 26 Pass、0 Fail、0 Skip 并捕获财税与票据全窗口图。命令、日志、截图和未验项见 [U4 实测记录](ui-redesign/TEST_RESULTS.md)。本分支不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，含 149 篇文库、1506 项合同、Excel/PDF workers 和原 PPT 环境。源码回退到 `checkpoint/20260924-ui-redesign-u3-layout-drafts`；完整包回退按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步在单独 Issue 进入 U5，核对文库/合同/课程/账号与说明来源；U3 逐页视觉和 U4 缺接口仍在 Draft，不随阶段推进自动标记完成。

## U3 场景展示与会话草稿检查点（源码候选，逐页视觉待验）

关联 [Issue #44](https://github.com/jmgim6276-arch/caishui-suiyue/issues/44)，依赖 [U2 Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `3feeef2ef2232536e14375dcb5b446f5bb2be749` / `checkpoint/20260924-ui-redesign-u2-result-state` 出发，预定标签 `checkpoint/20260924-ui-redesign-u3-layout-drafts`。用户 2026-09-24 明确授权开始 U3 及后续阶段；本检查点在真实 Qt 工作区为 54 场景统一 B 蓝白显示、紧凑行式参数、输入下方的独立结果框及空／错／失效提示，并让字段、金额单位、记录表及股东表在场景切换后按真值恢复。`equity-structure` 的股东表与只读预览共用一份状态；引擎公式、税率、授权和保存的业务 HTML 未改。原始录屏是视觉参照，但通用页尚未逐页验收，居间费六结果框与独立股权对话框仍有差异；逐场景状态见 [U3 台账](ui-redesign/U3_LEDGER.md) 与 [缺口](ui-redesign/GAPS.md)。

Qt 5.9 release UI 壳和业务版源码构建实际退出 0；设置已验 `_2` 包 library 与 Excel worker 的完整算税测试 26 Pass、0 Fail、0 Skip，剪贴板断言因本机桌面会话不可用而显式跳过。命令、日志和真实 Qt 截图见 [U3 实测记录](ui-redesign/TEST_RESULTS.md)。本分支仍不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，资源含 149 篇文库、1506 项合同、Excel/PDF workers 与原 PPT 环境。源码回退到 `checkpoint/20260924-ui-redesign-u2-result-state`；完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步先核对 U3 的独立股权对话框与录屏差异，再为 U4 建立 Issue 并继续财税体检与票据工作区；U3 逐页视觉未完成须保持 Draft。

## U2 结果空状态检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `e2a81221dda3565638333898d97d6a6671d74700` / `checkpoint/20260924-ui-redesign-u2-brand-blue` 继续；预定标签 `checkpoint/20260924-ui-redesign-u2-result-state`。按用户最新反馈，两处 U2 样板未测算、清空、参数失效和错误时显示白底浅蓝边框提示，实际成功结果才显示带边框的 `#103D6B` 深蓝计算明细；年薪页的空状态与成功态结果位置保持一致。`SmartTaxEngine`、公式、税率、授权、字段语义及导出 HTML 未变。Qt 5.9 release UI 壳和业务源码构建退出 0；完整算税回归 23 Pass、0 Fail、2 Skip，真实 Qt 截图与日志见 [U2 实测记录](ui-redesign/TEST_RESULTS.md)。两个 Skip 为未配置资料目录与 Excel worker 的专项测试；当前 Windows 桌面会话剪贴板不可用，复制断言显式跳过，历史通过记录仍在。此源码候选不是已验完整业务包；该包仍是 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。源码回退到 `checkpoint/20260924-ui-redesign-u2-brand-blue`，完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户在聊天中核对两页空状态与实际计算截图；确认前保持 Draft，不进入 U3。

## U2「稳重品牌蓝」配色检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `4e117720caaa0175d8b5670289c4e5d6ded9e789` / `checkpoint/20260924-ui-redesign-u2-original-recording` 继续；用户在 2026-09-24 从三套色板中选择 B「稳重品牌蓝」，并明确原有元素、状态和功能只换颜色、不移除。预定标签 `checkpoint/20260924-ui-redesign-u2-brand-blue`。录屏继续约束首页 24 卡顺序和两个样板的结构／字段；顶栏 `#164B82`、工作区 `#EDF4FB`、选中态 `#DDEBFA`、主按钮 `#1768B3`、结果区 `#103D6B`。卡片原图案保留，Qt 绘制裁掉旧深灰边缘，悬停和键盘焦点改蓝；原结果计算过程只在 Qt 预览换色，`SmartTaxEngine` 及保存的 HTML 原文不变。真实 Qt 截图、构建和回归见 [U2 实测记录](ui-redesign/TEST_RESULTS.md)。Qt 5.9 release UI 壳及业务源码部署构建退出 0，算税回归 23 Pass、0 Fail、2 Skip；本机剪贴板仍不可用，显式跳过本轮复制断言，历史 `replica-full-smart-tax-test.log` 已通过该断言。本候选不是已验完整业务包；该包仍为 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。源码回退到 `checkpoint/20260924-ui-redesign-u2-original-recording`，完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接在聊天中核对首页和两样板空白／计算截图；确认前 PR 保持 Draft，不进入 U3。

## U2 原始录屏唯一视觉基准检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。本次从 `b06eb292d6335d3961ae18e788302f01ef23130e` / `checkpoint/20260923-ui-redesign-u2-visual-replica` 继续；用户在 2026-09-24 确认 4 分 41 秒原录屏为唯一视觉基准。预定标签 `checkpoint/20260924-ui-redesign-u2-original-recording`。Qt 首页采用原程序卡片图，两个样板补正工作区边界与年薪内框／页签；引擎公式、税率、授权和字段语义未改。Qt 5.9 release UI 壳部署构建及业务源码增量编译通过，算税回归 23 Pass、0 Fail、2 Skip；本机剪贴板当前不可用，本轮显式跳过复制断言，前一检查点已通过该断言。原画面与当前 Qt 截图、构建／回归日志见 [U2 记录](ui-redesign/TEST_RESULTS.md)；剩余可见差异见 [缺口](ui-redesign/GAPS.md)。当前已验完整业务包仍是下文 `_2`：源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`、manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，本候选不是该运行包；回退源码到 `checkpoint/20260923-ui-redesign-u2-visual-replica`，完整包仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接核对聊天内首页及两张样板的空白／计算截图，确认或指出 U2 可见差异；确认前保持 Draft，不进入 U3。

## U2 录屏视觉纠偏检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 U2 `1204560e900e756799f50217b5fcb975f29e2fc8` / `checkpoint/20260923-ui-redesign-u2` 出发，按用户最新要求使用原始录屏而非执行包浅色稿作为可见界面参照。本次检查点标签 `checkpoint/20260923-ui-redesign-u2-visual-replica`：Qt 首页为 24 张原序卡片，两个样板显示录屏中的初始字段状态与结果布局；`SmartTaxEngine`、税率、授权及字段含义未改。Qt 5.9 release UI 壳和业务版源码实际编译部署成功；完整算税回归 23 Pass、0 Fail、2 Skip，两个 Skip 为无显式资料/Excel worker 环境的专项测试。真 Qt `MainWindow::grab()` 截图、计算哈希对照和日志见 [U2 纠偏验收](ui-redesign/TEST_RESULTS.md)；本轮没有重新验证四种财税报告、生产账号或完整包。当前已验完整业务运行包仍是下文 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`、manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，本候选不是该运行包。源码回退到 `checkpoint/20260923-ui-redesign-u2`；完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接在聊天中核对三张主画面及两张计算画面，确认 U2 后再定 U3，不自动迁移其他场景。

## UI 重设计 U2 源码检查点（待提交标签，等待视觉确认）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 U1 `226e040ae9029cfd1c0cce78b99cb3fa44a986b3` / `checkpoint/20260923-ui-redesign-u1` 出发，只完成 `invoice-uplift`、`annual-planning` 两个 Qt 样板。预定标签 `checkpoint/20260923-ui-redesign-u2`；release UI 壳、业务版源码和账号版本地演练配置均实际编译成功，Qt 算税回归 23 Pass、0 Fail、2 Skip。完整 HTML 输出与原引擎哈希对照，真实 Qt 截图在 `docs/ui-redesign/screenshots/`，验收记录在 `docs/ui-redesign/TEST_RESULTS.md`。当前完整业务运行包仍是下文 `_2` / `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3`；本分支业务构建尚未做整包四报告和账号运行验收。U2 源码回退到 U1 标签；整体回退到 `checkpoint/20260923-startup-splash-icon-delivery`。下一步等待用户确认样板视觉方向，不自动进入 U3。

## UI 重设计 U1 检查点

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。本次 U1 从 `ed2d73a4b13bd7c6367058f96fe3125d9341e0a5` / `checkpoint/20260923-ui-redesign-u0` 出发，提交 `226e040ae9029cfd1c0cce78b99cb3fa44a986b3` / `checkpoint/20260923-ui-redesign-u1`，新增 Qt 主框架的七项导航语义和 24 场景分组首页。UI 壳实际 release 部署构建与算税回归已通过；完整业务包继续使用下文 `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3`。回退 U1 使用 U0 标签，整体回退使用 `checkpoint/20260923-startup-splash-icon-delivery`。

## UI 重设计 U0 源码检查点

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42)。本轮开发工作树分支 `feat/qt-ui-redesign-u0-u2-20260923` 以 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff` / `checkpoint/20260923-startup-splash-icon-delivery` 为起点。U0 提交 `ed2d73a4b13bd7c6367058f96fe3125d9341e0a5`，检查点 `checkpoint/20260923-ui-redesign-u0`：只记录真实 Qt 基线、测试导航定位修正、54 场景清单与原版截图，不改变应用运行源码。运行包继续是下文 `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3` 对应的完整业务版 `_2`，清单 SHA256 仍为 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。整体回退参考 `checkpoint/20260923-startup-splash-icon-delivery`；当前普通 UI 壳构建不是该完整运行包。

## 固定身份

| 对象 | 身份与用途 |
| --- | --- |
| 本次交付记录检查点 | checkpoint/20260923-startup-splash-icon-delivery；分支 feat/startup-splash-icon-20260923；本提交只登记运行包 |
| 已验证应用源码 | a9c58625d78dbdd47d92f61505bf9f3fe60418d3；checkpoint/20260923-startup-dialog-lazy |
| 本次运行状态 | verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3；完整依赖、原生启动与四种报告已验 |
| 功能起点／整体回退 | 4f1fd048f98b0572f716d6d897e14590ffdb9afe；checkpoint/20260923-equity-dialog-delivery |
| PR 依赖／目标分支 | feat/equity-transfer-dialog-20260923；依赖 [PR #86](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/86) 及前序 PR |
| 完整包／资源基线 | 用户文档目录 财税分析工具验收/股权转让对话框_20260923_完整业务版；基线应用 f55ce769cd5160af3536435b01016ce524d15ca2 |
| 基线 manifest.json SHA256 | 7ed487409cdf20bd0e656779afd734aeff48f6e969293fa34700e57aae1e5987；5518 个程序文件 |
| 当前完整运行包 | 用户文档目录 财税分析工具验收/启动画面与窗口图标_20260923_完整业务版_2；入口 START.cmd；包内标记 STARTUP-20260923-02 |
| 当前 manifest.json SHA256 | 90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f；sourceCommit 为上述应用源码，5518 文件 |
| 当前 EXE SHA256 | 1db920b2fc9bfeba6124a420e70f5b521911184741be7d5c2a007b3c962c78bc |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、release business_engine、-ffloat-store、raster-widgets |

源码 PR 远端为 jmgim6276-arch/tax_consult.app-available（本机 available），Issue 留在 caishui-suiyue。[PR #87](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/87) 为 OPEN / 非 DRAFT；交付时核对远端 head、checks 和固定标签。基线 PR #86 仍 OPEN / DRAFT，股权表单背景额外复核待用户答复；本阶段启动画面通过不改变该结论。

**辨认要点**：窗口仍为 v0.2.0.914，不能仅凭版本号、EXE 名称或时间戳选包，须核对实际路径、源码 SHA、清单。当前入口目录带 **完整业务版_2**。此前文库缺失来自误开 UI 壳；本包保留 **149 篇文库、1506 项合同资料、54 个算税场景**。library、Excel/PDF workers、PPT 模板及环境一起交付。

## 本次改变与验证

- 蓝色 QSplashScreen、现有字体生成的 32／64px 蓝圆柱状图图标；最短显示 1.5 秒，工作区准备好后关闭。无新品牌资产，账号连接不变。见[本阶段记录](startup-splash-icon-20260923.md)。
- 资料模块消除重复列表和重复根目录解析，首次打开时填充列表；计税对话框首次点击创建后复用。完整资料、路径与权限检查、股权／分红别名及月薪入口保持。
- 业务程序实际编译成功；可选账号入口编译成功（不代表生产账号验收）；资料 QtTest 15 PASS、2962 资料／图片哈希；股权及五类按需创建 7 PASS；劳务 4、个体户 3、开票 3、工资综合 5 PASS（PASS 含初始化／清理，旧套件选功能槽）；UI 静态与修改文档链接检查通过。
- 直接启动当前完整包 EXE，以 Windows 原生窗口事件观测：主窗口在 1530ms 出现、启动画面在 **1826ms 完全隐藏**；大／小原生图标均存在且窗口可出现在任务栏。无界面健康检查观测到 0 个可见窗口。证据：包内 acceptance/startup/packaged-window-events.json。
- 两轮视觉预算内，最终有效证据覆盖 480×300／960×600、原生标题栏和大小 HICON；独立视觉结论 **ship**。后续仅优化初始化，无新视觉改动。硬件 DPI、Explorer 文件资源图标及旧固定快捷方式未验。慢硬件／并发负载可能延长启动时长，保留各次失败观测。
- 当前完整包通过 5518 文件哈希、Windows 自检、149／1506 资料及四份财务／税务 HTML／PPTX；开发工具从验收进程 PATH 移除。5517 个依赖和资源与股权基线哈希一致，只有主程序改变。证据：包内 acceptance/bundled-windows/result.json。
- 首轮候选（目录不带 _2）对应 f37eefb8c542cdf59de09ceaa396362be95fe692、manifest 904f23b666628bb4ebeb2fcf9a1a9f8ee760992f4c3c0b35ef9c962c72cffa12，实包启动 2244ms；已被当前包替代，保留供回溯。
- 基线股权外观仍为 `fix`，见[股权迁移记录](equity-income-dialog-20260923.md)。历史票据时间戳字形和 PPT 页数问题见[报告缺口](report-gap-closure-20260921.md)。干净 Windows、断网、生产账号、会计核准样本和客户发布未验。

## 下一次与回退

1. 核对本次交付标签、PR #87 head／checks、PR #86 依赖和当前完整包清单；从带 _2 目录的 START.cmd 打开。旧窗口不会自动切换程序。
2. 本阶段可试用蓝色启动画面、窗口图标及五类计算器；财税文库和合同下载首次进入时装入完整列表。股权表单额外视觉轮次仍待用户答复，不擅自扩张复核预算。
3. 每次提交仍需 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step 及固定标签。合并、生产部署和客户分发未授权。

回退交付记录：checkpoint/20260923-startup-dialog-lazy（应用源码不变）。回退整个启动功能：另建 worktree 指向 checkpoint/20260923-equity-dialog-delivery，运行整套“股权转让对话框”基线包；只替换 EXE 不构成完整回退。

代码、运行包和本次局部文档 changed-and-verified；规则 verified-current，沿用现有逐提交流程；宿主记忆 not-applicable，未改写。生产／客户发布 out-of-scope。旧包、worktree、失败证据和构建文件均保留，未清场。


## 2026-10-13 九模块合并前的模块阶段快照

下文完整保留合并前模块阶段记录；旧 Draft、待验和禁止合并描述属于当时状态，当前结论见 [当前版本](current-version.md)。

# 当前版本与下次续做










<!-- integration-20261013-begin -->
## 本轮合并执行状态（2026-10-13）

用户已确认本轮模块全部验收通过并授权合并，见 [父任务授权记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。本轮合并不含客户发布、部署或清理。

- 本步骤检查点 `checkpoint/20261013-integrate-pr113`；起点／源码回退 `e7425a43211d2295ff7ff9862b243c1491f1ee64`，固定批次起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。
- 本步骤合入 PR113 固定交接 `4ad0d53fa2f938cdc86dc99ea3c6250c4bcbad44`，保留原提交与阶段标签；共享冲突按场景保留两方意图。
- 整合工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`，本地 `codex/module-integration-20261013`；完成整合验证后推送约定整合分支并更新 PR103。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；已验收统一 `_02` 完整包及 manifest／EXE 原身份不变。当前步骤尚未构建新的整合包，未把模块验证当成整合验证。
- 下一步继续固定模块 head 合入，完成整合源码编译、全部受影响模块回归及独立完整候选验证，再核对远端 PR103／标签／checks 后按授权合主线。
<!-- integration-20261013-end -->

## 当前唯一答案

用户于 **2026-10-10 验收通过**财税／年度工资／批量工资统一内部包；[独立验收凭证](ui-redesign/evidence/integrated-financial-payroll-user-acceptance.json)只记录其结论，不推断具体测试。2026-10-12 本轮完善协调恢复入口，模块按各 Issue 的最新用户答复和认领继续；本协调文档阶段没有新程序构建、业务改动或产品发布，独立模块候选不替换统一包。

- 源码仓库：`jmgim6276-arch/tax_consult.app-available`；需求与验收在 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，仍 OPEN，后续评审／合并待办保留。
- [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)目标 `main`，截至本轮核对仍 OPEN／Draft、未合并。验收不构成主线合并、部署、客户发行或清理授权。
- **本批固定源码基线（复用）**：`checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本地标签、远端 peeled tag、PR103 head 与统一源码目录一致；核定时该 head 三个 Source checks 均 SUCCESS。本批不追随浮动 PR head／`main`，也不重建同义基线标签。
- 本轮文档检查点：`checkpoint/20261012-coordination-scope-recovery`；起点／文档回退 `eba68df730edc2a1e93f6502527f05707eefbfa8`／`checkpoint/20261012-coordination-routing`，Runtime 保持未变。文档继续在独立 `slick-emu` 分支的 [PR104](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/104)提交，目标 `codex/integrated-financial-payroll-20261010`；新 head／标签及实际 checks 在该 PR 和 Issue 单独核对，不将文档提交当作模块起点。
- 本机统一源码目录：`C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`，分支 `codex/integrated-financial-payroll-20261010`。本轮文档目录为 `C:/Users/10255/.paseo/worktrees/1j4cssp1/slick-emu`，文档分支的业务源码仍继承固定基线。旧 `lawful-alpacka` 和其他工作树保留，各模块另用独立工作树。

## 本批依赖与 PR 路由

- 核定时远端 `main` 为 `fdef13c0a298ecf482fdf48739023ed418e01e12`，尚未包含统一基线；[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103) OPEN／Draft、未合入，是本批明确的统一源码依赖。
- 财税 [PR101](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/101)（`190c643306df2e7e76e39b00cec85b029f3e1de3`）、批量 [PR102](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/102)（`6c3a2708d46a7eabdc5fe21d34222f114c4addae`）及年度 [PR98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)（`b85382391e43cfd63a8863673fb4f4a207b03021`）均未合并，但 Git 祖先核对确认其源码已在固定基线内，不重复合入或挑选提交。PR101 的三个历史 checks 仍 FAILURE；PR98／PR102 各三个 SUCCESS，不能混写为所有来源 PR 已绿。
- 本批默认路由：各模块任务 PR → `codex/integrated-financial-payroll-20261010`；PR103 → `main`。用户于 2026-10-13 已授权本轮合并；按约定先整合验证再合主线，不另建第二条永久主线。客户发布、部署和清理未授权。
- 本会话承担本批基线记录与共享文件协调入口；`mainwindow`、构建／资源清单、全局样式及统一 `docs/current-version.md` 由整合负责人协调。各模块的目标、路径及验收以对应 Issue 的最新需求／认领确认和模块 PR 为准；模块阶段不得覆盖统一交付结论。模块 Agent 按 [启动说明](module-agent-start-20261011.md)补齐记录，字段不明确时只暂停受影响的实现。

## 直接协调与本轮队列核对

- 当前整合会话为 **Codex**，threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，工作树 `slick-emu`。本机 Paseo Agent 列表没有该会话的登记；不要把该 ID 当作 Paseo Agent ID，也不要因找不到同名项继续等待。更换整合会话时更新本文和 Issue #52 的联系方式。
- 模块把精确场景／函数／路径、消费者和验证写入 Issue 后，使用当前 Codex 的 `codex_tui.send_message_to_thread` 直接通知上述 threadId，消息提供 Issue／范围链接即可。**只写 GitHub 评论不会自动唤醒整合会话**；不要用模块目录名猜通信服务。
- 整合会话每次收到认领申请或模块交接时，先批量检查本批模块 Issue 的最新评论，处理范围已明确的待认领项；确认完成后写回模块 Issue／父 #52 并直接通知模块。缺少业务目标、验收或路径时列明具体缺口，不把它混写成“只等整合负责人批准”。这一处理约定不表示后台轮询或自动文件锁。
- 本批认领及候选交接以 [父 Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)和各模块 Issue／PR 的最新评论为准，不在本文冻结单模块进度。早先 #57／#59／#60 缺目标的记录已被后续明确目标、答复和认领取代，#61 也已有具体任务；不能沿用旧“待澄清／等待协调”句子暂停已确认工作。用户的新答复在原范围内直接实施，Issue 正文／标题及时同步；只有实质扩展共享路径、消费者或业务口径才协调差异。
- 本任务范围内的私有图、日志、来源凭证及同类证据可以继续归档，不为每个文件名重复申请；保留匿名化、原失败和约定的视觉预算。已认领场景内保护原合同的必要生命周期修正写回 Issue 后继续。独立候选的源码、包身份、实际验证与用户验收在模块 Issue／PR 分别记录，不替换统一 `_02` 入口。

## 已验收完整运行包

- 唯一入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。
- Runtime `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`／`checkpoint/20261010-integrated-package-staging`。文档与非执行性注释变动没有生成新 EXE，运行源码 SHA 不改。
- manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE SHA256 `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。交付清单保留装包当时待验字段，后续验收由独立凭证承接，不改写原清单。
- 资源基线 manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，追加工资两份外置数据。包含 5521 个运行文件、2 个辅助文件、149 篇文库、1506 项合同及 Qt／PDFium／workers／原 PPT 环境。
- 统一配置 Qt 5.9／MinGW 5.3 i686 `business_engine` Release `-O2`，全局不添加 `-ffloat-store`，沿用既有注销报告单文件规则。历史编译、工资 56 Pass／0 Fail／1 按需截图 Skip、真实 Controller、状态／阅读、匿名票据与四类导出范围见 [整合记录](ui-redesign/FINANCIAL_PAYROLL_INTEGRATION_20261010.md)及 [包级证据](ui-redesign/evidence/integrated-financial-payroll-package.json)，不作为本轮重新运行的业务测试。
- 未验干净 Windows、生产账号、全部原版报告等价和客户发行；分享及票据其他三页仍缺接口。本轮不新增视觉证据。
- 此前基线阶段已核验 manifest 的 5521 个运行文件及 2 个辅助文件长度／SHA256，两份工资外置配置与源码一致；三份原模块回退包仅核对入口、manifest 和 EXE 身份。结果及核定时依赖状态见 [基线核对凭证](ui-redesign/evidence/module-baseline-20261011.json)。本协调文档阶段仅复核 manifest／EXE 身份，不重做逐件或业务运行，不推定完整回退包校验。

## 新 Agent 恢复入口

1. 核对源码仓库和 PR103 实际状态，取得本批固定标签并解析为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；对照 Git、远端标签与当前文档，保留不一致或未提交工作。不要仅按目录时间、版本号、浮动 `main`、PR103 新 head 或 PR102 选择基线。
2. 在独立工作树读取 `AGENTS.md`、本文、[模块工作流](module-development-workflow.md)和 [任务模板](module-task-template.md)；按变更类型读取领域、代码概览及报告规范。旧工作树未包含这些现役规则时先更正基线，不把聊天记忆当作替代。
3. 使用 [可复制启动说明](module-agent-start-20261011.md)，将模块目标、允许路径、共享文件认领及验收步骤写入该模块 Issue，并按上述联系方式直接通知整合会话。本批共享装配与统一版本入口按场景块协调；已确认范围内继续实现，不为同一项认领重复停工。尚未收到具体模块任务时只核对、补任务正文，不自行选择新功能。
4. 模块 PR 统一指向上述整合分支并声明 PR103 依赖。依赖变化或合入后重新核对差异与测试，本批起点仍保留；下一批才选择新的已验证检查点。按各模块最新目标推进候选和用户验收；合并和清理另等明确授权。

## 回退与保留现场

- 本轮协调文档回退：`checkpoint/20261012-coordination-routing`／`eba68df730edc2a1e93f6502527f05707eefbfa8`；直接联系入口的原交接：`checkpoint/20261011-module-baseline-handoff`／`aecb7f40d4834595a08abcb1613aca821f959bc0`；启动基线文档回退：`checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；此前知识文档回退：`checkpoint/20261010-module-workflow`／`701deef16f1091dde9c7b571c70b24007f59b1f1`；整合前源码回退：`checkpoint/20261010-financial-review-source`／`190c643306df2e7e76e39b00cec85b029f3e1de3`。恢复源码使用另一个独立工作树，保留当前现场。
- 新模块运行候选回退到当前已验收 `_02` **整目录**。如需回到整合前，财税入口为 `C:/Users/10255/Documents/财税分析工具验收/财税体检_改版_20261010/START.cmd`；年度／批量入口位于 `C:/Users/10255/.paseo/worktrees/1j4cssp1/ignorant-racoon/build/annual-planning-worktree/build/annual-preview-20261010/START.cmd` 和同层 `batch-preview-20261010/START.cmd`。这些是分模块历史回退，不是另一套统一产品；具体身份见基线核对凭证，不能只覆盖 EXE。首次无 `_02` 后缀的失败暂存仍不可用。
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

## Issue #56 输出编排续做（2026-10-12，decent-turkey）

上个模块阶段的“待样例”现已解除：原引用路径漏了子目录，实际找到 `C:/Users/10255/Pictures/Screenshots/年终奖规划/屏幕截图 2026-10-12 102337.png` 并读图，SHA256 `0b2e6faa65703390f059c46d6a2b63b11ba209a417f8f68924febcd49fb2bb46`。无需用户重新上传。此段仍只记录模块阶段，不改写统一交付结论。

- 本批任务起点继续为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；续做起点为本模块 `00596b231c0457e01f70a24c2fd0f5732edb4018` / `checkpoint/20261012-salary-measurement`，新阶段标签 `checkpoint/20261012-salary-output-layout`。同分支／同 [Draft PR105](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/105)，目标及未合入 PR103 依赖不变，不追随浮动版本。
- 私有三块 formatter 按样例恢复各三行及合并相加公式、两方向节税和相等提示；统一蓝白配色保留。裁掉的工资输入不猜参数，不声明工资逐数字等价。共享主窗口测试仅补本任务的文字／恢复几何及捕获时序；私有测试引用既有 resources.qrc，未改全局资源清单或公共引擎。
- 本轮原生组件51 Pass / 0 Fail / 0 Skip，主窗口受影响槽6 Pass / 0 Fail / 0 Skip，9项静态检查通过，测试与业务Release增量编译退出0。业务EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`，仍仅构建产物，没有完整新候选包／包级验证。
- 两轮各14张真实Qt主窗口图及finish review：第1轮整批未过（1360空态残留31px月份行空间）；只修捕获等待和新增恢复断言，第2轮14张通过本范围检查，无遗留重大／次要问题。两个尺寸下三行内容、固定位置、图标及年薪空公积金完整；截图预算2/2，不能自动再拍。证据见[模块记录](ui-redesign/SALARY_MEASUREMENT_QT.md)和[证据](ui-redesign/evidence/salary-measurement-20261012.json)。仅测试程序视觉检查，不是正式EXE部署或用户验收。
- 统一Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；上方已验收 `_02/START.cmd`、清单／EXE哈希与资源基线保留。未合并、发布、清理或覆盖其他Agent目录。干净Windows、生产账号、全报告等价及模块用户验收未完成，Issue OPEN、PR Draft。
- 回退源码用本批固定基线另建worktree；仅撤本轮输出续做可从上个模块检查点另建。运行回退使用已验收 `_02` 整目录。下一步核对本标签／PR head及实际checks，审阅输出和证据，再由用户及整合负责人安排模块验收／完整候选包验证。

## Issue #56 独立试用包交接（2026-10-12，decent-turkey）

用户明确指出前两阶段缺可直接打开的试用包，本阶段补齐内部独立候选；此前“没有新完整候选包”的结论限于当时源码阶段。统一已验收版本及上方正文保留，不改写统一交付结论。

- 本批固定起点仍 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本阶段源码／运行起点 `ebb12b166d6c29c16930669b6b9c00f27b634caf` / `checkpoint/20261012-salary-output-layout`，无新业务代码，沿用其已实际编译的业务EXE；构建核对 `mingw32-make -C build/salary-business -j2` 退出0、目标已最新。交接检查点 `checkpoint/20261012-salary-package-handoff`，同Draft PR105／未合入PR103依赖，远端head及新checks交接时另核对，不沿用旧成功。
- 独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/decent-turkey/build/salary-measurement-preview-20261012_01/START.cmd`。双击后进入 **智能算税 → 工资个税规划 → 个税测算**。本包Runtime `verified:ebb12b166d6c29c16930669b6b9c00f27b634caf`；manifest SHA256 `a6ee37a07ce449e229b8c9d59361efa2beb99896c6bd8c7c86274d673dbbdd50`，EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`。文档交接提交不改变实际运行源码SHA。
- 从已验收 `_02` 清单复制完整依赖，5520个program文件＋START共5521个运行项、3个辅助文件（原匿名示例／说明及新模块说明）；5524项逐件长度／哈希全通过，program无未声明文件。Qt／PDFium／workers／149篇文库／1506合同／原PPT及两份工资配置保留，资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。没有取PR106源码或包作基线。
- 本轮包内实际EXE `--update-health-check 0.2.0.914` 退出0，去掉开发Qt路径，检查包内workers、模板及Python/PPT依赖；用包内Qt DLL／plugins和主窗口的文库／工资JSON复跑组件51／主窗口6通过，共 **57 Pass / 0 Fail / 1按需截图Skip**。组件部分规则夹具仍读相同SHA源JSON，主窗口配置来自候选包；单独Qt5Test.dll仅在核验工具目录，不加入运行包。没有追加截图轮次（仍2/2）。
- 统一Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；已验收 `_02` 清单和EXE哈希再次复核未变。本包只作本模块内部试用，未用户验收；未重跑install verification／四类报告导出、干净Windows、生产账号、全报告等价或客户发行。未合并、清理或覆盖其他Agent目录。
- [模块说明](ui-redesign/SALARY_MEASUREMENT_QT.md)及[包证据](ui-redesign/evidence/salary-measurement-20261012.json)记录入口、清单、真实退出码及未验范围。下一步用户试用三个结果区及年薪空公积金／尾部；源码回退固定起点另建worktree，运行回退使用已验收 `_02` 整目录，不能只换EXE。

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

## 逐月测算 / Issue #61 模块阶段（2026-10-12）

本分支模块记录，已获slick-emu协调；不改变上方唯一已验收统一包结论。固定源码起点仍 `checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，worktree／分支 `maniacal-monkey`，模块PR目标 `codex/integrated-financial-payroll-20261010`，PR103 OPEN/Draft未合入依赖保留。用户截图与口径、共享路径和验收见[Issue61](https://github.com/jmgim6276-arch/caishui-suiyue/issues/61)及[模块说明](ui-redesign/MONTHLY_PAYROLL_20261012.md)。

预定源码检查点 `checkpoint/20261012-monthly-employee-ui-source`；新按人12列表、工资正算倒算、严格Excel导入、全员Excel导出及无滚动分页已实现。实际私有8/0/0、专属主窗6/0/0（含1248×828、1360×860、125%Qt）、全量56/0/1按需截图Skip；UI壳／business_engine均实际Release -O2构建，保留单文件规则；两轮视觉fix→ship只覆盖本页两项修正。失败和未验边界在模块说明保留。

Runtime候选 `pending:checkpoint/20261012-monthly-employee-ui-source`，拟独立完整入口 `C:/Users/10255/Documents/财税分析工具验收/逐月测算_蓝白同屏_20261012_01/START.cmd` 尚待装包；统一实际Runtime仍 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，_02入口及manifest／EXE哈希保持上方身份。未验真实扣缴端全部导出格式、用户验收、干净Windows／生产账号及全部原版报告等价。源码回退固定基线另建worktree，运行回退统一_02整目录；下一步提交源码检查点／Draft PR，再逐件核验独立包并实际启动交付，不合并／发行／清理。

模块交接更新：源码／候选Runtime `444d5378b3b4b48eb37972da854c79d3ee848255`／`checkpoint/20261012-monthly-employee-ui-source`；预定交接标签 `checkpoint/20261012-monthly-payroll-package-handoff`，后续仅本模块打包辅助文件处理与文档／日志／证据，不改应用源码或EXE。独立完整 `逐月测算_蓝白同屏_20261012_01/START.cmd` 已实际打开主窗并正常关闭；manifest SHA256 `086688d6be6bc1e8549738f9c03ab13630b0433af72f4403b4aac7323c0cf3cb`，EXE SHA256 `b71a1fa5caa88e8660f0c639ac2f98b5e5422fd1663afb537d6db95a275053b3`。5525条文件长度／哈希、包内健康及安装／匿名四类实际导出通过；详见[包证据](ui-redesign/evidence/monthly-payroll-package.json)。[PR113](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/113) OPEN/Draft，目标整合分支；源码head三个Source checks为SUCCESS，最终交接head另行核对，不能沿用旧head结果。当前本模块状态为独立候选待用户验收，统一已验收_02及本批固定起点不变。下一步用户从独立入口导入monthly-input.xlsx／匿名实际申报数据验证并把具体结果写入Issue61，之后按授权整合，不把独立候选当成新的统一交付。


## 2026-10-13 主线合并前最后门槛快照

原始时点保留如下；现役结论见 [当前版本](current-version.md)。

# 当前版本与下次续做

用户已验收本轮九个模块并授权合并，见 [Issue52授权](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。本阶段已在独立工作树保留历史合入 PR104–113，完成源码编译、整合回归与独立完整包验证；PR104–113已通过保留历史的合入进入约定整合分支，远端逐一确认MERGED。PR103最新head检查完成后按授权合main。客户发行、部署和清理不在本轮范围。

- 当前交接检查点：`checkpoint/20261013-module-integration-merge-gate`；本阶段起点 `9ebccdeff2dec7655e3630e9f7332f49199c362c`，运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`。仅补远端状态／隐藏进程启动证据，EXE与manifest身份不变。
- 下一步主线merge commit预定标签 `checkpoint/20261013-module-integration-main`，基点／回退为合前main `fdef13c0a298ecf482fdf48739023ed418e01e12`，Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`；合并后重编及回归，再核对主线标签和交接。
- 本批原起点 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 已被九个模块共同使用，保留历史。下一批在主线整合完成后选用新的固定交接检查点，不追随浮动 head。
- 当前工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`；本地短期分支 `codex/module-integration-20261013`。约定路由保持模块 PR → `codex/integrated-financial-payroll-20261010` → [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103) → main；PR104–113已MERGED到远端整合分支，PR103仍Draft等待其本阶段精确head checks；各本地短期分支及旧工作树均保留。
- Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`（本机完整内部候选）；当前唯一整合入口 `C:\Users\10255\Documents\财税分析工具验收\财税工资_全模块整合_20261013_01\START.cmd`。manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`；资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。
- 当前已验收旧统一包保留：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；manifest SHA256 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。
- 编译配置 Qt5.9 / MinGW5.3 i686，`business_engine` Release `-O2`，全局无 `-ffloat-store`，原注销报告单文件规则保留。完整产品内部候选与默认 app UI 壳分别识别。

## 完整内部包

本机包内健康／安装退出0；四份财务／税务HTML/PPTX真实导出并核验两个PPTX的ZIP CRC、全部XML和五模板逐页循环。5527运行项与3辅助项逐件长度／SHA256通过；包内EXE隐藏进程实际创建主窗口、响应原生消息并正常关闭，无截图或用户交互验收推定；149篇文库、1506合同、Qt／PDFium／workers／原PPT环境及工资／最低工资／补偿金资料齐备。程序版本仍0.2.0.914，以源码／manifest／EXE区分身份；整合候选用户验收尚未记录，模块验收结论不自动延伸。见 [包级证据](ui-redesign/evidence/module-integration-package-20261013.json)。

## 验证、来源与依赖

本次完整共享回归 77 Pass / 0 Fail / 2按需捕图Skip；六项模块专属测试、真实匿名财税Controller、状态、阅读、结果流程和票据导入均完成，详见 [整合记录](ui-redesign/MODULE_INTEGRATION_20261013.md)与 [源码证据](ui-redesign/evidence/module-integration-source-20261013.json)。9项静态检查通过；业务源码与测试实际编译退出0。静态 checks 与本机构建、运行验证分别记录，不代替用户整合包验收。

PR105–113 用户确认模块已验收；PR112 使用最新 `5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包含其已交接的页签串页修复，不使用粘贴信息中的旧 `9504a6b7`。私有模块实现、原源码提交、标签及候选包保留。模块／协调 PR 的固定 head 各三个远端检查 SUCCESS，远端已逐项核对MERGED；完整记录见 [合并门槛凭证](ui-redesign/evidence/module-integration-merge-gate-20261013.json)，PR103新head另行核对不沿用旧checks。

PR101财税、PR102批量和PR98年度源码已在原统一基线祖先中，不重复挑选；PR101历史失败保留。main 核定起点 `fdef13c0a298ecf482fdf48739023ed418e01e12` 是整合源码祖先；合主线前重查远端 head、依赖与当前整合检查。

奖金实际最小窗口回归通过；在此基础上再人为压缩39px的历史压力用例仍失败，本次复现并保留 [原记录](ui-redesign/evidence/bonus-planning-20261012.json)，不宣称完整bonus套件零失败。未验范围仍为干净Windows、生产账号、全部原报告同输入等价、客户发行；本轮不新增截图，原视觉预算及失败日志保留。分享及票据未接入的其他三页不推定完成。

## 回退、协调与续做

源码回退在新 worktree 使用原固定 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 或合前 main `fdef13c0a298ecf482fdf48739023ed418e01e12`，保留当前现场。运行回退使用旧统一 `_02` 整目录，不能只替换 EXE。所有旧包、模块工作树、分支和输出保留；全局记忆不在本轮范围。

整合协调仍为 Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，原 `slick-emu` 会话；此 ID 不是 Paseo Agent ID。Issue登记后以 `codex_tui.send_message_to_thread` 直接通知，GitHub评论本身不会自动唤醒会话。已确认范围内继续工作，只协调实质范围差异，不能沿用历史等待句子停工。

下一步核对本标签与 Git，推送本阶段head／标签并同步PR103；检查其最新head与远端checks后按授权合main，再验证主线应用源码树／构建与回归并记录主线交接。保留旧目录与所有现场。

[本轮历史启动快照](module-agent-start-20261011.md)用于解释已完成批次；新任务先读取本文和 [模块工作流](module-development-workflow.md)。[历史版本](current-version-history.md)保留全部模块阶段／旧检查点／原验收证据，旧“当前”不覆盖本文。

---

## 2026-10-21 归档：截至 2026-10-18 的版本与模块阶段原文

> 以下完整保留本轮起点的版本文件。旧“现役”、未合并、pending、会话地址和路径均是当时快照；现役入口只看 [当前版本](current-version.md)。

# 当前版本与下次续做

## 2026-10-18：统一交付入口（四模块＋六类报告中心）

[整合PR146](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/146)；[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。用户已授权合并固定PR142–145，移除视频课程，报告中心先接六类既有入口。文档检查点`checkpoint/20261018-report-center-verified`，base与运行源码`33b6de3b8532541433c8d59cef46ad1b3ce77f72`，产品app树`471c203f4cf2893ed5a740fed97080236634f7c9`。目标main，整合合并检查点`checkpoint/20261018-report-center-main`；最终远端合并状态及主线回归附于Issue93。下方记录均为阶段历史，以本入口为准。

本机完整包唯一入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`。manifest SHA256 `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE SHA256 `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。Release -O2/Qt5.9/MinGW5.3，无全局-ffloat-store；全部5564项资源继承invoice_fix_02清单124b8af7，缓存例外按相同原hash从existing_fix_02取回。新包运行验证另存证据，清单pending字段是封包时快照，未覆写其身份。

02健康exit0、仅系统PATH匿名安装exit0：149文库/1506合同，财务与税务HTML/PPTX生成通过；周转8P且缓存仍5ed0bda1；最新源码报告中心5P。实际START PID25400/包装进程6176均正常退出，响应/完整标题/本包Qt插件通过，2.291秒，0截图/无强杀。源码阶段已有跨模块44P、公司类型12P、股权收入11P、股权自动打开6P、票据queued5P、九静态检查；报告中心原生两尺寸2图无裁切。双轴独立复审无阻断，独立验包前后5564项核对记录见`docs/evidence/integration-report-center-20261018/final-package-02`。

01包因周转改写缓存被否决并保留；修复为Python隔离进程显式-B，非业务算法变化。旧套件初始行假设失效及测试重置后悬空指针失败保留；专用测试只重新查表，原断言不减。CI实查FAILURE，GitHub注释为付款/额度导致作业未启动，不能称CI通过。整合回归与用户验收分开；生产账号、干净Windows、全报告等价、R10完整恢复未完成。

源码回退固定`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`另建工作区，运行回退完整`Caishui_20261017_existing_fix_02`。原分支、工作区、包均保留；本次不清理、不客户发布。下一步先核对上述源码标签/PR/完整包身份，使用02包人工试用六入口并反馈具体模块问题；不再接入历史列表、归档或检索。

## 2026-10-18：统一包周转缓存修复（新候选待验）

当前源码检查点 `checkpoint/20261018-report-center-cache-fix`，base/源码回退70b523819e10086719501a76aaba42fc9a754d20。四模块与六报告入口范围不变。01完整包健康/安装通过、周转8P，但周转后sitecustomize.pyc由清单5ed0bda1…变为8d402349…，01保留作失败证据，不交付。嵌入式Python隔离模式忽略环境变量，周转进程补显式-B；重编生产EXE与周转测试退出0，修后8P且缓存hash不变。

02候选待构建与完整验证，Runtime pending。旧invoice_fix_02该缓存也已漂移，新包仅从existing_fix_02取清单完全匹配的同一文件（294字节/SHA256 5ed0bda1cff461bc6e80d3fffd97cefde27a7b317db53cc118b15cbece9013c0），其他资源逐项验证原清单；旧包不改。下一步02包health/安装/周转/实际START及前后全量hash，再合主线。旧主线回退2dfc08fda9b6a750fe7060828d6166358ebc8ce2。现役说明同步当前六入口及票据能力；不清理、不客户发布。

## 2026-10-18：四模块统一整合与六类报告中心（源码验证，完整包待验）

[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。用户“合并.txt”授权PR142–145固定提交整合，另明确移除视频课程、报告中心先接已有入口。本阶段检查点`checkpoint/20261018-report-center-source`，base为四模块整合435a554，公共起点e3d688191af15bfe8bcf53f588d16a1a5405b8f5；主线回退2dfc08fda9b6a750fe7060828d6166358ebc8ce2。四模块来源、六入口/输出/权限映射见[整合记录](REPORT_CENTER_INTEGRATION_20261018.md)。尚未宣称远端合main。

完整业务Release编译exit0；报告中心离屏5P/原生5P，两尺寸2张图完整；跨模块44P、公司类型12P、股权收入原生11P、股权自动打开原生6P、票据真实queued主窗5P，九静态通过。旧股权测试假设初始两行失效及专用测试重置后持旧表指针的崩溃均保留；后者仅修测试重新取表，产品未改。证据`docs/evidence/integration-report-center-20261018`，不称全部历史套件通过。

新统一完整包pending，资源固定继承invoice_fix_02 manifest124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5全部5564项，含PDF worker及周转worker/template。当前旧统一Runtime4796a156c58f162790ae065f26479a31c76e8ef5和完整existing_fix_02保留。下一步组新包、health/匿名财税四报告、实际START、资源全量核验，再合主线并更新唯一入口。R10、生产账号、干净Windows、统一包用户验收未完成；不清理、不客户发布。


## 2026-10-17：本机续开发与PPT缓存修复（本机候选已验证，待用户试用）

任务[Issue87](https://github.com/jmgim6276-arch/caishui-suiyue/issues/87)，源码起点/回退`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`。修复源码检查点`checkpoint/20261017-local-ppt-bytecode` / `4796a156c58f162790ae065f26479a31c76e8ef5`；本次仅补验证记录，交接检查点`checkpoint/20261017-local-development-handoff`，app树保持`6489fcd16b610af422fffae9e528729638f4ca43`。Qt5.9/MinGW5.3 i686、Rust1.88、开发Python3.11与PowerShell7已配置；原基线业务EXE全新编译，修复后增量编译及部署退出0。9项静态、原跨模块44P/0F/0S、Rust解析器3P/0F及release构建通过。仅修复原版PPT进程写字节码缓存：真实Execute回归修复前exit2、修复后exit0；公式/正文/UI未改。

Runtime已验证：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`；运行源码`4796a156c58f162790ae065f26479a31c76e8ef5`，manifest SHA256 `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`，EXE SHA256 `2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`，Release -O2、无全局-ffloat-store。资料、worker、PPT运行时和Qt DLL沿用原包声明文件，基线manifest `f35e8afcd85bf2aa216fb5a34cef0614aec411e76451eec67c545badb99b4b8f`；仅替换业务EXE并重建身份清单。仅系统PATH的offscreen健康/匿名安装验证均exit0，149文库/1506合同、财务/税务HTML/PPTX四报告通过，17/21页PPTX的CRC/XML及HTML资源存在性通过；导出前后5561文件全量长度/hash均通过。证据：本机`CaishuiDev/evidence/20261017/fixed-runtime-03`。原桌面包保持保留，运行源码e88d、manifest f35e8afc、EXE1ed9ad4d身份未改。

详见[本机开发与验证](local-development-20261017.md)。整包用户验收、干净Windows、原生界面人工试用和全部报告等价仍待验，历史已知问题未在本轮解决。下一次先核对本交接标签、PR head与上述manifest，再按现有问题逐项完善，优先复现个体户清除状态问题；不重做已验收模块。保持草稿提交，不合并、不部署、不客户发布。

## 2026-10-16：20个已验收模块统一整合

用户以《最终合并资料》验收20模块并授权合并；[整合PR138](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/138)已MERGED，交接head `d45c55db6ddd1f8300656cd9f8fdd2145265b325`，主线整合提交 `18a007b13973a941e5341b85d13b3e937ff8dc0f` / `checkpoint/20261016-next-integration-main`。20个模块PR117–120、122–137逐个实际MERGED、head与验收来源一致，20份原提交均为main祖先，完整列表见[来源清单](ui-redesign/integration-20261016/module-sources.json)。任务[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)保持整体新包验收待记；下方各模块“待用户验收”属于历史记录，本轮模块验收以用户最终合并资料为准。

本次交接文档检查点 `checkpoint/20261016-next-integration-closeout`，起点/文档回退为18a007b，Runtime保持e88d。主线app树 `56f76c024ba052c5919d0b10f04900d3c81a1bfc` 与运行源码完全相同；合main后重新执行qmake/make成功、复用已验证对象（make提示Nothing to be done，并非全量重新编译），EXE hash不变；重新执行跨模块44P/0F/0S，PID释放。证据见[主线核对包](ui-redesign/integration-20261016/main-verification.zip)。共同业务起点仍为11d，整合前main回退a2dc605；源码恢复另建worktree，原现场保留。

完整business_engine Release -O2已编译成功（Qt5.9/MinGW5.3 i686，无全局-ffloat-store）。共享冲突按实际消费者合并；新增21场景×两尺寸A→B→A检查，修复税负率倒算成本页继承买车页样式。九项静态检查通过；原数值/全文断言保留。各模块定向与旧工资回归、失败分类详见[整合记录](ui-redesign/NEXT_MODULE_INTEGRATION_20261016.md)，不宣称全部测试通过。

Runtime：已验证新统一内部包 `C:/Users/10255/Documents/财税分析工具验收/财税工资_20模块整合_20261016_02/START.cmd`；运行源码 `e88dce922df6f819781d0f732bb259d8b3425b9b`，源码检查点 `checkpoint/20261016-next-integration-source`。manifest SHA256 `f35e8afcd85bf2aa216fb5a34cef0614aec411e76451eec67c545badb99b4b8f`，EXE `1ed9ad4d0afd8ada97d23540a89c1d007e26af1e83962842368b1459cbf7901d`，资料基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。5561个声明文件全量长度/hash一致；唯一未列文件为测试启动生成的syylog日志。新包用户整体验收待记。

包身份阶段检查点 `checkpoint/20261016-next-integration-package`，起点/源码回退e88d，Runtime保持上述已编译源码。第二包在仅系统PATH环境健康exit0、149文库/1506合同及四份匿名财税HTML/PPTX安装验证exit0；17/21页PPTX的ZIP/XML及五配色跨页结构通过，不增加报告等价结论。实际START原生主窗口响应WM_NULL、正常关闭exit0，包内qwindows.dll路径/hash已核，所有测试PID释放。新增截图0张。首包缺Qt5PrintSupport.dll的exit3221225781失败保留；第二包补同工具链打印DLL/插件。下一步请用户试用本节唯一新包入口，统一新包验收结论登记Issue66；不重做已完成模块、不开新业务任务。

20261013_01旧包manifest/EXE hash再次核对不变；两份模板只在新包恢复。运行回退继续使用20261010_02整目录，旧包/其它工作树均保留。PR138远端源码检查实际FAILURE，逐项annotation为GitHub计费/额度阻止启动，不作通过。未部署、未客户发布、未清理。PR121养老金后台不在本20项授权中，未纳入、未启动。

已知限制继续可见：原冻结模块复现的个体户清除状态、居间社保测试初始报告状态、买车特定输入3px滚动，以及奖金39px额外压缩失败；旧跨模块测试部分仍要求新设计已取消的单位/私有字段。干净Windows、生产账号及所有报告完整等价未验。

## Issue 82 / 82-R2 参考布局修订（2026-10-16，待用户试用）

本分支仅劳务报酬（互联网），沿 [PR136](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/136)；起点及本阶段源码回退 `f6fd138e11b605a6d16e385f45e36862af55e48a`，检查点 `checkpoint/20261016-internet-labor-reference-layout`。统一现役包仍为下文20261013整目录，未覆盖、未合并、未客户发布。

按10月16日用户新图改为三列逐月输入、快捷填入、按月预缴与年度汇算两段；原版逐月表及汇算两段正文直接显示，原公式不变，固定元，社保/专项弹窗，220ms结果反馈动画。年度保存保留完整原始HTML；仅计算月度时导出月表，避免输出未经扣除确认的年度结果。修复隐藏任职控件切页残留。

完整业务Release编译成功，EXE SHA256 `7d19052c22b9c16aaf21127230475f91003b7ce96d77312717f93e5b14dbbd1d`。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_劳务报酬候选_20261016_01/START.cmd`；源码及清单由包内manifest绑定本阶段提交，Runtime `checkpoint/20261016-internet-labor-reference-layout`，不替代统一现役包。

七业务槽原生回归中六槽通过，新机械槽发现输入裁切，修后定向通过3P/0F/0S；最终弹窗/保存及两尺寸截图批次3P/0F/0S。年度原始42样本×两尺寸全文与文档边界通过，ABA输入恢复和控件唯一性通过。不是最终冻结全七槽重复执行，也不证明动画每帧及全产品UI通过。引擎15P/0F/0S、九项静态检查通过。

用户追加的首轮四图：两个主页面视觉失败，两个弹窗完整；后续明确追加的两张主图已执行并通过本机核对，年度文字重叠、输入边框裁切及外层滚动已修复。图标20px上限曾把同行输入压到20px，改图标垂直居中后实际24px、内容22px，达到字体19px和最小23px要求；Qt段落行高改用百分比。全部失败日志保留；截图额度已用完，不自动再拍。

最终包依赖健康exit0、PID2660正常释放；5527运行文件和2辅助文件逐项核验通过。运行源码`74488c4800e99c7c39caf30f49988a4153006430`，manifest SHA256 `8c46602b34751584f8c3cc58b769436fc0a072db49ca73af69f31bbdd7eeb009`；health凭证绑定同一源码/清单/EXE。源tag远端peeled与PR136 head一致，OPEN Draft，三个checks均FAILURE且annotation确认因账户付款/额度原因未启动，不称CI通过。文档收尾检查点`checkpoint/20261016-internet-labor-reference-handoff`；文档提交不替代运行源码，下一步用户试用该候选，未授权合并。此前匿名安装验证exit0，149文库/1506合同及财税HTML/PPTX四报告生成通过，来源为前一UI构建，缺UTC起止，不冒充最终EXE重跑或视觉等价。用户试用待验；offscreen消息框崩溃、历史全套UI基线失败、干净Windows未验仍保留。详见 [模块修订记录](ui-redesign/INTERNET_LABOR_20261014.md)与 [阶段证据](ui-redesign/evidence/internet-labor-r2-20261016.json)。

## Issue 82 模块开发阶段（2026-10-15，待验）

仅本分支互联网劳务页面，检查点 `checkpoint/20261015-internet-labor-inline-draft`；业务起点／源码回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，PR 目标 main。统一现役包及下文验收结论不变。

本模块完成蓝白季度输入、固定元、社保及专项弹窗接入、内联结果宽度适配和旧结果缓存清理。当前完整业务 Release EXE SHA256 `47f0c3fd804688aa65ac0124c163ac9161ed111ec80042689f6da3f0434e2c4b`；候选暂存 `build/internet-labor-candidate-declared/START.cmd`。运行状态 `pending:checkpoint/20261015-internet-labor-inline-draft`，不得称为同屏可验收版。候选最终源码与manifest身份由包内清单记录。

本轮引擎定向15 Pass/0 Fail，正式字体/QSS无模态offscreen专属5 Pass/0 Fail；结构静态检查通过。完整包offscreen依赖健康、149文库/1506合同及匿名财税HTML/PPTX安装验证通过，不代表原生窗口或报告视觉等价。原生完整交互/固定尺寸测试待执行；offscreen弹窗崩溃、完整内容高度限制及基线5项失败保留。基础包两份报销模板hash历史差异已实核，未修改现役包。

下一步：核原生零截图结果，确认重复参数呈现选择，完成适用回归/完整候选后提交用户试用；不合并、不客户发布。详见 [本模块记录](ui-redesign/INTERNET_LABOR_20261014.md)及 [Issue82](https://github.com/jmgim6276-arch/caishui-suiyue/issues/82)。运行回退继续使用下文现役整目录。

包身份记录检查点 `checkpoint/20261015-internet-labor-package-record`，文档起点/文档回退与候选运行源码均为 `8cdc710878ec836d020e05f4fec50424129628f7`。实际独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/polite-ape/build/internet-labor-worktree/build/internet-labor-candidate-declared/START.cmd`；manifest SHA256 `4225eda997e916bdbde12611e21e058061310693cae0cd43126fa45c8b9d895d`，资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，5527运行文件及2辅助文件全量长度/hash匹配。原生B02被自动策略在启动前拒绝，无具体原因、无PID/结果；仍为待验开发包。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 企业注销算税界面（Issue #83）

- **R3当前交接（覆盖下方R3待排状态）**：文档检查点 `checkpoint/20261015-company-closure-reference-layout-verified`，运行源码为 `a7f07953145caef05dcbf17d5075b75e935a3580` / `checkpoint/20261015-company-closure-reference-layout`，本次文档更新不改EXE。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261015_03/START.cmd`；manifest SHA256 `92DE4B39788EC01AFA85A083EFB581D653408C156E5309A616B25FF825D97A2E`，EXE SHA256 `3097B3C3CFFD1F66A7AB8E786CBB47D952BCE45DCAEB93B384213530B24C21E6`。5531运行文件/3辅助文件均核验，仅两份继承的报销模板hash不符，原声明与实际hash均保留，未伪装修复；清单runtimeVerification为打包时快照，后续实际运行凭证以下述记录为准。现役统一包不变，旧02明确用户验收不通过，新03视觉/用户验收仍未完成。
- 原生Windows零图功能槽 `I83-NATIVE-NOCAP-20261015-R3-B01`：2026-10-15 15:01:56.207–15:02:02.642 +08，PID45024，Qt8/0/0，真实uint退出0，正常释放、未强停、PNG0增量；清空取消/确认、旧万元归一、两尺寸三块/三列/无裁切、完整HTML逐字保存、错误输入和ABA通过。日志 `build/company-closure-ui-test/I83-NATIVE-NOCAP-20261015-R3-B01.txt` SHA256 `B624C928C8629C8EAB3C64932F4F078CBEE6FCDA4E9A608BD039FC2221258A62`。offscreen QMessageBox历史崩溃仍保留，不隐去失败。
- 候选START槽 `I83-CANDIDATE-START-20261015-R3-B01`：2026-10-15 15:07:59.903–15:08:02.863 +08，wrapper15244/候选19940；响应与非启动标题稳定2次，实际加载候选qwindows路径/hash匹配，CloseMainWindow正常退出、真实uint0、未强停、进程释放；PNG1330不变、syylog变化0，无导航/UIA。日志 `build/company-closure-ui-test/I83-CANDIDATE-START-20261015-R3-B01.txt` SHA256 `C2CC6DCFEC0DC3AE6484497D36CFEF9C7BBC9F4360C5A58459E90945B02AB2FA`。其他PID37024/45032/49996保留；31924在本轮验证前已不存在，本会话未关闭。以上只证明指定功能及启动/退出，不证明原报告全部等价或用户视觉验收。
- 当前下一步：用户使用候选03对照图二验收，绑定上述运行源码、manifest/EXE及PR135最新head；截图仍2/2，无新增自动视觉验证。缺失资料入口保持不可用。源码回退另建worktree固定11d49319；运行回退统一整合20261010_02整目录。a7f0795的三项远端checks为FAILURE、各jobs.steps为空，未执行源码检查；最终文档head的远端状态另按Issue交接实核。

- **2026-10-15 R3修正中**：用户明确候选02“验收不通过”，并要求“按图二布局重新设计修正”；下列历史“待验”不覆盖此新结论。图二现位于 `C:/Users/10255/Pictures/Screenshots/第二阶段/企业注销算税/屏幕截图 2026-10-14 210357.png`，SHA256 `BF62C98E8690CE1396A2140B9CF0BFCE7F3B961AD23AF6C8100DAED308C095A7`。本阶段检查点 `checkpoint/20261015-company-closure-reference-layout`，从 `02a9736d16ea622fe5747cafcd69fe23ca4543e0` 续改，业务base仍11d49319。原左右栏改为顶部导入与条件同排、资产/负债/所有者权益纵向三块、组内三列、对应组合计及底部操作/资料入口。保留原18余额、计算和完整HTML保存；三条资料原文映射尚缺，入口禁用并提示，不虚构资源。
- R3 Qt5.9 Release business_engine编译退出0，EXE SHA256 `3097B3C3CFFD1F66A7AB8E786CBB47D952BCE45DCAEB93B384213530B24C21E6`；仍是构建产物，尚未运行新候选。无截图非模态定向测试7/0/0，覆盖1248×828、1360×860布局/无裁切、固定元、完整HTML和ABA；新增清空确认/取消测试在offscreen插件崩溃，独立无业务代码QMessageBox最小程序同样退出`-1073741819`，原生验证待排，不能记为通过。中间布局失败、残留字段失败和崩溃证据保留在 `build/company-closure-ui-test/layout-r3-*`。截图预算仍2/2，未增加截图或自动导航；旧02包和运行进程保留。
- R3运行身份仍为下列旧候选02（用户不通过），新候选待原生无图测试与清单核验。源码回退使用独立worktree固定11d49319；运行回退沿用旧统一整合20261010_02整目录。下一步：按协调者新槽验证清空确认/取消，准备独立新候选并交用户对照图二试用；新布局尚未视觉/用户验收，不合并。

- 独立任务工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/next-83-company-closure-ui`，分支 `codex/next-83-company-closure-ui`，固定业务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；PR目标`main`。源码阶段检查点为 `checkpoint/20261014-company-closure-ui`，回退仍为上述base。
- 此阶段把注销页面改为分组紧凑布局，固定元并保留原公式、原报告及保存内容；金额余额、条件、合计均保留。现役统一完整包仍是下方 `_20261013_01`，其source/manifest/EXE身份未改。独立用户试用候选为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：任务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；候选复用的现役包source `218e2d329171f54a4b756b75c89b1cad48f9b402` / manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。清单把先前九模块验收保留在 `baseModuleAcceptance`，明确其只适用于旧模块；`fixedModuleBase=7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 是继承元数据，不是Issue 83任务起点。企业注销UI用户验收、候选整合验收均为false。5,531个运行文件与3个辅助文件均通过长度校验；仅两份既有费用报销模板SHA偏差保留，其余声明文件哈希通过。候选文件校验通过；B01启动探测失败保留，后续B02候选START启动/正常关闭探测通过（详见下文）；尚未完成原生视觉验收和用户试用。源码回退使用独立worktree固定base；运行回退为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02` 整目录。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2` 全产品编译成功，日志有1,281条既有源代码warning、0 error；当前工作树生成EXE 19,585,536 bytes / SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。产物在源码提交固定前仅为本机编译证据，不冒充完整候选包。候选START探测B02通过；页面视觉与用户验收待完成。
- 本轮离屏验证和共享套件失败／跳过详见[Issue #83](https://github.com/jmgim6276-arch/caishui-suiyue/issues/83)。企业注销页候选视觉截图仍为0；首次共享测试产生的22张通用PNG保存在忽略构建目录中且未清理。结果正文继续使用现有计算来源，不编造图二缺失文字；现有结果展示动画保留，未新增动画。若结果内容或最小字号要调整，需用户给出有效来源/边界。
- 本轮原生Qt功能槽（与视觉截图/候选整包启动分开）：B01平台键错误失败且保留；按协调者B02重新分配后，`I83-NATIVE-UI-20261015-B02`四个指定槽+初始化/清理为6/0/0，真实子进程exit0；进程释放，PNG变化0。随后 `I83-NATIVE-IMPORT-20261015-B02` 两个指定槽+初始化/清理为4/0/0，真实子进程exit0；进程释放，PNG变化0。两段均用Qt 5.9 Windows平台插件（QPA key `windows` / `qwindows.dll`），严格0截图/0capture，非全套回归。候选包用户验收和原生视觉验收仍待完成。
- 候选启动检查 `I83-CANDIDATE-START-20261015-B01`（180秒上限、0 capture/grab/截图）实际失败：2026-10-15 00:29:45 +08 启动候选PID 25796，窗口仍为“财税分析工具·正在启动”，runner未核实到已加载的候选 `qwindows.dll`；CloseMainWindow等待15秒未退出，最终仅强停本次自有PID，实际子进程exit `4294967295`，已释放，PNG增量0。不得将其记为运行通过。其他目录同名进程PID 37024保留。B01完整失败记录见Issue #83。
- 已修订忽略构建目录中的探测runner：响应窗口标题必须离开启动态、真实加载插件路径与哈希匹配并连续稳定采样；若 `.Modules` 静默漏掉目标插件也回退Toolhelp32Snapshot；所有等待共用160秒截止时间。PowerShell静态解析通过，runner SHA256 `AB9776F44E4A75716D305D9A88CF8B89EE5C55F9A3B35BEBADD847E6EC7A6A7F`。B02使用该runner通过受限START探测：PID 23732、HWND 48108106、响应稳定2次，实际候选插件path/hash匹配，CloseMainWindow正常退出，子进程exit 0，未强停，PID释放，PNG增量0、日志增量0。只证明候选入口启动与退出，不是页面视觉或用户验收；失败B01仍保留。
- 候选页面视觉槽 `I83-VISUAL-20261015-R2-B01` 于2026-10-15 00:50:11 +08实际启动候选PID 30920；候选启动及插件身份通过后，首个UIA定位中空元素结果被runner错误包装，触发null-valued expression。未导航到业务页、未调窗口尺寸、0截图；CloseMainWindow成功、实际exit 0、自有PID释放、PNG数量1330不变、包日志变化0；同名其他包PID 37024保留。视觉槽结束，失败不得用同ID重跑。完整运行证据 `build/company-closure-ui-test/visual-r2-b01-result.txt` SHA256 `299883C3AD36075284668370F8C1C178E65779FC870E7E9CF8B843A7AC8D9F98`。
- 候选无截图组合诊断 `I83-A11Y-DIAG-20261015-B01` 按协调者编号于2026-10-15 01:24:49.702–01:24:54.935 +08执行，自动导航到此停止。候选PID44772及worker PID37632均释放，runner总退出1（诊断失败）；候选真实ExitCode=0、正常关闭、未强停，其他包PID37024保留。UIA仅枚举候选根窗口一个节点（ControlType.Window/Win32，NodesExamined=1、截断false、未发现导航入口）；MSAA未遍历，`WindowFromAccessibleObject`在COM `System.__ComObject`转`Accessibility.IAccessible`时失败，名称/角色/状态均未读取。全程0截图、0交互、0业务值、候选syylog变化0。runner输出SHA256 `9DF12131F48F22B5339FCE67AB76ECA65C429EB87ED0827E2576E878B63F8142`；worker stdout/stderr SHA256分别为 `342FB02C5CE1703A7275FE8F527839CBCFA19F66ADFE7792FBB82C5EC485D910` / `525AC845C552C16341138BD587C6AD09D2DA6ED4A0E327E2E7E3B342E6DF0B8F`。最终runner `build/company-closure-ui-test/run-candidate-accessibility-diagnostic.ps1` SHA256 `1F7689AFB0E32341C35949365797FF28EDC6210D7006AB0FF4E7D773BA2E1689`，worker `build/company-closure-ui-test/accessibility-structure-worker.ps1` SHA256 `30BE8F99E5186781D33BAC57D00A4215D9A9771C348DEF4E01FE173BF908407D`。worker stdout/stderr已隔离到worktree下时段独立日志；句柄保留后实测退出码采集，离线 `cmd.exe /d /c exit 37`得ExitCode37且子进程释放。离线证据SHA256 `7365E3F47D82131DE047AB3014E0E654860A2CD933BCEA441C8EC047A72B73EB`。按协调者指示不再自动导航；视觉预算2/2耗尽，UI验收未完成。完整日志见Issue #83。
- runner已仅修正UIA空集合处理并增强下次诊断日志；新SHA256 `762B1E9279D8277FA15B4DC65F0EDE30667D04CF4D52AF4E1C3BBCD56841A199`。PowerShell语法解析通过；不启动应用的mock确认0匹配会明确失败，未生成图。当前截图历史按协调者记为2/2轮（首次共享套件的22张通用图计1轮，视觉槽失败0图仍计2轮）；Issue35旧注销导入对话框2轮×2尺寸单独统计。任何新候选视觉启动/截图都需用户额外批准及协调者新ID，本轮未重启。
- 候选完整包仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。现有候选运行身份未变；结果正文来源、最小字号及额外动画目标仍待用户明确，缺少来源时不编写新正文。用户试用时绑定确切候选、源码、manifest、EXE和PR head。新包不继承九模块整合包的用户验收状态。

## 唯一现役检查点与运行包

- 下一批固定基线（复用）：`checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`，起点为已合入且本机重新验证的主线 `d9677cca84f80dead0c98295f4bc3da38beeb213`。收尾短期分支 `codex/module-integration-closeout-20261013` 的文档PR目标main；最终head／标签／checks和合并状态由远端及Issue52核对。不要把附注标签对象SHA当成提交SHA。
- 本次文档链接修正检查点：`checkpoint/20261013-module-integration-closeout-links`，起点／文档回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`。恢复模块工作流和历史收尾指向本文的两个锚点；Runtime与下一批共同源码基线不变，下一步核对PR114新head/标签/checks后完成主线文档交接。
- 文档PR的main合并使用检查点 `checkpoint/20261013-module-integration-closeout-main`，基点／回退为 `d9677cca84f80dead0c98295f4bc3da38beeb213`；Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`，其实际提交由远端标签解析，只记录事实，应用源码与包不变。
- 当前统一内部包入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`。
- Runtime运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。文档／merge提交不冒充运行源码。
- 资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`；5527运行文件、3辅助文件，包括Qt、PDFium、Excel/PDF workers、149篇文库、1506合同、原PPT环境、工资扣除／社保／最低工资JSON和补偿金帮助素材。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2`，全局无`-ffloat-store`，原注销报告单文件例外保留。窗口版本仍0.2.0.914，必须用源码／manifest／EXE身份区分完整包与普通UI壳。
- 本机包内健康、安装及四类实际财务／税务HTML/PPTX验证通过，17页财务PPT与21页税务PPT的ZIP CRC、全部XML／关系文件及五模板逐页循环通过；所有已声明文件长度／SHA256匹配。隐藏进程实际创建主窗口、响应原生消息、正常退出。详见 [包级凭证](ui-redesign/evidence/module-integration-package-20261013.json)。
- 用户已验收九个模块；新整合候选本机验证通过，整合包用户试用验收独立待记，未推定客户或干净Windows就绪。

## 本次实际验证与限制

源码整合回归（Pass/Fail/Skip）：smart-tax-test 77/0/2；salary-measurement-test 51/0/0；salary-raise-test 12/0/1；multi-source-income-test 22/0/1；bonus-planning-test 13/0/1；monthly-employee-test 8/0/0；monthly-payroll-panel-test 6/0/0。真实匿名财税Controller 3/0/0、阅读10/0/0、状态／结果／票据链路退出0，9项静态检查通过。工资原oracle、完整HTML保存、单位、过期回复、54场景、年度／批量和真实鼠标补偿金／逐月导航保留。

PR103合main后再次重编完整业务和共享测试，退出0；主线应用源码树与Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`完全一致，EXE SHA256相同，完整共享回归再次77Pass/0Fail/2按需捕图Skip。见 [主线验证](ui-redesign/evidence/module-integration-main-verification-20261013.json)和 [整合记录](ui-redesign/MODULE_INTEGRATION_20261013.md)。Source checks、本机构建／运行、用户模块验收、整合包用户验收分别记录，不互相代替。

已修复整合发现的老板纵向splitter、退出横向策略恢复、年薪输入底部2px滚动；既有测试按已验收私有面板选择活跃控件，生成时间跨秒仅对齐唯一经过格式和运行时间范围验证的字段，其他HTML逐字比较。双轴评审Standards／Spec发现均已处理，无剩余范围或规范阻碍。

**保留限制**：奖金实际最小窗口通过，但再人为压缩39px的历史压力用例仍失败，本次复现且源用例／失败日志保留，不宣称原完整bonus套件零失败。未验干净Windows、生产账号和全部原报告等价；分享及票据未接入的其他三页不推定完成。本轮不追加截图或重置视觉预算。

## 新 Agent 恢复入口

九模块及协调PR104–113均已合入原整合分支，并随PR103进入main；准确冻结SHA／最终远端状态见 [收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)。PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包括串页修复；旧9504及其包保留。旧PR98、PR101仍OPEN/Draft，PR102仍OPEN/Ready，目标为各自旧来源分支；其年度／财税／批量源码早已在7ed祖先内并已进入main，此次不重复合入或改动旧PR状态，它们不再是本批运行依赖。PR101历史三个FAILURE保留，不改写为成功。

本轮模块源码／PR103依赖已解除。本次文档收尾PR不增加业务或运行依赖，其最终状态核对远端和Issue52，不因旧待合入快照停工。新任务从上述固定收尾标签在独立worktree开短期分支，PR目标main，遵循 [模块工作流](module-development-workflow.md)，使用 [本轮可发给Agent的启动说明](module-agent-start-20261013.md)。原 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 与 [2026-10-11启动快照](module-agent-start-20261011.md)仅保留已完成批次，不再作为新批默认起点。

## 直接协调与本轮队列核对

协调入口仍为原slick-emu Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，当前整合核验工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。此ID不是Paseo Agent ID；模块登记Issue精确范围后用`codex_tui.send_message_to_thread`直接通知，GitHub评论不会自动唤醒会话。已确认范围内继续工作，仅协调实质差异，不沿用历史等待记录。

## 回退与现场

源码回退可在另一个独立worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed；仅回退本次文档使用主线整合标签 `checkpoint/20261013-module-integration-main` / `d9677cca84f80dead0c98295f4bc3da38beeb213`。保留现有目录和未提交工作，不重写main历史。

运行回退用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**，源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`未变。各模块候选、旧包、工作树、分支和测试输出全部保留，未清理；全局记忆／客户发行／部署不在范围。

交接时先核对本标签、远端PR/head/checks、Issue52与模块Issue，确认本轮已合入事实。后续新功能按其Issue与本固定基线另开任务；新整合包试用验收独立记录。全部历史快照见 [历史版本](current-version-history.md)。

## 个人代开发票模块阶段（Issue77，尚未完成）

- 本模块独立base 11d49319e2e39cd6be86ecff55def5d5366aa50e；分支 codex/next-77-personal-invoice；检查点 checkpoint/20261014-personal-invoice-foundation，Draft PR目标main。此为四区域基础接入，统一完整包入口及runtime218e不变。
- Qt定向测试工程实际编译、77 OFFSCREEN-N1无图功能6Pass/0Fail/0Skip；9组原正文/保存、月额与笔数、结果及旧回复隔离、模式/ABA/权限通过。offscreen字体目录warning保留，未验原生字体/画面；静态检查按实际凭证。
- Q3长正文滚动层级、原生弹窗与布局、完整共享回归、business_engine主程序与新完整包、用户验收均待完成。不能将本阶段称为最终交付。详见 [模块阶段](ui-redesign/PERSONAL_INVOICE_77_STAGE1.md) 与 [N1证据](ui-redesign/evidence/personal-invoice-n1-20261014.json)。
- 运行回退旧财税工资_统一整合_20261010_02整目录；源码回退另树11d。下一步先读取Issue77最新Q3裁决/协调回执，再核Git现场完成尚未验证的范围；本模块本轮截图0张、未启动视觉核验，历史预算不重置。两份报销模板漂移及统一未验限制保留。

### 2026-10-15 阶段测试包准备

- 检查点 checkpoint/20261015-personal-invoice-stage-package，base ad0fd8e8e67bef8ede81424a622ac843f8ed3b65；PR128继续Draft。业务代码仍为ad0；统一包入口不变。
- N6原生Windows弹窗测试实际4Pass/0Fail/0Skip、exit0、0截图。仅修正测试输入为年度证书，保留monthlySpecial为0断言。N2–N5 offscreen崩溃及B01失败均保留。
- 新阶段完整包：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_01/START.cmd；runtime源码ad0fd8e8e67bef8ede81424a622ac843f8ed3b65，manifest3a81f06377e3f76e927378b200cb12f6845e184a363e2305050da417f6a034a8，EXEae48df10cb682b0b0d7fe8d890d6c1a87aa3a384d7889f7bdf4d292c4c325b10。Qt5.9/MinGW5.3 i686 business_engine Release -O2，版本0.2.0.1015；5529声明文件匹配，依赖health exit0；原生正式主窗实际有响应并正常关闭exit0，但自动启动门槛因严格标题不符/插件未核实及52.9秒超预算失败（0截图、不重试）。长正文滚动/布局、资料链接/复制、完整共享回归及用户验收未完成。
- 新目录两份费用模板仅从固定回退包验证恢复，旧包保留；回退用统一整合20261010_02整目录。下一步交用户START.cmd做阶段检查；无滚动要求及完整验收继续待办。

### 2026-10-15 复制与资料入口续做

- 检查点 checkpoint/20261015-personal-invoice-copy-materials；base/源码回退 b51be62754893ed90b8ee0768f8c58962b291ca3。四区新增完整HTML/纯文本复制，清空后禁用；宿主刷新本场景资料并转接原权限/缺件检查，切页重建链接。
- 定向offscreen实跑8Pass/0Fail/0Skip、exit0；九项静态检查通过；完整business_engine增量编译exit0。证据见 ui-redesign/evidence/personal-invoice-copy-materials-20261015.json。本次未运行原生GUI或捕图；完整共享回归、长结果布局和最终验收未完成。
- Runtime暂保持原阶段包ad0/manifest3a81/EXEae48；新候选待打包验证。PR128继续Draft，远端检查因账号付款/额度而未启动，不是通过。
- 下一步：核新包身份与共享回归；用户明确结果框无滚动但整页可滚动，或整页无滚动并分页的选择后完成布局。原B01启动脚本标题/插件/总deadline修正仍待办；统一入口和旧包保留。

### 2026-10-15 第二阶段包与原计算回归

- 证据检查点 checkpoint/20261015-personal-invoice-package-02；base/文档回退 a3781db736696ba013cce10fbf512a0cb99a02d0；应用源码仍a3781db736696ba013cce10fbf512a0cb99a02d0。
- 新入口 C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_02/START.cmd。manifest 3b4094ddc6a9b86dfb9ce6d926293a6585e11bf44befa9a82b5ed9373d6a2a8f；EXE 6a3533fb6cac79760e5d13f0dc53fd03e464803de954ef0f050ba6f183f8ee75；5529声明文件匹配；包内offscreen health实际exit0。旧01及统一包保留；02仅阶段检查，非最终验收。
- 共享原计算/正文/54场景/边界/保存草稿选定15槽加init/cleanup，17Pass/0Fail/0Skip，exit0；含3564+8745原数值案例、1307原对话框正文、414优化器、924行业表、88工资表、269股权注销报告。不是完整共享UI套件通过。证据 ui-redesign/evidence/personal-invoice-package-02-20261015.json。
- retirementDateRegression无条件生成1张offscreen退休日期截图，虽已设置SYY_SKIP_CAPTURE仍产生；只归档为共享测试副产物，不作为77视觉证据。本模块截图0，未原生启动新包，B01历史失败保留。
- 下一步先核用户长结果滚动层级裁决，再完成布局、底部指定资料、原生启动runner及完整UI回归；用户未验收，PR128仍Draft，远端额度失败不能由本地成功替代。

### 2026-10-16 新参考图与底部资料链接

- checkpoint/20261016-personal-invoice-reference-links；base/源码回退42b9b823c305cefd956bd89252447bc93aa791be。新有效图105109.png SHA256 58012475762ff02e92fd9ab4a4fdaa9fda2dd0498a51ed01f9c32b542486c070；Issue77 R1.2评论6207015034记录。
- 按图接入六个底部入口：劳务合同、工资劳务差异、省税比较、如何开票、缺发票处理、8项证据链。资料缺失禁用，沿用宿主打开和权限检查；重复进入不重复连接，离开页面不响应。原配色和公式不变。
- 本轮Qt测试编译exit0；定向offscreen 8Pass/0Fail/0Skip，exit0；git diff --check通过。检测器仅提示原有3px圆角和#B4233F颜色，沿用当前主题不扩范围。未GUI/未捕图/未构建新的完整业务包；Runtime保持02包a3781db。
- 新图结果为紧凑正文，旧R3要求整份正文：已询问用户是否按图展示紧凑正文、保存与复制仍保留完整测算单；待答后继续结果/几何调整，尚未宣称布局完成。旧原生B01门槛与完整共享UI回归待办保持。
- 旧42b9b82及package-02标签已推送恢复；本阶段仍Draft。下一步核用户结果范围选择，完成其余布局与原生校验后交新候选。源码可另树回退42b9；02及旧包保留。

### 2026-10-16 紧凑结果与原生布局

- checkpoint/20261016-personal-invoice-compact-results；base/源码回退928a59aa6cf16f38bbd79bfb04e2a153c78c1b8c。用户已确认R3.1：结果栏显示参考图紧凑计算正文，保存/复制保留完整测算单；不再等待这项选择。
- 四区预览与完整HTML分离；经营所得/倒算复用原正文，预缴/汇算排列现有结果字段，税率档位元数据复用原GetLWBC_yjse，不增加政策阈值。完整保存字节、原正文9例、结果隔离保留。结果框按实际文档高度布局、正文14px；顶部说明伸展、汇算标签列加宽，底部资料菜单与六个直达链接同排。
- Windows原生全私有套件11Pass/0Fail/0Skip，exit0；含两弹窗及两个真实主窗尺寸1248×828、1360×860的整页滚动范围0/正文不裁切断言。business_engine Release编译exit0；本轮原生视觉第1轮2张已核看，无需第二轮修正。证据ui-redesign/evidence/personal-invoice-compact-20261016.json。初始布局失败日志和测试前提修正均保留，不放宽断言。
- 新候选待打包及实际启动，旧02包和统一入口保留，Runtime暂不冒充已更新。新增模块私有check-personal-invoice-start.py验证版本后缀、Toolhelp32/32位插件和总deadline包含退出，不使用旧无版本严格标题。
- 下一步按本检查点生成财税工资_个人代开发票紧凑结果测试_20261016_01，实跑health和原生启动，核manifest/EXE/head/tag后交用户试用。旧B01失败保留；当前自测不代表用户验收、全共享套件或客户发行。

### 2026-10-16 紧凑结果候选交付

- 交付证据检查点 checkpoint/20261016-personal-invoice-compact-package；base/文档回退 b53fe66895610072763a0d0c40cf63ee33f2299d；runtime应用源码仍 b53fe66895610072763a0d0c40cf63ee33f2299d / checkpoint/20261016-personal-invoice-compact-results。
- 本模块当前试用入口：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票紧凑结果测试_20261016_01/START.cmd。EXE 98aef6e907d5fe3d7aab29f642e6c2af03f294bc3fa61f279ee3a19f3da3d6cd；最终manifest a7adc95b1914069bef2600fd2c1f9a235acfa134d4f97e48c5480819f57c25ce（写入本机验证记录后重算）。统一整合包入口不变，旧01/02整目录全部保留。
- 5529文件长度/hash匹配；包内health exit0；原生启动主窗有响应、版本后缀匹配、Toolhelp确认包内qwindows.dll路径及hash，正常退出exit0，总4.406秒含退出。运行脚本直接启动START对应同一EXE与工作目录；未把cmd外层退出当应用退出。原B01失败保留。
- 本轮原生私有11/0/0与两窗口布局/正文/截图核验通过；选定共享14槽+init/cleanup实跑16/0/0，含12309原数值及54场景，未重跑无条件截图的retirementDateRegression，不称全共享套件通过。九项静态通过。实际证据ui-redesign/evidence/personal-invoice-compact-package-20261016.json。
- 用户尚未验收；PR128保持Draft，不合并/发行/清理。下一步用户打开新入口检查紧凑正文与六资料链接；按反馈续改，源码回退可另树928a59a，运行回退用旧02或统一整合20261010_02整目录。

## 2026-10-17 开公司类型选择模块阶段（Issue91，独立候选待验）

- 固定base/源码回退 e3d688191af15bfe8bcf53f588d16a1a5405b8f5；分支 codex/business-entity-20261017，检查点 checkpoint/20261017-business-entity-inline，目标 integration/20261017-existing-functionality。PR140为已有基线依赖，PR121不纳入。共享范围由Issue91评论6233003101授权；协调会话01a14461-d238-7520-8213-166ec1adb15f。
- 紧凑蓝白输入、固定元、完整原分析正文内联与搜索/复制/保存已实现；引擎/公式/原输出不改。五项原教学动画缺素材，标签禁用并说明缺件，未称恢复。
- 最终原生10P/0F/0S、exit0、8.547秒，564原输出对照及21场景往返通过；两尺寸核图通过。截图2/2轮、4/4张用完，PID释放。九项静态检查及完整business_engine Release编译通过。原空路径警告可由独立原HTML浏览器复现，保留记录。
- 运行仍以上方existing_fix_02统一包为准；新完整独立候选待核验。当前自测不等于用户验收；原生保存对话框人工操作、干净Windows及全产品等价未验。详见[模块记录](ui-redesign/BUSINESS_ENTITY_20261017.md)。
- 下一步生成独立包、核对清单与依赖健康，申请0截图原生启动槽，再核远端PR/head/tag交用户试用；不合并、不部署、不清理旧目录。运行回退existing_fix_02整目录。

### 2026-10-17 开公司类型选择独立包交付记录

- PR143为OPEN Draft；应用源码395727106243328cee74c07ef3f05caba04aa2d8 / checkpoint/20261017-business-entity-inline。交接检查点checkpoint/20261017-business-entity-handoff补打包器与证据，应用不变；文档/脚本回退3957271，应用回退e3d6881。
- 独立试用入口：C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_01/START_ABSOLUTE.cmd。最终manifest 50adaf8df6d9550e8bb20929f9c8f3efb7471bd963e2e71518e54ecff8eea072；EXE 03c3ea37cc3e86d5929deee0a9446767a9fe2188cb3cf3517c31d915974023a7。统一existing_fix_02未替换，旧包全部保留。
- 5564声明文件全量hash/长度通过，CHECK_COPY实际exit0；包内offscreen健康exit0。0截图原生直启同EXE/cwd一次，版本标题/主窗响应/包内qwindows路径及hash通过，2.063秒正常退出exit0，PID4364释放；未实跑START脚本外层。初始漏拷贝启动脚本已补正，历史失败保留。
- 最终原生私有10P/0F、564原输出对照与21场景生命周期、两尺寸核图、九静态及完整业务Release编译证据见模块记录。远端源码三checks FAILURE，annotation为计费/额度阻止启动，不称CI通过。用户未验收，五项原动画缺素材；原生保存对话框人工操作、干净Windows及全产品等价仍未验。
- 下一步用户在智能算税→开公司类型选择试用并反馈；按原动画素材到位情况续做。内部候选，保持Draft，不合并/部署/客户发布；运行回退existing_fix_02整目录。

### 2026-10-17 开公司类型选择补充：行业面板及阅读放大

- 沿Issue91/PR143，从5f45eca59ae838e19424b6781ccfc1eb05818ff3续做。源码检查点checkpoint/20261017-business-entity-industry-preview。仅私有页面/测试/打包器及模块文档，旧共享接入不扩。
- 依用户录屏改为五组行业选择面板，保留47个原取值；正文15→18px，原图600→1200px且原比例，结果栏内部横滚，整页无新增滚动。公式/原全文/导出保持原样；五项动画缺素材继续明确。
- 本次离屏及Windows原生均12P/0F/0S，含564原输出与21场景往返；原生9.75秒exit0，PID24108释放。补充独立预算1/1轮3/3图已核，旧4/4不重置；不再捕图。完整业务Release增量编译exit0。详见[补充记录](ui-redesign/BUSINESS_ENTITY_SUPPLEMENT_20261017.md)。
- 新02完整候选待打包核验，暂不改变已交付01与统一existing_fix_02身份；源码回退另树5f45eca，运行回退01整目录。下一步完整包健康/串行0图启动及远端身份核验，再交用户试用；不合并、不发布、不清理。

### 2026-10-17 开公司类型选择补充02包交付

- 应用Runtime 343faa2cdb66e97219e2231d986ff9b8ff61cc24 / checkpoint/20261017-business-entity-industry-preview；证据交接checkpoint/20261017-business-entity-supplement-handoff仅文档，应用不变。PR143继续Draft、目标integration/20261017-existing-functionality。
- 新入口 C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_02/START_ABSOLUTE.cmd。最终manifest 6b99904e72c2a877cd18a07a1c4aa1dfd1eff389bcae644c1f39380d09a666f0；EXE c3207271ceec85defbcc8b84310accc735db0c97d9b067fd0a6b0a070ac1dafd。5564文件全量长度/hash及CHECK_COPY通过；health exit0、1.5秒；0图同EXE/cwd直启版本/响应/包内插件通过、exit0、2.078秒、PID15464正常释放；START外层未实跑。
- 用户录屏分组行业面板、18px正文和1200px大图已核；本次离屏/原生均12P/0F，旧4/4及补充3/3截图预算用尽。五原教学动画缺素材、原生保存对话框人工操作/干净Windows/全产品等价未验继续保留。源提交远端3 checks实际FAILURE，annotation为付款/额度阻止启动。
- 旧01及统一existing_fix_02清单复核未变，不覆盖、不合并、不发布、不清理。用户验收待记。下一步用户打开02入口→智能算税→开公司类型选择试用；运行回退旧01整目录，源码另树5f45eca；交接文档回退343faa2。证据见[补充记录](ui-redesign/BUSINESS_ENTITY_SUPPLEMENT_20261017.md)。

### 2026-10-18 开公司类型选择：图片适配小窗口

- 用户新要求替代上一轮固定1200px放大：按结果viewport扣文档边距等比例缩放，上限源图有效像素（七原图均855px宽），考虑DPR，不再超原图放大或横向拖图。18px正文、行业面板、原公式/全文/导出保持。
- 本阶段base/源码回退021943754168691eb013c1e032ef99814502011f，检查点checkpoint/20261018-business-entity-image-fit；沿PR143，私有页面/测试/打包说明/模块文档范围。
- 离屏全12P/0F，DPR2定向3P/0F，原生12P/0F、exit0、9.875秒/PID1680释放；含窄宽反复/重载/等比例/不超原像素/无横滚、564原输出与21场景往返。本补充1轮2图核对通过并用尽，旧4+3图保留不重置。完整业务Release增量编译exit0。
- 03独立完整候选待核验；当前已交付02及统一包身份未变。下一步完整包校验/健康/0图原生启动，核远端head/tag后交用户试用；运行回退02整目录。五项原动画缺素材、用户验收待记。不合并/发布/清理。详见[图片适配记录](ui-redesign/BUSINESS_ENTITY_IMAGE_FIT_20261018.md)。

### 2026-10-18 开公司类型选择图片适配03包交付

- Runtime 9f49690c10a9b2eb5832c848275fe58b8df8b804 / checkpoint/20261018-business-entity-image-fit；文档交接checkpoint/20261018-business-entity-image-fit-handoff，应用不变。沿Draft PR143/既定整合目标。
- 新入口 C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_business_entity_03/START_ABSOLUTE.cmd。最终manifest 51eba979e24857c5ef36227a00054bcd5f60d693143b95bc6932b504185d2af3；EXE 1ec6568aeac2b88048736fe3b8ef5a7722f61e0ad3c94cf0b3f15f6ae2fd1f0a。5564文件全量长度/hash及CHECK_COPY通过，health exit0/1.578秒，0图同EXE/cwd直启响应/版本/包内插件通过、exit0/3.110秒/PID24888释放；START外层未实跑。
- 新要求替代旧固定两倍图宽，图片适配viewport且不超原图有效像素，完整宽度可见、无横滚；18px/行业面板/原计算/保存不变。离屏12P、DPR2定向3P、原生12P均0F；FIT两尺寸2图已核且额度用尽。源提交远端3 checks FAILURE，均计费/额度未启动。
- 旧02及统一包清单复核未变；用户验收待记，原动画缺件及人工保存/干净Windows/全产品等价未验保留。下一步用户打开03→智能算税→开公司类型选择检查图片；运行回退旧02，源码另树0219437，文档回退9f49690。不合并/发布/清理。详见[图片适配记录](ui-redesign/BUSINESS_ENTITY_IMAGE_FIT_20261018.md)。
## 2026-10-17：股权分红转让算税嵌入页（Issue89，模块候选待验）

**本模块最终交接（覆盖本节下方待验过程状态）**：文档证据检查点 `checkpoint/20261017-equity-income-handoff`，运行源码保持 `539a46eee8f59eba670afb16839942479dbc3c7b` / `checkpoint/20261017-equity-income-page`，[PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144) OPEN Draft。新入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_01/START_ABSOLUTE.cmd`；manifest `590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c`，EXE `a3127fbe215e94db37cbba4bb737d6241b65b61d0d271e6c1af1b7fb6578de48`。新包仅替换业务EXE，5561声明文件组包及运行后长度/hash核验通过；统一existing_fix_02保留，未替代整批结论。

最终原生R2 11P/0F/0S、exit0、PID17724释放，两尺寸四态8图逐张通过，DPI96/DPR1；新增2/2轮共16图用完，历史2/2仍保留，R1失败证据保留。系统PATH/offscreen健康、149文库/1506合同、四报告安装验证exit0，HTML资源与17/21页PPTX结构通过。实际START原生0图启动2180ms，wrapper2456/app24468 exit0、正常响应关闭、包内qwindows路径/hash匹配、无强停。源码CI FAILURE且job无steps，不记CI通过；文档head在PR/Issue另行实核。详见模块证据及归档。本文档提交同时修复上一个提交本节末尾经过PS默认管道导致的中文问号，产品源码中文未受影响。

下一步请用户打开上述唯一新入口，进入“智能算税→股权分红转让算税”试用直接溢价输入、完整正文、另存和返回；自测完成，用户尚未验收。源码回退另建工作树固定e3d688191af15bfe8bcf53f588d16a1a5405b8f5，运行回退使用existing_fix_02整目录，不覆盖EXE。没有合并、部署、客户发布或清理。

本模块源码检查点 `checkpoint/20261017-equity-income-page`；起点/源码回退 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5`。任务 [Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89)，父 Issue88，目标分支 `integration/20261017-existing-functionality`；PR140 源码依赖已在起点内，不含 PR121。共享修改按协调回执限定 mainwindow.cpp 股权嵌入/返回/搜索接线，本记录仅末尾追加。

股权页改为主窗口内页面，按用户裁决直接填写转让溢价所得，横向单选/原股东图示/220ms箭头反馈；问号帮助隐藏，原完整正文立即进入结果栏，原公式、HTML另存及其他模块路径保留。162原文样本和18有效身份/模式组合覆盖；原生首轮10P/1F（测试文件框选名问题，OS退出码未取到），保存定向修正后3P/0F、exit0；最终布局离屏3P/0F，跨模块44P/0F、九项静态通过。业务 Release -O2 编译成功，无全局-ffloat-store。新增截图已用1/2轮共8图，原历史2/2保留；最终视觉轮待协调排队，完整包待生成核验。

Runtime仍为本文件顶部统一 existing_fix_02 整包（源码4796a156c58f162790ae065f26479a31c76e8ef5、manifest5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3），不以构建目录冒充交付；候选状态pending。原补充动画资源缺失，仅恢复选择图示反馈；不自编参考资料。不宣称全部报告等价、干净Windows或用户验收。详见 [模块证据](ui-redesign/EQUITY_INCOME_20261017.md)。下一步完成最终原生轮及新包身份/健康/启动验证，提交草稿PR供用户试用；运行回退仍用existing_fix_02完整目录，不合并、不发布、不清理。

## 2026-10-17：股权补充R6–R9（新02候选待生成）

[Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89)/[PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144)继续，起点fb4bd4fce763968baf172f3c47a386e5a7d528fb，源码检查点checkpoint/20261017-equity-income-supplement。删除顶部返回/底部说明与个人股东分红页签；结果仅界面隐藏参数尾部，正文16px、蓝标题/绿数字，原文公式/完整HTML导出保留。旧dividend搜索显式转到个人→有限公司分红模式，普通入口草稿、侧栏/Escape保留；共享回执限定原dispatch范围。

本次离屏10P/0F、原生全套11P/0F/0S、exit0、PID24416释放，9502ms、0图；162原文/18组合及旧个人分红数值对照，跨模块44P/0F、九静态、完整业务Release编译通过。新截图追加待用户答复，历史2/2与上一版新增2/2不重置，本次视觉未验。详见[补充记录](ui-redesign/EQUITY_INCOME_SUPPLEMENT_20261017.md)。

Runtime仍为旧01候选539a46e/manifest590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c，旧01及统一existing_fix_02均保留。新02状态pending，下一步独立组包/身份健康及实际START验证后交用户试用。源码回退fb4bd4f另建工作树，运行回退旧01完整目录；不合并、发布或清理，不记用户验收。
**R6–R9最终交接**：检查点checkpoint/20261017-equity-income-supplement-handoff，Runtime保持f2efcaa262ec17ae9b26680c3616bec090d0ab7b / checkpoint/20261017-equity-income-supplement。唯一新入口C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_02/START_ABSOLUTE.cmd；manifest aecab9edce75ac8aed37b62359817ba0488a4d222339c79e6b50322a4c36e9f8，EXE6b94a19f25acc5957f804f31ec9ae8212519508f2e833f1e34b4fc08b5f8564a。5561文件组包及实际运行后全量校验通过，系统PATH/offscreen健康exit0；实际START wrapper2488/app25568 exit0，2647ms，正常响应关闭、包内qwindows路径/hash匹配，0图、无强停，PID释放。

本次原生11P/0F、跨模块44P/0F和九静态通过；新增截图未获答复，本次没有视觉通过结论，旧历史2/2与上一版新增2/2不重置。证据见补充记录及equity-income-supplement-20261017归档；旧四报告证据不冒充本次重跑。源码CI FAILURE且job无steps，最终文档head在PR144/Issue89另行实核。旧01、统一包及输入保留，下一步用户打开新02入口试用这四项调整；未合并、发布、清理，未记用户验收。
## 2026-10-18：股权结果去包装标题R10

沿PR144/Issue89与591d84b288f096841d5f4b64489c75fa4a537957续做，源码检查点checkpoint/20261018-equity-result-body。仅结果栏开头隐藏用户指明的标题、复核提示及“原版计算过程与说明”；原正文公式数字、16px绿色数值、完整HTML导出及R6–R9保留。私有呈现/测试变动，无共享产品修改。离屏10P/0F（162原文、18组合及其余正文逐字比较）、ui-shell静态与业务Release编译通过；原生及新03候选待验，不新增截图。

Runtime仍为02候选f2efcaa262ec17ae9b26680c3616bec090d0ab7b，03为pending；02与旧包/统一包保留。详见补充记录R10节。下一步集中0图原生保存及03实际START，核身份后交用户试用；本阶段源码回退591d84b另建工作树，运行回退02整目录，不合并发布清理。
**R10最终交接**：checkpoint/20261018-equity-result-body-handoff，Runtime17c5a78a7c7bd5bd19caf5461ebcea2553378c6e / checkpoint/20261018-equity-result-body。新03入口C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_equity_income_03/START_ABSOLUTE.cmd；manifest2e4cf2b124a2b8ecdd518e9857027382fb7daa7c2d2efb93dc2dbc8942a31025，EXE993053217ef579f3d15918e60154a090930f9128ba6890b5aeba2f9891732b28。5561全量核验及健康exit0；原生11P/0F/0S、PID12156 exit0；实际START wrapper21912/app22940 exit0、响应/plugin匹配、正常退出，分别8707/2234ms，无强停、0图。证据在equity-result-body-20261018归档，本文档不改运行源码；远端head/tag/CI状态在PR144/Issue89实核。旧02和统一包保留，下一步用户用03试用结果正文；本次无新增截图视觉结论，不合并发布清理，不记用户验收。
## 2026-10-17：Issue92 票据处理阶段1（独立分支，未整合）

检查点 `checkpoint/20261017-invoice-processing-stage1`，固定起点/源码回退 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5`；目标 `integration/20261017-existing-functionality`。进销项参考布局、交易对方映射与独立清空修复；复用 PDFium 新增私有票据 PDF 合并适配。实际适配器、原发票报告、财税/票据状态及 PDF 生命周期定向回归通过，business_engine Release -O2 已构建。详见 [模块阶段记录](ui-redesign/INVOICE_PROCESSING_20261017.md)。

Runtime 仍为现役 `4796a156c58f162790ae065f26479a31c76e8ef5` / existing_fix_02，manifest `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`；本阶段完整候选 pending，打包后另记实际身份。OFD、报销单/明细导出、传统电票、工资条、商品周转报告未完成，四页未全部恢复；用户验收与原版全文等价未验。下一步核对独立候选包清单并试用，缺失功能继续依据原源码/接口补齐。不合并、不替代现役包、不客户发布。
Issue92补充检查点 `checkpoint/20261017-invoice-processing-package-prep`：源码app树与阶段1一致，原生R2局部4图/0F/exit0，2轮额度已用完；修复私有打包脚本并发建目录路径校验问题。Runtime仍pending，现役existing_fix_02身份未变。下一步新目录完整候选校验，不能使用失败01/诊断02目录。
## 2026-10-17：Issue92 候选03交接（仅本模块试用）

文档交接检查点 `checkpoint/20261017-invoice-processing-handoff`；Runtime源码 `43ca76834c066611522a3c23867ab4c4c55d23cd` / `checkpoint/20261017-invoice-processing-package-prep`，app树与阶段1相同。唯一新入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_invoice_stage1_03/START_ABSOLUTE.cmd`。

manifest SHA256 `f0da02bd36ac4194fea4145d3111ddaccbd0f13438a078b60d1b3779a1949b17`；EXE `f7df184ebb99f7738b91ef6131bc0148cb7a6f1582bc14802f464f9ae7c14d16`；PDF worker `e50ba27d230de333f639eded24ce331944fb91b460f0d076d39ff8c78c35cdea`。继承existing_fix_02完整依赖，新增worker，运行后5562文件完整校验exit0；健康/匿名安装验证exit0，149资料/1506合同、财务税务HTML/PPTX四报告通过，包内PDF11项通过。构建Qt5.9/MinGW5.3 Release-O2无全局ffloat-store。证据见模块目录package；原生R2局部0F/exit0，截图预算2/2用完。

[PR145](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/145)为草稿；43ca768远端Source checks实际failure、job无steps，本机验证不等于CI通过。用户未验收，主窗完整操作/生产账号/干净Windows/全部原报告等价未验。未恢复OFD、报销单/明细导出、传统电票、工资条和商品周转报告。回退仍existing_fix_02整目录（旧manifest5801454a…未改），源码回退固定e3d6881另建工作树。下一步试用03候选的进销项/PDF链路，依据原源码和接口继续补齐缺功能；不合并、不部署、不客户发布。01失败包、02诊断目录均保留且不可作为入口。
## 2026-10-18：Issue92 补充修复（候选待绑定）

检查点 `checkpoint/20261018-invoice-import-layout`，起点/源码回退86a1273cc62dafca0f9942645fbb39aba4dc0593。用户新要求整页无滚动覆盖旧允许整页滚动；选Excel后空白已复现3F，拆出独立单侧预览queued链路后主窗实测通过，原完整报告参数/双文件门槛不放宽。四批量操作分区恢复，缺接口项明确置灰；行业和报告动作紧凑排列，其余原参数/完整报告在独立窗口。

真实主窗queued导入/报告/两尺寸无滚动与权限代次共5P0F0S，原财税queued3P0F0S，原状态/HTML/PPTX/金额/PDF两宏回归通过。详情[补充记录](ui-redesign/INVOICE_PROCESSING_20261018.md)。本补充单独原生1轮4图，历史2/2不重置。当前Runtime仍为旧候选03源码43ca76834c066611522a3c23867ab4c4c55d23cd；新包pending，未把本次源码冒称已交付。下一步完整包和实际启动核对后交用户试用；OFD/报销/明细导出/电票/工资条/周转原功能缺口仍保留，不合并/发布/清理。
## 2026-10-18：Issue92 新候选 invoice_fix_01

本节取代上节pending状态。Runtime源码`5545109c6d35ccbd279d73361e7b6676d5108e0e` / `checkpoint/20261018-invoice-import-layout`，入口`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_invoice_fix_01/START_ABSOLUTE.cmd`。manifest `9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4`；EXE `76e3107c654af00932df184c2c40ad421f14cbd803e97e1f34326181919a480a`；worker `e50ba27d230de333f639eded24ce331944fb91b460f0d076d39ff8c78c35cdea`。全5562文件、精确包健康/匿名安装、四报告验证通过；完整主窗两尺寸原生4图已检查，无外层滚动及操作区裁剪。原生图后报告弹窗关闭修补由最终5P0F验证。源码5545109 Source checks实际failure，不称CI通过。

文档交接tag `checkpoint/20261018-invoice-fix-handoff`，Runtime绑定前述5545109。旧stage1_03及existing_fix_02保留。用户真实Excel/生产账号/干净Windows/全部原报告等价与最终验收待记，缺原功能列表不变。下一步用户试用单侧Excel导入与固定页面布局，依据原接口继续补齐缺功能。真实START启动结果见[补充交付记录](ui-redesign/INVOICE_PROCESSING_20261018.md)及package-fix-01/start-native.json。

实际START最终B03已通过：主窗标题含v0.2.0.914、响应及本包qwindows检查通过，app2584/wrapper20012释放，exit0、2592ms、无强制结束、0图。B01启动画面过早关闭及B02缺版本后缀的脚本失败均保留，最终证据`package-fix-01/start-native-b03.json`。不等同用户验收。

## 2026-10-18：Issue92 R7/R9 原进销项报告恢复（新包pending）

检查点`checkpoint/20261018-invoice-original-report`，基于93c03714。恢复只选行业、至少一侧Excel生成原CJxxtj HTML；移除票据额外参数核对按钮，财税四参数不变。同输入实际adapter与用户本机原版25标题/正文、12表全部单元格、15图series/轴数据一致，原随机外观及PPTX等价不在结论内；匿名12项、完整主窗5P0F、原财税3P0F、状态测试通过。见[原报告阶段记录](ui-redesign/INVOICE_ORIGINAL_REPORT_20261018.md)。

Runtime仍invoice_fix_01（源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4），新候选pending；旧包/失败/截图预算保留。回退93c03714。下一步商品周转原表接入及批量能力验证后打独立新包；不合并发布，用户验收待记。

R7/R9源检查补记：首次提交2833fe0新生成原报告适配文件带CRLF，git diff --check把CR标为行尾空白；命令未阻止提交。追加检查点`checkpoint/20261018-invoice-original-report-lf`仅统一这四个新文件为仓库LF，ignore-space-at-eol差异为空，无逻辑变化，源码字符契约不变。Runtime仍invoice_fix_01；下一步R8。

## 2026-10-18：Issue92 R8 商品周转恢复（新包pending）

检查点`checkpoint/20261018-invoice-turnover`，基于/源码回退7d1e0c134acea83745f252e3caddbdde1a49b0d4。恢复四键/两项展示设置及原模板Excel导出；同输入原表191行全表值和类型一致，其他ZIP成员未变。匿名1000行等通过，私有panel8P0F、主窗5P0F，Release构建通过。见[阶段记录](ui-redesign/INVOICE_TURNOVER_20261018.md)。Runtime仍invoice_fix_01：源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4；新候选pending。下一步独立完整包验证后交付R7/R8/R9，R10缺口保留；不合并发布，旧包和失败证据保留，用户验收待记。

## 2026-10-18：Issue92 invoice_fix_02 完整候选交付

交接检查点`checkpoint/20261018-invoice-fix02-handoff`，基于adea45c0a06a14f4080a6e23997d2deabb2f7974，仅文档与证据。Runtime仍绑定该adea45c / `checkpoint/20261018-invoice-turnover`。入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_invoice_fix_02/START_ABSOLUTE.cmd`；manifest `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`；EXE `c8b6189b003d32e722247fc097bd99cbeca7ba34c14d27b70a007094df25798f`。完整5564文件校验、精确包健康/安装/财税四报告、包内Python -I -S匿名周转8P0F通过。实际START B01：12900/5024均释放，exit0、2318ms、forced=false、0图，标题/响应/qwindows通过。

本次交付R7/R8/R9：原进销项HTML、行业+单侧生成、周转设置/原表Excel；R10报销/明细识别导出/PDF图片/OFD等仍未接通。真实报告与表格仅本机核验，未上传客户数据。Source checks在adea45c实际failure、job无steps，本机结果不替代CI。用户验收/生产账号/干净Windows及所有格式原版等价待验。证据见[周转阶段及完整包](ui-redesign/INVOICE_TURNOVER_20261018.md)。回退源码adea45c前的7d1e0c1另建树，运行回退整个invoice_fix_01（5545109，manifest9b4a1120…eda4）；旧包与失败证据保留。下一步用户试用fix_02的进销项与周转导出，R10待原接口继续恢复；不合并/部署/客户发布/清理。
