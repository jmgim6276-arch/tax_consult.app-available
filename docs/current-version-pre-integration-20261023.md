# 当前版本与下次续做

本页是当前源码、完整包、恢复顺序和协调地址的唯一入口。阶段过程查[历史版本](current-version-history.md)，2026-10-21知识核对和保留现场查[收尾凭证](knowledge-closeout-20261021.md)，2026-10-22流程固化见[Issue95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)。

## 唯一现役检查点与运行包

- 统一源码交付基线：`checkpoint/20261022-workflow-main`，对应[PR149](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/149)进入main的合并提交，交付时核对远端main与该tag。用户已授权合并PR147/149；PR147已MERGED为`377dc8562fdf11edcd8ac21ae46dc4e602c59152` / `checkpoint/20261022-knowledge-main`。最终主线SHA、PR149实际合并和合后检查由[Issue95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)记录；tag/状态未核实前不记主线交付完成。业务整合来源PR142–146均已合入，见[来源记录](REPORT_CENTER_INTEGRATION_20261018.md)。
- 交接文档检查点：`checkpoint/20261022-coordinator-handoff-source`，base/本阶段回退`37e1ddf219a491c87b47ab17f9f08ea6ac294294`。流程实现来源`checkpoint/20261022-workflow-enforcement`，知识收尾来源`checkpoint/20261021-knowledge-closeout`；保留各阶段提交，PR149已转main，交接文档随该PR整合。本轮应用源码和02完整包保持不变。
- 统一内部试用入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`。
- Runtime源码：`33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。Runtime的app树为`471c203f4cf2893ed5a740fed97080236634f7c9`；主线仅app/README文档有后续更新，可执行应用源码与Runtime一致。文档/merge提交不冒充运行源码。
- manifest SHA256：`bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE SHA256：`d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。
- 5564项资源按invoice_fix_02清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`构建，含资料、Qt/PDFium、解析器、Python/PPT、PDF worker和周转worker/template。原缓存已漂移，组包时仅从existing_fix_02取回同清单hash文件；来源留痕见整合记录。manifest的pending字段是封包时快照，后续验证在凭证记录，不覆写清单身份。
- Qt5.9 / MinGW5.3 i686，`business_engine` Release `-O2`，全局无`-ffloat-store`。窗口版本仍0.2.0.914，不能仅凭窗口标题或EXE名称辨别交付物。

## 企业注销自动回填模块阶段（Issue96）

### 2026-10-23 直接打开HTML报告续做

- 用户要求“出具注销算税报告”成功后直接打开HTML，不要页面结果栏；继续Draft PR153，起点/回退`4390ffc66da8c199b28f437510975600c9840336`。运行源码`0eb1c5d74c0ec5cc232aa24fc478db77c31e668a` / `checkpoint/20261023-closure-direct-report-source`；交接文档检查点`checkpoint/20261023-closure-direct-report-verified`不改变app/tests。统一02和此前候选均保留。
- 注销始终隐藏结果区并复用OpenReport；可见状态说明浏览器另存为及临时文件生命周期，失败提供可操作恢复说明。计算中撤权/授权修订、输入或场景过期不打开。报告正文、公式及其他消费者保持。实现和本轮凭证见[直接打开说明](closure-direct-report-20261023.md)。
- 原生UI9P、股权6P、导入13P、金额/报告oracle7P及business Release/3静态通过，无新截图。入口`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_closure_direct_report_01/START_ABSOLUTE.cmd`；manifest `c59a6cf8553d2ac6c437ffc2d727bf9c0e10aac268dd89b45c9159e790a0b325`，EXE `09e1749fa6f94f93a5f4fd2f7796aea11948f66d6d947509bd25106d48d93ebe`。前后5564/5564通过，系统PATH健康和真实START正常退出0，无强杀。
- 源码0eb1c5d云端Source checks实际completed/failure，最终文档head/标签/CI交接时另核，不报云端通过。下一步用户在新入口验直接打开与无结果栏；干净Windows、真实默认浏览器渲染与系统失败注入待验，无合并发布清理。

### 2026-10-23 用户反馈续做：行号误填、Excel大额与紧凑布局

- 继续Draft PR153与同一分支，续做起点/本轮回退`54918ecdce1a51dccb08df6b030e343e5383ecd3`；固定共同2030657起点不变。运行源码`5d451ee1549044a7598d35b9b02694e6b12cde39` / `checkpoint/20261023-closure-import-layout-source`，远端annotated tag已解引用一致；交接文档检查点`checkpoint/20261023-closure-import-layout-verified`不改变运行源码。之前所有包与下列历史凭证保留。
- PDF竖排“行／次”误作空金额的邻列已窄修于注销mapper；Excel解除旧1000万元限制，仅本场景复用10亿元上限，换算元后四舍五入到分并明示。顶部简短完整标签、最长下拉选项留宽，分组间距收紧，公共reader/worker与公式未改。详见[本轮说明](closure-import-layout-20261023.md)。
- 本轮原生导入13P、UI8P、选定算税/报告9P均0F/0Skip；新增PDF/Excel及旧季度PDF各18项经独立原表参考、实际回填、引擎及报告逐值验证。1248×828、1360×860顶部全部选项完整，空白及导入后均无横纵滚动；未新增截图，未声称像素视觉验收。完整business Release、9静态及布局检测通过。
- 新试用入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_closure_import_layout_01/START_ABSOLUTE.cmd`。manifest `cf12adf1aab1d65590468f1fa1089f2163a061486faec80ff74bc0a97072485b`，EXE `d742cb192ab21412b4a0090ceba82ee53b6622c8c1d222dc7e3e038b45b5f097`；仅系统PATH健康exit0，真实START新进程31376及包装19176响应/本包Qt通过、正常退出0，无强杀；运行前后各5564/5564固定身份及文件验证通过。首次后验在系统PATH中缺Git而引用校验失败，5564文件已过；环境恢复后新凭证通过，未改包/预期hash。
- 源码5d451ee的Source checks / regression-checks实际completed/failure，jobs无步骤/日志，当前原因未取得，不报CI通过；最终文档head随远端另核。用户验收、干净Windows与后续整合仍待完成，无合并发布清理。

