# 当前版本与下次续做

本页是当前源码、完整包、恢复顺序和协调地址的唯一入口。阶段过程查[历史版本](current-version-history.md)，2026-10-21知识核对和保留现场查[收尾凭证](knowledge-closeout-20261021.md)，2026-10-22流程固化见[Issue95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)。

## 唯一现役检查点与运行包

- 统一源码交付基线：`checkpoint/20261022-workflow-main` / `2030657e91e297396b04c0c3f53bd312278d2128`。2026-10-22新协调会话经GitHub API确认远端main、该annotated tag的commit目标与本地HEAD完全一致；[PR149](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/149)已MERGED至该提交，[PR147](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/147)已MERGED为`377dc8562fdf11edcd8ac21ae46dc4e602c59152` / `checkpoint/20261022-knowledge-main`。交接及采用回执见[Issue95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)。业务整合来源PR142–146均已合入，见[来源记录](REPORT_CENTER_INTEGRATION_20261018.md)。
- 交接文档检查点：`checkpoint/20261022-coordinator-handoff-source`，base/本阶段回退`37e1ddf219a491c87b47ab17f9f08ea6ac294294`。流程实现来源`checkpoint/20261022-workflow-enforcement`，知识收尾来源`checkpoint/20261021-knowledge-closeout`；保留各阶段提交，PR149已转main，交接文档随该PR整合。本轮应用源码和02完整包保持不变。
- 本次协调地址登记仅改本文；base/文档回退`2030657e91e297396b04c0c3f53bd312278d2128`，预定文档检查点`checkpoint/20261022-coordinator-registration-01a157d5`，远端标签发布待完成，不能记为已核验的检查点。该文档PR不变更统一主线或Runtime；本地接管工作区仍保留在固定基线。
- 统一内部试用入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`。
- Runtime源码：`33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。Runtime的app树为`471c203f4cf2893ed5a740fed97080236634f7c9`；主线仅app/README文档有后续更新，可执行应用源码与Runtime一致。文档/merge提交不冒充运行源码。
- manifest SHA256：`bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE SHA256：`d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。
- 5564项资源按invoice_fix_02清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`构建，含资料、Qt/PDFium、解析器、Python/PPT、PDF worker和周转worker/template。原缓存已漂移，组包时仅从existing_fix_02取回同清单hash文件；来源留痕见整合记录。manifest的pending字段是封包时快照，后续验证在凭证记录，不覆写清单身份。
- Qt5.9 / MinGW5.3 i686，`business_engine` Release `-O2`，全局无`-ffloat-store`。窗口版本仍0.2.0.914，不能仅凭窗口标题或EXE名称辨别交付物。

## 当前功能与验证边界

侧栏为智能算税、财税体检、票据处理、财税文库、合同下载、报告中心、我的；视频课程已移除。报告中心只导航到财务、税务、进销项、商品周转、企业注销、股权结构六个既有流程，每次按目标模块校验权限，复用输入和结果。未加入报告历史、归档、检索或新的报告引擎。

票据已接原进销项HTML、商品周转XLSX和PDF合并/拼版；传统电票、工资条、OFD、报销及明细识别导出等R10缺口仍待恢复。财税HTML及原PPT复用、文库149篇和合同1506项保留既有链路。其余功能及验收边界以[README](../README.md)、[代码概览](codebase-overview.md)和各阶段证据为准。

2026-10-21实际复核：远端main/检查点及PR142–146状态；02启动前后5564项长度/hash全部匹配；仅系统PATH健康exit0；真实START入口PID3256和包装进程32532均正常退出，无强杀，标题/响应/本包Qt插件通过，0截图。本次没有重跑业务oracle、报告等价或视觉截图。

2026-10-18历史验证：完整业务编译成功，实际main qmake/make退出0（复用对象），主线跨模块44P；报告中心离屏/原生5P、两尺寸2图；公司类型12P、股权收入11P、股权自动打开6P、票据queued5P、周转8P及九静态通过。02健康/匿名安装与财税HTML/PPTX四报告通过，PPTX40/107页仅验证结构。证据见[整合归档](evidence/integration-report-center-20261018/final-package-02/)、[主线最终记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93#issuecomment-6251665107)。旧股权测试失败、首次失败包和原始日志保留，不宣称全部历史套件通过。

CI与本机验证分别记录：2026-10-22接管重查PR147最终head `55530ff3eff700c2f225a03e375ce2174c91475c`、PR149最终head `ae6fc73dfd9c3d86bd1e01399639f0276a6b72c6`及合并main `2030657e91e297396b04c0c3f53bd312278d2128`，分别3/3/2个regression-checks均为COMPLETED/FAILURE。付款/额度导致作业未启动的原始注释见Issue94/95既有凭证；本轮连接器不支持annotations端点，未重新读取注释，不记CI通过，也不以本机成功替代云端执行。

待验：02包用户整体验收、生产账号/服务、干净Windows、全部原报告严格等价，以及R10完整恢复。状态为业务源码merged、本机验证完成、内部试用；未作客户发布或生产部署。

2026-10-22流程工具已实现：开工/交接运行`python scripts/check-development-workflow.py`，完整包使用固定身份的`verify-runtime-package.py`校验；使用方法及每次改进的生效状态见[固定工作流](module-development-workflow.md#流程改进的落实与生效)。本机9静态检查、文档门禁130链接/10锚点、11项合成失败场景测试及02包5564项校验通过；凭证见[evidence/workflow-enforcement-20261022](evidence/workflow-enforcement-20261022/)。未重编业务程序、生成报告或启动GUI。PR147依赖已解除；新协调会话于2026-10-22在固定主线实际采用：文档门禁131链接/10锚点零错误、11项流程测试通过/0跳过、02包5564/5564及三项固定身份和运行tag校验通过，命令退出码均0。核对主线与Runtime的app差异仅README，未重编产品、运行GUI或重做业务oracle。采用结果回填Issue95，不代表全部旧工作区已更新。统一执行器和多套打包流程迁移保留后续待办。

## 新 Agent 恢复入口

1. 读取本页和[模块工作流](module-development-workflow.md)，核对Git、远端PR/tag和实际包manifest；不要按目录时间选版本。
2. 新任务从统一`checkpoint/20261022-workflow-main`另开短期分支/worktree，默认PR目标main；该基线包含已授权的知识收尾和流程脚本，可执行应用源码未改变。先核对tag/远端状态，再确认用户目标、共享文件及任务Issue。
3. 新协调会话使用`C:/Users/22865/Documents/CaishuiDev/worktrees/coordinator-main-20261022`，按[协调接管说明](coordinator-handoff-20261022.md)完成首次核对。`CaishuiDev/source`仍停旧e3d6881，原integration-report-center工作区是业务整合历史，不自动更新或覆盖。
4. 直接使用02完整包试用六入口，按模块记录具体输入、预期和实际行为；用户试用结论独立记录，不从合并授权推定验收。

## 直接协调与本轮队列核对

新协调会话Codex threadId：`01a157d5-3dae-77d0-a7fa-9a2c58db1c86`。2026-10-22由宿主`codex_tui.set_thread_title`省略threadId返回真实地址，并以`codex_tui.read_thread`读取同一ID，核对本轮接管请求、标题与active状态；环境CODEX_THREAD_ID/CODEX_SESSION_ID一致。身份与可读取性已实证，本轮未发送自投递消息，未宣称离线唤醒已测试。

工具可用时使用`codex_tui.send_message_to_thread`投递到上述新地址，并提供模块Issue、固定基线、修改路径、PR/head和所需共享块；工具不可用时保留Issue记录并由用户转交。会话状态会变，开工先核对，不承诺后台常驻或离线唤醒。旧协调地址`01a14461-d238-7520-8213-166ec1adb15f`仅供追溯，不作为新协调入口。

接管技术核对已通过，地址登记文档以独立草稿PR保存并回填Issue95；文档PR合并、远端新检查点标签和本地工作区同步尚待完成。宿主会话cwd及可写根仍是`C:/Users/22865/Documents/paseo`，指定财税工作区在本会话仅可读取，因此未直接修改其文件或Git元数据；不要据此文档PR推定本地工作区已更新。

旧2026-10-13的10255机器路径和`01a12aa2-26d9-7e82-ac21-46b022e4523e`地址仅留历史。`coordination-20261017`分支有两份未进main的协调文档提交，本轮已提取仍有效的投递信息，原现场保留，不能因Git干净就删除。共享申请与阶段状态在本轮任务Issue及[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)核对。

## 回退与现场

业务源码回退`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`时另建工作区，保留当前现场。运行回退使用整个`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02`，不得只换EXE。

02现役包、existing_fix_02回退包、全部分支/worktree、旧候选和失败证据均保留。清场候选及必须保留项见[收尾凭证](knowledge-closeout-20261021.md#清场预览)；本轮未删除、重命名或停服，Codex生成记忆只读。下一步先补齐本次登记的远端检查点及本地工作区同步；文档PR合并按具体授权处理。新协调会话发回执后等待用户的具体业务任务；02包用户试用继续。清理、客户发布及后续业务PR合并分别按授权处理。
