# Issue92 — 2026-10-18 补充修复

继续 [Issue92](https://github.com/jmgim6276-arch/caishui-suiyue/issues/92) / [PR145](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/145)，起点 `86a1273cc62dafca0f9942645fbb39aba4dc0593`，固定批次起点仍为 e3d688191af15bfe8bcf53f588d16a1a5405b8f5。阶段检查点 `checkpoint/20261018-invoice-import-layout`。

## 需求修订与冲突

- **92-R4**：按新参考图恢复批量页四个操作分区和进销项缺失控件。保留现有配色、字体、公式、金额、完整报告和其他模块。
- **92-R5**：用户确认“能选文件，但表格始终空白”。选择单侧 Excel 后立即显示该侧记录，不要求先填写报告参数。
- **92-R6**：整页不滚动，只允许表格内部滚动。这一条覆盖旧“长内容允许整页滚动”，其他旧要求继续保留。

缺少原实现的功能不能用按钮呈现冒充恢复；原内容/公式不能自编。该边界仍有效。

## 原因与实现

新回归沿真实文件选择后的回调进入 AnalysisWorkspace 和实际 LegacyBusinessAnalysisAdapter。修改前：单侧/双侧 Excel 都为0行，校验请求数0，页面纵向滚动非零，共3F。原因：UpdateWorkflowState 先要求四参数完整，再要求双文件完整，预览和报告完整校验被绑在一起。不是已证实的 Excel 解析器故障。

新增独立预览链：Workspace → MainWindow → BusinessAnalysisController 的 queued Worker → PreviewInvoices → ImportFile/原 LoadInvoiceFile → UI。固定进/销两槽保留空位；只读取单侧原始记录，不生成分析结果、不改变原 Validate/Generate 缓存和报告放行条件。参数修改保留已读取预览，换文件/清空删除对应旧预览，另一侧记录保留；迟到结果不能覆盖新文件。

WorkAuthorization 仅新增同锁只读 Revision，每次 Grant（包括续租）递增，Deny 经 Grant 递增一次。Allows 和网络协议未改。新请求捕获代次，Worker 起止和 UI 收结果核对代次/权限；换授权对象作废请求。续租会保守拒绝当时在途预览，需重新导入，旧结果不改绑新授权。

布局：批量页恢复智能合并打印/报销单/全量Excel/格式转换四组；可用 PDF 合并使用真实原适配，其他缺接口项置灰并注明。进销项标题含导入说明，销项/进项分区保留；行业在紧凑底栏，其余原必填参数放到可打开的核对窗口，未使用默认值绕过校验。生成按钮、商品周转入口、已生成报告入口在底部。原报告预览移到独立窗口，仍保留原完整报告能力，不占主页面高度。

## 实际验证

- `invoice-processing-import-flow-test`：红3F→绿0F，真实单侧读取、双侧原记录、无整页滚动。
- `invoice-processing-main-test`：真实完整主窗、queued 后台、Excel worker、原交易对方和10000/20000金额、缺参数不放行、补参数后实际报告生成、清空、坏文件、乱序回包；两主窗1248×828、1360×860滚动范围0，四操作组和按钮完全在viewport。权限短撤销→恢复、续租、过期、换对象、乱序以及旧Mock默认失败，5P/0F/0S。
- 原 `FinancialControllerFlowTest` 原代码在完整主窗目标运行，3P/0F/0S，保持财税真实 Excel→校验→分析及原9.0/1.84指标与请求次数断言。
- 原 analysis-workspace-state-test 通过，财税生命周期、迟到回复、无实际报告文件等断言保留。只更新票据生成按钮文案期望。
- PDF 面板开发/账号宏两分支各5P/0F/0S，取消、超时、撤销及输出不覆盖保持。
- 原发票 XLSX→HTML/PPTX、原金额、缺列、企业不一致、损坏/缺文件回归通过。首次测试命令误多传一个参数而失败，日志保留，正确命令通过；没有放宽业务断言。
- business_engine Release -O2 已编译，无全局 -ffloat-store；历史源代码编译告警保留，不宣称无告警。

本补充截图获得单独1轮4张额度，旧2/2及8张历史图不重置。无图通过后才排原生槽；实际截图、PID/exit/DPI及最终候选身份在证据目录和后续交接中记录。

## 仍未完成

OFD、报销单填报、票据明细识别/Excel导出、图片转换、传统电票版式、工资条发送、商品周转报告仍缺可调用原实现。本次恢复对应分区/入口并明确不可用，不能称这些功能已完成。用户补充的 syycszj 中小尺寸 pjplcl.dll 并非PE可执行库；ForQTNew.dll导出仅QR/序列号/压缩相关；csyh.zip是资料目录，不能当作票据处理源码。没有读取邮箱凭证、发送邮件或自编原报告。

用户真实失败 Excel 未提供，本轮使用匿名原回归 XLSX 复现同一UI症状。用户文件的特定格式兼容、生产账号完整登录、干净Windows、全部原报告等价和用户最终验收仍待验。

旧候选03与统一 existing_fix_02 都保留，新包使用新目录；源码回退本阶段起点另建工作树。下一步核对完整新包身份，实际启动并由用户试用单侧导入与无整页滚动；未接通功能继续依原接口/源码恢复。不合并、不部署、不客户发布。

## 原生窗口证据（2026-10-18）

授权槽 I92-SUPPLEMENT-20261018-R1 已完成并释放。PID24396，exit0，2987ms，无强制结束，Windows 96 DPI / DPR1；3P/0F/0S（含初始化及清理）。native-r1 四张图已逐一检查：1248×828、1360×860 的批量页四组和进销项底部按钮均完整可见，导入匿名 Excel 的两侧记录和金额可见，外层滚动范围0。补充截图预算1/1已用完。

截图后补充一行报告弹窗关闭连接，避免“完整查看”后原弹窗遮挡结果页；未改变截图布局。重新编译产品及主窗测试，main-final.log 为5P/0F/0S，包含实际打开报告预览、切换完整查看后无残留模态窗断言。原生截图对应测试EXE SHA256 4c4a5da552d1c2b7f346208c32d63c99bfb88cfc5ee3e035656173c777b5cedf；最终包身份另记，不能混称同一二进制。

## 新独立包交付身份

入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_invoice_fix_01/START_ABSOLUTE.cmd`。

- Runtime源码：`5545109c6d35ccbd279d73361e7b6676d5108e0e`，tag `checkpoint/20261018-invoice-import-layout`（已推送）。
- manifest SHA256：`9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4`。
- EXE SHA256：`76e3107c654af00932df184c2c40ad421f14cbd803e97e1f34326181919a480a`。
- worker SHA256：`e50ba27d230de333f639eded24ce331944fb91b460f0d076d39ff8c78c35cdea`，与已验旧候选相同；其余依赖逐文件绑定manifest。
- 精确包仅system PATH、offscreen health PID8628和install PID1308均exit0且已释放；149资料、1506合同、财税HTML/PPTX四报告成功。全5562文件校验通过，原始证据在package-fix-01。
- 源码5545109的Source checks为failure，run39111619322；不能称CI通过。旧失败日志保留。

本阶段文档交接tag计划为`checkpoint/20261018-invoice-fix-handoff`，与Runtime源码区分。旧入口保留；本包是模块试用候选，未获得用户验收，不替代统一现役包。

实际START首轮B01保留失败：wrapper8676/app13276均释放，3832ms，forced=true、exit-1，Close timeout。已响应且本包qwindows加载，但标题仍“正在启动”，测试错误地把启动画面当主窗并过早关闭。只读核对main.cpp的1500ms启动画面流程和mainwindow.cpp主窗标题后，B02脚本改为等待精确主窗标题，产品未修改；B01不能算主窗启动验收。最终测试额外加严完整查看关闭断言，在兜底关闭之前捕获无模态窗状态，main-dialog-final.log仍5P0F0S；此后仅测试/文档改动，产品app树与Runtime5545109一致。

START第二轮B02仍失败：wrapper24964/app11720释放，10171ms，forced=true、exit-1，Main window readiness timeout。脚本标题核查漏掉updateclient.cpp33追加的版本后缀，属于验证脚本缺陷；本次未记录实际窗口标题，不可倒推其主窗就绪。重新遍历app的setWindowTitle并读取实际构建caishui-version.h，B03精确要求“凯旋创智财税专家v3.  v0.2.0.914”，新证据另存，产品及包身份未改变。B01/B02失败均保留。

**实际START最终B03通过**：许可I92-PACKAGE-FIX01-20261018-B03，runner SHA256 `a9cfa10d3683a3f7c0cc1dc71ecc22a634333b3e30eea09c1a864097706756b2`。从新包START入口启动，app2584/wrapper20012均已释放，exit0，2592ms，forced=false，响应true，完整主窗标题“凯旋创智财税专家v3.  v0.2.0.914”，本包qwindows路径匹配且文件hash核对通过，零截图。证据package-fix-01/start-native-b03.json；B01/B02失败分别保留，不宣称所有轮次通过。此项证明实际入口进入主窗并正常退出，不能替代全部业务/用户验收。