### 前轮交接（历史凭证）

- 模块源码检查点：`checkpoint/20261023-closure-auto-import-source`；本分支起点/源码回退`2030657e91e297396b04c0c3f53bd312278d2128`，PR目标main。此为模块阶段，统一现役02包及上方入口保持。
- 选Excel/文本PDF后直接识别18项期末余额并回填，无人工确认/单位选择；默认元，明确万元自动换算；有效报表空白/缺科目为0，错误/歧义不作全0成功。业务公式及报告正文未改，回填不自动分析。
- 本轮真实样本18/18核对一致，原生导入11P/0F/0Skip，原有注销页面8P/0F/0Skip，算税/报告选定回归11P/0F/0Skip，完整business_engine编译及9项静态检查通过。详细命令、验证限制和待验范围见[模块说明](closure-auto-import-20261023.md)。未沿用历史测试冒充本轮执行，用户验收仍待进行。
- 模块交接文档检查点：`checkpoint/20261023-closure-auto-import-verified`，base/文档回退为源码检查点`f2c70511f00598dd94f858e0026cefec7a43ddf3`。交付[Draft PR153](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/153)，尚未合并；运行源码保持`f2c70511f00598dd94f858e0026cefec7a43ddf3`，不把后续文档提交当作新运行源码。
- 注销模块独立试用入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_closure_auto_import_02/START_ABSOLUTE.cmd`。manifest SHA256 `af3196e2e23b41301bb00a76bded35256da8f391b91c60a16818e7604f1a2a25`；EXE SHA256 `79cd0c1e24d5adb1bb674dc568c466918b000ea64389c1fd1affca52814b01ed`。启动前后各5564/5564长度/hash通过；仅系统PATH健康exit0、真实START响应/标题/本包Qt及正常退出0，无强杀/无截图。
- 源码head的3个云端checks实际FAILURE；交接文档head按最终远端另核，不能把本机通过写成云端通过。首次候选01封包因Windows长路径前缀比较失败，未启动，目录和失败日志保留；成功候选02另建，原统一02包及上方现役入口均未覆盖。
- 下一步用户在上述独立候选重试同一财报并反馈；新公共reader的Issue98另分支处理，整合后重跑防重复偏移回归。合并、客户发布、生产部署及清理另按明确授权处理。

## 当前功能与验证边界

侧栏为智能算税、财税体检、票据处理、财税文库、合同下载、报告中心、我的；视频课程已移除。报告中心只导航到财务、税务、进销项、商品周转、企业注销、股权结构六个既有流程，每次按目标模块校验权限，复用输入和结果。未加入报告历史、归档、检索或新的报告引擎。

票据已接原进销项HTML、商品周转XLSX和PDF合并/拼版；传统电票、工资条、OFD、报销及明细识别导出等R10缺口仍待恢复。财税HTML及原PPT复用、文库149篇和合同1506项保留既有链路。其余功能及验收边界以[README](../README.md)、[代码概览](codebase-overview.md)和各阶段证据为准。

2026-10-21实际复核：远端main/检查点及PR142–146状态；02启动前后5564项长度/hash全部匹配；仅系统PATH健康exit0；真实START入口PID3256和包装进程32532均正常退出，无强杀，标题/响应/本包Qt插件通过，0截图。本次没有重跑业务oracle、报告等价或视觉截图。

2026-10-18历史验证：完整业务编译成功，实际main qmake/make退出0（复用对象），主线跨模块44P；报告中心离屏/原生5P、两尺寸2图；公司类型12P、股权收入11P、股权自动打开6P、票据queued5P、周转8P及九静态通过。02健康/匿名安装与财税HTML/PPTX四报告通过，PPTX40/107页仅验证结构。证据见[整合归档](evidence/integration-report-center-20261018/final-package-02/)、[主线最终记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93#issuecomment-6251665107)。旧股权测试失败、首次失败包和原始日志保留，不宣称全部历史套件通过。

CI与本机验证分别记录：PR146最终head的regression-checks仍为FAILURE，GitHub注释说明付款/额度导致作业未启动。PR147/149及合并main的检查按各自最终head另核，不能沿用历史结果。

待验：02包用户整体验收、生产账号/服务、干净Windows、全部原报告严格等价，以及R10完整恢复。状态为业务源码merged、本机验证完成、内部试用；未作客户发布或生产部署。

2026-10-22流程工具已实现：开工/交接运行`python scripts/check-development-workflow.py`，完整包使用固定身份的`verify-runtime-package.py`校验；使用方法及每次改进的生效状态见[固定工作流](module-development-workflow.md#流程改进的落实与生效)。本机9静态检查、文档门禁130链接/10锚点、11项合成失败场景测试及02包5564项校验通过；凭证见[evidence/workflow-enforcement-20261022](evidence/workflow-enforcement-20261022/)。未重编业务程序、生成报告或启动GUI。PR147依赖已解除；流程进入统一基线后，下一协调会话执行并记录采用回执，不把合并当成全部旧工作区已更新。统一执行器和多套打包流程迁移保留后续待办。

## 新 Agent 恢复入口

1. 读取本页和[模块工作流](module-development-workflow.md)，核对Git、远端PR/tag和实际包manifest；不要按目录时间选版本。
2. 新任务从统一`checkpoint/20261022-workflow-main`另开短期分支/worktree，默认PR目标main；该基线包含已授权的知识收尾和流程脚本，可执行应用源码未改变。先核对tag/远端状态，再确认用户目标、共享文件及任务Issue。
3. 新协调会话使用`C:/Users/22865/Documents/CaishuiDev/worktrees/coordinator-main-20261022`，按[协调接管说明](coordinator-handoff-20261022.md)完成首次核对。`CaishuiDev/source`仍停旧e3d6881，原integration-report-center工作区是业务整合历史，不自动更新或覆盖。
4. 直接使用02完整包试用六入口，按模块记录具体输入、预期和实际行为；用户试用结论独立记录，不从合并授权推定验收。

## 直接协调与本轮队列核对

旧协调/本次交出会话的Codex threadId：`01a14461-d238-7520-8213-166ec1adb15f`。2026-10-21通过`codex_tui.read_thread`确认该会话active且正在本轮收尾；这是消息投递地址，不是工作区名字、Git分支或Paseo Agent ID。工具可用时使用`codex_tui.send_message_to_thread`并提供模块Issue、固定基线、修改路径、PR/head和所需共享块；工具不可用时保留Issue记录并由用户转交。会话状态会变，开工先核对，不承诺后台常驻或离线唤醒。

接管尚待新协调会话回执；新会话须登记并核实自己的真实threadId后回填本入口和Issue95。未知ID明确标待登记，不能沿用旧ID充当新地址。

旧2026-10-13的10255机器路径和`01a12aa2-26d9-7e82-ac21-46b022e4523e`地址仅留历史。`coordination-20261017`分支有两份未进main的协调文档提交，本轮已提取仍有效的投递信息，原现场保留，不能因Git干净就删除。共享申请与阶段状态在本轮任务Issue及[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)核对。

## 回退与现场

业务源码回退`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`时另建工作区，保留当前现场。运行回退使用整个`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02`，不得只换EXE。

02现役包、existing_fix_02回退包、全部分支/worktree、旧候选和失败证据均保留。清场候选及必须保留项见[收尾凭证](knowledge-closeout-20261021.md#清场预览)；本轮未删除、重命名或停服，Codex生成记忆只读。下一步由新协调会话执行接管核对、登记新投递地址并发回执，然后接收用户的具体业务任务；02包用户试用继续。清理、客户发布及后续业务PR合并分别按授权处理。


## 财税体检导入模块阶段（2026-10-23，未整合）

[Issue98](https://github.com/jmgim6276-arch/caishui-suiyue/issues/98)已获协调ACK；工作区paseo/financial-import-20261023、分支codex/financial-import-20261023。从依赖PR148固定557b82c865912b23e65a427836936c885bec2cf6起步，接入统一流程基线2030657e91e297396b04c0c3f53bd312278d2128，两个父提交分别保留，不改写旧分支。当前检查点checkpoint/20261023-report-import-baseline；源码回退557b82c。唯一冲突为本文，采用统一入口正文并将[报告模块原历史](report-module-version-history-20261023.md)完整另存，不覆盖统一运行身份。

本模块源码检查点checkpoint/20261023-financial-import-fix，基线2656dea4fcf090845ec68c85c1b0d8d157f122b4。已修复纵向行次、复合头部、权益合计别名、无标题权益块首明细与解析错误定位；14匿名模式及三实际输入、12份HTML/PPTX导出通过，共享reader在Issue96固定f2c7051隔离组合11P/0F/0S。详细范围及字段边界见[任务记录](report-import-20261023.md)。Draft [PR152](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/152)仍依赖PR148并叠向codex/report-review-20261021。

单功能临时新包`Desktop/财税报告临时测试_20261023_01`已交付，桌面“财税报告测试”指向此包。运行源码81eccc3a365740483eb41a32d7589d6efb2becd3，运行检查点checkpoint/20261023-financial-import-fix；交付文档检查点checkpoint/20261023-financial-import-desktop-verified。manifest f2cc0317b47ea3af13143c0185b1456a4efc91f36ec0a63f60e8d895d42ede58，EXE b651be35ba068dac0adcd081b275d4483ebfbee51ecb24c9c5ecb63d91208cf9，2560项运行前后全部匹配，三实际输入12导出及原PDF170金额复核通过。报告输出/复核样例可直接查阅；[脱敏验证证据](evidence/report-import-20261023/verification.json)。本交付文档提交不等同于EXE源码。

旧已验收单功能_02（source6bbc760、manifest b2195e2f264224a331c472f689327a4ba2a1e94fffb3743f184e9c35e985e6d6）原目录和证据保留用于回退。统一完整02产品仍source33b6de3，原入口与身份保留。2026-10-23用户回复“ok，验收通过”，本轮单功能导入修复与新包已获用户验收；验收文档检查点checkpoint/20261023-financial-import-user-accepted，文档起点/回退825855aaea04efecbe0ace4679a65dfb066ab8c0，运行源码仍81eccc3。未合并、部署或客户发布；不从该回复推断Office像素级比对、干净Windows及其他全部财报格式均已验证。源码81eccc3的GitHub检查为3failure，原因未知；本地annotated tag尚未同步远端（Git TLS失败），同名checkpoint分支不替代tag。下一步协调者完成源码评审并核PR/head/远端tag、依赖PR148与共享reader整合路线。Issue96随后因当前Qt红测发现空金额误取竖排行号，协调者已重新启用固定81eccc3的reader相关差异条件移植，来源及要求见Issue96评论6359757017；不取parsecwtj，后续整合须按固定来源去重。依赖更正文档检查点checkpoint/20261023-financial-import-acceptance-dependency，base/文档回退0ac54d2eb679eda13277b95c8b4e4659599ef2dc，运行仍81eccc3，无重编。
## Issue97 模块阶段：进销项报告直接打开（2026-10-23）

本分支实现[Issue97](https://github.com/jmgim6276-arch/caishui-suiyue/issues/97)：生成成功后调用默认浏览器打开实际 HTML，移除“查看已生成报告”及中间弹窗；打开失败提示保存路径，失效/重复请求与已撤销权限不自动打开。原 HTML/PPTX 生成器、金额、商品周转及财税流程保持。共享范围已获[协调确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/97#issuecomment-6356553501)。

源码检查点 `checkpoint/20261023-invoice-report-auto-open`；base/源码回退 `2030657e91e297396b04c0c3f53bd312278d2128`。实际Qt定向11P、票据完整主窗5P、预览4P、财税queued3P及工作区状态回归通过（QtTest计数含初始化/清理，0跳过）；Release business_engine 编译退出0。原始失败与测试边界见[模块证据](evidence/invoice-report-auto-open-20261023/README.md)。未新增截图或原报告等价结论。

统一02运行包和上述入口仍保持 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`。独立模块试用包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_invoice_report_auto_open_01/START_ABSOLUTE.cmd` 已完成封包及运行前后5564项同身份校验、健康检查与匿名财税四报告生成验证。runtime为 `29143ed3e43ff85b776e46c32d4af4b9c8baeca2`，具体manifest/EXE及证据见上述模块证据。交接文档检查点 `checkpoint/20261023-invoice-report-handoff`；Draft PR151等待用户试用与协调审阅，源码CI实际失败、原因尚未取得，最终head检查另记PR/Issue97。真实浏览器窗口展示尚待用户确认；未合并、未发布、未清理。

## 2026-10-23 三模块整合准备

Issue99：用户已授权PR151/152/153及报告依赖PR148合并。此阶段checkpoint/20261023-integration-report-invoice，base/回退cc855d5bf77065f8933ffeeddff8ea55912608a6；接入进销项f68f9d5，保留双方阶段记录。Runtime仍统一02的33b6de3，组合尚未验证；下一步接入注销并运行整合回归。

## 2026-10-23 三模块组合源码待验

Issue99，检查点checkpoint/20261023-integration-three-source；base/回退34fa094，接入注销784d93b。报告与进销项来源见前段；组合尚待构建、规则/需求审阅与回归，不把模块测试视作整合通过。Runtime仍统一02源码33b6de3；下一步完成整合验证并提交main整合PR。
