# 当前版本与下次续做

## 2026-12-31  设备自助改密与安装临时空间（内部开发）

[账号任务 #189](https://github.com/jmgim6276-arch/caishui-suiyue/issues/189) 与 [安装任务 #190](https://github.com/jmgim6276-arch/caishui-suiyue/issues/190)。开发起点及回退为 [桌面 #307](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/307) 的 1221 `d24587121e6c4f922956c4b52120ad0ec18bf226`。检查点 `checkpoint/20261231-desktop-device-storage`。继续使用 1221 正式安装包作为升级起点，未改变产品版本号、渠道、签名或冻结启动器。本轮开发程序不得分发。

忘记密码优先提交登记电脑凭据，不回放写请求。核验不足或旧服务缺少接口，允许另行点击提交既有客服申请。安装包改用逐文件压缩，静默整包自动升级按已验证安装位置分配同盘新空目录。正常增量更新仍按安装目录下载。浏览器初次下载、历史整包桥接缓存和少量系统插件不受此安装器控制。交付前另需后端联调、新版本封包、实装和回退验证。


## 2026-12-25  2.0.0.1221 正式渠道候选

[协调任务 #188](https://github.com/jmgim6276-arch/caishui-suiyue/issues/188) · 起点 [桌面 #306](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/306) 98fa25da6f05414022b9b516befcbfa9a9bbe3da，含 [税务 PPT 修复 #305](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/305)。检查点 checkpoint/20261225-stable-1221，签发标识 stable-1221。当前正式对照为 1220 ba24bf33dd6db5b72026f1fadde2075c522b769a，保留整包和 1209 中转。

修复财税体检部分税务风险评估 PPT 导出失败，仅在合同下载中隐藏同步后出现的 9 份内部模板。冻结启动器不变。此次用户仅豁免 1221 的 360 默认防护实装，其余校验通过后授权上线。封包、验签、七个起点升级与回退和公网复核分别留存于 D:/CaishuiDev/release-1221。以任务中的最终回执核对是否已发布，不能从候选推定已上线。异常时停止发布或撤回暂停，保留 1220 和客户数据。

## 2026-12-25  仅在合同下载隐藏同步后的 9 份内部模板

[任务 #187](https://github.com/jmgim6276-arch/caishui-suiyue/issues/187) · 起点和回退为 [桌面 #305](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/305) 的 015de0df80ecb152c4efccaa703270b3f9b9cb87，检查点 checkpoint/20261225-contract-download-visibility。正式运行源码仍为 ba24bf33dd6db5b72026f1fadde2075c522b769a，沿用 1220 的正式发布记录。

合同下载依据目录中的替换关系继承内部模板的可见性，保留全部业务资料、关联、填写与生成。仅改下载页的显示范围。同步后从 1367 项恢复为 1358 项，逐项核对顺序与身份。开发证据在 D:/CaishuiDev/contract-view-1220/results 和 work/gates。下一步核验 PR 与后续候选，不改线上。

## 2026-12-25  财税体检税务 PPT 多段说明修复

[任务 #186](https://github.com/jmgim6276-arch/caishui-suiyue/issues/186) · 源码检查点 checkpoint/20261225-tax-ppt-paragraphs，起点、回退及当前线上运行源码为 ba24bf33dd6db5b72026f1fadde2075c522b769a（[桌面 #304](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/304)）。[1220 正式发布回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/185#issuecomment-8040694297)已登记。正式版继续使用 stable-1220，清单 SHA-256 为 b46eb01278625155ac8fc2e377b1b2b485a22bc64f47cde140fb8e5864239fad，文件池与冻结启动器同该发布记录。

修改范围为税务 PPT 对多段风险及建议的分段与文本编码。匿名场景在修复前导出失败，修复后校验真实生成的演示页，不能只验证导入和金额。开发构建采用 32 位 Qt 业务程序与 64 位 Word 工作程序。未改风险规则、HTML 和线上版本。核验记录在 D:/CaishuiDev/tax-ppt-1220/results 与 work/gates。

下一步先检查开发回归和 PR 状态，后续候选须独立验证含 1220 的七个发布起点及安装环境。没有新版本的封包或客户推送授权。

## 2026-12-24  2.0.0.1220 紧凑月报适配与提示整合

[任务 #185](https://github.com/jmgim6276-arch/caishui-suiyue/issues/185) · 依赖桌面 #302、#303。开发起点与回退为 a471820c6d03678c15506e69e15d543352a147a7。附注标签 checkpoint/20261224-compact-pdf-1220。线上对照 1219，安装器和运行文件摘要以独立验签回执为准。

修复双栏小企业报表的跨行权益科目，核对本月、累计、期末、年初。批量识别读取核算单位，剔除页脚打印日期。固定验收采用合成月报，利润表在前、累计金额在左，保留缺表、异企和日期冲突校验。沿用 #302、#303 的报告导出修复及统一提示。

下次先核对本检查点、实际候选包和 stable。保留 1209 桥接与 1219 发行回执。新候选须验证六个正式起点的升级与回退。本次用户仅对 1220 同意免做 360 默认防护实装，报告保留未测。

## 2026-12-24  统一弹窗样式与文字可见性

[任务 #183](https://github.com/jmgim6276-arch/caishui-suiyue/issues/183) · [桌面 #303](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/303) · 检查点 `checkpoint/20261224-prompt-presentation`。起点与回退为 `dfdc646aadc1e86dbc05c38e865f2e908d95e076`。仅开发验证，线上 2.0.0.1219 未变。

应用内错误、提醒、确认框和 HTML 报告另存失败提示统一白底、蓝色图标、微软雅黑 UI 正文和主次按钮。短提示按内容换行，长提示保留独立正文滚动区，确认按钮不随正文滚走。保留已有的默认操作、取消及核对详情行为。Windows 文件选择、安装器及浏览器离开页面等系统提示仍由各自环境控制。

下次先核对 #302 与 #303 的源码、门禁和实际弹窗截图，另行安排候选包级装卸、升级、回滚和安全软件实测。

## 2026-12-24  全软件错误提示统一整改

[任务 #183](https://github.com/jmgim6276-arch/caishui-suiyue/issues/183) · 检查点 `checkpoint/20261224-unified-user-errors`。依赖 [#302](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/302)，开发起点与回退为 `7b277ef73d106042d09e1c6c23c8e8736bc47fdc`。线上基线仍为 2.0.0.1219 的 `ecef32cac72400e46f24c85cf405b12fd9231444`。本轮不封包、不发布。

智能算税、工资条、票据、财税体检、报告中心、合同和文库的异常改用中文处理建议。保留可操作的缺表、行列及账号核对提示。安装与卸载提示不显示内部路径和错误码。Word 导出失败仍只显示“请重新尝试”。通用异常分类日志仅记时间及固定类别，按月写入本地“税参谋2.0/日志/操作异常”。不记录客户原文件、异常原文或输入数据。

下次从本检查点核对门禁回执及 #302 的合入情况，再安排候选包级装卸、升级、回滚和安全软件实测。

## 2026-12-24  财税体检与报告中心提示修复

[任务 #182](https://github.com/jmgim6276-arch/caishui-suiyue/issues/182) · 检查点 `checkpoint/20261224-report-feedback`。起点和回退为正式版 2.0.0.1219 的 `ecef32cac72400e46f24c85cf405b12fd9231444`。财税体检缺表时可按弹窗补充，导出失败不回显内部错误。PPT 将带单位的表头只用作图例。报告中心取消进销项多工作表差异提醒，选表、计数及其他核对规则不变。

本次为隔离开发，未变更正式版本号。下一步复核匿名用例与回归回执。出包和发布另行安排。

## 2026-12-19  2.0.0.1219 离线候选

[任务 #180](https://github.com/jmgim6276-arch/caishui-suiyue/issues/180) · 检查点 `checkpoint/20261219-word-account-1219`。包含桌面 #299 和 #300。源码起点及回退 a1522f035d215bc48a71fbe51b9eeee96b1e4467。仅提升打包版本，保持 1210 启动器原字节和现有更新验证。上一版正式运行包 1218，源码 6a2b52bade0f287fce57c9283d4bc0884e33c5f3。

下一步核对新版本专属门禁回执，制作候选并复验。客服核实重置密码依赖账号服务 #181。原问题机 Word 和默认防护实装需另验，候选阶段不部署服务、不发布客户端。

## 2026-12-18  只复制当前版本号

[任务 #180](https://github.com/jmgim6276-arch/caishui-suiyue/issues/180) · 检查点 `checkpoint/20261218-version-only`。基于 [#299](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/299) 的 `84e8ceb826c51a190219e61c541d1bc0fb2ad497`，可回退到该提交。点击“复制版本信息”只复制正在运行的完整版本号。客户剪贴板不再带显示诊断，单独的显示回归仍可读取诊断。两组模拟版本在 4 档缩放下的独立剪贴板检查已通过。

正式客户端为 1218，源码 `6a2b52bade0f287fce57c9283d4bc0884e33c5f3`。本次开发版本待定。下一步完成整合核验，候选封包及实装另行安排。

## 2026-12-18  1218 后续隔离修复

[任务 #180](https://github.com/jmgim6276-arch/caishui-suiyue/issues/180) · 检查点 `checkpoint/20261218-word-account-payload`。起点及源码回退 `931f702a05732a97a095b1bd48f86a24d16d481c`，正式运行包仍为 1218（`6a2b52bade0f287fce57c9283d4bc0884e33c5f3`）。新候选待定。

- Word 区分渲染、包内正文及临时文件错误，有限重试并防止 Word 和完整 Excel 在保存失败时相互影响。仅使用匿名数据验证股权报告、超量表格、非法内容、短锁、异常退出及恢复。用户现场尚需复验。
- 登录、注册和找回允许短时查看密码。设备超额提示“设备已达上限，请联系客服”。找回申请 24 小时有效，客户联系时只需提供注册手机号，客服核实后审批。账号服务和桌面须配套验证。养老金页面、数据与公式不变。
- 新客户包按白名单排除已确认的测试与示例，保留模板和运行依赖。下一步核验本次构建、客户现场及实际安装升级。尚未签发或上线。

## 2026-12-15 正式发布与后续升级验收

[协调任务 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95) · 检查点 `checkpoint/20261215-stable-1218-live` · [版本选择规则](historical-regression.md#正式版本范围)

北京时间 2026-12-15 23:12:47，正式渠道从 2.0.0.1217 切换到 **2.0.0.1218**。生产发布事件和公网一致。客户版本对应 [#297](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/297) 的提交 `6a2b52bade0f287fce57c9283d4bc0884e33c5f3`。[#298](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/298) 仅维护验收工具与记录，不改变已签发安装包。

用户明确 1208 之前的版本已无人使用。以后只验从 **1208 起实际向正式渠道发布过** 的客户版本和本次候选。当前升级起点为 **1208、1209、1216、1217、1218**。1210 至 1215 从未正式发布，不用逐版安装测试。保留 1209 过渡升级路径和在用启动器。

1218 本机验收 31 组通过、0 组失败。仅 360 默认防护安装由用户批准跳过，仍记为未测。公网 v2、1209 过渡程序和 v4 均获得 1218，旧 v3 先获得 1209。官网、首装跳转、断点续传、签名清单与回执、四个变更文件及其压缩还原均已复核。当前使用文件级增量，未提供二进制补丁索引。

公网完整下载 362,720,232 字节，SHA-256 为 `79abb58409092d8c0818587178b87ce7068b25fa8263b9651fd786681773eff7`。上一个正式版为 1217。保留正式包、签名材料、回执和历史证据。只清理核对过独立保留件且无活跃引用的测试副本。

## 2026-12-15 2.0.0.1218 商品周转及报告中心大型发票附件（已正式发布）

后续检查点 `checkpoint/20261215-invoice-readonly-gate-1218` 修正测试程序的 Python 启动参数。嵌入式解释器会按配置先加载 site，测试入口也必须加 `-B`，避免写入字节码。沿用 822dd86 的产品编译结果，要求签发前及安装后的完整程序目录在检查前后摘要不变。

[票据处理 #92](https://github.com/jmgim6276-arch/caishui-suiyue/issues/92) 和 [报告中心 #102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102) 一起交付。源码起点 0c33d158b3fff4e7b426df917f3d34bd65dc4ea5，发版对照及回退 1217 的 8b83a048fe51838f40d0dceb0cf9ae47bcbdc667。检查点 checkpoint/20261215-invoice-appendices-1218。客户要求先完成全部自动验收再统一推送，明确豁免本次 360 防护现场观察，该项保留未测。未接触客户输入。

普通发票小表继续使用报告既有 11 列展示。超大或累计超过附件预算的发票表改为报告内说明与有限预览，同目录按文件另存 11 列全量行明细 Excel，文本不作为公式执行。明细与正文分开核验，报告只带相对文件名和行数。提示用户附件中的标识信息需要妥善保管。未确认、取消、重名、明细校验失败均不提交结果。报告中心同向多份表优先选择有数据的表，沿用既有得分与顺序，出现差异时提示选中和未计入范围。商品周转补齐疑似无归属行以及同组价税合计缺失检查。发版时对比 1217 的 5,945 项，只允许变更业务程序、64 位 Word 助手、商品周转独立程序和新增独立大表读取组件，共 5,946 项。冻结 1210 启动器，禁止改写既有发版文件。

## 2026-12-15 票据处理 · 商品周转大表修复（内部验证）

关联[票据处理 #92](https://github.com/jmgim6276-arch/caishui-suiyue/issues/92)。基线及回退均为 1217 `8b83a048fe51838f40d0dceb0cf9ae47bcbdc667`，检查点 `checkpoint/20261215-turnover-large-tables`。没有发布新客户版本。导出超出原生读取容量时共用分段读取，边汇总边写表，缺失侧留空且不得复用已写入的数据。默认用带时间的文件名，不覆盖已有文件。进度与无进展超时分开处理。封装须同步包含业务 EXE、`invoice-turnover-worker.py`、同目录 `report-center-batch.py` 和未更改的模板，缺任意组件不得放行。

用双侧各 5 万、10 万、25 万个不同票号的合成数据，含一票多行、负数及单侧商品。独立读回 10 万、20 万、50 万组核对每格及六个合计。各 5 万张另过 Qt 离屏面板。后续核对整包和更新连续性。其他报告仅排查，报告中心的大型 HTML 原表附件仍可能因单元格上限无法显示，Word 对超大附件仍需确认后省略，不将两者登记为已修复。

后续检查点 `checkpoint/20261215-turnover-input-guards` 在 `9cff7945be4625c2aeaeed0ce549db847333b960` 上追加逐行企业核验、异常金额与多张有效明细表保护。同一侧只允许一张有数据的商品明细表，跳过空壳表。遇到多张有效明细表时请用户核对后整理到一张表，防止漏算或重复汇总。该步只更新独立脚本和测试，复用前一检查点的 Qt 业务文件。

## 2026-12-14 2.0.0.1217 Word 词云与备注

[协调任务 #179](https://github.com/jmgim6276-arch/caishui-suiyue/issues/179)。基线及回退检查点为已于 12 月 14 日发布的 2.0.0.1216（df35e538e564c24aeb1324bf56a24e542ad95e06），保留 1209 桥梁和 1210 启动器。首轮检查点为 checkpoint/20261214-word-notes-1217。封包前补齐两张示意图中使用三角形标记的 11 处说明，与其余 23 处一同验图标、悬停内容与禁点。最终检查点为 checkpoint/20261214-remark-spots-1217。Word 截取词云前等候排词，减资去重，借款等说明只悬停，统一蓝色图标和提示小字，窄窗保留备注空间。未变更税务计算、试用政策、服务器和客户数据。用户要求两项合版，按本轮签名、安装及回归回执核对发布状态。

## 2026-12-13 2.0.0.1216 异机测试安装包（内部测试，暂停发布）

基线 c82bd0d9eadc1c07c5f14450331648cced06c7ed，检查点 checkpoint/20261213-installer-1216。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178) / [评审 #295](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/295)。仅提高内部测试构建号，重新构建主程序和 64 位 Word 进程，沿用冻结的 1210 启动器。使用已复核的资料索引和展示文案。内置邮件设置说明的文档标题与文件名统一，保持 24 页正文、渲染和布局不变，避免旧启动器对同内容跨路径复用的限制。独立核对全量文件和公司签名后供用户异机实装，优先复验 Word 直接生成、图表边缘及 360 默认防护。最终版本升级回滚及用户确认前不分发。

## 2026-12-13 常规操作静默与预览复核（内部评审，暂停发布）

基线 c24a45eab495798eff99b9d7737ddab89b519a21，检查点 checkpoint/20261213-quiet-actions-review。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178) / [评审 #295](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/295)。取消复制、清空、切换名称显示及自动打开成功时的重复状态文字。保留错误、读屏状态、结果数量和文件位置。资料预览测试按 264 × 426 的边界核对等比例缩放、顺序和像素，未改变预览图片或绘制方式。未发版，分发前置条件不变。

## 2026-12-13 客户提示精简与展示文案核对（内部评审，暂停发布）

基线 f12cf38cbc1639414de62a5b8f34809bcbb33d24，检查点 checkpoint/20261213-customer-guidance-review。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178) / [评审 #295](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/295)。分次补表只在按钮标明缺哪张表。跨文件已合并的重叠明细只显示行数，同一文件可疑重复仍须核对。减少报销重复提示并保留工资表编辑焦点。清理面向客户的开发来源说明，保留业务依据、计算条件与风险。将界面、生成文本及随包资料索引的措辞检查纳入输入纠错门禁。仅隔离校验，未更改线上、已交付安装包或客户文档。Word 现场确认、安装验收与用户确认前保持暂停分发。

## 2026-12-13 财税体检分次补表与输入纠错（内部评审，暂停发布）

基线 7514ab502074bf1e88302f9e7d5c527402863219，检查点 checkpoint/20261213-statement-supplement-review。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178) / [评审 #295](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/295)。同一期间的两表可合在一个文件、同时选两份或在有效单表后补另一份。保留整组替换，校验期间及可明确判断的表头企业。补充财报列、票据、合同及工资表的错误定位和风险确认。普通成功不另弹提示或气泡，保留结果、操作选择和异常处理。公司名不明不能据此确认主体。未改线上，原现场 Word、完整安装与用户确认仍为分发前置条件。

## 2026-12-13 财税体检与报告中心操作精简（暂停发布）

财税体检保留财务及税务报告生成、自动打开和失败时的保存位置提示，移除二次打开按钮。报告中心移除本批次文件备注入口与临时编辑状态，资料选择、补充、复核、清空及 Word 打开重试保持独立。基线 50d6000967a79495157d265dc97fe4a4f35b310f，检查点 checkpoint/20261213-report-actions-review，归属[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)。仅内部评审，原故障电脑 Word 和候选实装仍待验，暂停分发。

## 2026-12-13 大批发票报告生成复核（继续暂停发布）

独立的 50,001 张匿名发票验收发现，分析完成后按月、分类、交易方及票种统计会反复复制已见票号集合，报告中心 180 秒未能完成。改为原地更新集合和分组累计，新增同分类集中样件及同票多行去重检查。基线 59077d527946cacc5e7c04c7686ace44c8d5f837，检查点 checkpoint/20261213-invoice-render-review。仅隔离验证。所有 1215 安装包继续保留，不分发。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 2026-12-13 暂停发布，报告与导入修复仅供隔离回归

基线为 1215 源码 77bdb8c9a652ecea3aa7be65b11216a96122413d，检查点为 checkpoint/20261213-report-import-review。Windows 兼容诊断标志下可复现 Word 渲染没有返回内容，另有图形标签超出画布后被裁切。只在 Edge 导出子进程中处理已复现的诊断标志，按可见内容扩展图像。大表走发票专用读取，分析仍逐行校验。纯发票原表超过 Word 预算需明确确认方可不嵌入，混合财务资料不走这条路径。另含上传提示、最大化修复和备注统一。

保留既有候选及发布记录。1209 仅为后台草稿，1215 不放行。该开发验证沿用基线版本资源，不产生新发行版本。不得把本机样件通过视为用户故障电脑验收通过。待客户复验 Word 生成和图像、完整安装验证及用户重新确认。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 2.0.0.1215 完整版候选

基于修复提交 `a32fcbfcdfc9ef53cb4f3239a95e3e89ecbbd577`，包含 Word 导出占用恢复，沿用 1210 冻结启动器。1214 纳入安装升级验证。候选交付后由用户以 360 默认防护实测，生产切换须验证 1209 桥梁与正式新版的更新路径。检查点 `checkpoint/20261211-desktop-1215-candidate`。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## Word 导出文件占用与临时目录恢复（隔离开发）

临时成品被占用时先等待最多 8 秒。若仍有 Windows 共享冲突、输入和授权仍有效，程序使用原快照在独立任务目录自动重做一次；再次超时即停止。每次保存都保留取消与完整性核验，脱敏日志可区分 Windows 32/33。默认临时目录通过实际写入探测后才使用，自动选择 Edge 时会继续尝试其他合格的已安装副本。这些修改尚未随 1214 分发。检查点 `checkpoint/20261211-word-private-handoff-retry`。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## Word 成品交接短时占用修复（隔离开发）

基于 1214 候选 `c7cbba87`。隔离复现表明，临时成品已生成时，第三方短暂独占文件可导致报告中心显示「请重新尝试」且保存目录没有 Word。交接读取对共享冲突最多等待 1.2 秒，并继续执行原有长度、摘要和最终文件校验。原反馈电脑的实际失败阶段待确认。检查点 `checkpoint/20261211-word-report-handoff-lock`。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 2.0.0.1214 Word 修复候选

本候选基于逐份生成修复提交 63d0b4cd1d1a359971da3874020ba15549ee05ba，复用 1210 冻结启动器。以 1213 作为新增安装升级回归起点，在安装后的报告中心用匿名资料直接生成 Word。检查点为 checkpoint/20261211-desktop-1214-candidate，候选另行验收，生产发布须独立确认。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 报告中心 Word 优先逐份生成

桌面报告中心沿用 1208 的独立单次导出流程。用户直接选择 Word，每份报告由业务程序的子进程启动一次 Edge、写包、校验并交付。常驻 64 位导出助手独立保留兼容验证，桌面入口无需该助手。检查点 `checkpoint/20261211-word-stable-default`。源码起点及回退点为 `14bd592c0ce783033cb7b97f6caa66edcaaa66a2`。本次为隔离开发，已签发的 1213 候选仍按原签名清单识别。下一步在原反馈电脑验收新候选的首次导出。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## Word 首次导出时 Edge 慢启动

从 1213 候选源码 `4c6a3f7ca44fcc6c90d2f279bfd082d916b15e67` 开始修复。使用全新、重定向的 Windows 用户目录时，1212 与 1213 的首次请求可能在读取 Edge 版本时超时，导致没有生成 DOCX。现在仅在首次握手超时、尚未载入报告时，再启动一次独立渲染进程。Word 进程门禁新增同条件冷启动、真实产物校验、坏输入恢复与热态复用。检查点 `checkpoint/20261210-word-cold-handshake`，回退源码为上述 1213 提交。已签候选继续按原清单识别。下一步是在原反馈设备确认并对新的完整候选独立验收。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 2.0.0.1213 发布候选

从已通过 CI 的 `3c2be304` 构建，包含加固后的 64 位 Word 导出程序与中文版本资源门禁。复用 1210 冻结启动器。1212 已签候选作为独立升级起点，本次验收增加 1212 的实装、回滚及入口恢复。检查点为 `checkpoint/20261210-desktop-1213-candidate`。生产发布状态与本地候选分开登记。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## Word 导出子进程加固复验

检查点 `checkpoint/20261210-word-worker-versioninfo` 将 windres 的输入编码固定为 UTF-8，并从成品资源校验中文文件说明与产品名。

在已签发的 1212 基线 `6bd155b1` 上修复 64 位 Word 导出子进程的链接配置与权限清单。正式封包前和整包实装后均核对实际文件，检查架构、版本资源、ASLR、DEP、LAA、可用的 x64 重定位及 asInvoker。远端 CI 单独编译并检查 Word 子进程。安装包仍按原 SHA-256 标识，源码变更随下一份独立候选验收。检查点为 `checkpoint/20261210-word-worker-pe`，跟踪见 [协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)。

## 2.0.0.1212 隔离候选

启动自检的测试清单从当前源码读取产品版本，使隔离登录程序与版本检查一致。修正前测试把 1212 程序与 1211 版本相配，启动器按预期拒绝。复验检查点为 `checkpoint/20261210-desktop-1212-startup-gate`。

以 1211 R2 的 `28f11f74` 为起点，依次纳入 #288 的利润表识别与安装提示、#289 的历史回归校验和 #290 已经用户验收的财税体检动效。1212 的安装升级校验在原有七个起点之外增加 1211 R2。沿用 1210 的冻结启动器。源码检查点为 `checkpoint/20261210-desktop-candidate-1212`，回退源码为 `28f11f74`。下一步是核对本次双签成品、安装升级回执与独立 360 实机记录。[协调任务 #178](https://github.com/jmgim6276-arch/caishui-suiyue/issues/178)

## 财税体检 1208 动效对照

按 1208 源码 `8ef6731ec02398dae3fda15bdb3791197ed91491` 复原四组波纹及图标、利润柱箭头、三个百分比圆环和四个报告操作按钮。指标名、读数、单位、按钮文案由 Qt 各绘一次。视觉基准为真实 1208 业务对象在同一批匿名样件上的 Windows 截屏，四档缩放与大金额归入长期门禁。源码检查点为 `checkpoint/20261209-financial-review-1208-parity`，隔离业务程序已验，候选安装包待验。回退到 `36d1b0b2`，下一步核对用户视觉验收结果。[协调任务 #177](https://github.com/jmgim6276-arch/caishui-suiyue/issues/177)

## 历史回归总校验

在亲测问题集成源码 `f9be24ec524c884ccefd2531c27115bb4e399346` 后加入两端共用的技能与封包检查。测试目标和执行入口见[历史回归总校验](historical-regression.md)。本阶段只交付隔离门禁，实测结果及未验项在[协调任务 #176](https://github.com/jmgim6276-arch/caishui-suiyue/issues/176)登记。

首次自动提交后回归 `51b20bba` 共 32 组，30 组通过，成品七起点升级与 360 默认防护实装待新安装器。离线交付检查已实际拒绝放行。[门禁 PR #289](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/289) 叠加于亲测问题修复 #288。校验流程回退点为 `checkpoint/20261209-historical-regression-gate`，业务构建来源仍为 `b4f099b3`。

## 1209、1210 亲测反馈的隔离修复

基于 1211 R2 源码 `28f11f74ee08c4ece62f148c5cac12aa86cb9bd1`。在 1209、1210 原版安装向导中，分别观察到安装目录创建 104、101 个与清单逐字节一致的 DLL，临时目录出现 NSIS 的 System.dll、nsDialogs.dll、nsExec.dll。安装向导现在区分校验工具启动失败、文件校验失败和启动器初始化未能运行。三种失败均在登记快捷方式前停止。该改动不改变校验规则或已交付的候选。安装器源码检查点为 `checkpoint/20261209-installer-verification-feedback`，真实 360 规则归属待现场告警对象确认。[协调任务 #175](https://github.com/jmgim6276-arch/caishui-suiyue/issues/175)

同一阶段的财务看板恢复 8 张卡片和 4 个报告按钮的独立无字动效。Windows 100%、125%、150%、300% 四档各验 11 帧，金额及标题区像素保持稳定。报告导入修复同一行带排版空格的表名识别，区分有效标准利润表与横排四季度比较页；缺少唯一有效主表时仍停止。临时识别进度仅传递阶段、计数与请求标识。两种输入四版对照及修复后各 12 次内存业务复验由协调任务记录。源码整合检查点为 `checkpoint/20261209-fieldreport-integrated`。三个组件分别见 [看板 #285](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/285)、[安装器 #286](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/286)、[报表识别 #287](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/287)。

## 2.0.0.1211 P1-4 隔离开发

从 1210 运行源码 `90ca454168e77bdfbc3434c3dfc8f328fd6a49ba` 开始。启动器固定为 `558342977e8db06a01cd421babc1f30ffb23f4f5f9f8988c0efff3db5708d55b`。智能算税按需创建并复用工资及个税面板，常用静态样式集中在 styles.qss。合同编辑器最多保留两个隐藏窗口，移出缓存时只保留本次运行的填写字段，模板哈希改变时丢弃旧草稿。缩略图使用按解码体积计量的 8 MiB 缓存。开发、实测、构建及签发进度见[协调任务 #174](https://github.com/jmgim6276-arch/caishui-suiyue/issues/174)。

年薪筹划页的紧凑选项卡在选中并获得焦点时保留文字空间。在 1248 和 1360 两档窗宽下，实测覆盖 11 个标签的点击、绘制与焦点切换。隔离整合检查点为 `checkpoint/20261209-p14-candidate-source`。

首轮归档 `84d95f70` 的干净升级在复制只读文件时报 Windows 错误 5。原启动器会在跨路径复制旧内容后对临时副本请求写入。1211 整合封装须传原 1210 签名清单做逐路径兼容检查。组件授权书通过 `third-party/native64/component-licenses.zip` 按原字节交付。恢复路径与回归门禁见 [#174](https://github.com/jmgim6276-arch/caishui-suiyue/issues/174)。

第二轮离线候选标识为 stable-1211-r2，源码检查点为 checkpoint/20261209-p14-frozen-layout-r2。门禁按原 1210 签名清单逐个核对新增和变更的目标路径。

## 2.0.0.1211 Word 导出专项候选

[协调任务 #174](https://github.com/jmgim6276-arch/caishui-suiyue/issues/174)。来源及回退基线为 1210 的 `90ca454168e77bdfbc3434c3dfc8f328fd6a49ba`，本阶段检查点为 `checkpoint/20261209-p14-word-session`，候选标识为 `pending:stable-1211`。64 位 Windows 使用独立写包程序。每次导出拥有独立浏览器上下文和文件目录，连续导出共享空闲最多五分钟的 Edge 进程。

隔离冻结样件保留 35 张表和 34 张图，Microsoft Word 16.0 已用只读方式打开。报告写入和进程管理的 Qt 测试分别通过 28 和 40 项。2 秒性能目标仍需验证。下次先在完整候选中加入 64 位运行库，执行 `scripts/check-word-session.py` 并复验业务界面导出。

## 2.0.0.1211 票据与报表 64 位运行库

冻结 1210 启动器跨路径复用文件时继承只读位。R2 运行库采用微软 14.44.35211 AMD64 原始运行库，并保留完整 wheel 授权文本和命名空间逻辑，打包层单列归集重复许可。

[协调 #174](https://github.com/jmgim6276-arch/caishui-suiyue/issues/174)。基于 1210 R2 固定源码 `90ca454168e77bdfbc3434c3dfc8f328fd6a49ba` 完成独立运行库隔离验收。64 位 Python 与 PDF 辅助程序的来源、组装方式和验收入口见[运行库交付说明](../packaging/windows/runtime64.md)。候选包和渠道以协调侧签发记录为准。

## 1211 登录首屏与网络开发检查点

[协调任务 #174](https://github.com/jmgim6276-arch/caishui-suiyue/issues/174)。基线为 `90ca454168e77bdfbc3434c3dfc8f328fd6a49ba`，检查点为 `checkpoint/20261209-p14-startup`。第一个可交互页面为登录框。公开客服资料在后台读取，公开缓存按设备共享，业务资料按账号和权限选择。进入工作区时先显示“我的”，五个业务导航和报告中心按首次授权点击创建，后续切换保留原页面。

Windows 独立用户、原生桌面、相同输入三次实测，给公开清单增加 2 秒延迟时，从 Qt 初始化到手机号框可接收输入的中位耗时由 2454 毫秒降到 517 毫秒。断网为 2542 → 591 毫秒，正常本地网络为 572 → 487 毫秒。比较驱动使用实际业务源码和构建对象；两版分别编译。回归覆盖多窗公开资料去重读取、撤回、旧缓存离线继承、权限撤销、HTTP/1.1 连接复用、gzip 与只读重试。HTTPS 的 HTTP/2 协商留给受信的隔离联调。正式安装包由协调集成后验证。

## 2.0.0.1210 离线集成候选

[协调任务 #172](https://github.com/jmgim6276-arch/caishui-suiyue/issues/172)。起点为 1209 运行源码 `955b38f31377a9cac985fd675fed83cdf4c43935`。桌面合入 [资料与地区数据 #276](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/276)、[辅助程序 #277](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/277)、[启动器 #278](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/278)、[离线打包工具 #279](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/279) 供隔离验收。分发配套为 [服务端 #173](https://github.com/jmgim6276-arch/caishui-suiyue/pull/173)。

首个 v2 启动器的 PE 版本为 2.0.0.4，固定 SHA-256 见 [启动器指纹](../packaging/stable-1210-bootstrap.sha256)。`CAISHUI_SIGN_MODE=off`，沿用既有 Ed25519 公钥与配置。1209 及之前封包继续按原启动器指纹校验。地区核验覆盖范围及缺项见 [离线组件说明](offline-payload-1210.md)。本阶段的检查点为 `checkpoint/20261209-p1-desktop-integration`，生产发布与 1209 客户端验收分别登记。

封包复测检查点为 `checkpoint/20261209-p1-nsis-temporary-image`。NSIS 使用本次构建的专用临时目录，签名钩子验明临时卸载程序为 Windows 可执行文件。2.0.0.4 启动器继续沿用正式的卸载和说明入口名称。

## 1210 隔离构建 · Windows 辅助程序

[协调任务 #172](https://github.com/jmgim6276-arch/caishui-suiyue/issues/172)。本分支从 955b38f31377a9cac985fd675fed83cdf4c43935 开发，检查点为 `checkpoint/20261209-p1-windows-helpers`。安装验证、Excel、PDF、票据 PDF 四个辅助程序保留调用者权限，Windows 实测核查版本信息、重定位表与 DEP。升级占用检查以签名清单中登记的可执行文件为范围。卸载内置文件比较保留有修改的说明文件。发布渠道与 1209 交付件保持现状，待固定集成源码后重新构建和整包验收。

## 1210 启动器开发检查点

协调任务 [#172](https://github.com/jmgim6276-arch/caishui-suiyue/issues/172)。启动器模块检查点为 `checkpoint/20261209-launcher-v2`，源码与回退起点为 `955b38f31377a9cac985fd675fed83cdf4c43935`。集成目标为 `integrate/p1-1210`，新包及其清单签名状态为待集成。已签发 1209 客户启动器和更新信任配置沿用原记录。

新启动器文件版本 2.0.0.4。隔离测试使用正式发布工具产生的公开 QA 向量验证签名差分和两级回退。初次 Windows 443 规模样件含 5,955 条已签名路径，端到端 4.716 秒，业务进程采用等体量测试样件。证据在 D 盘 `CaishuiDev/p1-1210/launcher-qa/run-20261209-110536-abf06/evidence.json`。下一项验收为真实 1210 业务程序快检、升级耗时与新旧安装交接。



## P1 开发 · 离线补丁发布工具

协调任务 [#172](https://github.com/jmgim6276-arch/caishui-suiyue/issues/172)。发布工具检查点 `checkpoint/20261209-p1-offline-publisher`，起点/回退为 `955b38f31377a9cac985fd675fed83cdf4c43935`。仓库中的开发构建增加离线签发补丁的入口，客户安装包与正式渠道沿用已登记的身份。使用说明见 [updater](../updater/README.md)。下一步由协调侧合入 P1 集成分支，验证完整候选与多版本更新。

## 2026-12-08 · 1209 桥梁候选源码

[协调任务 #170](https://github.com/jmgim6276-arch/caishui-suiyue/issues/170)。模块检查点为 `checkpoint/20261208-desktop-1209-bridge`，含分析辅助实现的完整构建使用 `checkpoint/20261208-desktop-1209-runtime`。起点及客户运行回退版本均为 1208，源码 `8ef6731ec02398dae3fda15bdb3791197ed91491`，线上账号试用策略保持 off。

本轮包含「我的」与登录页说明、兼容登录指纹、报表看板、十个大额算税场景、Word 导出圆环、工资条和发票批处理、资料库 PDF 与启动器交接。1209 使用原 1201 启动器，签名清单保留旧版 6578 个路径，仅准业务 EXE 字节变化。退役的九个看板 GIF 保留在清单以兼容现有安装，115 份教学动画继续可用。

D 盘 p0-1208 留有算税、Word 圆环、PDF 100 份逐项比对、OFD 和工资表实测。独立 Word 对照的中位数由 13.657 秒降至 6.488 秒，曾观测到 38.602 秒的冷启动。50 份 OFD 两轮分别为 8.580 秒和 8.500 秒。正式候选按此检查点干净构建，双签、整包解包和更新链另行记录。默认防护下的 360 实测由用户在候选完成后执行。


## 1208 候选 · 增值税清空按钮字号与实测

1207 三次候选源码为 38fe3dd00d5123591439ae335a771bebe5f209e5，签后独立复核证实两个增值税页的次级“清空结果”沿用了应用默认 10pt。在受控 Windows 150%/300% 下，主按钮的实际文字增至 20/38 屏幕像素，次级按钮仍为 12 屏幕像素。已签 1207 安装包 SHA-256 为 f9af71210bfdee4d3296b22cb53872333507202361698f6fc97c9fa6b8b8c6fb，已停止发布。历史签名和全部原始证据保留在 D:/CaishuiDev/batch-1207-r3。

本次修复及验收见 [PR #269](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/269)、[PR #270](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/270)、[PR #271](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/271)、[PR #272](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/272)。新候选使用独立标识 stable-bridge-1208，版本 2.0.0.1208，检查点 checkpoint/20261206-desktop-1208-candidate。沿用正式 1201 启动器和既有公司密钥，候选工作区为 D:/CaishuiDev/batch-1208。公网此前正式版本为 1204，回退源码 4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922。验证仍须核对独立真实字号、Word 目标目录锁、实际完整及增量更新和独立复核。

## 2026-12-06 · 11 页带字按钮跨缩放复核

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点和回退为 `3f9007ccb525cf22b3db9cdc4608a1c47a1955b9`，模块检查点为 `checkpoint/20261206-action-fonts-1208`。互联网劳务的应用、两组计算/清空、月收入清空和导出共七项，经营所得与企业所得税页的查询参数、注销页的导入资产负债表共三项，均在受控 300% 下继承到了过小的字体。修订保留普通桌面的 13 像素字号。股权架构的自绘标题实测随比例绘为 18/27/52 个物理像素，保留现有实现。五组门禁逐一核对 75 个带字按钮在五种窗口状态下的实际字号及字形，并附快速应用的原生点击。正负证据在 D 盘 `CaishuiDev/batch-1208/evidence/labor-font`。下一步用完整候选的固定源码与安装文件重新核验。

## 2026-12-06 · 两个增值税页清空按钮字号

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。模块检查点 `checkpoint/20261206-vat-readable-1208`，起点与回退为 `f2db67871fdbeb8327a0fdf5956cb2ecf36ba0d3`。1207 的第二个清空按钮沿用默认 10 磅字体，同页首个清空按钮为 13 个逻辑像素。在本机受控 100%、150%、300% 下，两者文字的实绘高度分别为 12/12/12 和 12/20/38 个物理像素。两页现统一使用 13 个逻辑像素，26 像素辅助大字仍可生效。五组 Windows 探针通过 750 条常规检查及 128 组增值税状态。原始图片、旧版失败与修改后结果保存在 D 盘 `CaishuiDev/batch-1208/evidence/vat-font`。后续由协调人固定 1208 完整运行源码，在新构建上重新核验。

## 2026-12-06 · 高负载下的 Windows 绘制回执

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。检查点 `checkpoint/20261206-vat-event-gate-1207`，起点及回退为 `38fe3dd00d5123591439ae335a771bebe5f209e5`。本次只改测试的取样时间和证据，1207 业务 EXE 继续使用该固定提交。并发占用窗口事件线程时，旧用例等 100 ms 后可能仍未收到绘制回调。现在分别等到实际绘制和随后一轮调度，保留其间每一帧；滚至按钮后只取一次九点命中、坐标与字形。原门禁与新门禁各通过四组 600 条常规及 100 组增值税状态。受控 180 ms 延迟下原门禁缺 28 次下一轮回调，新门禁 28/28。回执位于 `D:\CaishuiDev\batch-1207-r3\evidence\vat-first\events-pr\final`。下一步将测试检查点与 1207 签名候选源码分别登记，签后再核业务 EXE 身份。

## 1207 三次候选 · 低内存诊断与页面首绘

实机只限制独立的 Word 导出进程时，主界面能继续生成 HTML，半成品也得到清理。二次候选曾将渲染期间的异常退出误记为浏览器故障，现已在 [PR #266](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/266) 区分受控的错误答复与意外退出。客服日志仅含阶段、耗时和枚举错误码。二次候选 dd3c6da97b2ae6de6ef96b353dbdad5fd6564951 在签发前退回。

另外，[PR #267](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/267) 补充两个增值税页打开当下的完整按钮与文字校验，在受控缩放和不同窗口尺寸下验收。

本次运行版本为 2.0.0.1207，更新标识为 stable-bridge-1207，固定源码见注解标签 checkpoint/20261206-desktop-1207-candidate-r3。完整构建与本机证据位于 D 盘 CaishuiDev/batch-1207-r3。完整安装和旧版升级使用 D 盘独立测试账户现场。公网前一版为 1204，正式切换及核对结果另行登记。

## 2026-12-06 · 增值税操作栏首开与大字显示

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。基线与回退为 `dd3c6da97b2ae6de6ef96b353dbdad5fd6564951`；模块标签 `checkpoint/20261206-vat-first-paint-1207`。正式程序包等 1207 第三轮固定和签后验收。R2 的两个增值税页首开仍有横向偏移，26px 文字在 282 视口可截断；一版布局调整在字体增高时又出现一帧重叠。紧凑空间改为左齐分行操作，长标签换行并为每行提供真实文字高度。两轮布局更新结束后才显示。Windows 四组 600 条常规检查，最高 300% 的 100 种增值税状态逐帧验证四个按钮，按下/释放门禁保留。原始失败、真实先开观察器和发版单测在 `D:\CaishuiDev\batch-1207-r3\evidence\vat-first`。下一步从 1207 新集成固定 SHA 复验整包及登录后的全部业务对象。

## 1207 二次候选 · 最后一次复制与高缩放按钮边缘

首个 1207 检查点 18187413ff2057d7af81ffd2cb570a1c63fc914d 在签发前退回。Word 导出的故障注入在父进程复制途中把源文件缩到恰比已读数据多 17 字节，旧构建把不完整的 DOCX 视为成功。300% 下窄窗口也曾出现计算按钮比所在视口宽 2 个逻辑像素，文字可读、中心可点，右侧外缘依然被裁。本次补齐两处修复与针对性的验收。[PR #264](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/264)、[PR #265](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/265)。

本次更新标识为 stable-bridge-1207，注解检查点为 checkpoint/20261206-desktop-1207-candidate-r2，运行源码由该标签固定。构建与验收根目录为 D 盘 CaishuiDev/batch-1207-r2，普通用户安装矩阵存于 D 盘 CaishuiDev/batch-1207/qa-win 并验证新固定提交与 EXE 哈希。已签 1206 与未签 1207 首轮均归档。线上回退来源为 1204（4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922）。

## 1207 模块复测 · Word 异常退出与扫描占用

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点和回退均为 `dd3c6da97b2ae6de6ef96b353dbdad5fd6564951`，注解检查点为 `checkpoint/20261206-word-worker-exit`。Windows 实机在 Edge 已启动后，仅限制 Word 工作进程的提交内存，观察到 C++ 运行库未受控退出与浏览器初始化失败同为退出码 3。主程序现在只采信与退出码匹配的私有错误回执，意外退出统一记为 worker_exit。前端失败只显示“请重新尝试”。

扫描程序曾在最后一次写完与重开之间拿到暂存文件，短暂占用也会让旧实现保存失败并留下中间文件。Windows 现在从创建到校验和改名一直使用同一个专属句柄，已存在的用户目标继续受保护。遇到共享冲突最多约 1.2 秒按次重试，每次均检查取消或授权变化。实测、故障原件和回执位于 `D:\CaishuiDev\batch-1207-r2\evidence\word-exit-final`。下一步由协调人整合后重建完整候选，在新固定 EXE 上复验。

## 1208 模块复测 · Word 保存时被强制结束后的恢复

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点与回退为 38fe3dd00d5123591439ae335a771bebe5f209e5，模块注解标签为 checkpoint/20261206-word-publish-recovery。1207 的业务程序在复制到目标卷时被强制终止，下一次同目录导出后仍遗留 2,621,440 字节的 report.part。修订版在开始复制前，将本次暂存目录、暂存文件的卷号、文件标识与创建时间登记在当前私有任务中。下次普通启动在后台恢复，下一次导出也会重试。只从已退出任务的有效租约读登记，只用验证过的原文件句柄删除；不扫描客户目录，不覆盖已生成的报告。突然退出到下次恢复之间，或目标卷暂时离线时，暂存内容可能保留。目标不可用时保留最小重试凭据，尽早清掉源财报缓存。

本机 Windows 定向回归包含持锁、目标目录暂不可达、同名文件和同名目录被替换、陌生同目录文件、并发活窗口。错误提示仍为「请重新尝试」，客服日志仍只记阶段、耗时和错误码。缺少可验证稳定文件标识的目标卷保留既有导出与正常关闭清理，后续进程不能仅凭同名文件跨进程删除；当前本机未覆盖这类实体卷。证据位于 D 盘 batch-1208/evidence/word-recovery，旧版反例在 batch-1207-r3/review/word-target-0331/late-stop。下一步由协调人在新固定 EXE 签前和签后核验同一程序，复验普通启动、提交前后中止、旧报告完整性和 Word 全量矩阵。正式签发及上线另外登记。

### 允许共享删除的外部读取句柄

起点与回退为 ca99d44a144db90fdd73d154904f3aad4f012671，模块标签为 checkpoint/20261206-word-deferred-directory。实测外部读取程序允许删除但继续持有 report.part 时，Windows 延迟到其关闭才移除文件。旧恢复逻辑提前注销票据，留下空的产品暂存目录。新逻辑在已核验的原文件仍等候系统删除时保留重试凭据，下一次启动或导出才移除已经空出的原目录。未知同名文件与其他活窗口不受影响。Windows 原始与修订复测在 D 盘 batch-1208/evidence/word-recovery/b1-original 和 b1-fixed。签发前仍须核对最终 1208 全量构建、运行程序及成品。

## 2026-12-06 · 增值税双栏操作的窄窗修订

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点与回退为 `18187413ff2057d7af81ffd2cb570a1c63fc914d`，检查点 `checkpoint/20261206-vat-viewport-1207`。Windows 受控 300% 的窄窗中，两个增值税页有 284 逻辑像素宽的按钮，实际视口只有 282。现在按视口实际宽度同步收窄按钮，封包时检查宽窄往返的首绘、下一轮事件和稳定状态、完整外框与字形。原始失败和新对象回执见 `D:\CaishuiDev\batch-1207-r2\evidence\vat`。下一步在 1207 二次集成的全新构建及签名成品上复测。

## 1207 候选 · 主动取消 Word 导出

2.0.0.1206 的签名安装包已归档，源码为 `c2a5ee607169ea92a8fc9c0fa3e5ed5fc480c693`，没有向正式客户发布。验收从报告中心实际点击取消时发现，任务虽已退出，界面却把用户的操作误报为输入或授权变更。[修订 PR #263](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/263) 区分主动取消与失效任务，核验 Word 文件复制完整性。此前复核的 GIF 跳帧、界面缩放与 Word 长路径均需在本次固定构建上重新验证。

本次产品版本为 `2.0.0.1207`，更新标识为 `stable-bridge-1207`，沿用 1201 正式启动器与既有公司 Ed25519 签发身份。候选检查点为 `checkpoint/20261206-desktop-1207-candidate`，回退来源为当前发布的 1204（`4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`）。构建、实测和交付记录在 D 盘 CaishuiDev/batch-1207。放行后记录公网 v2/v3 及两条真实增量结果。

## 1207 模块复测 · Word 最终交付完整性

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点及回退提交为 `18187413ff2057d7af81ffd2cb570a1c63fc914d`，检查点为 `checkpoint/20261206-word-verified-handoff`。第一轮候选在子进程交付报告后，将一份中途截短的 262161 字节文件当作成品。新协议从子进程的私有管道给主程序传递已经核验的 ZIP 字节数和 SHA-256。主程序逐块复制，在目标磁盘重读完整性并按已核验的同一文件句柄提交。目标存在、文件截短、变长或等长损坏时均保留已有报告。

Windows 复测包括 262161 字节故障复现、缺失交接信息、等长篡改、中文和特殊字符长目标以及已有文件保护。证据位于 `D:\CaishuiDev\batch-1207\evidence\word-handoff-verified`。真实报告中心失败提示只有“请重新尝试”。下一步由协调人合入整合分支，在第二次固定的 1207 完整候选上重新验收。

## 1207 模块复测 · Word 取消、保存与打开

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点及源码回退均为 `c2a5ee607169ea92a8fc9c0fa3e5ed5fc480c693`，带注解检查点为 `checkpoint/20261206-word-cancel-and-copy`。主动取消生成后只显示“已取消生成”。参数或授权变化仍使结果失效，实际 Word 故障仅提示“请重新尝试”。若保存已原子提交，稍后到达的取消点击不会把已生成的报告标作取消。

ZIP 完成时固定预期字节数，检查每次读取与写入以及提交前偏移，短读或目标被占时保留原件。Windows 超长目标优先尝试可核实为同一文件的短别名。没有短别名时仍交给现有默认阅读器，并提供“更换保存位置”，以便在较短目录重新生成。实际默认应用接手后的行为取决于阅读器。

本轮模块复测覆盖 27 项写入与转换测试（含缩短输入、变长输入、占用目标）、实际按钮取消与参数变化、完整九章报告及默认应用分发失败提示。证据在 `D:\CaishuiDev\batch-1206-r3\evidence\word-cancel-fix`。1206 R3 原始双签件与复核证据保留。下一步由协调人集成并在 1207 全新候选上重新验证。

## 1206 第三次固定 · Word 源附录完整性

二次候选 a63bef19aacde37879a4dafe7aabbbcdba1b82d7 未签发。对 236 字符临时根目录做完整客户操作实测时，部分原始附录在转换前已变为错误提示，即使 Office 能正常打开，仍不足以交付。三次固定修订把 Word 前置附件解析也纳入工作目录适配。预期附录依同一输入和生成参数核对，并单独验证原表及正文；同一报告不同排版模式可能改变表和卡片的数量。

[附录修复 PR #262](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/262) 固定在 7f16ba8766444ac553cdcc6df3a5c1d5f37e3970。[整合 PR #260](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/260) 的检查点为 checkpoint/20261206-desktop-1206-candidate-r3。产品版本 2.0.0.1206、更新标识 stable-bridge-1206，沿用 1201 正式启动器。正式交付及实测回执在 D 盘 CaishuiDev/batch-1206-r3，前两轮对照均保留。

## 1206 模块复测 · Word 草稿原表

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。开发与回退基线为 `a63bef19aacde37879a4dafe7aabbbcdba1b82d7`，检查点为 `checkpoint/20261206-batch-word-appendix-root`。Word 点击后在有租约的当前用户临时目录内准备原表，再冻结本次报告。附件助手启动、退出、协议或存储故障使本次 Word 生成失败，前端只提示“请重新尝试”。原始文件本来缺失、确实不受支持及无附件的原有展示规则继续生效。

Windows 模块复测涵盖 152、165、175、200、236 字符的临时路径。五次真实报告中心点击均保留 14 个附件块和 4 张原表，同一冻结稿交给 1204 转换后，全文、单元格、图片和表格一致。普通 PDF 进入 HTML、236 字符路径 PDF 进入 Word 两条调用均已覆盖。证据位于 `D:\CaishuiDev\batch-1206-r2\evidence\word-appendix-fix`。下一步由协调人合入 `integrate/batch-1206-review`，在 R3 的固定源码和全新构建上独立复验后再签候选。

## 1206 二次固定 · Word 渲染临时路径

首轮 1206 源码 5735777ccc451641a294c2ac3deaba018bb399c6 进入实机验收后退回，未签发。Word 在同一份有效样件、200 或 236 字符的 Windows 临时根目录上曾无法生成。首轮解决了长路径下任务登记和客服日志写入；二次修订同时处理 Edge 的页面和私有配置路径。此前线上基线为 2.0.0.1204。首轮证据、候选和检查点分别保留。

[修订 PR #261](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/261) 固定在 937cba3d21df415dcae85abae5bfe07cb63b4585。[整合 PR #260](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/260) 使用注解检查点 checkpoint/20261205-desktop-1206-candidate-r2。候选产品版本 2.0.0.1206、更新标识 stable-bridge-1206，沿用 1201 正式启动器。整套构建、实机、签名、复审及交付回执分别归档在 D 盘 CaishuiDev/batch-1206-r2。客户可见版本以发布后独立核对的公网接口为准。

## 2026-12-05 · 1206 整合候选

[复核任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。1205 候选的正式发布已退回。客户当前在 1204 时，回退源码为 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`。新候选检查点为 `checkpoint/20261205-desktop-1206-candidate`，更新标识 `stable-bridge-1206`。继续使用已经分发的正式 1201 启动器及其 Ed25519 信任配置。

- [GIF 修订 #258](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/258) 的模块提交为 `ef604074831b2e0fd373944b176098c9a7928b9e`。百分比圆环定位超过目标帧时会回到实际目标。教学进度条仍可回拖，受限帧可重播。
- [Word 修订 #259](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/259) 的模块提交为 `7a21bb30df93ecf12c966ce36669eb79097c7aaa`。异常退出后清理本次导出工作目录，任务持有 Windows 进程生命周期锁。再次导出时仅回收能核验身份、原持有者已退出或已经结束的任务，并保留仍在运行的其他窗口。多窗口在 Windows 上将每条脱敏日志以一次追加写入文件。长路径专项已涵盖 236 字符的临时根目录及总长 270 字符的诊断日志路径。
- 打包使用逐页面、逐状态、逐按钮的完整点击门禁。核对 1206 正式对象后重新签发，验收与签名证据归档在 D 盘 `CaishuiDev/batch-1206`。放行条件为最终程序、完整包、两代增量、旧版整包、回退和外部独立复审均核对。发布后再核对公网 v2、v3、整包与差异文件。

## 2026-12-05 · 1206 受限动图定位

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。模块基线 `b64a3c189399b9f968e8ee4ddfcff3ad8cf9ca12`，检查点 `checkpoint/20261205-gif-bounded-seek`。对百分比圆环通过 QMovie 基类发起越界定位后，播放器恢复实际目标图像并保持暂停。Qt 回归覆盖默认顺序解码、缓存模式远跳、重复恢复、重播，以及两个教学进度条通过窗口坐标回拖后继续。下一步由协调人把此提交纳入 1206 后，在该候选对象与签名资源上做完整集成复验。

## 2026-12-05 · 正式候选签发与整合验收

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169) · [源码 PR #255](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/255)。唯一候选为 `stable-bridge-1205`，运行源码 `071f573dfe7bafeb3cf00927f019536ddc92301e`，业务 EXE SHA-256 `179ca468febd6555a7522e03050764fe02abc059ace50b3bfc19a078002a6048`，清单 SHA-256 `61b29b6470742896856c01aab31d444edbc7e720953c49576ebd3c6708b4f027`，完整安装包 SHA-256 `0aa32cb588a77e0298876c65074387b31341ac25a1f0f868db1ac7346864c49b`，共 422,093,931 字节。沿用 1201 正式启动器和签名身份，构建为 Qt 5.9 Windows x86、business_engine 与 account_client、正式渠道配置。整包独立解开逐项校验，1201 与 1204 的隔离增量、回滚及 1125/1126 的旧接口整包兼容均通过。Windows 缩放验收 600 项，最终 GIF 回归 134 项，Word 进程生成 34 图 792 格样件。现场边界与交付件见 D 盘 `D:\CaishuiDev\batch-1205\1205候选验收报告.md`。后续开发包含完整点击门禁 [QA PR #256](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/256)，其测试专用提交为 6693bdfd88b3a5d493e86d507c558061f251f1a7。文档检查点 `checkpoint/20261205-desktop-1205-handoff`。公网仍为 1204。回退提交 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`。下一步由用户决定是否将候选发布至正式渠道。

## 2026-12-05 · 1205 候选完整点击追加验收

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。测试检查点 `checkpoint/20261205-full-click-qa`，起点和回退为已签发候选源码 `071f573dfe7bafeb3cf00927f019536ddc92301e`。复用这次候选的完整 Qt Release 对象，Windows 四组门禁验证 460 次同坐标按下、释放与唯一 clicked，包括出资页 20 组真实计算/清空。十个横查页面保留真实控件和原生事件派发，拦截点击后的业务槽。下一步由协调人将本次测试回执登记到 1205 交付记录，并在未来封包中使用补强门禁。

## 2026-12-05 · 2.0.0.1205 联合候选

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点与回退为 1204 源码 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`。公网 v2/v3 正式渠道在本轮开始时均为 2.0.0.1204。整合检查点 `checkpoint/20261205-desktop-1205-candidate`，封包身份 `stable-bridge-1205`。正式 1201 启动器 SHA-256 为 `ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76`。下一步从本检查点构建 Windows 完整候选、复核缩放和 Word/GIF、受控升级及回滚，双签后将验收及摘要登记到任务。公网发布另等用户确认。

## 2026-12-05 · GIF 播完保留画面

[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。模块检查点 `checkpoint/20261205-batch-gif`。基线和回退源码均为正式 1204 的 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`。通用帮助、两类说明专窗、报告按钮和财务卡片共用一次播放规则。圆环按当次百分比停帧。保留原素材、重播按钮、模板热点与教程进度条。

使用 Qt 5.9 对 [GIF 回归目标](../tests/gif-playback-test.pro) 执行 qmake 和编译。将候选包的 `program/assets` 放在测试程序旁，或用 [资源暂存脚本](../packaging/stage_help_assets.py) 从对应源码准备素材。运行测试程序逐份核对原图摘要、首帧、末帧、关闭重开和交互。模块验收记录位于 D 盘本轮证据目录的 `gif/verification.xml`。完整候选待三项整合，下一步在同一集成版本复跑并校验签发清单。

## 2026-12-05 · 报告中心 Word 导出独立进程

Edge 长临时路径检查点 `checkpoint/20261205-batch-word-private-root` 以首轮 1206 源码 `5735777ccc451641a294c2ac3deaba018bb399c6` 为起点和回退。Word 在已验证长度的本地临时根工作；遇到过深路径时，在当前用户的本地应用数据或配置目录创建专属短目录，核验所有者与受保护的访问权限后交给独立导出进程。其他窗口继续使用自己的任务，报告保存到原目标。可供客服读取的固定日志和「请重新尝试」提示沿用既有规则。验收包括 152、165、175、200、236 字符路径、已有不安全目录及双窗口，证据登记在 `D:\CaishuiDev\batch-1206\evidence\word-shortroot`。下一步在 R2 最终业务 EXE 上复验证据并重封候选。[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)

Windows 长路径检查点 `checkpoint/20261205-batch-word-longpath` 以 `a3ecb5a7d988fdea211387545702addb020877e2` 为起点和回退。Word 任务凭据、目录身份和客服日志的原生文件调用共用绝对长路径处理。152、200、236 字符的测试临时根目录均可生成、收回私有任务；270 字符的诊断文件保留 1,200 条记录。模块 Windows 专测 19/19，下一步合入 1206 并复验最终运行包。[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)

同轮复审检查点 `checkpoint/20261205-batch-word-lease` 以 `1baed1614a10fe81358252afc3ed8bda4dee8887` 为起点和回退。每次生成在写入报告前独占内核文件句柄，并记录任务目录的卷与文件标识。强关主程序后，用户下次导出会清回本次遗留的 HTML 等文件。其他窗口继续生成、同名替换的目录或缺少归属证据的旧目录会保留。空台账保留以供并行窗口登记，目录删除遇阻时仅可在原文件系统标识对应的目录补回归属标记。下一步在 1206 最终业务 EXE 上再验强关、失败、原生 Word 打开及速度对照。[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)

联合复审在 1205 候选源码 `071f573dfe7bafeb3cf00927f019536ddc92301e` 发现两项问题。Edge 异常退出后有一次遗留 17 个暂存文件，多窗口同时写客服日志也会丢行。后续模块检查点 `checkpoint/20261205-batch-word-cleanup` 基于该源码，按任务确认私有目录归属、在子进程树停止后重试清理，并在下次导出补清仍被外部占用的已结束任务。Windows 各业务窗口按整行追加原有三字段诊断记录。验收使用短时锁、跨导出的持续锁、正在运行的另一任务、目录联接和多进程日志。证据位于 `D:\CaishuiDev\batch-1205\review-night\office-native`。下一步将此检查点合入 `integrate/batch-1206-review` 并用最终业务 EXE 复测，回退源码为上述 1205 提交。[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)

[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。基于 1204 源码 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`，检查点 `checkpoint/20261205-batch-word-worker`，依赖流式 DOCX 写入及成品校验提交 `27becc5f7603fd170fdb4472e37796c7c1dbce45`。报告中心在原授权检查后交付冻结内容，由独立子进程转换、分段写包及校验。主程序检查任务和资料后在目标卷原子提交并打开成品。失败提示为「请重新尝试」。客服可从 `%LOCALAPPDATA%\税参谋2.0\日志\Word导出\YYYY-MM-DD.log` 获取阶段、耗时和错误码。

本机以 32 位 Qt、实际 Edge 和匿名样件验证完整报告的 9 章、图表和原表，在受限地址空间复核 Word、HTML 及再次生成 Word。专项验证覆盖十万格、并发、工作进程异常、取消/关闭、授权变化、目录冲突及默认打开失败。证据目录为 `D:\CaishuiDev\batch-1205\evidence\word`。现行运行包为 `stable-bridge-1204`，回退源码为上述 1204 提交。下一步将本检查点与写包、DPI 和 GIF 检查点集成，对同一候选运行升级、签名及整包验收。

报告中心后续检查点 `checkpoint/20261205-batch-word-transport` 基于 `97f28e62ef087febfed52de8bc0f759b2a11fa33`。Word 图表采集结果改用浏览器的 Base64 编码，早期 Edge 按三字节对齐分段编码。用同一份含 34 幅图、792 格的报告在同机交替生成六次，1204 和本实现的中位耗时分别为 15.343 秒和 14.138 秒，六份均通过 ZIP 和主文档校验。结果见 `D:\CaishuiDev\batch-1205\evidence\word-final\timing.json`。下一步用两项 Word 提交和其余模块的共同候选验收。

## 2026-12-05 · 智能算税高 DPI 操作按钮

[需求 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。以已发布 1204 的 4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922 为起点和回退，模块检查点为 `checkpoint/20261205-batch-dpi`。修复出资方式评估与另外十页的按钮遮挡和文字裁切。Windows 受控 150%/300% 在宿主及模拟 4K 工作区各跑五种窗口状态，共 600 个按钮观测和 20 次出资计算/清空。其余十页验证滚动后可操作。下一步将此提交并入本批整合，在完整候选 Release 对象上重跑[发版检查](module-development-workflow.md#智能算税操作按钮的-windows-发版检查)。

## 2026-12-05 · Word 文档分段封装

[协调任务 #169](https://github.com/jmgim6276-arch/caishui-suiyue/issues/169)。起点和回退提交为 1204 的 `4a2518414d9dcdfb7ab7e355f9f9d9ec133a1922`。本阶段检查点 `checkpoint/20261205-batch-word-archive`。Word 按片段生成正文，逐个写入压缩包并校验后原子保存。真实 Windows x86 写入器在受控 400 MiB 可用地址目标下完成十万格。34 幅图、792 格样件的 42 个包内部件与 1204 解压内容逐字节一致。25 项 Qt 测试均通过。下一步把独立导出进程的文件接口接入并验证整链与候选包，运行基线仍为 1204。

## 2026-12-04 · 2.0.0.1204「我的」页面更新

[任务 #249](https://github.com/jmgim6276-arch/tax_consult.app-available/issues/249)。仅在主窗口「我的」中隐藏设备登记提示，登录页客服视图继续显示。基础提交 7b6c267f7102e9ee70d027c32c2ac52354580c5c。当前已发布基线及回退包为 stable-bridge-1201，源码 fde64bcd6d0a6ec1dc1b5563d85fdf0b32a2c7be。候选检查点为 checkpoint/20261204-my-device-hint，固定 1201 启动器与正式信任配置。下一步用该检查点构建 1204，验证两种视图、旧版完整包与受管增量更新并记录签发结果。

## 2026-12-02 · 1201 起的跨版本更新验收

正式候选仍为 `stable-bridge-1201`，固定业务源码 `fde64bcd6d0a6ec1dc1b5563d85fdf0b32a2c7be`，完整 EXE SHA-256 为 `cca9654bc2b4d00a14c02cadb15761a672fb645fda85f4187d106bfd8ba00978`。本次修改正式包封包检查和发版验收要求，检查点为 `checkpoint/20261202-update-continuity`，回退到上述固定源码。

1201 遇到启动器摘要变化时会提示使用完整安装包。普通正式更新复用已交付的启动器、信任配置和签名身份，继续支持 1201 可读的清单协议。封包入口现对这些条件执行检查，配套测试纳入 Source checks。[逐版验收要求](module-development-workflow.md#从-1201-持续升级到正式最新版)

隔离后台按旧 v2 接口返回正式 1201，1125、1126 原提交的检查与校验代码均接受该版本及完整 EXE。旧业务窗口发起、下载、退出、安装并重开的整段路径仍待真实窗口验证。最新验收记录保存在协调任务。每次发版用 1201 和上一正式版分别升级到同一候选，核对启动、回滚和旧数据。[协调任务 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)

## 2026-12-01 · 2.0.0.1201 整合候选

本轮从车辆动图 PR #246 合并提交 `e39f7ef6345442b53d60c1a600d934a7b2cae9e8` 集成，整轮回退可定位到同一提交。候选源码以带注解的 `checkpoint/20261201-polish-verified-source` 固定。2.0.0.1134 已供本机试装，本轮提高序号至 1201，以便这类安装也能识别新版。日常构建配置使用 test，正式候选单独编译生产地址与 stable 信任。

Windows 启动器、业务程序、安装与卸载共用多尺寸品牌图标；首装保留一个桌面入口，混装卸载按所有权还原前任。登录区分网络、证书、密码、限流和会话核验；成功提交密码后可单独重试会话核验。底部同类链接统一显示并跟随工作区缩放，社保弹窗的操作区在小屏上固定可见。补回公司买车与小规模增值税原片，核定个体户提供三个资料分项，修复医疗依据与激励机制模板。29 份归档模板保持原字节。

对外仍为 2.0.0.1126，运行源码 `8e7a1e3a43e631239e35caae94db861eb3d02b57`。本机试装的 1134 的运行源码为 `99ef843b9f3cbf8e770d8e5c0de2385936e607e1`。正式候选的签名、安装包哈希和实机结果以本轮独立回执为准。[集成 PR #247](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/247) · [整合任务 #168](https://github.com/jmgim6276-arch/caishui-suiyue/issues/168)

## 2026-12-01 · 车辆买卖原版讲解恢复（开发分支）

从 PR #245 的固定头 `74baaec1e10acc42410f57ce3ce744bc80f98b37` 派生，回退到同一提交。预定检查点 `checkpoint/20261201-company-car-help`。本机已安装的 `stable-bridge-1134` 运行源码仍为 `99ef843b9f3cbf8e770d8e5c0de2385936e607e1`；本次开发改动待后续整合封包。

买车、卖车共享的“公司买车的注意事项”已接回旧版 67 帧讲解。外置 GIF 为 1,136,360 字节，SHA-256 `53a01d202fcb14c950b6f4cdd8b81222707f9b32d7a9063565ac2174dfe9272f`。两条入口均在 Windows 125% 下实测打开、播至末帧、重播、关闭和重开。8 项车辆专项和 7 项媒体检查通过。车辆完整套件另有一条既有几何断言，旧基线和本次代码均测到 3 像素滚动范围，断言预期 0。

下一步评审此叠加改动，待集成后在新安装候选复验两条入口。物料勘误与缺口清单由协调任务跟踪。[需求与验收](https://github.com/jmgim6276-arch/caishui-suiyue/issues/167) · [前置桌面 PR #245](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/245)

## 2026-11-30 · 2.0.0.1134 候选签名与实机验收

| 交付 | 当前记录 |
| --- | --- |
| 已签完整候选 | stable-bridge-1134，420,310,296 字节，EXE SHA-256 `447c004e10c0de98ec6277f4e845d4eb486f1c227af4cbe7ab0bf152204340bb` |
| 实际运行源码 | `99ef843b9f3cbf8e770d8e5c0de2385936e607e1`，带注解标签 `checkpoint/20261130-fix3-integration` |
| 安装清单与回执 | 原密钥 `scm-prod-stable-20261130-01` 双签，文件清单 SHA-256 `4b24e60925a0c5714020adc9cb66c993a38408b4ffd1014e65d9e3dfc4eac390`，发版回执 SHA-256 `cad5db84b86b7e7557bee0921c9606e423b26c8b32121551ce2fe567bccde763` |
| 公网状态 | v2 stable 仍为 2.0.0.1126，运行源码 `8e7a1e3a43e631239e35caae94db861eb3d02b57`。v2 test 和两个 v3 渠道均为 HTTP 204。正式发布待用户确认。 |

七份实包原生卸载后，四个公共入口的原始字节与工作目录、两个产品的前任登记均恢复。同一业务进程连续三次选择“稍后”后可以重新检查。实际 125% 缩放下，三条升级路径合计 248 次有效采样均为九点可见，键盘焦点保留在原应用。1134→1135 增量只下载一个 23,172,608 字节的对象，两种升级交互和自动回滚通过。正式 EXE 已分别解包两次，逐项核对 6,577 个业务文件和 6,238 个对象。[集成 PR #245](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/245) · [协调 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)

实测边界与现场遗留包括旧 1125/1126 原厂登录及生产自动下载全链待验、三个实际增量副本卸载后各留下约 24.7 MB 更新缓存，以及测试用户根证书的 Windows 确认超时。本机受保护文件和登记最终差异均为零，测试 HTTPS 已停止。远端源码构建的 Source checks 显示失败且未列执行步骤，本机同配置 14 条检查命令全部成功。验收文档检查点 `checkpoint/20261130-fix3-acceptance` 只追加本次回执。

## 2026-11-30 · 1134 候选重做与 Windows 三项修复

源码起点与本轮整体回退为 `e016001f9ec659f5a568d15c19165cab43c4d62c`，集成检查点为 `checkpoint/20261130-fix3-integration`。正式渠道继续提供 2.0.0.1126，运行源码为 `8e7a1e3a43e631239e35caae94db861eb3d02b57`，完整 EXE 的 SHA-256 为 `71ad7957376b9b59a3e1a6bee6bb96ed132f282fa9177c1f8785a11811288e3f`。新固定构建的实测记录及候选两份签名回执另行登记到集成 PR。[集成 PR #245](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/245) · [协调 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)

| Windows 场景 | 源码、回归与核验边界 |
| --- | --- |
| 七个新旧副本混装并全部卸载 | `b9f47531881fb57f11ce6ff2a6d0bfba7aa9e8f0`。仅移交给已登记且健康的前任，保留已观察到的四项入口原始内容与前任登记类型。在菜单被占用时持久记录交接结果，重试后继续恢复。原版 1125/1126 卸载器与轻量业务夹具的 252 项断言均已通过。 |
| “稍后”后重新检查 | `85929c917b8c74eded1eba554b5ffbc9a7f4ac1b`。关闭选择框即允许重新检查。仅明确选择“立即重启”才安排重启协商。旧版存在快速复查漏弹的可复现窗口期。上次整包记录缺少原 PID 退出码，不能据此认定历史退出原因。 |
| 重启交接与下次启动进度窗 | `2a76f5d72258c2d066b77795eb329942a157daa3`。原生窗口在升级期间持续高于普通窗口，显示和进度变化保留原键盘焦点。独立桌面用例验证普通应用的焦点和另一显式置顶窗口的操作。 |

后续按本检查点构建，以 Windows 实包验证 1134→1135、两种更新选择、七副本恢复、125% 可见性和失败回滚。候选沿用 `scm-prod-stable-20261130-01` 签名，正式渠道发布由用户另外确认。[桌面更新 #162](https://github.com/jmgim6276-arch/caishui-suiyue/issues/162) · [安装器 #163](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163)


## 2026-11-30 · Windows 混装快捷方式修复与集成评审

开发起点和本次修复的源码回退是 `9dad5b44c484f7c74e10ac99a79c04a46b4e4d6c`，目标是 `integrate/update-desktop-1127`。本阶段检查点为 `checkpoint/20261130-shortcut-recovery-v2`。已交付的运行包仍为正式 2.0.0.1126，源码 `8e7a1e3a43e631239e35caae94db861eb3d02b57`，完整 EXE 的 SHA-256 为 `71ad7957376b9b59a3e1a6bee6bb96ed132f282fa9177c1f8785a11811288e3f`。本次提交提供安装器源码和回归夹具，后续 1134 签名、完整业务包实测和发布仍待单独安排。[协调任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95) · [安装器任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163)

- 已登记的历史安装器与新副本共存时，新版保留“税参谋2.0（新版）”桌面入口和同名开始菜单分组。先卸旧 1126 时，它仍可能删掉旧公共名称，启动、说明、卸载可从新版分组直接使用。用户预占同名位置时使用带序号的空位置。
- 目标损坏但有原始写入凭据的链接可切到健康副本。恢复前任时按每个链接的历史及已登记旧版前任链选择。未完成副本单独登记供清理，成功完成后才进入正常的产品卸载登记。普通卸载保留用户原先的缺位及自定义链接；需要主动重建时，使用 Windows 应用列表中当前完整副本的“修改”。
- 回归使用 1126 原版 NSIS、同期校验器、后续旧模板及当前候选源码，运行真实 Windows 安装和卸载流程。测试负载为小文件，桌面、菜单和文件式注册表均独立。可复跑入口为 [快捷方式矩阵](../tests/installer-shortcut-ownership-test.py) 和 [常规及 recovery 回归](../tests/installer-upgrade-test.py)。固定提交的本机证据位于 `D:/CaishuiDev/step1-1130/evidence/final-sha/`。签名完整业务程序与客户现场体验留待封包后验证。
- 11 月 30 日核对生产下载分发已经启用，当前 stable 为 1126。服务端双产物模式仍关闭。[服务端整合 PR #166](https://github.com/jmgim6276-arch/caishui-suiyue/pull/166) 的 head 为 `3cc0d65dcdf0c14b458f6737998ac0a148bc45d4`，状态为 draft、未合并。本次仅核对该 PR。

在提交前，11 个快捷方式场景共 79 项命名检查、普通升级 8 项、恢复 12 项全部通过。同一夹具在原集成提交有 8 个快捷方式场景失败，显式修复也失败。11 月 30 日三个已有轻量标签继续保留；对应功能提交及两次合并另加 `checkpoint/20261130-retro-*` 带注解的追溯标签。

接回此 Windows 工作站时，所有新 Git 仓库及工作区、构建目录、缓存、临时文件、测试沙箱和证据均使用 D 盘。现有 C 盘源码、工具及历史包只读。先检查 TEMP、TMP、TMPDIR、编译器及各工具缓存实际落盘路径；本机已有环境设置在 `D:/CaishuiDev/step1-1130/d-env.ps1`。下次先核对集成 PR 的 head、检查结果和上述检查点，再决定合并。

## 2026-11-27 · 本机受控实测发现跨产品卸载缺陷，暂缓放行

真实安装向导首装 test 1133 后，桌面与开始菜单分别成功拉起新业务窗口。正常卸载后，新副本清除，同一产品的前任登记正确恢复。安装前属于另一产品的四个公共快捷方式却全部改指向同产品前任。实测涉及不同 ProductId 共用相同应用名称的两个本机 QA 包。原副本及用户数据仍在。该缺陷计入本轮验收，生产 Nginx、账号服务及正式发布渠道继续冻结。

在已封包的 1130、1133 上，立即重启、稍后退出再开、增量、回滚、三路一致性和两个业务窗口独立操作均有本机实测。下次打开时能看到带中文百分比的原生进度窗口。在从后台测试驱动启动的场景下，两个观察进程均测到进度条中心被其他窗口遮住。隔离过渡包和目标版的固定源码、安装器摘要见下表。旧版业务 PE 使用编译期账号地址，原厂公网登录与本机演练分别登记。

1125 和 1126 各自从原 NSIS 实装，使用同一源码的本地演练业务程序、回环更新配置以及安装根原版助手，均从真实业务窗口自动过渡到签名 1130。安装与卸载共四个临时副本后，逐副本 19 项登记回到原值。另实测跨产品同版同副本序号的菜单重名，单轮卸载遗失五个原入口，原默认登记的前任字段也需要从备份恢复。

本次文档检查点 `checkpoint/20261127-controlled-desktop-gate`，起点及文档回退 `cb51af48fa9f0fc27070c1bd90efb75416b8b1e5`。运行包沿用下方 QA 1130、1133。下次先核对跨产品四项入口的安装前归属、卸载恢复和用户自改链接，再评估放行。[协调任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95) · [Windows 安装器任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163)

## 2026-11-27 · 更新系统 Windows 联合报验

文档检查点为 `checkpoint/20261127-update-windows-acceptance`。本次登记的起点及文档回退提交为 `59a95cdbc131d94db470139bea5f6ec5f4e24307`，运行包沿用下表实测产物。下阶段由用户决定是否进入生产切换及正式签名核对。

C/D/E 和安装登记修复已合入 `integrate/update-desktop-1127`，代码集成提交 `59a95cdbc131d94db470139bea5f6ec5f4e24307`。本轮使用独立 Windows 普通用户及回环 HTTPS。线上 Nginx、账号服务与正式发布渠道继续冻结，生产切换待用户单独授权。[协调总表](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7216847386) · [代码集成](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/242)

| 隔离包用途 | 实际业务源码 | 完整 EXE SHA256 |
| --- | --- | --- |
| stable QA 1130，原始 1125、1126 自动整包过渡 | `5fc62e958b23e0ebe8a90a20a0170c294b5322f1` | `d404a6f52d03362bc7ec31ea835bef4247fb2233ee9c5ddb90ac33d6f8d96a18` |
| test 1130，增量起点 | `3f754d0eb9db06fa6838ff5fffe788667d73b438` | `6b2d9e0c149175d79ec479896062dff696c798c3a69c6f3fa489bea361214a34` |
| test 1133，全新、整包升级与增量升级对照 | `13d910aad44d7d63073ac84a9c70ebfff7ca735c` | `9d3a5dc2cf2a339fec6d562c5c4175ff371b7848d3f206e00f8267938dd31335` |

两条旧版路径均使用原始安装器、旧 UpdateClient 和原版自动更新助手。登录后的更新由隔离测试窗触发，原版公网登录未实测。普通用户实测了立即重启、稍后关窗并在下次打开时升级，以及多副本回滚、卸载、防降级和客户自改说明保留。三条路径到达 1133 后，6,577 个受管文件、668,888,532 字节逐项一致。修复线单次增量实传 23,173,384 字节。资源试验的 GIF 与新增文件两次实传分别为 23,507,152 和 23,312,678 字节，各含一份随版本号变化的业务 PE。[C 构建核对](https://github.com/jmgim6276-arch/caishui-suiyue/issues/161#issuecomment-7215547830) · [D 实机任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/162) · [E 实机矩阵](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163#issuecomment-7216383183)

上述安装器使用 localhost 与本机 QA 公钥。客户放行需另核生产域名、签名、ECS 参数及回退步骤。三套本机验收服务均已停止，保留测试账号和历史证据。GitHub CI 运行 45976818691 显示失败且没有作业步骤；物理断电、手工取消 UAC 和公网客户体验均未计入本地通过项。[CI 记录](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/45976818691)

## 2026-11-27 · Windows 安装登记和完整包桥接（#163）

开发起点为 `64b7f91bed60744c3905694af3ee71f7a733f31e`。1129 隔离实机的全新安装、从 1128 完整安装器升级、从 1128 增量升级分别核对同一签名清单，三者均为 6577 个文件。旧 1128 增量安装保留了失效的开始菜单说明入口和原始安装版本登记。

引导器 PE 版本 `2.0.0.2` 经完整安装器交接。后续增量激活和回滚按签名活动版本同步对应安装目录的卸载项，默认产品登记只可由当前默认安装更新。卸载恢复前一份仍已登记的安装和它的可用说明入口。旧引导器收到不同引导哈希时需要完整包。1130 和 1133 已完成隔离验收，结果见页首。[交接任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163)

完整包自动更新持有前任安装的版本切换锁。卸载使用同一个健康快照取得前任的版本和发布标识，跳过忙碌或损坏的副本，逐项恢复可用的快捷方式。受管根目录中的说明文件随签名版本更新和回滚；已经由用户修改的说明继续保留。

## 2026-11-27 · C/D/E 开发整合与过渡包

开发整合目标为 `integrate/update-desktop-1127`。用户已将 A 的生产切换暂缓，要求 C/D/E 完成过渡包实机验收后统一报验。发布以用户后续决定为准。[协调决定与验收记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7212446081) · [更新协议及兼容边界](update-system-contract-1127.md)

| 隔离运行包 | 构建源码 | 安装器 SHA256 |
| --- | --- | --- |
| 2.0.0.1129/test | `0f3f7c158dc70c7770da0c94b89405956c872814` | `00b58f96da6176a09dd4f61142f7ed12cd66f4c7185f2baa7722acef0f00da14` |
| 2.0.0.1127/stable 旧客户端过渡验收 | `38a31e8ea9355a6b9ed5c27108268f1f3312eb35` | `ce9a116c12b477157927e312d7f5b55554ac041978df81098a2c4fb8a44f2da2` |

两包使用隔离 HTTPS 服务与对应 QA 公钥。每包从安装器解出的 6,577 项与受管清单一致，篡改文件会阻止初始化，恢复后引导健康检查通过。后台对 1128→1129 复用 6,236 个对象，新增的两个对象共 23,173,282 字节。后续使用独立 Windows 普通用户复核了旧版过渡、整机升级及回滚，结果见页首。日常 1125 安装及其快捷方式保留。[实包与后台记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7212015888)

检查点 `checkpoint/20261127-update-cde-dev-integration`。开发起点及源码回退 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`，程序回退包见下方已交付 1126。协议测试向量见 `tests/fixtures/update-protocol-p01/`。协调报验已登记于 #95。

## 2026-11-27 · 联合构建测试身份

联合首装和第一份真实测试发行使用 `2.0.0.1127/test`，第二份真实增量发行预留 `2.0.0.1128/test`。每次从包含 C/D/E 的干净提交重新构建，Qt、NSIS、运行清单和签名回执分别核对版本与渠道。签名中的 sourceCommit 取各次实际联合构建 HEAD。根引导具有独立 PE 版本，回执记录其实际 SHA256。

本配置检查点为 `checkpoint/20261127-update-test-identity`，开发起点及回退为 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`。现有运行包见下方 1126。下一步整合各组固定提交并构建测试版；真实 1125/1126 客户端另在隔离 stable 服务使用匹配渠道的过渡包验收。[协调版本分配](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7210220172)

## 2026-11-26 · 当前交付为税参谋2.0 完整版 2.0.0.1126

桌面目录为“税参谋2.0-1126合同与备注整合版”，内有“税参谋2.0-完整安装包.exe”和“后台填写与测试说明.txt”。正式渠道标识为 `stable`，生产发布由管理员决定。交付时本机安装登记仍为 2.0.0.1125，可用于后续从旧版实测更新。

| 身份 | 核对值 |
| --- | --- |
| 后台源码提交 | `8e7a1e3a43e631239e35caae94db861eb3d02b57` |
| 构建源码检查点 | `checkpoint/20261126-contracts-remarks-1126-source` |
| 安装包 | 423169181 字节，SHA256 `71ad7957376b9b59a3e1a6bee6bb96ed132f282fa9177c1f8785a11811288e3f` |
| 运行清单 | 6444 项，SHA256 `f6f3b725f482b17313d224feaa1b7779ef702d84dd964a6c13e1fb4f457106c5` |
| 主程序 | SHA256 `400fd5b838bee96d29c64196ef6e69ea64f3a72d46f528f31197d3804cda3c29` |

[公共播放器 #228](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/228) 交接后，依次合入[合同和收据 #230](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/230)（`84fa0b9`）和[备注 #229](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/229)（`eee103d`）。完整包使用 Qt 5.9 / MinGW 5.3 Release，启用了业务引擎与账号客户端，沿用已固定的 1123 依赖和 44 张合同首页。[整合 PR #231](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/231) · [本轮授权](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7183559796)

- Windows 150% 和 300% 均从业务入口验证合同填写、改参后重新测算、房租收据 1,010 元边界、车租实际月租、客户间隔离和主体跨重启复用。两档各导出 12 份 DOCX，11 种表单的表格结构与样本相符，Microsoft Word 16.0 实际打开了其中一套全部 12 份。
- 备注在两档缩放下分别核对普通和最大化窗口，每组 54 个场景。年薪规划和个税测算真实问号都能播放收入组成 GIF，编辑与纯文字说明的行为符合审阅稿。税负率页纸笔与两处动画在整合后另行复验。
- 完整运行目录与最终 EXE 的解包目录均在启动器健康检查前后逐项比对 6444 个文件，四轮通过。桌面分发副本 SHA256 与检查过的安装器一致。当前用户配置下的覆盖安装和从生产渠道下载升级留给用户实测。
- 附加旧用例涉及老板页横向余量、切换场景的单位控件、车租结果框滚动及窗口边界。这些断言在 1125 对照中也失败。居间报告的补充测试补入安装包自带的图片目录后通过。固定像素位置的旧用例及其日志保留。GitHub 对构建源码的检查因付款或额度未启动，记录为 failure。
- 证据目录为 `CaishuiDev/evidence/integrated-contracts-remarks-1126`。联合验收见 `final-joint-ui`、`final-feature-extra`、`final-docs-structure-*.json` 与 `final-word-verified.json`。完整包见 `sealed/artifact-identity.json` 及该目录的四份校验报告。旧版对照见 `baseline-legacy-extra`、`boss-before.txt` 和 `procurement-before.txt`。

交付文档检查点为 `checkpoint/20261126-contracts-remarks-1126-delivery`，本条文档基于上述构建源码。源码回退点为 `checkpoint/20261125-four-sessions-delivery`，程序回退包为保留的 1125 完整安装包。下一步由用户试用桌面安装包，决定发布后核验 1125 客户端自动更新。

## 2026-11-27 · 更新器 E1 多窗口阶段

[任务 #163](https://github.com/jmgim6276-arch/caishui-suiyue/issues/163)。基线与源码回退均为 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`，阶段检查点 `checkpoint/20261127-update-e-multiwindow`。独立 Rust 启动器在正常运行期间对同一安装持共享锁，只有候选切换才争取独占锁。切换进度窗使用 Windows 原生控件，逐项验证后再登记当前版本。迟到的旧进程失败不会回退已经变更的其它活动版本。

在隔离 Windows 目录使用两份独立编译和同一签名测试程序对照。基线双开失败，修订版两份启动器、两个业务测试进程同时保持运行，运行期间禁止切换，正常关闭后测试故意破坏的候选被拒、旧版保留。阶段测试使用原更新器清单格式；生产的 1126 完整包、源码与哈希均沿用本页交付记录。证据位于 `CaishuiDev/evidence/update-system-1127/e-tooling`。下一步整合 P0.1 签名交接、根启动器与安装布局，实测正常退出/关机、150%/300% 进度显示及真实安装升级。

### E2 显式重启与多窗口同意

E2 基于 E1 `c523e0c80c9447f8d4a1f52a233e7c07df939e98`，检查点 `checkpoint/20261127-update-e-restart`。Qt 接口 `WinUpdateLifecycle::Install(root)` 登记本安装的窗口，`RequestRestart(root)` 消费显式立即重启意愿。同一安装的其他窗口须同意，业务弹窗、拒绝关闭和系统关机均可中止。Rust 引导器只在对应候选仍为立即重启且所有运行租约已释放时重新打开。Qt 5.9 双进程测试共 5 项通过，Rust 集成测试共 13 项通过，日志为 `qt-restart-votes.log` 与 `restart-helper-suite.log`。正式包、1125/1126 升级与整合后的双按钮交互另验。

### E3 稳定引导与首装登记

E3 源码回退为 `bd63559a349e864b82339886f41b7d206dacbdae`，检查点 `checkpoint/20261127-update-e-bootstrap`。新安装布局使用独立 PE 版本 2.0.0.1、Windows asInvoker 的根启动器与嵌入的配置 SHA256。安装器收到受管负载时，先校验文件、调用 `init-install <releaseId>`，成功后才生成登记和快捷方式。保留 `--launcher-health-check` 供旧客户端过渡。NSIS 3.11 真实负例在隔离目录退出 24，未产生 current、卸载器或安装登记。已用两个签名原生测试程序验证新版损坏或启动崩溃可自动重开旧版，账号业务退出 28 保留当前版。额外证据为 `bootstrap-package-neg/rejection-result.json`、`rollback-real.json`。P0.1 完整首装、线上候选确认与 D/C 联调后另验。

### E4 签名交接候选

E4 接线基于 `ff1deb294836835063a60f89705a2c3561cccf52`，单独固定 `checkpoint/20261127-update-e-handoff-candidate`。E 按 P0.1 读取显式意愿，核对签名绑定、引导器、序号和目录完整性，复用本版本已验证文件或下载池内容，执行健康检查后更新指针。隔离适配器用临时 Ed25519 密钥与真实 Windows PE 验证了正常切换、离线后重试、撤回、回执篡改、引导变更和意外 DLL 六种情况。日志在 `e-tooling/handoff-adapter.json`。远端 PR #233 先固定独立验过的 E3。E4 直接编译还需要 C 的 `verify_receipt`、清单 source_commit 和 D 的 `confirm_current`；真实 C/D 与真实过渡包验收待完成。

E5 进一步覆盖安装专属的后台工作进程、文件短暂占用与长路径，检查点 `checkpoint/20261127-update-e-worker-locks`。D 的 v3 stage 在旧协议加锁前分派。两个不同安装的工作进程各自独立，同安装 PDF/解析器进程退出前继续可开旧窗。原子写入遇 Windows 共享冲突时短暂重试。新增三项实测后协议适配器共 9 项通过，原 Rust 集成 13 项通过。证据 `e-tooling/handoff-workers-adapter.json`、`e-tooling/p01-adapter-suite.log`。

### E6 开始菜单的测试说明

检查点 `checkpoint/20261127-update-e-managed-guide`，回退到 `ff339bdc92f62e44955bd87ec2da09659ec3e583`。完整包首装通过签名和健康检查后，从本次版本目录复制通用《测试说明》至安装根，开始菜单指向该固定位置。通用文本由 C 的版本化文件提供。卸载核对归属标记和原始字节，保留用户修改过的说明。隔离 Windows 上用实际 NSIS、开始菜单快捷方式、1127→1128 增量和回滚验证，移走旧版本目录后仍可读取，卸载当前副本后可恢复前一安装的说明链接。证据位于 `e-tooling/guide-ownership-1795761699511/results.json` 和 `rollback.json`。

## 2026-11-26 · #158 算税字段备注

模块检查点 `checkpoint/20261126-158-field-notes`，依赖及单模块回退点 `50b4595`（#157 公共播放器）。年薪规划和个税测算的收入问号播放原版 `gzzc.gif`。编辑纸笔保留编辑动作，老板领收入六行撤下旧问号和附加标记。采购两行五个选项、借款三个标题与地区及纳税人选项已逐项复验。[模块任务与验收记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/158)

Windows 150% 和 300% 的普通、最大化窗口均跑过 54 个场景，15 张原反馈图各有四种窗口条件的对照。两处收入问号都从实际按钮打开 342 帧 GIF 并推进帧号。附加旧用例的老板页 23 像素横向滚动余量、采购切到借款后的全局单位框可见性断言，在 1125 基线同样复现。本阶段交回后，协调方按 #157 → #158 完成整合，安装包结果见页首。

[模块 PR #229](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/229) 的业务提交为 `346c830`，文档与整合分支对齐后的检查点为 `checkpoint/20261126-158-integration-ready`。

## 新 Agent 恢复入口

新任务从交付检查点 `checkpoint/20261126-contracts-remarks-1126-delivery` 创建独立工作区，任务 PR 提交到 `integrate/four-sessions-1125`。程序源码、运行包和本机已安装版本见页首。[子 Agent 启动说明](module-agent-start-20261126.md)

1125 交付时核对过本机登记、桌面快捷方式、清单及安装包。当时正式渠道返回 2.0.0.1119。受退出更新问题影响的 1123 客户需一次手动过渡。

## 直接协调与本轮队列核对

协调会话为 `01a1f33a-b477-7e53-94a1-417fada019a9`，已通过宿主会话 ID 和线程读取核实。[子 Agent 启动说明](module-agent-start-20261126.md)列明直投方法、共享文件认领及回执格式。[协调 Issue #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95) 留存交接记录。下一步由用户指定模块任务，子 Agent 按具体任务接入。

合同阶段已固定到 `84fa0b9c71be12cf164eef830f364eb1c7ef12b0`，整合检查点 `checkpoint/20261126-integrate-157-contracts`。

## 2026-11-26 · #157 业务合同、收据与测算带数

合同阶段检查点 `checkpoint/20261126-157-contracts`，接续 `50b45956e5b34f2c603e3a8387d168f27c479007`。年薪、多地领收入、个人代开、居间、购销、借款、开票加点和房车出租的业务文字直接打开专用表单。双方主体按客户和主体编号保存到当前 Windows 用户的本机设置，账户另行选择。期限、合同条款和测算金额只在本笔表单使用。DOCX 复用 1125 九类受校验的 Word 模板。

开票加点、房车租赁文书从本次有效测算取数。一般纳税人测算只选销项税率时，表单显示普通发票并可按实际约定选择专票。房租收据要求勾选收据模式且输入月租小于 1,010 元，车租收据不作金额拦截。旧版 `qzcdlg.cpp` 的车租倒算赋值位于第 398–514 行停用的条件编译块，启用的实现用本次月租与付款月数。三处劳动合同备注和车辆型号备注已从原安装程序的中文资源核对。完税证明预览标明“测算示例”。

独立 Qt 5.9 / MinGW 5.3 Release 业务主程序 SHA256 为 `e6f18f2f1972fc2e81de94dba193c8e33943ff94d906edf709e5ce3b77f93d85`。Windows 150%/300% 模块验证覆盖可滚动到的业务入口、跨进程主体复用、房租金额边界及车租付款周期。脱敏 Word 样本、原生选址按钮读数和模块日志位于 `CaishuiDev/evidence/contracts-gifs-157`。安装器、更新渠道及整合包验收由协调组接续。

## 2026-11-26 · #157 公共播放器与资料入口

模块检查点 `checkpoint/20261126-157-help`，基线及回退 `1c61134`。字段备注按钮在创建时调用一次 `OriginalHelp::BindIcon(button, "gzzc")`，保留按钮现有样式和提示；已有点击回调可调用 `OpenLibraryArticle("original:gzzc")`。小规模增值税说明依据截图 105016 分两段呈现，随 Qt 资源编译。合同表单继续在 #157 分支实施。安装包由协调组整合。

## 2026-11-25 当前交付 · 税参谋2.0 / 2.0.0.1125

桌面交付目录为“税参谋2.0-1125四会话整合版”，内含“税参谋2.0-完整安装包.exe”和“后台填写与更新验收.txt”。管理员上传选正式渠道 stable，填写版本 2.0.0.1125 及源码提交 `1b0f2e6aa94a64ef4b3e150f61ca8266bca58611`。EXE 共 423053388 字节，SHA256 为 `694d3949649b57ab90711f02a83918db73875e6199470a18312ed0975265a314`。该源码检查点为 `checkpoint/20261125-workspace-update-exit`，整合在 [PR #227](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/227)。1123 原安装包保留用于回退。

Qt 5.9 / MinGW 5.3 Release 完整业务版，含 1123 依赖与 44 张合同首页。运行清单 SHA256 为 `58528fa1dcee9f6aa2ec3f0400091b427ba45cf2f5f00de6f1502ccbd5415bec`，主程序 SHA256 为 `86b23aa270c3913c263bf43b5b4092d02736766bc3a03f33a3b357ab944f18cc`。启动前后与从最终 EXE 解包后三次校验各 6444 项通过；解包后启动器健康检查通过。150%/300% 首页和动图、加薪 17 项、合同首页及悬停回归通过。真实后端代码在隔离库完成上传、草稿 204、发布 200 和匿名 HTTPS 下载，下载字节与桌面包一致。1123 原生版本比较及 PE/哈希校验通过。明细位于 CaishuiDev/evidence/integrated-release-1125/final。

已确认 1123 在账号工作窗口的正常关闭路径不能发出安装标记，需要手动过渡一次。修正后的 1125 使用真实登录窗口、已准备好的本地缓存、隔离执行器和合成 1126 安装包，正常退出、静默安装、新入口启动和原测试报告保留全部通过。公网 stable 实测仍为 2.0.0.1119；本轮未发布，生产更新由用户亲测。源码 [CI 45568173710](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/45568173710) 因付款／额度未启动，记录 failure。

文档检查点 `checkpoint/20261125-four-sessions-delivery`，源码与程序回退见下节。下一步由用户在后台上传并决定发布；1123 的失败路径与 1125 后续升级分别验收。[协调任务 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)

## 2026-11-25 四会话整合版及账号窗口退出更新修正

当前候选为税参谋2.0，stable 构建 2.0.0.1125，检查点 `checkpoint/20261125-workspace-update-exit`。四个模块的多父提交是 `f4a15eed930f6cf7062b0e5a584e1af2b7fba417`。运行和源码回退分别使用 1123 完整包及上一整合提交。四会话内容沿用下节；本次纠正账号工作窗口正常关闭时未通知更新执行器的问题。注销、系统结束会话和未完成下载仍不安装。

隔离账号登录及实际 Qt 窗口关闭对照：已准备好的 1123 没有生成退出标记，1125 已生成。客户从受影响的 1123 需一次手动过渡；上传新包无法修改旧进程。用户保留本机登记的 1123 自行验收。可收到有效更新的客户端在状态栏看到“新版已准备好”后，正常退出会安装并重启。公网发布属管理员操作。[整合 PR #227](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/227) · [协调任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)

下一步校验最终 EXE 及隔离后台的草稿、发布、下载。构建配置 Qt 5.9 / MinGW 5.3 Release，business_engine 与 account_client，依赖清单及 44 张首页见下节。证据目录 CaishuiDev/evidence/integrated-release-1125/final。

## 2026-11-25 四会话整合候选 2.0.0.1125

整合检查点 `checkpoint/20261125-four-sessions`。共同起点 `c76ab12f7438454584ea7c2d1ea39e7fc996ac15`，回退使用 1123 完整包及其源码 `1c51a5cc0571f00b017103be498d6fe94866103b`。本轮合入 #220 高清图标、#221/#224/#225/#226 合同和动图、#222 侧栏和加薪页面、#223 字段说明。共用的资料对话框同时保留动图和说明。44 张合同首页随包分发。

界面名称税参谋2.0，stable 构建 2.0.0.1125。依赖固定 1123 完整清单 9be5f169f47f9cb219273bb0e1e708cc837522033e25ac86bc9f3f0f3b98c642。采用 Qt 5.9 / MinGW 5.3 Release，business_engine 与 account_client。候选使用原自动更新执行器；线上发布由管理员操作。源码阶段待校验新完整包、最终安装文件和旧版更新链路。证据目录 CaishuiDev/evidence/integrated-release-1125。跟踪 [协调任务 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)。

## 2026-11-23 智能算税首页 24 项高清图标（模块候选）

[需求 #153](https://github.com/jmgim6276-arch/caishui-suiyue/issues/153)。分支 `feat/smart-tax-icons-1123`，检查点 `checkpoint/20261123-smart-tax-icons`，起点与源码回退均为 `c76ab12f7438454584ea7c2d1ea39e7fc996ac15`。智能算税四列入口以原生文字和 SVG 绘制，工资个税规划使用橙黄钱包。Qt 5.9 / MinGW 5.3 Release（business_engine、account_client）已编译。使用产品对象的 Windows 界面验证覆盖 24 项键盘进入与返回、4 列 6 行、200×76 和 300×114 逻辑尺寸及不同像素密度。实测记录与预览在本机 `paseo/artifacts/smart-tax-icons-1123`。

下一步由协调整合本候选并在新完整包复验。当前安装包仍为 2.0.0.1123，源码 `1c51a5cc0571f00b017103be498d6fe94866103b`，完整目录清单 SHA256 `9be5f169f47f9cb219273bb0e1e708cc837522033e25ac86bc9f3f0f3b98c642`。本阶段尚待安装版和客户机验收。

## 2026-11-24 侧栏字体与涨薪规划滚动（模块修复）

[第四轮桌面修复 #155](https://github.com/jmgim6276-arch/caishui-suiyue/issues/155)。检查点 `checkpoint/20261124-sidebar-salary-raise`，基线及源码回退 `c76ab12f7438454584ea7c2d1ea39e7fc996ac15`，目标分支 `feat/desktop-windows-1123`。桌面 1123 安装包仍对应 `1c51a5cc0571f00b017103be498d6fe94866103b`，身份与入口见下节。

侧栏两类入口共用字号、字重和选中颜色。报告中心、我的、智能算税与财税体检对应说明文字在普通窗口为 13px。涨薪规划将表单和结果需要的高度传给外层滚动区。Windows 生产配置编译成功，涨薪专用测试 17 项通过。Qt 125% 下，1248×720、760、828 三档均能点击测算与清空、滚到结果末尾并切页返回；650 高另有回归。旧版 720 高按钮可见区域为空，修复后为 145×32。前后对照图和日志在本机 paseo 的 `evidence/ui-font-salary-raise-1124/fix`。下一步由协调方整合并从新安装包复验。

## 2026-11-24 算税字段源码原文悬停

模块检查点 `checkpoint/20261124-source-hover`，源码起点与回退 `3fae9e72d3a2f70ceae6729e695d777104a93a91`（桌面 PR #221）。Windows 正式业务配置已编译，54 个算税场景、二级弹窗、显示原文和计算结果通过定向验收。473 处中有 10 处冲突或停用条件待确认，4 个重播动作随媒体模块 #154 集成。完整安装包沿用下方 1123 记录。下次在合入 #154 和本模块后运行 `source-hover-test --with-media` 并核对整包。[原文核对与暂缓明细](source-hover-1124.md) · [模块 #156](https://github.com/jmgim6276-arch/caishui-suiyue/issues/156)

## 2026-11-23 协调入口与后续小改动基线

本轮继续由当前协调 Agent 对接，宿主会话投递地址为 `01a1f33a-b477-7e53-94a1-417fada019a9`（已与本地会话元数据核对）。模块交接请注明模块、起点提交、改动及验收结果。[协调任务 #95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95) · [本轮验收 #149](https://github.com/jmgim6276-arch/caishui-suiyue/issues/149)

| 对象 | 后续开发和验收依据 |
|---|---|
| 桌面源码 | `feat/desktop-windows-1123`，安装包源码 `1c51a5cc0571f00b017103be498d6fe94866103b`，标签 `checkpoint/20261123-desktop-windows-final`。[桌面 PR #219](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/219) |
| 本机完整包 | 桌面“税参谋2.0-1123双窗口内部测试版”中的“税参谋2.0-完整安装包.exe”，版本 2.0.0.1123，SHA256 `2f4d09f3e25d35ba745b9309e6f1371400fe168362f2505aea63c997ccefd827`。客户端允许多份安装和独立工作窗口，同一设备共用一个登记名额。原 1121 包保留供回退。 |
| 线上账号服务 | 生产底座 `67de7e3`，叠加窗口会话 `1ef1f43` 的运行文件及设备重新绑定 `68099e7`。后续账号源码改动从 `fix/device-rebind-1123` 接续。生产目录后缀为 `67de7e3-rebind-68099e7`，accounts 0007 已应用。[服务端合同](https://github.com/jmgim6276-arch/caishui-suiyue/blob/fix/device-rebind-1123/docs/customer-service-20261030.md) |
| 客户自动更新 | 11 月 23 日公网 stable 接口返回 2.0.0.1119。1123 完整包已交付本地，向客户发布更新仍待单独授权。 |

**验收与未决项。** 已核对安装包哈希，打包时 6400 个文件及启动器健康检查通过。隔离环境的双窗口三种启动顺序通过；重新绑定本地账号测试 67 项通过，生产主机隔离库另验证两项。生产 Web、下载服务已启动，线上登录源码哈希与 `68099e7` 一致。客户真实账号释放后的再次登录、三个以上实际工作窗口仍待验收。桌面 #219、服务 #150 和 #151 在核对时均为开放草稿，交付代码提交对应的远端 CI 均记录为 failure。业务或发布变更另行授权。

### 合同下载及智能算税说明动图模块

模块检查点 `checkpoint/20261123-contract-previews-help-gifs`，起点及源码回退 `c76ab12f7438454584ea7c2d1ea39e7fc996ac15`。本机 1123 完整安装包继续采用上表的 `1c51a5c`。模块候选已编译，合同下载的 102 项展示图、五项说明动画、合同填写与另存已在 Qt 定向验收中通过。下一步由协调方将模块及外置首页包纳入下一轮安装包，复测安装后的相同入口。[模块交付及组装方法](contract-previews-help-gifs-1123.md)

### 原版 GIF 与合同资料续做（11 月 24 日）

检查点 `checkpoint/20261124-original-help`。模块基于合同与首页检查点 `3fae9e72d3a2f70ceae6729e695d777104a93a91`，源码回退同该提交，运行回退为 1123 完整包。Qt 5.9 / MinGW Release 业务版采用该基线的 6,444 文件候选和 44 张外置首页。独立验收目录为 `CaishuiDev/evidence/original-gifs-1124/candidate`，身份及运行前后凭证与其同级。第一批 32 处和全场景已接入口按控件复测。下一步由协调方与 #156 一起核对 28 个目前缺少独立入口的旧版业务素材，并复验整合版。[逐项原版对照、帧延时及入口](original-help-1124.md)

### 算税说明栏与注销教程（11 月 25 日）

模块检查点 `checkpoint/20261125-help-buttons`，源码起点及回退为 `394343107e31e0851c6fd177efc1a35ba16a1ecf`（#224）。按用户确认移除业务页额外的五个白色说明按钮。企业注销页在导入提示下方提供电子税局下载财务报表教程，原导入操作仍可选取本地文件。上轮 28 项中恢复 1 项，其余 27 项待确认。[动图逐项清单](original-help-missing-1125.md)

候选使用 1123 Qt 5.9 / MinGW Release 业务版及 #224 全部资料，存放于 `CaishuiDev/evidence/original-help-buttons-1125/candidate`。可复跑测试为 `closureTutorialAndImport`、`sourceInfoDialog` 和 `originalHelpScenarioLinks`。下一步由协调方复验注销页双入口及说明栏移除，再与其他模块整合。运行回退可用 #224 独立候选。

### 算税页面底部原版动图（11 月 25 日续）

检查点 `checkpoint/20261125-original-help-links`，源码起点与回退为 `45b01040a61861b92c36c521c4c2c60b14de8a55`（#225）。股权所得、退休与养老金、股东出资、个体户与公司缴税对比、互联网平台劳务报酬五组业务资料共 27 项。页面底部按原题显示可换行的蓝色文字，企业注销教程继续位于导入提示下方。[28 项入口清单](original-help-missing-1125.md)

模块候选与缩放验收记录位于 `CaishuiDev/evidence/original-help-links-1125`。可复跑 `originalHelpFooters`、`originalHelpScenarioLinks`、`originalHelpTemplateColors` 和 `closureTutorialAndImport`。下一步由协调方复验整合包。

## 2026-11-20 窗口恢复测试版 2.0.0.1121

基于报表修复源码 9e1042f57172c3ecfce412ed637abe4af667c675，回退使用桌面 1120 报表修复包。检查点 `checkpoint/20261120-window-recovery-1121`。[Issue149](https://github.com/jmgim6276-arch/caishui-suiyue/issues/149) 跟踪窗口找回和卡死恢复。本机独立进程测试覆盖隐藏、最小化、模态、无窗口移交、卡死及手动强制重开。1120 进程沿用旧通信协议，无法正常交接时需用户点击强制重开。客户故障机复测待验。

## 2026-11-18 PDF 双行余额表头修复（源码）

分支 fix/pdf-split-balance-20261118，检查点 `checkpoint/20261118-pdf-split-balance`，base/rollback dca81ddd3111c57d16f7eaae69e3ae9fbb9d3acb。PDF 导入先按列拼合跨行金额表头，再重建科目和金额列。原样本经共享财务报告生成代码复测，六个重复项目各出现一次，恢复遗漏项目，资产及负债权益两期总计与原表一致。15 项布局和金额回归通过。实际安装包仍为下节 1120；下一步整合并验证安装版两处界面。客户样本和本地诊断不随源码提交。

## 2026-11-18 自动更新完整过渡包已验证

当前测试入口：桌面 `税参谋2.0-自动更新版/税参谋2.0-完整安装包.exe`，内部2.0.0.1120、界面2.0。运行及安装器源码 `33067fb9790d4fcfadae549705c76918f221966d`，manifest `9cbc78fed7bc06b3852324f1d5c2248e6fb0ff534c272f925ea2c64e114d7bfb`；EXE SHA256 `f5e8bd105c982066ab94ccb37a890b0ac67e2ecac790e70d4f307079a5d29b38`，312966454字节。[交付与后台填写值](automatic-installer-update-20261118.md#完整包交付)。6400文件运行前后校验、健康检查、最终EXE六项隔离安装验收通过；旧应用未关闭，旧包保留。

旧客户端先手动安装一次过渡版，之后更高版本自动下载校验、正常退出后安装重启。2026-11-18知识收尾实时核对：生产stable API仍1119，本机打开的仍D:/0.4.8.1112；1120不会安装后台1119。真实客户、生产完整升级链路、关机断电及干净Windows待验；本会话没有生产发布或主线合并。PR216 draft/open，交付head/tag78791e9已核验；源码CI44263187243、交付文档CI44267711926均failure，非通过。

本次知识收尾检查点 `checkpoint/20261118-automatic-installer-closeout`，base/文档rollback78791e9ecf52ff3b82f5783dd1fe3d40d34ec482，运行包不随文档提交改变。[六面核对与残留预览](automatic-installer-update-20261118.md#知识收尾状态2026-11-18)。程序回退保留1119安装修复包。下一步用过渡包做客户验收；本次新文档head/tag/CI提交后核验记录于PR216/Issue148，后台发布仍为独立操作。

以下自动更新源码阶段与1119记录为历史快照。

## 2026-11-18 自动更新过渡版（源码阶段历史）

用户确认自动下载、正常退出后安装重启，免网页和手动EXE。[实现及验证](automatic-installer-update-20261118.md)。检查点 `checkpoint/20261118-automatic-installer-source`，base/rollback9c4767eeaaac65407c6822fc7bb3c4314ed2068c，依赖PR215。正式主程序/执行器编译、48协议断言、10生命周期、12恢复、8升级卸载通过；真实生产313MB安装包已自动下载校验通过。

新候选内部2.0.0.1120，尚待完整组装/精确安装验收。当前可用交付仍为下节1119修复包，运行源码d9983ef、manifestac07540679f5da40f7932642431c7f558e94bcc4e15f120bf54ca3b3b4c2235d，旧包不变。下一步固定远端源码head/tag，封装并验证1120；不自动发布生产。客户旧版需一次过渡安装，后续更高版本自动更新。

## 2026-11-18 安装记录异常恢复完整包

唯一当前交付为安装修复包，[身份、后台填写值及验收边界](installer-recovery-20261118.md)。安装器源码a2c3e0d2ce10017436c5ba467300479a2aa75931，检查点 `checkpoint/20261118-installer-recovery`。12项恢复、8项升级卸载、GUI失败恢复及完整EXE6项验收通过。PR215 draft/open依赖PR214，a2c3e0d远端head/tag已核验，三项CI failure，非通过。

业务程序不变：税参谋2.0/内部2.0.0.1119，运行源码d9983ef65418b899dbfcac402a6bbb3352024be9，manifestac07540679f5da40f7932642431c7f558e94bcc4e15f120bf54ca3b3b4c2235d。当前入口：桌面 `税参谋2.0-安装修复版/税参谋2.0-完整安装包.exe`（已改名）；SHA2568601f9a724666a8b8e1dace2a6d98651d2ace756f4761fbd66cfe8d9d652cf0d已再次核对。6399文件前后校验沿用该包验收证据。旧包保留；本会话未发布自动更新或合并主线，用户后台实际上传/发布状态pending。同版客户端不会收到升级提示。

本次文档检查点 `checkpoint/20261118-installer-recovery-closeout`，base/rollback a2c3e0d2ce10017436c5ba467300479a2aa75931；不改变安装器或运行包源码。下一步核对本次文档远端head/tag/CI，并在客户故障机复测、确认后台渠道已发布版本；干净Windows与物理4K验收仍pending。

## 历史记录边界

下列均为当时的阶段快照和回退证据。其中“当前”“待封包”“待登记”等文字仅描述对应日期，不代表今天仍有效；今天的入口、状态与下一步只以上文为准。

## 2026-11-17 社保显示修正版完整包

当前入口：桌面 `税参谋2.0-社保显示修正版/税参谋2.0-完整安装包.exe`，另有完整ZIP；界面2.0，内部2.0.0.1119。运行源码d9983ef65418b899dbfcac402a6bbb3352024be9，manifestac07540679f5da40f7932642431c7f558e94bcc4e15f120bf54ca3b3b4c2235d。[修复及交付证据](social-total-labels-20261117.md)。正式字体91px文字被90px截断，现按文字尺寸布局；14项组件、Qt150%/300%标签、完整校验/健康/安装卸载通过。物理4K及用户原截图场景待复测。

本记录检查点 `checkpoint/20261117-social-total-labels-delivery`，base/rollback d9983ef；PR214 draft依赖PR213，提交后复核远端head/tag/CI。源CI三项failure，非通过。旧包保留、未发布自动更新；下一步关闭旧窗口再测试修正版。


## 2026-11-17 社保合计标签遮挡修复（待封包）

用户截图“个人公积金合计”截断；正式字体Microsoft YaHei UI10pt测量需要91px，旧布局只分配90px。底部改为按标签最小宽度排列，金额框80×23、基数/比例/计算均不变。组件回归14/14，Qt1.5/3缩放标签检查各3/3；不等同真实4K实机验收。

分支fix/social-total-labels-20261117，base/rollback3a5770a308abf04efa44aaeba4594ae20dddaa9a，依赖PR213；检查点 `checkpoint/20261117-social-total-labels`。内部2.0.0.1119，界面仍税参谋2.0。新包待生产构建与封包；当前交付仍e58c087/manifest5d837b67f21a13b9cbe377aaa72230404327ff095e2d88a6619863357c622e04。下一步固定源码并完整组装验证，不覆盖旧包。


## 2026-11-17 税参谋2.0最终完整测试包

唯一当前测试入口：桌面 `税参谋2.0-最终测试版/税参谋2.0-完整安装包.exe`（另有完整ZIP）。界面税参谋2.0/2.0，内部2.0.0.1118；运行源码 `e58c08738130718da41c2ffa4d9e5c662412b0eb` / checkpoint/20261117-shuicanmou2-display；manifest `5d837b67f21a13b9cbe377aaa72230404327ff095e2d88a6619863357c622e04`。[完整交付证据](shuicanmou2-delivery-20261117.md)。6399文件前后校验及最终实际安装/窗口/退出/运行中卸载保护/正常卸载通过，旧版及用户文件保留。

本次记录检查点 `checkpoint/20261117-shuicanmou2-final`，base/rollback e58c087；PR213 draft依赖PR212。源码e58c087远端PR匹配，CI44060057799/44060046407/44060046536 failure，不能记通过；本记录提交后复核head/tag/checks。无主线合并/生产部署/自动更新发布。下一步用户测试此桌面最终包；真实业务、其他电脑及物理4K150%/300%仍待用户验收。旧1117及首候选全部保留。


## 2026-11-17 界面版本简化为2.0（待封包）

用户补充要求去掉v1117；标题与普通版本提示仅显示税参谋2.0/2.0，诊断与更新身份保留完整构建号2.0.0.1118。检查点 `checkpoint/20261117-shuicanmou2-display`，base/rollback884ef344f40e1d0e9b308f4ec1611487a993e8f3。生产/启动器重编译0，NSIS隔离8项再次通过，显示转换未影响完整版本比较。新包待封装，下一步固定源码并重新验证交付产物。

上一候选2.0.0.1117已补做真实主窗口启动/正常关闭、运行中卸载拒绝14和关闭后卸载0；无需手工提交登录，新窗口已进入本机账号主界面，未处理财务资料。旧版保留；该结果修正早先“真实窗口待验”记录。本轮显示修订将另生成包，不覆盖原证据。


## 2026-11-17 税参谋2.0完整测试包已生成

当前交付入口：桌面 `税参谋2.0-完整版测试/税参谋2.0-完整安装包.exe`，另有完整免安装ZIP。构建2.0.0.1117，运行源码 `6db47a629b25468b25812a7c3416810f45ccfa81`，manifest `12d913b790094456b19d6c12fb6cc2ec3ffd9d5c6f37c3db99adaad2f5cb1929`。[交付记录及未验范围](shuicanmou2-delivery-20261117.md)。本次文档/测试驱动检查点 `checkpoint/20261117-shuicanmou2-delivery`，base/rollback6db47a6；原1117完整包保留。PR213依赖PR212，未合主线或生产发布。

完整文件与运行检查、实际安装卸载通过；新版真实登录窗口因旧版1117正在运行而尚未验收，已请用户保存关闭旧版。真实账户业务、干净Windows及物理4K150%/300%待验。下一步关闭旧版后补做新窗口验收；远端最终head/tag与CI提交后独立核对，不将本地测试视作CI通过。


## 2026-11-17 税参谋2.0完整包构建阶段

用户要求最新社保完整安装包并更名税参谋2.0。基线/rollback `9be3afaf9dd8eb6380534926416f4c9e97965d93`，依赖PR212；分支build/shuicanmou-2-20261117，检查点 `checkpoint/20261117-shuicanmou2-source`。构建号2.0.0.1117，显示名/登录/启动/快捷方式统一；原数据标识保留。新recipe固定原1112 ZIP及全部6399文件，替换主程序、启动器、说明和regions.json；入口改名税参谋2.0.exe。启动器构建0、NSIS隔离升级测试8项通过；生产编译与完整包验收尚在进行。源身份未固定时的漂移测试被门禁拒绝，保留失败证据，提交后重测。

当前已交付运行包仍0.4.9.1117/sourcea7c96ecbcb463e053b028aed03e4506ea06f3d96/manifest36b7215a276a86ceb7e617975b0a52c4e895e00af16cd3e15b49eeb8df63b4f6。新包待验，未部署后台或发布。下一步固定源码，完整组装后验证文件、运行、安装/卸载及旧版保留；真实账户、干净Windows、物理4K/150%/300%仍需实机验收。


## 2026-11-17 社保原比例与新默认基数（源码阶段）

用户确认恢复1112原比例区，只更新顶部实际基数；“其他”4579/2270元/月。31省取用户Excel，表外6城市补查2026参考，来源及城市差异见[本阶段说明](social-bases-restored-20261117.md)。38地区原比例与null空项与1112一致；新默认值独立于历史上下限保存，原比例不冒充2026法定逐项核验。

检查点 `checkpoint/20261117-social-bases-restored`；base/rollback `6314fc239983906f97aecee6cfbb85b70253ea88`；分支fix/social-bases-legacy-rates-20261117，依赖草稿PR211。组件13/13、schema7/7、联合编译0及14入口/集成/布局/拖动19/19；两轴审核P2修复关闭。远端PR/head/tag及CI须提交后核对。

当前桌面完整安装包仍0.4.9.1117，运行源码 `a7c96ecbcb463e053b028aed03e4506ea06f3d96`、manifest `36b7215a276a86ceb7e617975b0a52c4e895e00af16cd3e15b49eeb8df63b4f6`，尚不包含本轮源码修改。后台与旧包未动。下一步：完成本阶段远端登记，再以固定源码生成新完整验收包。真实4K/150%/300%、全险种全国政策与生产发布未完成。

## 2026-11-17 安装包验收登记完成

0.4.9.1117 本机安装包验证通过；[验收矩阵与限制](complete-offline-install-verified-20261117.md)。运行源码仍为 `a7c96ecbcb463e053b028aed03e4506ea06f3d96`，完整包 manifest SHA256 `36b7215a276a86ceb7e617975b0a52c4e895e00af16cd3e15b49eeb8df63b4f6`，桌面 Setup/ZIP 字节保持不变。

本次仅补登记文档：检查点 `checkpoint/20261117-complete-offline-closeout`；base/rollback `f94fe184b35e82d754e4d796f55e15065fba92c9`。源检查点及安装验收检查点远端已核验；[草稿 PR211](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/211) 登记时 head 为 f94fe184，与本地及远端 tag 一致，本次文档提交后须再次核对 head。CI 44027053305、44026160062、44026160533 均 failure，原因未确认，不能记为通过。[Issue146 验收登记](https://github.com/jmgim6276-arch/caishui-suiyue/issues/146#issuecomment-6939997188) 已提交，整个实施任务未关闭。

全国政策来源覆盖、真实4K/150%/300%显示、干净Windows及真实账户业务验收仍未完成；未合并主线、部署后台或发布生产版本。下一步：核对本次文档远端 head/tag；安装包验证阶段结束后，继续按具体范围处理上述未完成事项。旧包、分支、工作区及失败证据保留。

## 2026-11-17 Installer0.4.9.1117 verified locally

[Exact package, install/uninstall results and limits](complete-offline-install-verified-20261117.md). Runtime sourcea7c96ecbcb463e053b028aed03e4506ea06f3d96, manifest36b7215a276a86ceb7e617975b0a52c4e895e00af16cd3e15b49eeb8df63b4f6. Desktop Caishui-0.4.9.1117-验收 has exact Setup/ZIP.6399 file identities before/after pass; installed login/exit, duplicate/nonempty/busy guards, uninstall and user-file/old-version preservation pass. Internal acceptance, not published. Documentation checkpoint `checkpoint/20261117-complete-offline-install-verified`, base/sourcea7c96ec. PR210 verified614a13c with failedCI; new source/doc remote closeout pending transport recovery. National policy verification/live deployment and physical display acceptance remain explicitly incomplete. Old1112 ZIP preserved.

## 2026-11-17 Complete candidate source0.4.9.1117

Checkpoint `checkpoint/20261117-complete-offline-source`; base/source rollback614a13cab6635232c3e3292ea1cfdd73bc67fb18. [Build identity and delivery gates](complete-offline-source-20261117.md). Main and launcher compiled0, PE0.4.9.1117. Archive1112 all6399 original files verified; retained runtime has one changedpyc, so assemble from originalZIP. Package/installer verification pending. Internal acceptance only, no production publication. New installer identity isolates old shortcuts. Policy coverage remains incomplete; pending references stay pending. Next: pin source then assemble and verify exact Setup.

## 2026-11-17 Fourteen social entry regressions

Checkpoint `checkpoint/20261117-social-entry-acceptance`, base/rollback e7c8221e15c548738b1a6082d21075a1244ca5c0(PR209). [Entry matrix and evidence](social-entry-acceptance-20261117.md). Native19/19 covers14 actual entries, original integration, compact controls and drag; nondefault region identity, actual bases/rates, accept/reopen/cancel verified. Test-only; original0.4.8.1112 retained. PR209 and backendPR147 heads/tags verified; both CI failed, not passes. New stage submission pending. Next: policy coverage and complete installer validation. No new workflow rule.

## 2026-11-17 Social policy schema candidate

Client checkpoint `checkpoint/20261117-social-policy-schema`; base/rollback `46b617fbe7e8711e452202e706163ce9bb07554e`. [Contract and evidence](social-policy-schema-stage-20261117.md). Client schema7/7, joint integration115/115; backend32/32 and independent module7/7 native exit0. Both URL findings closed. No live publication or new package; prior0.4.8.1112 retained. Remote submission/CI pending. Next: coverage,14 entrances, installer validation.

## 2026-11-17 Desktop startup and repeat-launch activation

Checkpoint `checkpoint/20261117-desktop-activation`; base/rollback95a10f34f3fcda763cb2e33bcfb49eea6565069c(PR207 draft). [Evidence and limits](desktop-activation-stage-20261117.md). Native multiprocess6/6, production main and full integration builds exit0, isolated115/115(ff8cb13cd38b), both reviews closed. PR207 remote head/tag verified95a10f3; CI43905195700 failure, cause unconfirmed. This stage submission pending at commit. Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. Next policy provenance/backend compatibility,14 entry-point acceptance and complete package. No new workflow rule.

## 2026-11-16 Report upload guidance and local batch notes

Checkpoint `checkpoint/20261116-report-upload-guidance`; base/rollback175cfce1d030c5ec6a9402afea995bab0eed3b61(PR206 draft). [Evidence and scope](report-upload-guidance-stage-20261116.md). Six-category guidance, report intent independent of readiness, missing-material generation guard,500-codepoint optional local notes implemented. Native component6/6 and full isolated115/115(dd98a2981824); both reviews closed. PR206 remote head/tag verified175cfce; no PR CI runs returned, not passed. This stage submission pending at commit. Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. Next: submit, then startup activation; policy/backend/14 entries and package remain. No new workflow rule.

## 2026-11-16 Pending social reference state

Checkpoint `checkpoint/20261116-social-reference-state`; base/rollback ff76dcde86686b576fd5865d621e8e816004e8a7(PR205 draft, depends PR204/203/202/201). Unreviewed schema1 values remain evidence but are not prefilled; explicit pending/percentage/not-applicable states and schema3 local defaults implemented. [Evidence and remaining scope](social-reference-state-stage-20261116.md). Native10/10; synthetic150%/300% each10/10; full isolated integration100/100 receipt774f8e13dc78; two reviews no P1/P2. PR205 remote head/tag verified ff76dcd; no PR CI runs returned, not passed. This stage submission pending at commit. Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new package/deployment/main merge. Next: submit, then schema compatibility/provenance and actual call-site tests. No new workflow rule.



## 2026-11-16 Actual social/housing base configuration

Checkpoint `checkpoint/20261116-social-actual-bases`; base/rollback `e87a37578cc7da5df37f9a4a7b777bf46fe6e540` (PR204 draft, dependent PR203/202/201). Actual bases now survive subsequent salary recalculation; shared dialog/defaults and annual/retirement adapters updated. [Evidence and remaining scope](social-actual-bases-stage-20261116.md). Native Qt9/9, native150% and300% each9/9 (synthetic available-area tests, not complete physical visual acceptance); full account/business build exit0, isolated integration100/100 (`3ae5fd033f4a`). Both code reviews closed after high-wage regression fix. All14 entry-point acceptance and policy provenance/unknown values still pending. Remote submission pending at this commit. PR204 remote branch/peeled tag/head verifiede87a375; CI43871434615 failure. Delivered runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new package/deployment/main merge. Next: submit this checkpoint then explicit reference provenance/unknown handling. No new workflow rule.

## 2026-11-16 Verified content cache stage

Checkpoint `checkpoint/20261116-content-cache`; base/rollback `89dd09009eb1becf18cec2c0e4714a7ed9153369` (PR203 draft, dependent on PR202/201). Account-scoped latest manifest with permission matching, complete hash/schema validation, fixed selection date, withdrawal preservation and visible fallback/unavailable notices implemented. [Stage evidence](content-cache-stage-20261116.md). Native Windows integration100/100 passed (`84e18e1f15ed`), including first-login content failure opening the real workspace; cache QtTest10/10 (8 test methods plus setup/cleanup), both independent reviews closed. PR203 remote head/tag verified89dd090; CI query returned no PR-triggered runs, not passed. This stage remote submission/check status pending at commit. Delivered runtime remains0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new package/deployment. Next: submit cache stage then social actual-base configuration and reference provenance. No new workflow rule.


## 2026-11-16 Local session review corrections verified

Checkpoint `checkpoint/20261116-local-session-reviewfix`; base/rollback `6cbf91167c50baa2897667758a039804a4c6ed56`. Both independent reviews closed: failed online session validation clears cloud credentials while retaining local work, and the local session freezes before private content synchronization. Native Windows isolated integration98/98 passed (`7a403237fc8d`); workflow239 links/12 anchors passed. [Evidence and retained failures](local-session-modal-stage-20261116.md). Remote submission/check status pending at this commit. Delivered runtime remains0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new installer or production deployment. Next: submit this stage against PR202's branch, then implement verified cache fallback. No new workflow rule.


## 2026-11-16 Local session and social modal candidate

Checkpoint `checkpoint/20261116-local-session-modal`; base/source rollback `e5e404e80cf4952a1d7fc1ca9912f517ae01e40a`. [Stage scope and verification](local-session-modal-stage-20261116.md). Full business/account build and native Windows isolated v2 integration96 checks passed; social modal4 passed. Offscreen full lifecycle crashes are retained as failures; 150%/300% visual acceptance pending. Independent review and remote PR/check status pending. Delivered runtime remains0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No installer or production publication. Next: review this stage, then cached-content fallback, social reference data/custom bases, report upload guidance, activation and complete packaging. No new workflow rule.


## 2026-11-12 Stable transition complete package and live backend delivered

Checkpoint `checkpoint/20261112-stable-transition-delivery`, base/document rollback `5b9be424670040836586b2ae9cd1d914fb55c7dd`. Runtime verified source `133ce194645c2f6ecfda2b5c85c5433d593bc432`, version0.4.8.1112/channel stable; complete6399-file package `Caishui_20261112_stable_transition_01`, manifest `8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc`. [Delivery identities, verification and rollback](stable-transition-delivery-20261112.md). Desktop Setup 312313800 bytes SHA `18ac4bcf4ace9e1345d01e5103171ebb475542dad0ec98f6eb6af40518846d3b`; ZIP 386665931 bytes SHA `d9ded865fcd82d3840284109f3283d6914f9cc20c19524f208f4d6fdd50a6dc3`. Full builds/NSIS, payload pre/post/no-extras, ZIP6400, health0/wrong21, worker15/reader18, protocol44 passed. Installer review correction rechecked: zero outstanding findings. Old complete0.4.7 unchanged.

Backend runtime67de7e3 deployed preserving payroll/policy/timers/mail baseline8. Admin https://scm.uf-tree.com/admin/clientupdates/release/; both channels204/no publication. Native client observed correct204; initial unavailable observation and deployment CHDIR rollback preserved separately. No SMTP or actual Setup upload/publication. Manual transition once enables future update prompts. Actual install/uninstall and new real-machine display matrix untested; CI43166990860 failure, final documentation head checked separately. PR202 draft depends on PR201, no main merge. Next: user tests this exact installer and operates separate backend publication. No new workflow rule.

## 2026-11-12 Stable installer display-name review correction

Installer-only checkpoint `checkpoint/20261112-stable-installer-name`, base/installer rollback91b231b2a98c0a82715c1572b640dfb146541af3. Spec review found one P2: stable installer window/PE name used AppEdition but Windows uninstall DisplayName still hardcoded test. Now DisplayName uses the same edition; registry ProductId/keys retained for upgrade compatibility. Standards0 definite violations; Spec delta recheck pending. Product/source133ce194 and newly assembled6399-file package `Caishui_20261112_stable_transition_01` unchanged, manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc, pre-runtime verification passed. Setup/ZIP/runtime postcheck pending. Next compile this corrected installer, verify artifacts and record final delivery. Old packages preserved; no new process rule.

## 2026-11-12 Live update service verified; stable assembly in progress

Backend owner deployed fixed runtime67de7e3b871228a5521d7bda3c9776248d46d253/tree5152ed1a7a4e4b8cc674c6860d431a0db097cef6, preserving payroll source/policy and both timers; current accepted-mail count8 retained, Release0. Source archive fe509fe44b75d6e1e61dfbf1382a1c9885e7110e5866f855bfc77f2d776ff7b0;140 deployed source files match. First CHDIR due new release directory0700 was automatically rolled back before migration, directory corrected0755, fresh backup and successful deployment; original errors retained. Rollback/config/SQLite backup `/root/scm-backup-updates-20261112-67de7e3`; root rollback script `/root/scm-deploy-runtime-67de7e3.py rollback` preserves new audit tables, no old DB overwrite. No Setup upload/publication or test SMTP.

Independent coordinator Windows direct HTTPS/default TLS test/stable204 and unpublished404/no-store passed, native WinHTTP two feeds204 passed. Actual UpdateClient first reported temporarily unavailable without transport detail; unchanged product with read-only observer then reported204/succeeded/empty body and correct no-publication label. Source logs show only204/no limiter errors but cannot establish first-failure cause; keep failure separately, no invented fix. Evidence `paseo/artifacts/stable-transition-live-1112` and backend `client-updates-20261112/DEPLOYMENT-RESULT.txt`.

Assembly/tooling checkpoint `checkpoint/20261112-stable-transition-assembly`, base/document rollback133ce194645c2f6ecfda2b5c85c5433d593bc432; product source remains133ce194/version0.4.8.1112/channel stable. Main build exit0 SHA128b84cb6a6faa7b79f27b98b4b1834db1a7b3c8b2a8f9167bd5b2b330beaf08; launcher e3b75ec66e3003ad0cdb127e8667bb6d8e6da55444d32ca0ef5412caba1e53a9. Recipe waits for live evidence before writing stable feed, replaces only pinned main/launcher/config/guide in6399-file accepted parent. Installer now receives channel to display stable name; legacy installation identity retained for upgrades. Package verification/Setup/ZIP pending; old0.4.7 unchanged. Next: fixed payload checks/runtime/installer and deliver transition package; no new process rule.

## 2026-11-12 Authorized update-service deployment and stable transition candidate

After accepting admin display and receiving the concrete next step (deploy update service, verify HTTPS, create transition installer), user replied “确认”. Backend owner alone executes the prepared deployment plan with backups and production/payroll preservation; no real email or installer publication is authorized by this step. Test/stable feeds start empty204. User display acceptance supersedes the prior acceptance wait; historic tool-validation limits remain.

Client checkpoint `checkpoint/20261112-stable-transition-source`, base/source rollback `de11434aa1b5fe0569f2112f7794c2f3ab571234`, PR202. Version0.4.8.1112/channel stable; preserves verified client update product8d0abc93 and complete invoice/OFD/report/payslip/display features. Runtime pending this source; old accepted0.4.7.1111/source7f2d94f8/manifestcdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25 remains unchanged. Next: fixed-source main/launcher build, actual HTTPS verification, independently checked new complete package with stable feed, Setup/ZIP. No same-version replacement, old artifacts retained; no new process rule.

## 2026-11-12 用户确认后台页面显示验收通过

用户在得知本地只有临时测试留下的静态预览、正式后台尚未部署后，明确表示“可以后台页面显示验收通过”。据此登记为用户对后台页面显示的验收通过；此前截图乱码/样式异常和自动工具验证未完成的记录保留，不改写为工具测试通过，也不推断完成真实后台上传/发布/下载或生产验收。当前验收决定取代下方历史“等待用户显示验收”的状态，技术证据范围仍按原记录。

文档检查点 `checkpoint/20261112-update-admin-user-accepted`，base/文档回退 `a305539f384ebc64c0ca2cc2070b53213f10e7be`；客户端产品8d0abc93/PR202、后台PR145 remote3f7b0274dce3753f58c53ddfa9d8cf1d67769191不变。运行包仍0.4.7.1111/source7f2d94f8，完整包manifestcdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25。仅登记，不重新构建、部署、合并、配置更新源或改动旧包。下一步按已准备的部署方案核对集成版本并取得具体上线授权；上线后核验HTTPS，再升版生成一次手动安装的过渡包。无新增流程规则。

## 2026-11-12 Update client built and backend protocol integrated; publication not live

Verification/document checkpoint `checkpoint/20261112-desktop-update-client-verified`, base/document rollback `8d0abc931bfc6c64ea3fd5dc95653963f6f01d04`, [PR202](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/202) Draft stacked on accepted PR201. Product remains8d0abc93; runtime still accepted0.4.7.1111/source7f2d94f8/manifestcdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25. No feed configured, replacement package, deployment or merge.

Fixed-source44 protocol assertions/workflow11/236links12anchors passed. Complete HTTPS account-client Release build and final incremental exit0, EXE9c1510bc73e736f6a74d9352c32e7bd484e8764d6f387e44ac612c4f83ce3959 build-only. Two-axis client reviews0/0. Actual Qt parser accepts independently generated backend JSON fixture; isolated backend113 tests and204/withdrawn-download404 receipt read by coordinator. Source CI43142963686 failed; not passed. [Evidence and limits](desktop-update-publishing-20261112.md).

Backend page visual acceptance incomplete: first preview lost charset; corrected preview has style/rendering abnormalities. Automatic approval blocked browser screenshot startup; official browser host unavailable. Do not claim deploy-ready or silently bypass. Next: complete backend fixed PR/deployment plan and restore supported visual validation; then review real deployment preserving payroll, verify HTTPS, and create a higher-version transition installer. All prior packages/evidence retained, no new process rule.

## 2026-11-12 Desktop update publication client contract candidate

[Issue143](https://github.com/jmgim6276-arch/caishui-suiyue/issues/143) tracks user-approved backend upload/draft/manual publish and client notifications; backend [Issue144](https://github.com/jmgim6276-arch/caishui-suiyue/issues/144) is independent from blocked PR142. Source base/rollback6bbf5f8a957a906555b1c5d0359504edb1b6433a, checkpoint `checkpoint/20261112-desktop-update-client-source`, dependent on PR201. [Frozen protocol and transition](desktop-update-publishing-20261112.md). Client accepts204/no publication, clears old offers for withdrawal/errors, rechecks before presenting a cached download offer and requests uncached metadata. Anonymous/browser-download boundary retained; no forced or silent installation.

Protocol44 assertions passed before final no-cache/fixture-driver addition; final rerun/full build and backend fixture compatibility pending. Initial script-policy and incorrect test-target runner errors retained, not product passes. Runtime remains accepted0.4.7.1111/source7f2d94f8c2ed3497b58a71f517a51d0a53abc287, manifestcdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25; no new package, version reuse or feed mutation. Empty-feed users need one transition installer after real HTTPS deployment verification. Backend deployment must preserve current production payroll tree; no deployment/mail/main merge here. Next: fixed-source build/test, backend protocol integration, then concrete deployment review. No new workflow rule.

## 2026-11-12 User accepted complete 0.4.7.1111 on a real computer

User explicitly confirmed “当前版实机验收完成” for delivered0.4.7.1111, then agreed to backend upload/draft/manual publication and client update notification. Register user acceptance without inferring a complete150%/300%/IME/install/uninstall matrix. Source7f2d94f8c2ed3497b58a71f517a51d0a53abc287 and all package/Setup/ZIP hashes below remain unchanged; no rebuild, merge or production publication here. Documentation checkpoint `checkpoint/20261112-complete-display-user-accepted`, base/document rollback `fa5f200e15eda0d48d587901230b9da526bc6b33`, same PR201. Existing CI failure remains separate from acceptance.

New update workflow is a separate task. Read-only audit confirmed this package's program/desktop-update.json has an empty feedUrl; existing ManualUpdates supports anonymous same-origin HTTPS schema1 metadata, startup checking and user-triggered browser download. Backend publication cannot reach these empty-feed installations automatically: users need one manually installed transition version before later notifications. Backend owner confirmed existing content publishing is not EXE publishing. Next: implement/test independent backend draft/publish/withdraw and transition-client configuration; preserve current accepted package and all old artifacts.

## 2026-11-11 Complete customer display/OFD package delivered 0.4.7.1111

Documentation/recipe checkpoint `checkpoint/20261111-complete-display-delivery`, base/document rollback `7f2d94f8c2ed3497b58a71f517a51d0a53abc287`; product remains that source. [PR201](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/201) Draft to main. New complete package `Caishui_20261111_complete_display_01`,6399files, manifest `cdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25`, EXE `411137f98fd13a7d9ae5f7068b895ac19a8c0efb2befd514b893029579241358`. Unlike old1111, this includes accepted new invoice/OFD with607 fixed dependencies, current report/payslip and automatic system DPI/maximized typography. Normal/restore keeps baseline, no manual zoom. Full identities and [delivery evidence](complete-display-delivery-20261111.md).

Desktop `C:/Users/22865/Desktop/Caishui-0.4.7.1111` contains customer Setup312312224bytes SHA256 `293f54864917b6f5c92805770f8611685c1ce31249aa517f1f6353991c0fab65` and ZIP386665814bytes SHA256 `f80702f8da31f65ad4872958ea5c92338d8d861c9785034503cd59eb6e02c42f`. NSIS exit0, PE version and payload verified, ZIP6400members verified. Runtime pre/post6399 and final no-extra passed; health0/wrong-version21, payroll worker15/panel39, invoice22+22, readers18, coordinator system6/product6 passed. Product tests use candidate objects, eight maximize/restore cycles without drift; simulated150%/300% are not real OS/customer4K acceptance. Initial external probe-link path failure retained and driver corrected without product changes. Workflow11 passed. No new screenshots or SMTP.

Actual install/uninstall, clean Windows, real4K/150%/300% and IME remain unverified; existing D:/0.4.6.1111 preserved. Source CI43019553054 failed without steps, never green; final documentation head checked separately. Backend deployed daily service unchanged; PR142 first regression failure remains unresolved. Rollback whole old daily02/source430eb49; old packages/workspaces retained. Next: customer tests this exact new Setup on real displays; PR remains draft and no automatic-update publication or main merge performed. No new workflow rule.

## 2026-11-11 Complete display and OFD customer candidate 0.4.7.1111

Checkpoint `checkpoint/20261111-complete-display-source`; base/source rollback `82323665dc80ee725ab12ab2d4ed6950c8568bec`. User requested a genuinely complete invoice/OFD installer and repair for small text on another 3840x2160 Windows100% computer, then automatic adaptation (no manual zoom) and enlarged readable UI on maximize, prioritizing system150%/300%. Integrates display product `155e4f4346339d5863839796ca56ad5e705ca89b` over the accepted main invoice/OFD source. Runtime pending this checkpoint; old1111 remains unchanged and still lacks new OFD.

Display strategy uses native system DPI once and bounded main-window readability separately; normal/restore retain baseline, maximize scales supported interface fonts/styles/cards without changing exported report/Excel/PPT typography. No user zoom menu. Reliable native screen maps disable Qt5.9 automatic density to avoid multiplying twice; failed verification has a visible warning, not a falsely claimed fallback. See [implementation and limits](desktop-system-display-20261111.md). Owner final build07 passed; system matrix6 and product matrix6 passed (injected DPI/large-logical-workspace cases labelled simulation). Actual customer4K/system150/300/real IME remain unverified. Initial probe-induced native-child drift, missing-DLL runner failure and earlier font-restore failures retained. Original whole-client proxy approach rejected, not shipped. Late private explicit fonts/document content are not claimed to uniformly follow main-window readability.

Complete assembly will preserve daily02 parent manifest434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7 and add607 allowlisted invoice dependencies from accepted portrait02 donor manifest87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76. Components list23ad5176ec1b93b3f64a58e7c82e5ef977e64d036e491bd0269d694d38b56293. Rebuild main, launcher and invoice worker; do not replace modern payslip dependencies with an old invoice package. Backend daily service remains independently deployed; PR142 merge regression still unresolved, no new server operation/mail. Next: fixed-source full build, independent combined payload checks/runtime regressions, new Setup+ZIP. Preserve all prior packages/worktrees/evidence; no new workflow rule.

## 2026-11-11 Client main merge completed; backend merge blocked separately

[PR198](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/198) was merged under the user's explicit four-module authorization (including new invoice/OFD). Actual client main merge `e874ff5fe0756d432bd9f7a8fdadbae7f0ae965e`, checkpoint `checkpoint/20261111-main-accepted-four`; former main/rollback `9bd2876d1a47378ca1816c61d9fc931765371662`. Product app tree equals verified integration `2f24f5175940e845d65560f24af823c2560dad8d`; no post-verification product change. PR184/195/178 histories and integrated report/payslip products are included. Keep old branches/worktrees/packages/evidence. This closeout documentation checkpoint is `checkpoint/20261111-main-merge-record`, base/document rollback e874ff5; no new runtime build or package delivery in closeout.

Existing customer 0.4.6.1111 Setup/ZIP still runs source430eb49 and excludes new invoice/OFD. Source main and delivered runtime are intentionally different; do not claim the existing installer contains this main merge. New integrated full package/OFD dependencies and clean-Windows/installer validation remain future work, not silently performed by merging. Account-client full compilation, invoice22+22/payslip39/report25+6/reader18/workflow11 checks below passed on the same product tree; cloud final-head run42983755460 failed, never reported green.

Customer-management cloud [PR142](https://github.com/jmgim6276-arch/caishui-suiyue/pull/142) remains unmerged at a7bba0c5feacf81c33a47c9ca554cf32dff5367f. Cumulative isolated240-test first run231passed/8skips/1failure: expected AUTH command absent in account-revocation test. Later two instrumented full runs232passed/8skips and limited30-case sampling passed, but initial cause was not recovered; no assumption of platform failure and no speculative weakening/fix. Owner stopped uninformative reruns and preserved original logs, diagnosis OPEN. Existing production daily-enabled deployment stays unchanged; no real mail or deployment in this merge stage. Scope review alone is not a passing full regression. External records: payroll-production-20261110/CUMULATIVE-MERGE-AUDIT-20261111.txt and CUMULATIVE-DIAGNOSIS-OPEN-20261111.txt. Next: diagnose a failing sample with phase/child-exit evidence, fix/verify if needed, then complete the already-authorized backend merge. No new user approval is needed for that authorized work; evidence remains the blocker.

## 2026-11-11 Four-module source integration verified, main merge ready

Documentation checkpoint `checkpoint/20261111-accepted-four-verified`, base/document rollback `2f24f5175940e845d65560f24af823c2560dad8d`. Product is that fixed integration source; no new complete runtime package exists. [Main-target PR198](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/198) preserves both PR195 and accepted invoice PR178 histories, including desktop PR184 and necessary report/payslip dependencies. User authorized this merge and explicitly included new invoice/OFD. Existing1111 Setup/ZIP remains unchanged and does not contain new invoice/OFD.

Actual fixed-source verification: formal HTTPS Qt5.9/MinGW business_engine/account_client Release build exit0; invoice ordinary/account Qt22+22 passed with no skips (including cancellation/revocation staging checks); payslip panel39 passed; report batch25 and native choice6 passed; independent invoice readers18 passed including synthetic OFD conversion; workflow11 and documentation233links/12anchors passed. New merge Standards/Spec reviews found0 definite blocking findings, limited to preservation of accepted parent contracts, not a replacement for historical business reviews. No screenshots or SMTP were performed. External logs under `paseo/artifacts/accepted-four-1111`, `accepted-four-payslip-bb36cae0`, and `accepted-four-readers-1111-03`; earlier test-driver failures retained: host311 missing test dependencies, a PowerShell argument quoting failure, and embedded reader missing openpyxl/pdfplumber. Corrected outer reader uses existing primary-runtime Python, inner worker still uses fixed invoice package runtime. Product code/assertions unchanged between these runs. Native tests use old pinned module runtimes as dependencies, not a newly assembled combined package; no new full-package pass claimed.

Customer-management backend PR142 is separate and temporarily blocked: first cumulative isolated240-test run had231passed/8skips/1failure before expected AUTH; subsequent passes do not erase it. Owner diagnosing without production changes. This does not block independently verified client source merge. Source rollback2e42a8b, pre-merge main9bd2876; old branches/packages/evidence and current user installation retained. Next: verify exact PR198 head and merge commit into main under existing authorization, then record actual main identity and continue backend diagnosis. Cloud checks recorded from GitHub without calling unexecuted jobs passed. No new workflow rule.

## 2026-11-11 Authorized four-module main integration (verification in progress)

User explicitly authorized version management, report, customer management and invoice processing in Desktop/合并.txt, then explicitly included the previously deferred new invoice/OFD after checking acceptance. This stage merges source into main only; existing 0.4.6.1111 Setup/ZIP remain unchanged and do not contain new invoice/OFD. No production deployment, new SMTP or cleanup is implied.

Integration starts at PR195 `2e42a8b77fe1519a0ced5732ee379baa1c2e867e`, containing accepted desktop PR184 `ef561eb3199b870ccf4cfa840bd31b738367db06`, report product `a13096cb0230900a3a59e901385cadf015e02f6e` (PR189 acceptance66ebe0b), and payslip PR196/197. Main before integration `9bd2876d1a47378ca1816c61d9fc931765371662`. Merge parent invoice PR178 acceptance `bfdbca0e6febf43309b662ab138e798495f284af`, product `e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31`, includes OFD exit-confirmation fixes and its accepted dependency chain. Product code merged without conflicts; PRODUCT/current-version documentation reconciled retaining both histories.

Intended checkpoint `checkpoint/20261111-accepted-four-integration`. Source/runtime pending this checkpoint; old delivered runtime remains430eb49/complete02 manifest434c1d35 (full identity below). Source rollback2e42a8b; prior main9bd2876 retained. New integrated runtime is not represented by an existing package. Backend customer-management PR142 `a7bba0c5feacf81c33a47c9ca554cf32dff5367f` is a separate repository/main merge with separate evidence. Next: fixed integration regressions, main-target PR and authorized merge; actual cloud failures/untested boundaries retained, no new workflow rule.


## 2026-11-11 Unified 0.4.6.1111 Setup and ZIP delivered

Documentation checkpoint `checkpoint/20261111-unified-daily-delivery`; base/document rollback `430eb49d3fdc9dd67932c6211c5489989d93fa1e`, runtime remains that product. [Delivery identities, validation and limitations](unified-daily-delivery-20261111.md). Complete02 manifest `434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7`, 5792 files/noextras. Main EXE `632f8397eb97210cfa513c7c7aea9e92182ea16d842a783ef84086e9913d1357`. Desktop `C:/Users/22865/Desktop/Caishui-0.4.6.1111` contains customer-named Setup (255737622bytes, SHA d16283f8c9bbcd05215780a25ea845c9ea5f4904c82ce3f647867443e33f7323), ZIP (325642137bytes, SHA 3af3d9f9adf54ad71a4f4266212759d6aa6cc18b6781579e2d7d00a0924cdac9) and instructions.

Actual new build0, root/main health0, wrong version21, worker15, integrated panel39/0skip, complete-package postcheck5792, ZIP5793 all hashes and NSIS compiler/payload checks passed. Pre-runtime assembly and client independent checks passed. Actual install/uninstall/clean Windows NOT RUN, existing installation untouched. Corrected stale inherited distribution text by rejecting initial01 and stopping only own incomplete installer; all rejected artifacts preserved. No extra SMTP or new images. Backend daily-enabled and independent normal-client status ready; six original user-confirmed emails unchanged. Source CI42953621690/job130303447024 did not execute, not green; documentation CI checked separately. PR195 still Draft and stacked on desktop dependency, not main. Next: user acceptance and separately authorized main-bound dependency review. Old packages retained; no new workflow rule.

## 2026-11-11 Unified customer handoff candidate 0.4.6.1111

Checkpoint `checkpoint/20261111-unified-daily-source`; base/source rollback `5608a088efec1c6e998b5d256e3e14ebb424c2ec`. Runtime pending this checkpoint. User expanded scope to daily payroll sending and a complete customer Setup/ZIP, relayed by module owner; prepare a reviewable PR, do not merge main or publish an automatic-update channel. Existing 0.4.5.1110 package remains unchanged.

Integrates only panel and panel tests from product `24c6274f86e3feda9fea9498421658bca67e0548`, [PR197](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/197), evidence head `fcd46ed9b3a9ad623a255ce752bc283bfae2d747`. Visible send-state explanation and read-only refresh preserve imported rows, column selection and templates; sending authorization is unchanged. Module panel39 passed. Coordinator's independent Standards and narrowly scoped new-UI Spec reviews found no definite findings; neither replaces historical business Spec limitations. Two fixed anonymous images (cumulative24) passed author/reused-reviewer and coordinator pixel inspection; no new screenshots in integration. Source CI42952265675/job130299072837 failed without steps, not passed.

Backend owner reports [PR142](https://github.com/jmgim6276-arch/caishui-suiyue/pull/142) production `a7bba0c5feacf81c33a47c9ca554cf32dff5367f`, approved/send true, probe false, bounded dispatcher and health timers active. Daily policy: 1000 items, 1MiB/file, 100MiB/batch, expanded4MiB/100entries, upload1800s, content7days, idempotency90days, global interval10s, claim120s. Two empty scheduled ticks and health passed; existing six accepted receipts unchanged. Coordinator read owner `daily-activation-20261111.json` and client `daily-independent-ready-60692681.json` under external payroll-production-20261110 artifacts: normal AccountClient/service status available/canSend true, public GET checks passed, no submission/extra email. This is not production EXE manual end-to-end acceptance. Owner retains exclusive production writes and shutdown/source rollback records. Backend Linux140 passed/2 skipped, stop7 passed; cloud jobs did not execute.

Includes previously integrated desktop/report/payslip; new invoice/OFD remains excluded. Next: rebuild formal HTTPS main executable and launcher, verify new complete payload before/after runtime checks, create versioned ZIP/Setup and disclose actual installer verification. Preserve every previous package, failure and evidence; no new workflow rule.

## 2026-11-11 工资条邮件发送部分用户验收通过

文档检查点 `checkpoint/20261111-payslip-mail-partial-accepted`，base/文档回退 `a3005f3e0d55b71e8c03206e27e8040251135bf9`，仍属[PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195)/[Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。本阶段只登记验收，产品源码仍 `34712edb6584168c0580f47d9e1a4daa96df7d31`，0.4.5.1110包/ZIP/Setup身份沿下条不变，无重编、重测、补发或新截图。

工资条Agent会话01a162ad-1517-7df3-bf4f-2f8cf51aa973转达用户11/11确认：两个邮箱各收到3封，并确认工资条邮件发送项目部分验收通过。用户收件确认与服务器SMTP接受回执分列；不推断用户逐格检查附件或完成安装器验收。协调此前只读核实际脱敏凭证 `C:/Users/22865/Documents/paseo/artifacts/payroll-production-20261110/six-final-redacted-20261111.json`：三轮各accepted2，consumed/Attempt总6，未补发，空displayName成功。此流程使用正常客户端服务辅助器，不是生产EXE手点全流程。

测试收尾已证实policy原字节恢复approved/probe/send=false，临时Grant禁用，lease idle、无SMTP子进程、窗口inactive/MainPID0，web active。该验收不表示常态发送已开放。用户新规则“发送资格与账号使用权限一致、无需独立开通”另阶段处理中，灰按钮原因提示亦待后续固定源码/验证；不可用本次部分验收覆盖其未完成状态。历史Spec/视觉角色/CI/安装器未验限制保留，不合main、不清理、不扩大发信授权。下一步完成已授权的统一资格及状态提示技术收尾，无需用户重复提供邮箱资料。无新增流程规则。

## 2026-11-10 Unified 0.4.5.1110 reference UI test delivery

Documentation checkpoint `checkpoint/20261110-unified-reference-delivery`; base/document rollback `34712edb6584168c0580f47d9e1a4daa96df7d31`. Product remains that source/checkpoint/20261110-unified-payslip-reference-source; this stage only archives recipe and actual delivery. [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195), not main-merged.

Current complete candidate `Caishui_20261110_unified_reference_01`, 5792files, manifest `66c15cf0df141dd19b35601812c62a7950fe0b7d1354817b47e15c0a9a41d393`, EXE `2e4e930ef5ea8615ff061914ca114fc60aaa901aa92296cd1cd93b810dcbcbf7`. Desktop `C:/Users/22865/Desktop/Caishui-Test-0.4.5.1110` has ZIP/Setup/instructions/local shortcut. [Complete identities and evidence](unified-reference-delivery-20261110.md). Formal HTTPS build/root launcher rebuilt; before/after5792 and no-extra checks passed, root/main health0 and wrong-version21, integrated native panel36/package Python worker15 passed. ZIP all members+manifest verified; Setup compiler and payload verification passed, actual install/uninstall not run.

Only user-approved payslip reference UI changes are new: simplified controls, one display/attachment column selection, exact empty display name, original XLS/empty-sheet handling. Other modules retain0.4.4.1110, with new invoice/OFD still excluded. This is not every outstanding agent project. Module visual-role/execution gaps, original service timing failure, strict Check input clearing and business Spec refusal remain documented. Source CI42816651739/job129831315368 failure/no steps or logs; doc head checked separately, no cloud pass claim.

Six controlled real sends are a separate backend/client operation, not initiated or validated by this package. No normal-customer sending or inbox-receipt claim. All old packages/ZIP/installers retained; full rollback0.4.4.1110 complete02/source d77f2a8/manifest6ad858… remains. Next: user tests the new fixed UI, separately finish controlled sending evidence. No cleanup, main merge or new workflow rule.

## 2026-11-10 Payslip reference UI unified candidate 0.4.5.1110

Checkpoint `checkpoint/20261110-unified-payslip-reference-source`; base/source rollback `74d6257184a5aec0d88497fa3b04441568ccc2c6`. Integrates only the six private payslip product files and four tests from product `58133f20c85b851462a224c2fa16abfc87f197b7`, documented at `44e67d5523ab31c3942d958d6e9d7a53f15fecc6` / [PR196](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/196). User approved the simplified screenshot-led UI, one shared display/attachment column selection, unchanged XLS import and optional empty display name. No new invoice/OFD or unrelated pending module is added.

Version becomes 0.4.5.1110; runtime pending this source checkpoint. Existing 0.4.4.1110 complete02, ZIP and installer remain unchanged and usable within their documented limits. The new version needs its own main/launcher build and complete-package checks, not inherited passes.

Module-owner evidence: panel36/worker15/wire12/service20; initial service timing failure and unchanged rerun passes retained. Original XLS two employees and six attachments checked separately from anonymous screenshot fixture. Four new images total22; author and a reused non-fresh, non-original reviewer resolved two text/cropping findings, limited to depicted states. Initial capture executor rebuilt helper but bytes stayed equal; second capture-only flow has package pre/post but did not perform the later requested outer expected-plan assertion. Those limits remain; no retroactive strict-flow or business Spec pass. Source58133 CI42815030029 failure, no steps/logs404. Final backend empty-name compatibility and six-attempt guard are separately owned, no real delivery implied.

Next: compile this fixed source for formal HTTPS, verify new complete package and generate versioned ZIP/Setup, preserve all previous evidence. Six real sends await the separate explicit execution gate and are not triggered by packaging. No new workflow rule.

## 2026-11-10 Unified 0.4.4.1110 test ZIP and Setup delivered

Documentation checkpoint `checkpoint/20261110-unified-test-delivery`, base/document rollback `d77f2a893cc3be9cf738193d44806ab34943737c`. Runtime verified within the stated scope: that same product source, new complete `Caishui_20261110_unified_test_02`, 5792 files, manifest `6ad8582e8d837ccac5fb5862b694ec149a6b19a460bf88482a7e9eb116ddde0d`, EXE `160bafd5f7f828b7c7f453c3e1fa49a2f8362dd1211f04c17ec9fb25b0ce8df8`. [PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195) remains Draft, not merged.

Desktop `C:/Users/22865/Desktop/Caishui-Test-0.4.4.1110` contains the complete ZIP and Setup.exe, instructions and a local test shortcut. Both deliver the same pinned payload. Detailed identities, actual checks, preserved failed attempts and limits are in [delivery record](unified-test-delivery-20261110.md). Complete-package pre/post5792 passed, launcher/main health0 and wrong-version21; package worker13, integrated panel34/report choice6/cache7, earlier report25/boundary6/workflow11 passed. ZIP all-file and manifest verification passed; installer compiled and payload recheck passed, but actual installation/uninstallation and clean-Windows testing were not run.

This supplies the requested software test package with report improvements and payslip import/preview/export over the formal HTTPS account service. New invoice/OFD is excluded. Real mail sending is still not enabled/validated; customers do not configure SMTP. Prior Spec refusal, strict Check input clearing, CI failure without steps, and other-PC/whole-report limits remain. Initial runner failures and cache-contaminated candidate01/first ZIP are retained; clean02 uses the exact unchanged manifest and fixed bytes. Old packages and production rollback evidence remain. Next: user testing of this fixed delivery and separate server-side email readiness. No new workflow rule.

## 2026-11-10 Unified test package 0.4.4.1110 build in progress

Checkpoint `checkpoint/20261110-unified-test-version`, base/document rollback `92d28590d25cada7bef1ab87db8c801232cbe102`, product integration `4270a97f351f120bccc3e00c5507642d2aeac3ef`. Only the single product version changes to 0.4.4.1110. A new production HTTPS executable and native launcher must be rebuilt; no old binary is renamed. Runtime pending: this checkpoint. PR195 remains Draft.

The user requested a runnable unified package and EXE for others to test. This delivery preserves old invoice features and excludes the deferred OFD chain, so the optional newer invoice choice does not block report and payslip testing. It includes the accepted desktop baseline, report a13096c and customer payslip 8f34189. SMTP/operator configuration stays server-side; this package does not contain local-backend scripts, credentials or admin accounts. Mail sending is currently disabled server-side and is not part of the ready-to-test claim.

Next: build from this fixed source, assemble a new complete directory from pinned 5570-file parent and 221 payslip dependency files, verify independently before/after runtime checks, create ZIP and Setup. Keep all previous packages and installers. Backend deployment and validation details below still apply. This entry is not a delivery or test pass.

## 2026-11-10 Production payroll module deployed; client package still pending

Documentation checkpoint: `checkpoint/20261110-unified-backend-status`. Base/document rollback: `4270a97f351f120bccc3e00c5507642d2aeac3ef`; product source remains that same commit, with no rebuild or package delivery in this documentation stage. [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195) remains the unified candidate.

The backend owner completed the authorized module deployment to the existing https://scm.uf-tree.com service: remote source `43ad48661b897c051b9962824b4863c6a67e8eae`, local `a705288821f39e764312d2ca25f5d089f7f6b95b`, tree `0363aa6216817f7e5595cf71b44e144c9407a12f`. Owner reports migrations 0001-0006 complete, approved/probe/send false, worker/timer not enabled, and Grant/SenderRevision/Batch/Attempt all empty. Production rollback evidence is retained by the owner at `/root/scm-payroll-backup-20261110`; this is not a client package path.

Coordinator independently checked public HTTPS with normal TLS validation: health 200/status ok and anonymous payroll status 401. The client agent additionally verified old anonymous session 401, admin login 200, and both payroll admin entrances redirecting anonymous users (six checks total), with receipt `C:/Users/22865/Documents/paseo/artifacts/payslip-scm-module-20261110/after-235be47776.json`. Its first TLS timeout/SSH disconnect and successful unchanged retry are preserved separately. Anonymous endpoint checks do not prove authenticated customer use or email delivery.

The earlier production 404 record below is historical. Real SMTP verification, controlled delivery, operator configuration, quotas and customer grant decisions remain pending; no sending is enabled. Backend final Linux evidence is 225 total: 223 passed and two Windows-only skips, not 225 passed. Client Spec/hosted CI limitations are not erased by backend deployment. Full ZIP and installer remain unbuilt; old packages are unchanged. Next: finish fixed client integration runtime verification and packaging, resolve pending invoice scope, and obtain the backend owner's final deployment receipt. No new workflow rule.

## 2026-11-10 Unified test integration preflight (not delivered)

Checkpoint: `checkpoint/20261110-unified-preflight`. Base and source rollback: `ef561eb3199b870ccf4cfa840bd31b738367db06`. This isolated integration combines report source `a13096cb0230900a3a59e901385cadf015e02f6e` with payslip source `8f341898556370ca232fef8ca8fb41034875f22d` ([PR194](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/194)), preserving the desktop baseline. Tasks: [Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125), [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126).

Runtime pending: `checkpoint/20261110-unified-preflight`. The complete rollback package remains `Caishui_20261106_window_assets_01`, source f2f1714850ebefc38d116ca4663088e8a36e5c38, manifest 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9. No existing package or desktop entry was changed.

Actual integration checks: clean patch application and diff check; production HTTPS `business_engine account_client` compilation exit 0, Qt5.9/MinGW5.3 i686 Release, no local rehearsal. Internal EXE SHA256 7069383c7f040cb8e056f9d5cf950372e036fdce58d6f0f4be23577c1c450e52. Version remains 0.4.3.1107 for this internal preflight only, not a new delivery. Report batch tests 25 passed; account request boundary 6 passed; workflow tests 11 passed; document links passed. Build evidence: C:/Users/22865/Documents/paseo/artifacts/unified-test-20261110-build-preflight.log. Module-owner tests are separate from these integration checks.

Invoice choice remains pending: the accepted new invoice chain contains OFD; the user previously deferred OFD. This preflight retains the old invoice feature set, except the report's shared sheet-selection policy. No new invoice/OFD chain was applied. Production https://scm.uf-tree.com is healthy but payroll status returns 404; deployment, quotas, grants and controlled real SMTP acceptance remain pending. The local Windows backend is not a customer dependency. Prior client Spec review rejection remains unresolved and was not retried or replaced. Hosted CI has not passed by inference from local checks.

Next: resolve invoice scope, verify the assembled native/report/runtime paths, assign the delivery version, rebuild launcher and full package, and produce the ZIP plus installer with independent pre/post identity checks. Production deployment and real sending require their concrete authorized steps. No main merge, production mutation, distribution or cleanup occurred. No new workflow rule was introduced.

## 2026-11-08 窗口显示优化0.4.3.1107用户核验通过

用户在本会话回复“核验通过”，登记0.4.3.1107的本轮窗口显示需求通过：最大化时智能算税24卡保持原100%大小/四列、不拉长；合同下载可见封面随窗口等比放大。凭证见[用户核验记录](evidence/window-assets-20261106/user-acceptance.json)。本次仅记录该使用范围的用户确认，Setup实际安装/卸载仍BLOCKED / NOT RUN（0项），真实混合DPI跨屏、Office/WPS及全业务不由简短答复推定通过；合并/发行/其他独立候选或统一包整合另按已核定范围处理。

验收文档检查点checkpoint/20261108-window-assets-accepted，base/文档回退8e9f78c9ffec4f89673a1fd515e3f2ac13f74999/checkpoint/20261106-window-assets-delivery；产品源码仍f2f1714850ebefc38d116ca4663088e8a36e5c38，Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38。关联Issue123/PR184，目标仍codex/desktop-density-20261106（PR180）。完整包Caishui_20261106_window_assets_01/5570项，manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9，程序b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b，根d9a755320183a473bc27f628e64867b0fd3c4c06c4d977d5bd1edeb567c6d383，ZIP6b887344b8babe71984bb00f049ab03e2341dbc4ff495b1b1f397c538693b0ea和Setupf18977a32a2df8063ccc449fa268e5e1bdacee49817a71f1502ae57d2b5d1c7f均未重建/修改；本轮仅复核上述固定身份，未新增运行测试或UI图。既有累计9图和所有失败证据保留。

本条覆盖下方1107“用户待验”状态；下条保留交付时快照。源f2f CI42200538485、交付文档8e9 CI42203247433 success均属历史固定head，新核验文档head/remote tag/PR/CI在本阶段交接核对。下一步由协调将该已验UI来源登记到后续明确范围的整合记录；独立1107与旧统一业务包继续保留，不自动纳入新票据/工资条/报告候选或发布更新频道。

## 2026-11-06 最大化图标/合同封面独立候选0.4.3.1107（完整包与限定视觉验证通过，用户待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/[Draft PR184](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/184)，依赖PR180/codex/desktop-density-20261106。交付文档checkpoint/20261106-window-assets-delivery，base源码f2f1714850ebefc38d116ca4663088e8a36e5c38/checkpoint/20261106-window-assets-source；Runtime verified:f2f1714850ebefc38d116ca4663088e8a36e5c38，限完整包/根EXE健康/本轮Qt fixture。文档不重建产品。此次只固定24算税卡200×76（198×74原画+边框）四列居中，以及合同可见列表封面等比放大、保留标题与小窗滚动/页码选择；沿用已验1106固定100%初始化，不混入其他模块。

包Caishui_20261106_window_assets_01，5570项，manifest 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9，程序b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b，根入口d9a755320183a473bc27f628e64867b0fd3c4c06c4d977d5bd1edeb567c6d383。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client/既有生产HTTPS；library/workers/PPT继承固定1106资源基线ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa。包前/health0后/采图后5570P，协调独立前后5570P。原生3组/模拟18组/资料16P0图/九静态11流程通过；源两轴无确定finding，源CI42200538485 success。

固定计划aa66d4e13bd5af9ec2c629f99932ace58736c768dd0799fbcd396355a713cffd经协调核准；新包真实library四态各一图4/4完成、实施方original逐张查看，新helper02单列身份，fresh视觉ship/四帧无material finding；fresh documenter判定为既有界面的局部扩展，不改全局设计，已完成采前pending状态归档。累计旧误采5（保留未查看/不当验收）+核准4=9，无重拍；私有runner证明16P/0新增图，不改历史/全局规则。桌面财税专家测试版_0.4.3.1107_窗口显示优化含ZIP/Setup/说明/版本记录；ZIP325066803字节/SHA6b887344b8babe71984bb00f049ab03e2341dbc4ff495b1b1f397c538693b0ea，5571条目CRC/全SHA通过；Setup255288741字节/SHAf18977a32a2df8063ccc449fa268e5e1bdacee49817a71f1502ae57d2b5d1c7f，构建与负载校验通过、复制同hash。

**本轮Setup实际安装/卸载BLOCKED / NOT RUN（0项）**，已有D盘1105登记且无可用隔离环境；只读核对，未执行安装/卸载或更改用户环境。NotSigned；用户新需求验收、真实Windows缩放/混合DPI、Office/WPS未进行。下一步核对最终远端tag/head/CI，用户用免安装包复测；不合main或发布更新频道。回退源4a6cb4c603862fdee7a377a5aff421419443aca2/完整已验1106包ba8c9a5f…0beaa，保留所有旧产物与安装。详见[任务记录](window-assets-20261106.md)和[固定交付凭证](evidence/window-assets-20261106/final-delivery.json)。

## 2026-11-06 固定100%显示0.4.3.1106用户验收通过

用户在本会话回复“ok，验收通过”，确认本轮固定100%文字/图标大小、智能算税四列的150%使用场景通过。凭证见[用户验收记录](evidence/desktop-density-20261106/user-acceptance.json)。本次只记录此显示验收，不将简短确认扩大为新Setup安装/卸载、实际混合DPI拖动、Office/WPS、全部业务、合并或发行授权。

检查点checkpoint/20261106-desktop-density-accepted，base/文档回退53d225a61d7a63fa34f462a8148015a9b830bdd3；关联PR180/Issue123，产品源仍a6749656d5935a85cc26c578090e84744f718417，0.4.3.1106，Runtime unchanged:a6749656d5935a85cc26c578090e84744f718417。完整包manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa/5570项、程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd、根入口eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884、ZIP674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063及Setup fcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa均未重建/修改；本轮未新增捕获或运行测试。

实际Setup11项仍BLOCKED / NOT RUN（0项），其他未验范围和旧版保留同下条。PR180仍按其依赖链交协调处理，无main合并或更新渠道发布。本条覆盖下方“用户原150%待复测/待反馈”状态；下条为交付时验证快照。下一步由协调将此显示已验版本纳入后续统一测试包的固定来源，具体整合范围另登记；当前53d225a的CI42185523829 success仅属于该head，新验收文档head及远端tag/PR/CI交接另核。

## 2026-11-06 固定100%显示候选0.4.3.1106交付

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/[Draft PR180](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/180)叠PR176并依赖PR174。用户明确选择整个程序文字/图标保持100%大小、智能算税固定四列，Windows150%/200%设置不变。交付文档检查点checkpoint/20261106-desktop-density-delivery，base/文档回退656b0d55114490855e96afd722a4aaf18fa21bab；产品/fixture/packager源均a6749656d5935a85cc26c578090e84744f718417，验证工具656b0d5；后续提交不重建产品。

Runtime verified:a6749656d5935a85cc26c578090e84744f718417（限定免安装包完整性、根EXE健康和本轮Qt fixture/可达验证；新Setup实际安装未验）。包Caishui_20261106_desktop_density_01，5570项，manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa，程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd，根入口eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，既有生产HTTPS配置；资料/library/workers/PPT运行时继承0.4.3.1105并逐项匹配固定基线。完整包前、健康/ZIP后及采图后5570项通过，协调方独立前后亦5570通过；旧0.4.3.1105源包5570后验通过。

桌面C:/Users/22865/Desktop/财税专家测试版_0.4.3.1106_固定100显示提供完整ZIP、Setup、测试说明、SHA256和版本记录。ZIP325333545字节/SHA674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063，5571条目CRC/全SHA通过，建议先免安装在原150%电脑对比。Setup255285707字节/SHAfcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa已构建并校验；**本轮新Setup实际安装/卸载11项BLOCKED / NOT RUN（0项）**：本机已有用户旧版且未发现可用隔离设施。真实guard在安装前拒绝，稳定/目标键、四个快捷方式及旧D盘两EXE哈希前后相同；未切换安装、恢复用户登记、关进程或启用系统功能。旧版历史Setup11项不能代本轮，安装器NotSigned。

生产编译exit0；生产对象密度18项、综合可达18组（登录/报告/工资/过大弹窗/小工作区）通过，9静态/11流程/5拒绝guard测试通过。六图按计划5c8119444f64e224a9fec3b871dbc8ab639f4fb35754a7d604e9a15da97dc988一次完成6/6、无重拍；实施方和fresh视觉终审逐图查看，ship，无本轮material finding。三个1248×828智能算税fixture在继承因子1/1.5/2、生效DPR1时输出同SHA794f874d39012c0b55130814abecadec62910ef65adbd6907b9133b4a129dcf0，四列/24类及文字图标一致；不是用户真实Windows150%或登录/跨屏实测。详见[最终记录](desktop-density-20261106.md)与[固定凭证](evidence/desktop-density-20261106/final-delivery.json)。

产品两轴无确定finding；5c9未运行的旧安装恢复模式因并发交错被否决，已删除路径，656拒绝已有键模式两轴通过，不宣称CAS被修好。a674 CI42175974587、656 CI42183593557 success各自归属明确，最终文档head/远端tag/PR及其CI另在交接核对。用户原150%电脑、真实混合DPI拖动和Office/WPS仍待实测；未改业务算法/鉴权/报告内容/OFD，不含其他独立模块候选，无main合并或正式更新渠道发布。下一步按测试说明用免安装包复测100%大小与四列，再在隔离环境补Setup测试。整体源码回退040e791，完整运行回退保留0.4.3.1105/cb3/e8e754；旧D安装、原包与所有失败证据保留，下方阶段状态均由本条覆盖。

## 2026-11-06 安装验证收窄为拒绝已有安装（产品源未变）

检查点checkpoint/20261106-installer-isolation-guard，base/文档回退5c9ee8403254a0cf1fac00364e28e74926521a0e；产品运行源仍a6749656d5935a85cc26c578090e84744f718417，app/EXE/5570项完整候选身份不变。两轴发现5c9旧版保留模式不能保护所有并发交错：卸载可能先删外部额外值，再将空键误当己方删除；读快照后Delete/Create或快捷方式恢复也非原子，12项受控测试未覆盖该交错。该模式从未实际执行，现已移除，不再尝试恢复用户稳定安装键。5c9与其测试结果留作历史失败设计，不宣称旧版恢复已实测通过。

实际Setup执行器恢复refusal-only，且任何已存在稳定键或目标版本键（含空键/未知值）均在安装和证据目录创建前拒绝，5项guard正反例通过。只读探查未发现可用WindowsSandbox、Get-VM、VMware/VirtualBox命令；未创建系统用户、启用功能或关闭其他进程。新Setup实际11项受已有安装/缺少可用隔离设施限制，记为未运行，旧版历史11项不能代本轮。保留源包5570前后、实际根EXE健康0及ZIP5571 CRC/全哈希证据。

下一步定向复核本安全收窄工具，六图按本机Qt fixture固定密度范围单独核准并复核，交用户用原150%电脑复测；Setup本机实装缺口明确披露。当前0新图，原计划5c8119及所有固定输入不变；旧D盘安装、旧包及其他进程未被改动。Runtime pending:checkpoint/20261106-desktop-density-source，无main合并或渠道发布。下条为已撤销、未执行的旧版恢复工具阶段。

## 2026-11-06 安装验证的旧版恢复工具（产品源未变）

检查点checkpoint/20261106-installer-preserve-verifier，base/文档回退a6749656d5935a85cc26c578090e84744f718417，PR180叠PR176。产品源仍a674965，0.4.3.1106；完整5570项候选manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa，程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd，根启动器eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884。5570项前验、真实根入口精简环境health0及ZIP/health后5570后验通过；Setup fcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa/255285707字节，ZIP674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063/325333545字节，5571条目CRC及哈希通过。

真实Setup验证默认guard发现用户已有D:/Drivers/应用下载/0.4.3.1105而在变更前停止，未安装或修改现有文件/登记。另有独立票据候选进程在运行，不关闭也不操作。协调允许测试工具扩展显式旧版保留模式，先固定送审再执行：新版本登记必须不存在、固定旧路径/版本/EXE/根入口哈希；测试前保存全部原类型注册值、目录元数据及快捷方式字节/目标/存在性；仅在新测试根安装。finally恢复必须符合本测试写入状态或已确认由本测试卸载删除的状态，遇并发变化保留并报错，不强制覆盖，也不宣称抵御进程被杀。12项恢复正反例通过；实际保留模式尚待独立复核后执行，不能记作新Setup11项已通过。

当前0新图；六态无图预检通过，固定计划SHA5c8119444f64e224a9fec3b871dbc8ab639f4fb35754a7d604e9a15da97dc988含194项输入与12项固定文件，继承因子和生效DPR1分列，尚未批准捕获。产品a674两轴协调复核无确定finding（仅会话回执，无独立报告文件），精确CI42175974587 success；不借作本工具检查点CI。下一步工具复审、真实新Setup与恢复边界、六图核准/复核及用户150%复测。旧包保留，无main合并或渠道发布，Runtime pending:checkpoint/20261106-desktop-density-source。

## 2026-11-06 固定100%显示密度源码阶段（新候选待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)外测反馈0.4.3.1105在150%智能算税两列/大图标，用户随后明确选择整个程序保持100%的文字图标大小与四列。独立desktop-density-20261106/base040e79124a27a64ab02caebb3a18b0e06be383cc，拟Draft叠PR176，仍依赖PR174。源码检查点checkpoint/20261106-desktop-density-source，Runtime pending此候选；候选版本0.4.3.1106，尚无新完整包交付。现有0.4.3.1105完整02包、旧0.4.2.1104及六图均保留不变。

集中pre-QApplication固定Windows本进程100%坐标/96DPI字体，仍使用原生DPI-aware窗口；智能算税仅移除列数断点固定四列，保留小屏滚动，不改全局QSS、业务算法、鉴权或报告内容。实际Qt Windows显式DPR2复现两列3/3；共享初始化修复后18例密度检查通过，字体13px、卡片76逻辑=76物理px、四列、DPR1，Windows awareness2。用户设备自动取整根因仍为有Qt5.9源码依据的推断，未取得其完整显示信息；旧76→114只证明缩放发生，不倒写为此前已确认缺陷。

范围、来源、失败与验证边界见[本轮记录](desktop-density-20261106.md)及[源码摘要](evidence/desktop-density-20261106/source-summary.json)。当前0新图；生产账号构建exit0、生产对象重新链接的密度18例与综合显示18组通过（含登录/报告/典型弹窗/小窗滚动），9项静态门禁与11项流程测试通过；新完整候选与视觉验证待闭环，新图另按固定计划申请。源码回退040e791，完整运行回退下条0.4.3.1105/cb3/e8e754；下一步固定源码审查和完整候选后，请用户在原150%电脑复测。没有main合并或渠道发布。

## 2026-11-05 桌面测试候选0.4.3.1105验收交付

关联[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)和[Draft PR176](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/176)，依赖未合PR174。最终文档检查点checkpoint/20261105-desktop-delivery-verified，base/文档回退3b376aed3ee379af923baecca2c61c46971a05fa。产品运行源cb3cbaac1901463ffe39b80e63569bbde9465236，打包recipe dd66a22e2cda07626772a5a011cdae27a306d04b，renderer fixture b0b168d04ebea8e902cafac0756c68c1898c931f，验证工具3b376aed3ee379af923baecca2c61c46971a05fa；文档提交不代表重新编译业务。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，生产账号HTTPS配置沿用原包，未操作真实登录。

Runtime verified:cb3cbaac1901463ffe39b80e63569bbde9465236（仅[本轮桌面交付验证范围](desktop-delivery-20261105.md)）。完整候选Caishui_20261105_desktop_delivery_02，5570项；manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5，程序b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73，根启动器88070ab7e56552278d234e5cc14f8e5420cafd871f966c60cf3bb9df949f9346。资源、library、workers及PPT运行时继承旧统一包并逐项匹配固定清单，未带真实财务/账号数据。安装/采图后的同身份5570项复核均通过，旧0.4.2.1104亦5569项后验通过。

桌面目录C:/Users/22865/Desktop/财税专家测试版_0.4.3.1105包含Setup、完整ZIP、测试说明、SHA256和版本记录；复制后按独立预期哈希复核。Setup 255279460字节/SHA fe02089e8de9eb27b6977f10d7ee05fa4de4074f76a8069c46821190ec453602，实际安装/卸载11项通过；ZIP 325333512字节/SHA 4ad7f2f857e34aeab8590f2ae8f753d684a2c28a0d5542ee7ace1255a586a49c，5571条目CRC及文件哈希通过。详见[最终凭证](evidence/desktop-delivery-20261105/final-delivery.json)。旧桌面发行和所有旧包保留。

18组100%–500%工作区模拟、32项更新协议/取消、8项真实NSIS合成升级场景、3项打包漂移、9项静态门禁及11项流程测试通过。固定计划仅采6图且无重拍；独立视觉终审ship，无material finding，限Windows Qt QWidget fixture/DPR模拟，未作产品EXE登录自动化。文档复核保留既有设计，历史context/platform/sidecar漂移只披露，不宣称修复。3b的CI42009931380 success仅属3b；最终文档head、远端tag及其实际CI在PR176交接核对，不借用前序CI。

当前为本轮测试验收候选，用户验收、PR合并、其他电脑及Office/WPS实测未完成；不将有限样本称所有屏幕均已实测。正式程序更新清单/下载渠道未发布，空配置如实提示；无现役后台部署或main合并，不含OFD新修改。下一步按测试说明验收，之后另行确定更新清单与下载托管、代码签名和混合DPI实机验证。源码整体回退1fe1562，运行包回退保留的0.4.2.1104/source9bd/manifest4dfde380。下方均为历史阶段记录，以本条替代其中0图/待安装等旧状态。

## 2026-11-05 完整02候选与验证工具固定（待最终六图）

检查点checkpoint/20261105-desktop-verification-tools，base/文档回退dd66a22e2cda07626772a5a011cdae27a306d04b；仅测试/文档，产品运行源仍cb3、打包recipe dd66、renderer fixture b0，app树7db8a6b3944211d65cc0ee71b38a2817b9cf44ee未变。修复后完整02候选在新目录重现相同5570项manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5，程序b663、根启动器880身份不变。

实际Setup02 SHA256 fe02089e8de9eb27b6977f10d7ee05fa4de4074f76a8069c46821190ec453602，255279460字节；本机完整安装/占用拒卸载/普通卸载等11项通过，安装后5570项前后及拒卸载后均匹配，根EXE精简环境health0，两份模拟用户报告保留，原快捷方式快照已恢复。ZIP SHA256 4ad7f2f857e34aeab8590f2ae8f753d684a2c28a0d5542ee7ace1255a586a49c，5571条目CRC与逐文件哈希均匹配。候选/产物仍在packages与本树build中，尚未作为最终桌面入口交付。

完整六图计划与绑定见[固定计划凭证](evidence/desktop-delivery-20261105/capture-binding-final.json)：明确Qt DPR模拟、产品/根启动器/probe、QSS、环境和178项输入哈希。六态Windows无图预检通过，当前0图，尚待协调核准。下一步只按此固定计划采集并逐图复核，然后同身份后验和桌面交付。dd66的远端CI42006220264 success仅属于dd66，不代本检查点CI；用户试用、其他电脑/Office及真实渠道发布未完成。

## 2026-11-05 打包复制完整性修复（业务运行源未变）

检查点checkpoint/20261105-launcher-package-integrity，base/源码回退b0b168d04ebea8e902cafac0756c68c1898c931f。两轴审查唯一P2为启动器复制后/封清单前未按独立expected复核；两个注入漂移红测后新增两处目标hash校验，3项定向测试转绿（含固定输入正例）。不符保留失败候选且不写manifest，旧失败证据保留。

产品app树、EXE与根启动器未变：source cb3、EXE b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73、launcher 88070ab7e56552278d234e5cc14f8e5420cafd871f966c60cf3bb9df949f9346；无需为打包脚本修复重建业务。下一步用本修复recipe生成完整02候选，核前后固定清单及实际Setup，再按更新的完整绑定申请最多6图；当前0图。当前对外0.4.2.1104和旧候选均保留，未合main或发布更新渠道。

## 2026-11-05 视觉fixture固定（产品源码未变）

测试检查点checkpoint/20261105-desktop-visual-fixture，base/文档回退cb3cbaac1901463ffe39b80e63569bbde9465236。仅补充显式单图捕获/无图预检fixture及输入绑定；产品app树未改变，运行源仍cb3，候选仍Caishui_20261105_desktop_delivery_01/manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5、EXE b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73。5570前验及根入口精简环境health0；完整安装仍待最终闭环。

fixture与计划指纹见[捕获绑定](evidence/desktop-delivery-20261105/capture-binding.json)。真实计划路径在artifacts/desktop-delivery-20261105/visual/capture-plan.json，178项链接/Qt运行时/相关字体/fixture输入已另存哈希清单。Windows平台六态无图预检通过，产品exe与helper身份分列；当前0图，尚未获得捕获批准。下一步等待固定源码审查齐套，批量修复打包P2并续审，然后按核定计划采图；保留全部失败证据与原0.4.2.1104。

## 2026-11-05 原生启动与版本管理源码阶段（完整候选待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/Draft PR176叠PR174。检查点拟checkpoint/20261105-desktop-launch-version，base/源码回退c759c0ade65873a349b139874f79a7e38bc2c156。0.4.3.1105集中版本、无控制台根EXE、完成页运行、按版本安装及旧卸载入口保护、用户手动更新提示和复制版本/显示信息已实现。详见[阶段与UX发现](desktop-delivery-20261105.md)和[版本发布流程](desktop-release-process.md)。

Runtime pending:checkpoint/20261105-desktop-launch-version。生产账号编译exit0；18组100%–500%模拟几何/可达检查、32更新协议/取消断言、真实NSIS夹具8场景及9静态门禁通过。新完整Setup/ZIP、固定源码视觉图、实际新包前后校验待闭环；0图。正式程序更新源尚未核实/发布，空配置不会冒报最新版。现役0.4.2.1104仍为下方9bd/4dfde380，旧包保留。下一步固定本源码、封装独立候选并做实际启动/安装与视觉验证；未合main或部署真实更新渠道。

## 2026-11-05 桌面显示适配源码阶段（候选待验证）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)；独立desktop-delivery-20261105，base/源码回退1fe15628be37961c6b8407a38ac8395e14285dbd，依赖PR174。检查点拟checkpoint/20261105-desktop-display-adaptation。修复主窗固定最小尺寸导致高DPI下超出工作区，增加按当前页画布、按需滚动、登录及过大弹窗适配；业务和账号授权逻辑保持原接口。详见[阶段记录](desktop-delivery-20261105.md)。

Runtime pending:checkpoint/20261105-desktop-display-adaptation；新生产账号构建参数0.4.3.1105，未交付新完整包。已交付统一版仍9bd/0.4.2.1104及下方4dfde380清单，原Setup/ZIP和所有旧包保留。首轮10组模拟工作区几何与按钮可达检查通过；新增弹窗/跨屏检查与生产账号构建exit0，0新图，不称全屏幕或其他电脑均已验证。下一步完成源码提交/PR，再做原生入口、版本与手动检查更新；未合并main、部署或发布更新渠道。

## 2026-11-04 统一测试版0.4.2.1104已交付

用户授权向他人测试分发，关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)和[安装/验证记录](unified-tester-package-20261104.md)。固定业务源码9bd2876d1a47378ca1816c61d9fc931765371662/checkpoint/20261104-accepted-three-main-final；生产HTTPS https://scm.uf-tree.com，Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，无测试入口或本机服务。打包/文档head与产品源码分开；本交付检查点checkpoint/20261104-unified-tester-delivery，base/文档回退44bf4e93c9a28002353762fddfd88ca2526805cb。

Runtime verified:9bd2876d1a47378ca1816c61d9fc931765371662；完整包C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261104_unified_tester_01，5569项，manifest4dfde380e18da767cc55525697cb90bb5fc679c5a96f4d002c786f9324f27433，EXE9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365。运行前/业务测试后/最终全项均P；实际EXE健康exit0、版本窗口响应；受控终止仅自有测试进程，未称正常退出。隔离同源helper使用本包runtime93P/0F（含四报告、资料与账号），PDF worker11P；主线年薪12P/Word23P1skip按原源适用范围继承，未冒称本轮重跑Office全稿。

桌面交付C:/Users/22865/Desktop/财税专家统一测试版_20261104：Setup.exe254911755字节/SHA c62c86c2e874ff50da7f13b30bae5eced4dc65db23d95ca0cc0e9c6b446f8649；免安装ZIP322707862字节/SHA40a3caf534832352692a46a97c0dbea2599e1b847002da61d1dcffdb17984438，5570条目CRC通过，附测试说明和SHA256。Setup中文空格目录实装5569项hash一致、精简环境健康0、非空目录/超长目录/已安装版本拒绝、运行中及占用时卸载拒绝14、关闭后卸载成功且两份模拟用户报告保留。旧安装失败及日志保留，不覆盖或清理原包。安装器未签名，干净Windows及真实其他电脑验收待测试者反馈。

现役后台仍30f8，部署公钥和原云02/报告/年薪包保留；不含票据PR169/171/OFD或本机账号DPAPI/库。新打包源码PR174，提交/CI另核，不把文档head当新EXE。下一步把Setup.exe发测试人员，按测试说明反馈；业务修改从9bd实际运行源码和本包清单识别，票据阶段另等用户安排。以下pending均保留为当时证据，由本条替代当前状态。

## 2026-11-04 统一安装器路径与卸载保护复核中

关联Issue121，检查点checkpoint/20261104-unified-installer-path-guard，base/局部回退1ad03592bc2286b8607a0217d6af0ca42f94bcb0。产品仍9bd/EXE924252...af365，统一包5569项/manifest4dfde380e18da767cc55525697cb90bb5fc679c5a96f4d002c786f9324f27433前验通过，实际健康exit0/窗口响应；隔离同源helper使用新包资料完成93P（含四报告导出），不当真实EXE点击验收。

安装候选02在过长中文自定义目录安装后缺少一个长路径XSL，实测失败保留，不能交付。已补按最长相对路径限制安装根目录、逐文件解压失败中止且不登记成功；卸载跳过已缺失文件，实际删除失败保留卸载入口。失败测试自身注册项经InstallLocation及专用测试根核对后移除以便复测，旧产品未操作，失败目录和日志保留。新候选03继续安装/卸载验证，当前不算通过。下一步固定修复复审后完成短中文空格目录、文件占用拒卸载及正常卸载报告保留验证，再交用户Setup.exe。

## 2026-11-04 统一测试运行包与安装器制作中

用户明确授权生成可发给别人测试的统一运行包和EXE安装版，OFD阶段暂不处理。关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)和[制作记录](unified-tester-package-20261104.md)。固定产品源码9bd2876d1a47378ca1816c61d9fc931765371662/检查点checkpoint/20261104-accepted-three-main-final；独立分支codex/unified-tester-package-20261104，本阶段checkpoint/20261104-unified-tester-packaging，base/源码回退9bd。生产HTTPS新EXE0.4.2.1104已编译，SHA9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365，业务源不变。

Runtime pending:新统一候选，父包cloud02清单6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282只读继承。新包与Setup.exe尚待生成/完整性/安装卸载/实际运行核验，不以原组合回归当新包通过。现役服务30f8及旧包不变，账号缓存不分发，票据169/171/OFD不纳本轮。下一步核打包源码并生成独立候选，测试后回填清单与桌面交付路径。

## 2026-11-04 三项授权源码已合入主线

本条为当前协调入口，关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)及[整合记录](integration-accepted-three-20261104.md)。用户《合并.txt》授权年薪PR164/e885、报告PR167/67d、客户客户端PR170/35b及后台PR117/02fd；本轮排除票据PR169/171。桌面base/整体回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943；检查点checkpoint/20261104-accepted-three-verified，局部base d2a5f03e0de96286f13768853509f6c235452e77。业务代码无冲突，产品和历史文档双方保留；仅补年薪测试目标缺少既有Word renderer链接。

本树组合构建通过：账号/资料89P、年薪12P、Word23P/1既有明确skip、流程11P；后台独立93P。两轴整合审查无确定缺陷。后台PR117已合main=1b8ed0a74a2eb0b2fe49fa0620c56fabb6dcd7c3，远端checkpoint为分支而非tag，CLI凭据限制例外保留。桌面整合PR172已合入main=b7b71a1e2dc03a25dd4d8d748f3d142b6084da59；PR164/167/170均已显示merged。整合head3e18af5 Source checks run41791097260 success，不改写历史年薪CI失败。

Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af；服务仍30f8b056a95cc033254ba83db13b8333996e1917，云02 manifest6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282。没有新统一完整包，旧报告/年薪/云端包各自保持；资料页视觉待验收，部署公钥保留。合并检查点checkpoint/20261104-accepted-three-main已推送。后台文档PR120也已合main=07a78470990077649e66c76f33019d6f0c26eea5。本收尾文档检查点checkpoint/20261104-accepted-three-closeout，base/文档回退b7b71a1；下一步如需统一运行包，从合后主线新建并验证，票据后续工作继续独立。以下日期段为历史证据，不以其中旧pending或未授权状态覆盖本条。

## 2026-11-04 三项桌面源码已整合，组合验证待完成

关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)。用户《合并.txt》授权PR164/e885、PR167/67d与PR170/35b；当前已接入三者与必要祖先，排除票据169/171。检查点checkpoint/20261104-accepted-customer-integration，base/局部回退768c4bdf26002888b4088c7f8e2b0fdb064d16a1，整轮回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943。代码无冲突；PRODUCT同段保留全竖版与账号v2，current-version历史阶段双方保留。Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af；现役云02与报告/年薪旧包仍按各自身份，尚无新统一包，不称组合运行通过。下一步受影响模块组合编译/回归与独立整合审查，通过后按授权合入main。客户资料页面视觉仍待用户验收。


## 2026-11-04 三项整合：年薪已接入

Issue119，检查点checkpoint/20261104-accepted-annual-integration，base/局部回退c0a3fbec6ec75d5d9b20c02d5f325ef057b4cc49；固定e885fc50039c018193b75ee6851a05358cb9ec01与报告67d同时保留，仅current-version历史段冲突按双方保留。Runtime unchanged:f6d95c1aee8672870d994c4b5539037fc5a61ceb（原年薪包），新统一运行包未构建；源码受影响模块回归待客户接入后运行。下一步整合客户35b，旧包/部署不变。


## 2026-11-04 三项整合：报告依赖已接入

关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)，用户《合并.txt》授权年薪PR164、报告PR167、客户PR170/服务PR117整合；票据PR169/171留后续。检查点checkpoint/20261104-accepted-report-integration，base/源码回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943。报告固定67d231b及其必要祖先接入，年薪和客户随后整合。Runtime unchanged:a85c157685cb8303b810cbc50bbc651ee923af57；旧完整包与部署未改变，新统一运行包尚未构建。启动文档门禁124links/8anchors通过；组合回归待三项合齐后运行。下一步整合年薪e885与客户35b、后台02fd并验证。

## 2026-11-02 竖版候选03修复待复核

[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108) / [PR167](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/167) Draft叠166；拟检查点 `checkpoint/20261102-report-word-portrait-fix`，base/源码回退a3b4dcc31ced8824b5d4794a17c740f32b1605ae。候选03修复余额表前两元信息竖排，实际native适配保留空公式保护，专用列宽拒绝不等长行签名。23P/1明确skip、真实render→Writer20场景、投影7P；9章/49表/9158格/42图有序通过；WPS120页/286种金额单行、几何无越界。最终重生DOCX各解压部件等同候选03，ZIP时间戳单列。

初轮16图review为fix，仅余额元信息F1；页脚疑似finding撤回。新替换计划/Word03/完整包待验，不称已交付。详见[实施记录](report-word-portrait-20261102.md)。Runtime pending：全竖版独立候选；已验收04 source1b4d793f62074ec3a10828c4424a9e61b065c17d及原入口不变，本轮5581文件只读核验P。下一步固定修复head供源码续审，核定F1替换图与包前后验证。

## 2026-11-02 综合Word全A4竖版实施中

用户已明确全部转换竖版；[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108)，独立树/分支 `report-word-portrait-20261102` / `codex/report-word-portrait-20261102`。base/源码回退cd31b67ef9835d2eeb74fab7b51e488387a46752，拟检查点 `checkpoint/20261102-report-word-portrait-source`，Draft叠PR166，旧依赖未合入。此前“待选择方向”是历史状态，本次已进入实施。

封面至交流统一A4竖版；全列纵向分页、样稿列宽、金额列最小宽度及安全元数据跨空格展示。候选02同冻结真实快照9章/49表/9158格/42图精确对账，全分节竖版；候选01实际Word/WPS保存重开通过。候选02实际Office、金额预检、有限视觉及完整包仍待完成，详见[实施记录](report-word-portrait-20261102.md)。启动门禁通过；初轮21P/1明确skip及新增金额测试3P。私有证据不进Git。

Runtime pending：全竖版新独立候选；当前已验收04仍source1b4d793f62074ec3a10828c4424a9e61b065c17d，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577，旧入口不变。下一步先核对候选02Office/金额及固定视觉计划，再新包前后核验。无合并/发布/清理授权。

## 2026-10-30 Word竖版宽表离线样稿

用户同意先看发票表、科目余额表竖版样稿，再选整份方向，未改产品。任务[Issue107](https://github.com/jmgim6276-arch/caishui-suiyue/issues/107)，独立`portrait-table-sample-20261030`树与`codex/portrait-table-sample-20261030`分支，base/源码回退ec9d87cef0391f703d1fdaf470d23d027f4783c1；拟检查点`checkpoint/20261030-portrait-table-sample`，Draft PR叠PR162分支，未合入链保持。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d，04完整包及原入口不变；manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577本轮只读核对，无重建或运行产品，不做新完整包回归声明。03/05/annual/客户管理不变。

两份匿名原生Word表，A4竖版、20mm边距、9.5pt；发票109×11含表头，余额328×10含表头。金融数值/全部行列/空格保留。余额仅前三个单值元数据行跨已证空格展示，物理格3280→3256，虚拟展开精确还原，其他325行10列不变，3个非空/公式/行号反例拒绝。实际Word/WPS编辑及保存重开通过，最终7/19页；4479虚拟格逐格对账，WPS26页文字几何及293不同金额单行预检通过。Word PDF仍受既有Office许可限制未验，不称普通打印通过。

原4图fresh review为fix，仅余额元数据竖排F1；协调批准2张余额替换，发票两图保留，共6捕获/4最终状态，不扩为全26页。同reviewer复评F1 resolved、disposition ship仅覆盖修复项，无该批可见回归；fresh documenter完成，DESIGN/sidecar不变，既有视频课程叙述漂移披露未修。[样稿实施记录](portrait-table-sample-20261030.md)含私有证据与脚本范围。桌面独立样稿目录`C:/Users/22865/Desktop/报告中心Word竖版样稿_20261030`已准备，待远程身份/协调交付核验及用户看样，不是整份报告全竖批准。

下一步核定远程head/tag/PR、实际CI及样稿清单后给用户看样；确认长编号换行、字号和页数取舍后，再明确全稿方向方案，不自动实施生产导出或合并发布。

## 2026-10-30 用户确认04本阶段验收通过

用户原话：“好的本阶段验收通过。准备下一阶段的修改”。本轮仅登记报告中心04（含核对流程修复）的用户验收，不扩为全产品验收、合并、部署或客户发行授权。拟检查点`checkpoint/20261030-report-center-review-accepted`，base/文档回退fde7e302526f496427ca3fc0a86ee4ca02c9d075；PR162继续Draft，状态为用户已验收、待具体整合授权。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`，完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。本轮只读核对这两项hash与交付tag，无重建、运行测试、新截图或旧证据改写。交付回执c570276919960a198ac599128a68ca4ac370b2302611a15c4bc76962d020ba07及原5581/原格/4态证据按原范围保留；桌面04、旧03/05和年薪入口均不变。

新阶段用户提出Word报告希望全横或全竖，不再混排。当前仅确认方向选择需求，用户询问竖版是否需重排，尚未选定方向/生成前可选方式。静态已定位reportwordwriter.cpp的分节、图形尺寸和表宽逻辑；现有A4、20mm边距下横版表宽约257mm、竖版约170mm，全竖须适配宽表/宽图及分页，不能仅替换方向值或缩小字号。下一步先确定统一方向及方案，再新Issue/隔离分支推进，不在本验收登记中改产品，不改客户管理基于fde7的新树。

原CI fde7 run41016550136为failure（job无steps、日志404，原因未知），本次文档head另查；用户验收不改写CI结果或原未验边界。04作为新报告修改的已验收运行基线保留；文档回退fde7，03/05归档保留，不自动合并/发布/清理。

## 2026-11-04 资料管理简化云端02

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)/[PR170](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/170)。本条仅部署文档；base/文档回退cf7b4aacc220a8c8eab8ae358f53961b4602b9af，检查点checkpoint/20261104-content-simple-client-deployed-api。Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af，实际服务30f8b056a95cc033254ba83db13b8333996e1917已上线。完整包Caishui_20261104_content_cloud_02，桌面入口“客户管理云端版_20261104_简化版/启动云端版.cmd”。上一完整包cloud01及候选simple_candidate_01保持，后者manifest9edbd3f7bfbf616e2b80b041829a3b47944b163105f4fc0d4017ec08091bd4cb，EXEd8d10ad98407e6b2b51b5e271c67cf072f754d4268df065088811e2eaa531303。

客户端隔离89P，服务器Linux93P，真实HTTPS后台登录、资料列表/静态样式、数值编辑入口、历史与差异、权限隔离通过；44项原发布版本不变。用户要求部署公钥保留，后续不得自动删除。PR未合并。视觉仍recapture，不宣称用户已验收这轮页面或新桌面入口。下一步用户核对真实界面；需修复时以此运行来源和完整包为基线，不覆盖旧包。

## 2026-11-04 资料升级提示简化候选（上线前记录）

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)，见[实现与验证记录](content-upgrade-20261104.md)。base/源码回退86af68fca553bddddcaa2aa7d16934b23154976a，检查点checkpoint/20261104-content-upgrade-quiet-api。Runtime pending:checkpoint/20261104-content-upgrade-quiet-api；线上及回退完整包Caishui_20261104_content_cloud_01仍为客户端86af68f、服务5c2ec46，manifest875e7d25c32a5a8794065dd420f94d1344817b5c86e59e5ef674a18efafb7325。此前44项已于11月4日上线，下方旧阶段“未部署”描述仅指当时。

去除日常同步弹窗；实际下载/修复才显示“正在升级”原生不定进度，公开检查静默。生产配置实际编译通过，Qt隔离89P/0F与外发边界通过，收据81d8daafe1d5；服务93P与44项1200模板响应通过。没有本轮视觉截图，独立reviewer为recapture，不算视觉验收通过。本轮未重跑四报告、未更新生产。下一步补齐视觉验证，待恢复已撤销的部署连接后更新后台/collectstatic，再验收候选；已验收云端包保持。

## 2026-11-03 弹窗资料后台客户端候选

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)，详情见[接入记录](content-admin-client-20261103.md)。base/源码回退61f76a588378a3bc5e849ec32642d86c235bb088，检查点checkpoint/20261103-content-admin-client-api。Runtime pending:checkpoint/20261103-content-admin-client-api；已编译候选不替换已验收云端包f254206。内容清单、固定会话版本、各参数/帮助/动画/客服/DOCX接入已实现；配套服务必须先升级。

实际Qt内容测试4P，隔离发布44项/四类既有参数读取器/9模板填充通过，配套服务88P；完整业务/account helper85P/0F，真实公开/私有内容下载和数据外发边界通过，收据563fa8280b32，0截图。本轮未重跑四报告导出。浏览器/native控制不可用，新增后台视觉与人工验收待补齐，独立复核recapture；不能使用旧登录截图证明本轮。旧 `Caishui_20261103_customer_cloud_01` 继续作为现行及回退包，无生产数据改动。下一步核对源码PR，再补齐视觉验收和授权服务器连接，部署后才发行客户端。

## 2026-11-02 登录local03运行证据与待手工验收

关联[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[反馈110](https://github.com/jmgim6276-arch/caishui-suiyue/issues/110)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)。本次仅收录证据与[表面说明](../.impeccable/surfaces/account-login-shell-20261102.md)，base/文档回退f254206a8715f423868695a5c6e7152e1561ca24，检查点checkpoint/20261102-customer-login-runtime-evidence-api；不重编程序。Runtime unchanged:f254206a8715f423868695a5c6e7152e1561ca24，完整包仍为待完成手工验收的候选，不能因文档提交改为整体verified。

固定包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261102_customer_login_local_03`，source/executableSource f254206a8715f423868695a5c6e7152e1561ca24、service345314934a243a266889b0eebf2c71e75c5444f4；manifest bfd10ce8db508c5eaa450708f6fa54cb77b62759baa7888f9ed1392f35c76207，EXE adce822fe99cd7cf725a432fa1a2c5c4f06bb7610a58d41db7285b43cb23ac20。Qt5.9/MinGW5.3 i686 Release-O2 business_engine/account_client/account_local_rehearsal，无test入口；继承固定报告04资料/worker/PPT/503资源，baseManifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0。5619项运行前及初次运行后bytes/hash/固定checkpoint全P，收据build/login-package-03-before.json及after-initial-runtime.json；后者不是正常退出后的回执。

用户已手动正常关闭旧03，确认原client/listener消失后建立原DB/WAL/owner凭据/DPAPI基线。实际prepare只读复制原19表并在新state迁移，完整性/自然键/权益试用/密码hash/同用户安装身份保持；旧源在prepare、初次启动、API/后台处理及测试收尾后均全项不变。包内START已实际启动新client22280/owned service7096，OS标题“财税分析工具 · 登录”、响应正常，后台login/CSS均200。当前新窗口仍运行，未强行结束。新桌面入口`C:/Users/22865/Desktop/客户管理登录界面验收_20261102/启动客户管理.cmd`已建，尚未实际从该入口重启。

实际新副本中仅自建合成QA账号走register201/login200/feedback201；真实HTTP后台CSRF登录、反馈列表、原文只读、状态/备注保存及actor/time+1条审计通过。QA账号现已正常停用，试用和密码未重置，已处理反馈及审计保留。暂存DPAPI测试fixture未写入live profile，执行脚本已禁用，不把API登录称为界面密码登录。私有回执build/runtime-03-evidence/，不提交账号、令牌、库或含电话二维码截图。

F1/F2的第二轮5图已获批准并一次完成，原reviewer结论ship仅覆盖返回按钮裁切与提示色，5图无可见回归；contact按来源/布局等价复用。两轮共11图/最终6状态，截图预算结束。最终索引SHA8c1180f31fc63d78132ded1ce62e43c0f782ab9df4970efb4f9a702787742ff0，helper07e237e1b991e6ea653ac2c196a715d64f99dabc3340f212ae27626a180befa5；完整business/account helper85P/0F，prepare22P及实际Qt/Python DPAPI互通独立记账。本轮未重跑四报告，其实际导出仍属于85f/86P。f254实际三项CI success；服务345仍两success/一旧并发429 failure，原因未定。

下一步：用户正常关闭当前新登录窗后，核launcher client exit0/自有服务停止/端口释放，再从桌面入口原样重开，不注入凭据或改记住选择；真实UI输入/勾选记住后的重启、GUI退出和旧03重开仍需实际操作。Computer Use native pipe不可用（os error2），CUA亦无可用app/browser，未改用自制UI控制。实现已提交，完整手工验收未完成。旧03/local01/02保留；原03此次5608文件hash一致，但旧manifest缺sourceCheckpoint使当前通用门禁失败，不能写全门禁通过。完整回退仍下方旧03及其原外部state；scm.uf-tree.com仅后续目标，未部署/DNS/生产迁移/合并/客户发行。本地annotated tag与远端checkpoint分支分别核验，远端分支不是tag，接口限制沿用已披露例外。

## 2026-11-02 登录界面F1/F2修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退170009a5c0e1c07a47435de72bdc05339fb8df64，拟检查点checkpoint/20261102-customer-login-visual-api。协调已独立关闭原prepare P2并实跑22P，170009a三项CI实际success。按固定plan-v2获批首轮6PNG，helper82P/0F（省略此前已验4报告），输出build/customer-v2-verification/bd38ab298250；全部逐张查看，索引.impeccable/review/login-shell-20261102-round1/index.json SHA2f8eeeb8fd8c61cd01158f3231f7134d36f7b3a7a70640391b496e7b4fbc5c2a，helper/EXE/app来源与下方记录不变，非实际EXE/后台/报告截图。

fresh impeccable_finish_reviewer独立结论fix，仅F1客服返回按钮被祖先viewport裁9px、F2原生提示色#8e949d对白3.06:1。已保留原6图与报告build/impeccable-finish-review-round1.md，不自行追加截图。先补祖先可见区域检查，原UI真实helper81P/1F红测在ed9112d00c82/receipt.json；现将客服返回移到滚动外footer、该页反馈116高，保207px二维码；Qt5.9私有原生编辑子类仅空且无IME预编辑时绘制不透明#596572提示（对白计算5.95:1），保正文/选择/密码遮罩/焦点/只读禁用及无障碍描述。

新完整business/account helper85P/0F、0图，收据build/customer-v2-verification/5041d5f72a47，含新增手机/反馈IME提交、选择、只读/禁用与祖先几何；本轮未重跑4报告，原86P/实际四报告仍属于85f。新实际Release EXE adce822fe99cd7cf725a432fa1a2c5c4f06bb7610a58d41db7285b43cb23ac20、helper07e237e1b991e6ea653ac2c196a715d64f99dabc3340f212ae27626a180befa5；编译无QtTest生产入口。仅私有UI及定向测试改变，授权/业务算法/服务345和prepare身份修复不变。

local02已组且当前门禁5619项全P，source170009a/app85f/service345，manifest d73bbe7166b1a2232b081db2d9fba0776fba167aeaad3355c668673b9f6d0451、EXEd1f064…；因UI修复后续另组local03，02保留不覆盖。实际包prepare对占用18787明确拒绝，未创建新state，旧listener4360保留；原03当前只读5608文件hash全匹配，但旧manifest缺sourceCheckpoint使当前门禁失败，不能称此次通用全P、不改原包。Runtime pending:checkpoint/20261102-customer-login-visual-api；下一步固定新head/替换5图计划与contact复用证据交协调，获准后一次替换并交原reviewer评分，再documenter/新包实际启动和旧03隔离。原03/生产/DNS/合并/客户发行不变。

## 2026-11-02 登录副本桌面身份保持修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退0739ff917495ab28a39f13478273f2e5e11e4e89，拟检查点checkpoint/20261102-customer-desktop-identity-api。协调Spec实证P2：已有目标DPAPI缺失后prepare仍复用，AccountClient会当新安装。原14项中的缺失/损坏2F保留build/login-test/prepare-identity-red.log。

首次目标发布前始终有可由当前Windows用户读取的DPAPI：有源则核origin/protocol/UUID/secret保留原installation，无源仅初始化未登记安装身份、不含账号或token。seal记录稳定origin+installation+device_secret摘要；复用必须有有效文件且身份匹配，缺失/损坏/跨origin/换identity/旧seal缺件明确拒绝并保留，不自动重导入03。正常refresh轮换、记住勾选变化或退出只改变凭据，不改变身份，不能以整文件hash拦截。

prepare现22P/0F，含首次无源、复制后/初次初始化后丢文件、损坏源/目标、不同origin/身份/缺seal、正常token/退出/不记住与元数据自然键/失败隔离。真实合成e90919表/当前用户DPAPI经固定345 Django迁移再P，收据build/login-prepare-integration/5d63dba3a6ce；额外实际Qt5.9/32位AccountStore读取Python DPAPI、写refresh、退出/取消记住后Python继续核seal三项通过，证据build/identity-interop，非跨机器承诺。

app/相对85f910b520d3f275fbc150d5604e886172734768仍零差异，实际EXEd1f06441b7cff78c14513d37e83c4874d80bd9714c28c98b4326db235666d5c2、helper88b804f31d7f9e940b94c5a6d5405801f673be124edde4274a7431a2c415ed95及原86P/四报告证据保持，不重编/重拍。Runtime pending:checkpoint/20261102-customer-desktop-identity-api；local01失败冻结，local02待以新固定源码/检查点另组和前后校验。现0图，下一步送协调固定head复审P2和核六图计划；原03/生产/域名/合并/客户发行不变。

## 2026-11-02 登录包源码清单修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退85f910b520d3f275fbc150d5604e886172734768，拟检查点checkpoint/20261102-customer-login-package-api。仅私有stage脚本与阶段文档；app/相对85f无变化，实际EXE仍85f/d1f06441b7cff78c14513d37e83c4874d80bd9714c28c98b4326db235666d5c2，helper88b804f31d7f9e940b94c5a6d5405801f673be124edde4274a7431a2c415ed95，原86P/四报告及源码审查对象不变。源码85f三项CI实际success。

local01在新目录组出5619项，manifest c46e12fe77e4d658e4992fd83433e9676e04928b21a6f46305478b7e38077cd7，通用前验文件hash均匹配但因missing-runtime-checkpoint失败，证据build/login-package-01-before.json保留，01冻结不交付。原因是清单漏sourceCheckpoint字段，并非缺少实际运行验收标签；stage新增必填checkpoint、验证标签解引用与source一致后写入清单。Runtime pending:checkpoint/20261102-customer-login-package-api，新local02另组/前后验证，不能改01清单掩盖失败。

真实合成e909 19表+同用户DPAPI，经01内固定345 Django迁移到独立目标、精确自然键/旧行/权益/密码hash/完整性/重复复用均通过，收据build/login-prepare-integration/2a9d9e42731c/receipt.json；不涉及原03。当前原03仍占18787，未动其进程/数据。截图0张，等待协调85f源码结果和六图计划核定；生产/合并/用户验收/新包真实启动均未完成。旧03完整回退保持。

## 2026-11-02 启动登录与我的页面候选

关联[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[反馈110](https://github.com/jmgim6276-arch/caishui-suiyue/issues/110)，固定base/源码回退44407af5052ccf56292f1d4b1a36eb52f8ed5440，新树/分支customer-login-shell-20261102/codex/customer-login-shell-20261102，Draft叠PR165及报告04前序依赖，不含后来的年薪/报告Word修改。检查点checkpoint/20261102-customer-login-shell-api，Runtime pending；旧03仍为下方已核完整回退，未改旧包/库/DPAPI。服务345314934a243a266889b0eebf2c71e75c5444f4/Draft PR111已获协调固定head审查及隔离Qt联调许可。

新增独立启动登录/注册、保留名称的记住密码、四项账号信息/200码点反馈/客服图/退出；只有验证成功才创建业务主窗，退出和401销毁旧输入后返回登录，support无业务授权/设备名额，登录前公共客服仅二维码。小Qt69P为中间证据，最终全business Qt86P含四份合成财税HTML/PPTX实际导出，prepare故障/保留12P含精确元数据自然键校验；失败日志保留。图片只在私有本机包，原像素与真实二维码保留。接口、生命周期、图片及新state副本方案见[实施记录](customer-login-shell-20261102.md)。当前旧03仍占18787，不接管现有进程；新副本/新包/视觉/实际入口尚未完成。下一步固定源码送审与六图预算核定，再完成独立新包运行及原03隔离证明。服务345真实CI两success/一failure（旧并发注册429/429），原因未定；生产目标scm.uf-tree.com未部署，Draft未合/未客户发布；远端checkpoint分支非tag的接口限制如旧记录。

## 2026-10-30 客户管理v2本机验收03收尾

关联[Issue105](https://github.com/jmgim6276-arch/caishui-suiyue/issues/105)/[Draft PR165](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/165)，文档检查点checkpoint/20261030-customer-local-delivery-api，base/文档源码回退85df77c491edd07756d57fc9cf3ca5087e7a9793。Runtime verified且不随文档head改变：完整包source85df77c491edd07756d57fc9cf3ca5087e7a9793，实际EXE source85a828325767442c7d231565066b50e20b6f2ea8，服务e9096c61334915ad5bf082c4009741a53e9a8590。独立包C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_customer_v2_local_03，manifest b5222565e1bed966ff31d12401de11c06bcfe64afd6f2231a18bbf2089fd1125，EXE9d146b0993302a1f2122cbe2199ee7a08e21db4a0e1b1d72a4737b9dd6fb1773。Qt5.9/MinGW5.3 i686 Release-O2，actual business_engine/account_client/account_local_rehearsal；EXE无QtTest/report_test_entry，无ffloat-store。继承报告04清单program资料/worker/PPT/503资源，未混未整合年薪/Word方向修改。

固定5608项前验、正常运行后、桌面实际入口后均通过。实际主窗口两次启动/响应/WM_CLOSE→launcher exit0、后台login/CSS200；复用失败02状态的owner凭据文件/密码hash及非空试用期限不变，非splash冒充主窗。桌面新入口C:/Users/22865/Desktop/客户管理本机验收_03_20261030/启动客户管理.cmd，亦实际两次开启精确主窗并正常关闭；首次创建独立owner后重复启动保持，不在日志/GitHub输出凭据。退出后本次服务停止、18787不留监听。隔离SQLite backup→restore19表，计数、授权/试用、owner hash、integrity及foreign_key均通过，非生产恢复。

账号服务44P、Qt全链62P含4报告导出、启动器6P、流程11P分别记账；85a helper仅注册/已登录×1248×828/1360×860四图一次完成并全看，脚本更新不重拍，无实际EXE/后台/报告新增截图。协调固定head源码续审关闭发现；最终包协调独立核验与用户试用结论另记。所有私有证据在artifacts/customer-management-implementation-20261030，具体凭据及已保留失败见[实施记录](customer-management-v2-20261030.md)。local01/02保留不交付，原04/年薪入口与完整回退保持。

本包仅当前电脑的loopback隔离验收，不能复制为跨电脑客户包。scm.uf-tree.com仅后续目标，未部署/改生产库或DNS，社保独立后台来源及现役部署身份仍未知。PR165/106 Draft未合；85df真实CI两项failure原因未知，本次文档head另核。GCM受限的远端checkpoint均为分支非tag、本地annotated tag保留，远端tag待补。协调已独立逐项核5608文件bytes/hash零差异、读恢复与桌面两次正常关闭回执，核定固定local03可供用户本机内部验收；用户尚未试用。实际上云另核服务器身份/备份/升级/容量，不因本机通过自动合并或发布。

## 2026-10-30 客户管理Windows本机启动适配

同Issue105/Draft PR165，base/源码回退2bce172beb630c3fb36b759a824efff37afa3e3a，检查点checkpoint/20261030-customer-local-runtime-api。local02完整前验5608通过，但真实启动两次均因PID就绪超时、未起主EXE，smoke-evidence-02保留；失败期间owner与凭据持久保留，未改旧包。新真实子进程测试证实venv redirector PID与Python进程不同，另真实HTTP检查admin CSS404。先保2红失败再改用真实解释器+同venv依赖路径，PID/Job归属与bind记录一致；仅loopback启动器提供StaticFilesHandler。组包从固定Git对象取启动器，并核EXE复制前后不变。

启动器定向6P/0F，包含真实进程PID和真实HTTP静态资源；app与85a仍无差异，原62P、EXE9d146b及helper77988e2b/85a四图证据保持，未重编/重拍。Runtime pending:checkpoint/20261030-customer-local-runtime-api，新local03待组及实际启动/关闭/重复持久状态/前后全项验证。local01/02冻结不交付，完整回退仍原报告04。下一步固定head续审并完成local03证据；无生产/合并/客户发行。

## 2026-10-30 客户管理启动器身份修复与有限视觉

同Issue105/Draft PR165，base/源码回退85a828325767442c7d231565066b50e20b6f2ea8，检查点checkpoint/20261030-customer-launcher-identity-api。协调Spec指出预检端口释放后可能被foreign服务抢占，单health200不足以证明本child就绪；真实隔离foreign HTTP200红测1F已保留。现child真实bind后在ACL状态路径原子写本次随机nonce/PID/port，父进程核对且检查存活，启动前清旧ready、启动后持续监控，仅终止自有client/server。4项启动器定向测试通过，缺/旧/错ready、服务退出、过早正常退出不可冒充startup通过。

产品代码未变，实际EXE仍源于85a，SHA9d146b0993302a1f2122cbe2199ee7a08e21db4a0e1b1d72a4737b9dd6fb1773；helper77988e2b0d36d4924154878bdeb3befd7cf93488cd3c67cb99dd20a451356819。已按协调批准一次4PNG全部捕获并逐张实际查看：9823b840e07d，注册/已登录×1248×828与1360×860、96DPI/DPR1；无裁切或泄密。只属85a的Qt helper四态，不是实际EXE截图或全产品视觉；脚本变更不重拍。该轮58P/0F只省略已跑的4报告导出，前次全62P/4实际报告证据保持。

local01 source85a已组清单5608项、manifest95d2357a14960ee774adf797c5e98b9c4a4c9cc20b8fab22e1fb78958ea81532；因启动器问题冻结保留不交付。Runtime pending:checkpoint/20261030-customer-launcher-identity-api，新local02待组/前后验证。PR165原85a GitHub两个regression-checks failure、原因未知，本head另核。下一步固定修复head续审并验证local02启动/退出/重复启动持久状态和完整包身份；不部署/合并/客户发行。

## 2026-10-30 客户管理v2私有桌面候选

关联[Issue105](https://github.com/jmgim6276-arch/caishui-suiyue/issues/105)，新树分支codex/customer-management-report04-20261030、固定base/源码回退fde7e302526f496427ca3fc0a86ee4ca02c9d075，PR目标codex/report-center-customer-template-20261029及报告04前序未合依赖保持，不含PR164年薪或后来报告方向修改。拟检查点checkpoint/20261030-customer-desktop-v2-api。仅账号私有Client/Widget、定向tests/docs、新增customer-v2-*隔离脚本；无WorkAuthorization/MainWindow/moduleIds/.pro/全局样式改变。

固定服务e9096c61334915ad5bf082c4009741a53e9a8590/[Draft PR106](https://github.com/jmgim6276-arch/caishui-suiyue/pull/106)，不是本仓历史四设备backend。实现v2手机号/一次24小时试用提示、两设备、后台换机/重注册、非空密码且无128位截断、64KiB JSON预算和旧DPAPI迁移。[本阶段记录](customer-management-v2-20261030.md)说明接口、真实测试和边界。

完整账号业务helper与实际本机主程序Qt5.9/MinGW5.3 Release-O2已编，最终62P/0F（58功能+4无图几何）含4份匿名HTML/PPTX导出和无财务标记上传，几何为1248×828/1360×860、96DPI/DPR1；0图。内部组包/脚本/视觉尚待核定，Runtime pending:checkpoint/20261030-customer-desktop-v2-api。未连接生产scm、未迁移真实库或发布；旧报告04/年薪包不变，04 source1b4d793f62074ec3a10828c4424a9e61b065c17d及其清单保持，仍为完整运行回退。

服务e909 GitHub checks三个failure原因未知；本桌面head CI另核。GCM无非交互凭据，连接器无tag写接口，协调ACK以固定SHA+远端checkpoint分支记录，annotated tag仅本地且远端tag待补，不把分支冒称tag。下一步固定新head审查与独立候选前后校验，通过无图几何后提交精确四图计划核定；不合并/部署/客户发行。

## 2026-10-30 核对流程修复04内部验收收尾

拟文档交付检查点`checkpoint/20261030-report-center-review-delivery`，base/源码回退1b4d793f62074ec3a10828c4424a9e61b065c17d。Runtime verified且不随文档head改变：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`。独立完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577；Qt5.9/MinGW5.3 i686 Release-O2，无ffloat-store，worker/library/PPT及资料基线沿用已验收05。

用户03反馈的邻格表号污染、空编制单位元数据、空关联来源已修复；严格完整覆盖的发票Sheet自动采用，真正差异仍待选。默认仅待处理项，可展开全部，一次综合财报选择带出另一类未选表，应用后重算；权限/身份/来源冻结不绕过。模型25P、生产reader21P、UI20P；ffede的综合48P/1专用oracle skip按原提交继承，未冒称本次重跑。协调源审P2续审关闭。[反馈实施记录](report-center-review-feedback-20261030.md)包含各红绿与真实路径。

04自身5581项运行前/后/桌面启动后均通过，实际CHECK_COPY及桌面校验exit0，实际EXE health/install exit0。用户原7文件同源MainWindow路径HTML+Word3P（49表42图），匿名四表另3P（37表34图）；不是打包EXE报告操作自动化。实际Word/冻结参考XML相同、有序块/格/图对账通过，原随机图差异单列；Excel6868原格、PDF1334格/190数值、实际首HTML及DOCX8357展示格通过。PDF独立原reader模型为历史复用，仅在3原PDF SHA逐一不变后比较新04输出，不称本次新reader模型生成。

新4态均实际查看，capture-index SHAe50aed500d668bc2440c188822d71b29b56ae98737fd0a49dfb1d6ff88f5d5d7；fresh reviewer同时打开用户失败图，五段完整、disposition ship、无material fixes，仅新4个Qt态。documenter完成，仅同步PRODUCT本scope，DESIGN/sidecar不变，旧叙述漂移披露未修。4/4图一次完成，无追加，无新HTML/Word像素、非全文审查；旧03图只作不变样式证据。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate04`。

新桌面入口已备`C:/Users/22865/Desktop/报告中心核对修复验收_04_20261030/启动报告中心04.cmd`，含说明、校验、匿名资料及2份本次实际生成的匿名HTML/Word样例。原客户报告仅私有QA，不复制入匿名样例。实际桌面CMD拉起精确04自有进程36812、窗口响应，随后只结束该测试进程；旧03/05和annual未改。本包不含PR164年薪改动，保留原年薪入口。最终交付回执待协调核定后提供用户试用，Issue103仍待本阶段反馈。

PR162 Draft未合并、固定base54670d9及前序依赖保持。source1b4 CI41005191367实际failure，原因未知；本次文档head另核，不以本机结果替代CI。另一电脑/Chrome、正常打印、新全文Word/WPS排版仍未扩大验证，旧图裁切/拥挤保持。源码文档回退1b4，内部03冻结保留，完整已验收回退05。下一步协调核对最终head/tag/CI/桌面回执后，用户从独立04入口用原资料验收；不合并、客户发行或清理。

## 2026-10-30 空企业名元数据边界续修

拟检查点`checkpoint/20261030-report-center-review-empty-company`，base/源码回退ffede909e0f397554de1263d61cf3826a7281ab3。协调Spec续审复现P2：编制单位为空时取右侧独立表号仍伪混企。新增匿名红测覆盖独立表号/日期/期间/单位/币种9值，修复仅在标签值边界将明确元数据保持为未知，不继续抓其他列，不全局删合法名称子串。模型25P、生产reader21P、UI20P；综合48P/1专用oracle skip沿用ffede适用范围，不冒称本次重跑。

业务及验收helper重新编译，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。Runtime仍pending:独立04；03/05/annual不改，04尚未组、新图0。[反馈记录](report-center-review-feedback-20261030.md)补P2红绿。下一步固定新head续审，闭环后组04并提交实际身份/4态计划，不能将等待视为已通过源码审核。

## 2026-10-30 用户03反馈：自动采用与待选流程修复

用户反馈核对反复无法通过，03不视为用户验收。拟检查点`checkpoint/20261030-report-center-review-simplify`，base/源码回退5598ccf0770d6d3634f268130c7222dd49fc0ad1，同Issue103/PR162。真实本机复现：仅保留综合XLS仍混企，原因是编制单位邻格表号拼进企业名；冲突来源为空。现按单元格/明确边界识别；完整/基础发票Sheet仅在严格逐行全字段覆盖证明时自动采用完整表，原附件全保留，真金额/日期/ID/行数/方向等差异仍待选。

UI默认仅待处理项目，可展开全部；选择同一综合财报带出另一类未选表，应用后重算剩余项。发票人工选择按文件/方向绑定，冲突精确关联文件/Sheet，权限/身份/冻结/取消不绕过。[本次反馈记录](report-center-review-feedback-20261030.md)含红绿、范围与边界。模型24P、生产reader20P、UI20P、综合48P/0F/1原专用oracle skip；本机7份原输入选择综合财报后ready、全部7附件保留，源数据只本机。新截图0，尚未视觉通过或用户验收。

Release business EXE c6e2ab8892038c481f078571d34a1b080b1ebe057fd6f1b4e8bd7f547dbf2de9已编译；Runtime pending:candidate04，不能当新完整包。现行03 source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75/manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc/EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5冻结保留，旧05/annual不动。下一步固定head协调复核，再独立04及核对态精确截图计划；无新增截图许可、无合并/客户发行/清理。

## 2026-10-30 客户模板03内部验收收尾

拟交付文档检查点`checkpoint/20261030-report-center-template-delivery`，base7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75。Runtime verified且不随文档head改变：source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75 / `checkpoint/20261030-report-center-toolbar-navigation`，完整独立包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_03`；manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc，EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5。Qt5.9/MinGW5.3 i686 Release-O2无ffloat-store；资料/worker/library/PPT与已验收05清单继承，新增明确合成匿名示例，未集成并行annual。

03自身5581项前后校验、实际CHECK_COPY、实际EXE health/install均通过。四表/PDF/同簿进销/多版本分别同源MainWindow生成HTML+Word各3P；9个RCC资源与EXE静态精确匹配。每个Word按本次冻结HTML做有序块/格/图对账，实际与参考XML相同，图差异仅单列既有随机词云/液体等；原税务随机布局让不同生成表数/图数可不同，未拿02固定数冒充03。实际Microsoft Word87→93页，WPS91→93页，37表34图、目录第2页、9一级编号、保存重开和90段跨页通过。

HTML98391291dc5ca9f5930a9b695d860cd95817550047a8072910e5b9fa3f66a414；实际按钮下载并隔离重开048d51672098724e676239204557aea1d383c244b28c43f1465e0459f7a5dc6b，两个填写值保留、初始无未存提醒，原页发起下载仍dirty。另两次重开另存共三轮9章/29画布/41目录稳定，无外部script/link/img依赖；原件hash不变。成品原生HTML导航及下载副本125%长状态导航均通过。

有限视觉7态全部实际查看：3个原生1366×768状态、2个HTML交流状态、WPS Word格式91/93页。首次两张CLI全灰作废保留；协调只批准2次替换，CDP先无图预检后每态1图，累计9次捕获/7有效态，不扩大成全文。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate03`。独立finish-review五段完整，disposition ship且仅这7态、无material fixes；documenter完成对应比对，DESIGN/sidecar不变，仅PRODUCT本scope描述同步。既有设计文档旧布局/视频叙述漂移保留披露，不借机修复。

独立桌面内部验收入口已备：`C:/Users/22865/Desktop/报告中心客户模板验收_03_20261030/启动报告中心.cmd`，同目录含说明、校验入口、三个匿名示例文件夹及4个实际HTML/Word样例。样例复制hash一致；真实桌面CMD启动精确03自有进程，窗口响应，通过后只结束该测试进程，不动旧/annual。桌面校验exit0，启动后5581项再次通过；协调独立5581项亦通过。最终回执随文档head/tag/PR/CI核定，不把此阶段待用户试用记为已验收。

Draft PR162仍未合并，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。7cf8 Source checks40970506266实际failure，原因未确认；文档head检查另查。非另一电脑/Chrome实测，非Microsoft Word像素、全文视觉或正常打印验收，旧图裁切/拥挤保留。01/02均保留不交付，完整运行回退为已验收05（manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc）；旧桌面及annual入口不变。下一步协调核对最终回执后供用户从独立03入口试用并反馈；本包不含PR164年薪修改，两入口可同时保留，勿合并或客户发行。

## 2026-10-30 目录固定栏偏移收尾，准备独立03

拟检查点`checkpoint/20261030-report-center-toolbar-navigation`，base/源码回退8c372b773a15be0125c4878810e030c50272c915。协调复核已关闭全Sheet身份与选择P1/P2。完整02已固定并完成5581项前验、实际EXE health/install、四表/PDF/同簿进销/多版本各3P及静态9资源匹配；但目录跳转标题被新固定保存栏遮住，02保留不交付，03须独立组包。02 manifest3208c180b3796368613b0c277a4dcf9f94313617d9db4d90e655e794fe37b355，EXE4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d。

本次仅报告CSS/outline按实际保存栏高度计算一级/二级跳转偏移，监听栏高与窗口变化，打印CSS清零scroll-padding。DOM红证据标题47.5/13.5低于栏底71.25；修复默认119.5/85.5，窄窗换行、125%缩放、去栏、隐藏栏均通过。模拟隐藏不等同真实打印。完整成品嵌入资源与保存重开仍须03复核，7张视觉尚未捕获。

02实际Microsoft Word正文/表格可编辑、空白/90段填写保存重开通过，86→92页；WPS另存重开通过，PDF90→92页，90段逐项唯一且跨90—92页，COM末页范围不可靠故独立以PDF文字流验证。非另一电脑/Chrome实测，非全文视觉/原生打印通过。附件原格、参考快照及实际Word有序结构对账见[实施记录](report-center-customer-template-implementation-20261030.md)。Runtime pending:candidate03，完整回退已验收05及annual入口不变。下一步重建独立03、复核保存与导航、提交固定身份后按7张预算完成有限视觉及内部桌面入口；PR162依赖链和CI失败边界保留。

## 2026-10-30 全集合身份作用域及追加导入修复

拟检查点`checkpoint/20261030-report-center-identity-scope`，base/源码回退a8cce83bf6714ad7387925c2ffe7c4aa83acff38。继续P1剩余同名/空名不同税号：完整scan在worker内建立一次性匿名等价组，出进程仅scope/组/冲突/未知状态，无税号或税号哈希。新追加会重读完整集合建立新scope，不混用旧组；只按文件指纹重映射人工方向、Sheet、排除选择。同批唯一已确认主体且只匹配一方时可自动采用新文件，两方都匹配仍核对。select再次检查保留原件及冻结副本hash，纯附件也执行。

RequestToken绑定sourceIdentities，生成器在全不选及多组选择均拒绝已知冲突/跨scope，未知税号仅“未完全核验”确认，不能覆盖已知冲突或异名。追加失败保留旧选择，失败结果不自动重规划为成功。普通综合48P/0F/1专用oracle skip、UI18P（追加/人工方向/排除重入换向）、Python18P/生产reader19P；新增生成器多组合定向3P。去重别名也逐个绑定原件hash，第二来源改动使旧核验和发布失效，附件仍1份。具体红绿及当前oracle见[实施记录](report-center-customer-template-implementation-20261030.md)。

Release business EXE 4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d，batch源a21deb5e8151e57b66fdfd66b12aab94be5e47dd1fd7e4145d6f241dd9d009d8；尚未组新完整包。Runtime pending:candidate02，01继续停止交付；已验收05不变。下一步固定head给协调者P1续审，未核定关闭前不组02/不捕7张视觉。PR162及依赖链、CI失败/Office未验边界保持。

## 2026-10-30 HTML下载状态独立修复，P1仍待补齐

拟检查点`checkpoint/20261030-report-center-save-state`，base/源码回退df23c0b5b36b2f2eeb32be0fa3cbf977e79fa37e；仅exchange.js与阶段文档。下载发起不再清除原页dirty，副本中的提示按已包含的交流内容初始化。旧完整HTML仅替换本次JS的实际按钮路径：模拟阻止下载红→绿；真实Edge下载落盘39312251字节/hash1e421c267e02a18a7f77470b6b0a8e2661aaac919d565e4b610ad0659da2fffa，重开九章/31画布/41目录及填写文字保留，未修改时无关闭提醒。最终EXE嵌入资源验证仍待，不把注入测试等同最终包。

协调续审P2已关闭，P1仍有“同名或空名但税号不同”反例；原名称冲突修复不足，接下来在worker原始身份仍在内存时补全冻结集合的匿名等价组/冲突状态，不输出原税号/hash，并覆盖跨批追加、换方向/排除/缺ID。02与视觉仍等待；01保持修复前证据，已验收05不变。Runtime pending:candidate02，PR162/依赖链与CI失败边界保留。

## 2026-10-30 全Sheet冲突修复及工作表级选择

协调复核568e355发现全Sheet身份遗漏及同簿同类冲突漏提示，候选01停止交付/视觉并保留：manifest8dc5eea58ddb6dcc61ebdbfdabea80f7f7fffc6ba57156c0bf1d5486db5366a2、EXEcde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb。拟新检查点`checkpoint/20261030-report-center-sheet-selection`，base/源码回退568e355，Runtime pending:独立candidate02，已验收05与annual不变。

已补财报具体Sheet选择、每张发票Sheet方向与分析版本，支持同簿进销分别取分析副本；整簿附件仍1份，全部Sheet本方企业核验独立于正文勾选。XLSX仅过滤workbook表引用，选中Sheet/样式/共享字符串/公式缓存等part原字节保留；XLS副本只采用生产reader标量缓存值，不计算公式或替代原表附件。原件hash/Sheet索引名/角色/副本hash冻结到请求，分析前双hash核验与发布前fingerprint保留。均为报告私有改动，无公共reader/算法修改。

实际结果分别为Python17P、生产reader11P、UI17P；普通综合46P/0F/1skip（仅新增严格随机输入对照case须oracle）。既有oracle生成私有随机固定副本，新增Sheet→独立工作簿完整financial/tax/closure HTML对照3P/0skip；旧原报告独立对照另3P/0skip。脚本/原源/生成源hash见build/oracle/oracle-src/manifest.json。未删图表或排序放宽；产品随机行为不改。原两次随机对照失败、重用目录导致Publish保护失败与修正后新目录结果均保留。[实施记录](report-center-customer-template-implementation-20261030.md)有证据路径。

下一步固定提交供协调者P1/P2续审，复核后才准备02与7张预算的视觉；实际Word/WPS、完整包前后核验仍未完成，01不得作为可验收交付。

## 2026-10-30 客户模板核心实施，运行包仍待验证

用户已明确“确认进入实施”，授权[第二版及全Sheet补充](report-center-customer-template-plan-v2-20261029.md)。实施起点dd28ffa0de4246526c6a1eb4cf5dd7c31c9c71f8，拟检查点`checkpoint/20261030-report-center-template-core`，仍Issue103/Draft PR162，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。产品修改局限报告私有页、batch、生成/文档、Word桥/写入器和qrc私有资源；无公共授权/MainWindow/工资改动。

已实现六行统一全Sheet导入、五组正文选择且全部附件保留、横排参数/股权局部滚动、末尾两空白交流区、原生Word写入、完整HTML另存。分suite证据：综合44P；Word21P无跳过；界面16P含七个菜单真实Qt文件选择框导入四Sheet（未称系统原生选择器）；Python批量15P、生产reader6P。32空来源组合检查筛选及旧请求拒绝；另补实际数据选择及附件格对账，详见[实施记录](report-center-customer-template-implementation-20261030.md)。首轮失败及夹具超时不改写为通过。

完整HTML实际Edge九章/31画布/41二级目录，填写特殊文字后连续另存重开两轮通过，文件39322053字节；隔离配置/域名解析阻断不等同另一电脑或Chrome实际验证。实际Word/WPS、有限视觉、完整包前后固定检查仍待完成。私有Release business EXE已编译，SHA256 cde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb；此处尚无新包验收声明。

Runtime pending:客户模板candidate01。已验收05保持92cd5d289793cf71f933fad25a60fa8de04891bb，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc；未覆盖旧目录/桌面入口。源码回退dd28，完整运行回退05。下一步固定核心提交后完成native Word/WPS及候选包核验，并按协调者7张预算审查新增视觉；旧图表裁切/拥挤边界保持。

## 2026-10-29 第二版补充：任一入口逐Sheet识别，仍仅方案

用户明确为减少操作，从资产负债表行或任意行上传综合工作簿，也应识别全部Sheet并自动填到对应资料行。[现行第二版](report-center-customer-template-plan-v2-20261029.md)已补“工作簿→Sheet→资料类别”统一路由：入口不做类别过滤，正常识别不逐表确认，冲突才核对，文件只冻结一次、附件不重复，不自动改变正文勾选。现有分类器有逐sheets遍历基础，本轮仅运行旧合成三Sheet定向回归1P；四Sheet真实文件/所有入口及新UI仍待方案验收后实施验证。

检查点 `checkpoint/20261029-report-center-plan-all-sheets`，增量base/文档回退1aed90d25c3f79a45edae217d46466654b5420dc；PR162固定base仍54670d9，依赖161及前序不变。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，仅两份文档修改，未编译或改产品。桌面现行入口及“第二版”副本同步；下一步用户验收补充后的方案再实施。此前CI失败及未验范围保留，当前head检查另查。

## 2026-10-29 客户模板第二版：先核共用资料，方案仍待验收

用户最新修订覆盖第一版附件排除规则：[现行第二版方案](report-center-customer-template-plan-v2-20261029.md)明确五组勾选只控制正文，全部保留且可读取的上传表格进附件；现金流量表与科目余额表均有独立资料行且仅附件；参数横排于股权上方（建议位置）。源码只读核查：资产负债/利润共同进入CWBB，供财务与税务；资产负债期末另供现有科目建议；进销项单独InvoiceAnalysisResult，股权手填；税务当前无额外发票/现金流输入依赖。此为实际消费者清单，不是已实现的新布局。

检查点 `checkpoint/20261029-report-center-customer-template-plan-v2`，base/文档回退9cc013598d187d793335203fe61dd8a83aa19659；仍同分支Draft PR162/Issue103，目标批量报告分支及161→160→159→158→157→155未合依赖保持。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc。仅文档更新，未修改/编译/运行产品，无新功能或新视觉验证。第一版及其CI40850447716 failure原因未知保持历史；当前检查点CI另查。

桌面现行入口“报告中心客户模板_分析及实施方案_20261029.txt”同步第二版，另提供“报告中心客户模板_分析及实施方案_第二版_20261029.txt”；旧版保存为“报告中心客户模板_分析及实施方案_第一版_历史_20261029.txt”。下一步先核对共用关系及第二版方案，用户验收通过后再实施，不把方案修订当开工批准。

## 2026-10-29 客户模板第一版历史（已由第二版替代）

用户已明确上一阶段batch_05验收通过，记录于[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102#issuecomment-6491605309)。新的[Issue103](https://github.com/jmgim6276-arch/caishui-suiyue/issues/103)按用户要求先提交[分析及实施方案](report-center-customer-template-plan-20261029.md)，方案通过后才修改产品。已确认按财务/税务/进销项/科目建议/股权五组选择，未选正文及专属附件排除、共用资料保留，HTML交流可填写并另存完整文件；本期先离线文件分享。方案包含全宽资料区、下方参数与可局部滚动股权、统一导入菜单、末尾两空白交流子节及32种组合的验收范围。全不选生成交流空白模板等建议随本方案待整体验收，不视为已实施。

本分析检查点 `checkpoint/20261029-report-center-customer-template-plan`，base/源码回退54670d95572a04465e9d71b7b4b8e3e9ae59990f；独立分支codex/report-center-customer-template-20261029，文档PR目标codex/report-center-batch-import-20261028，161→160→159→158→157→155未合入依赖保持。Runtime unchanged：92cd5d289793cf71f933fad25a60fa8de04891bb / 已验收batch_05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7、EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc，本次两项哈希已只读核对。完整运行回退仍已验收05，旧Word反馈03继续保留。

本次只有文档和静态核查：已有真实HTML约37.9MiB，8内嵌章节、50处内嵌加载依赖，未发现外部script/link/img等加载地址；源码已有EmbedAssets，但Word桥/写入器等仍有八章假设。此为方案证据，不等同新增功能、另存持久化、跨电脑兼容或新UI视觉通过。此前CI失败和交互/打印未验等原边界保留；本检查点CI另查。本轮无编译、运行包修改、产品实现或部署。下一步用户验收桌面“报告中心客户模板_分析及实施方案_20261029.txt”；确认后再认领实施及安排原生布局/新报告验证。

## 2026-10-30 年薪两项修复：用户已验收，待具体整合授权

用户在本任务会话明确反馈“验收通过”，范围为年薪规划每月社保/公积金即时回显和顶部11页签文字裁切修复，见[Issue104验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104#issuecomment-6513482010)。协调已登记同一结论。报告客户模板新需求独立待反馈；PR163/164仍未合并，下一步等待具体整合授权。

本次仅文档登记，检查点 `checkpoint/20261030-annual-report05-acceptance`，base/文档回退 `b8dc5eeb662f72ecf596bd236e9f1ce5f125921b`，Runtime unchanged:`f6d95c1aee8672870d994c4b5539037fc5a61ceb`。验收包仍为 `Caishui_20261029_annual_report05_01`，manifest `6d42d5e0d277d0c97a81af8d611955131f6cd8dc61c7e69ac2673f9f20749208`，EXE `7ea921f0ea64cb097ae046fff0773a8f387da1256d37a08ce74527a3c4c8c59c`；包、清单和旧交付凭证均保持原身份。详见[模块记录](annual-report05-trial-20261029.md)。

本轮验证文档与流程门禁，不重跑或重记旧业务测试。旧交付b8的CI三项failure、无steps且日志404、原因未明仍保留；本文档检查点实际CI另在PR164交接回执登记。用户验收不扩展为干净Windows验证、CI通过、主线整合或客户发布。

## 2026-10-29 报告05 + 年薪修复内部试用包

本模块交付检查点 `checkpoint/20261029-annual-report05-trial-delivery`，base/源码回退 `f6d95c1aee8672870d994c4b5539037fc5a61ceb`，Runtime unchanged:f6d95c1。此阶段仅文档及证据，实际组合 EXE 来源为 `checkpoint/20261029-annual-report05-trial-source` / f6d95c1；不要用文档 head 冒充。Draft PR164 目标报告批量分支，依赖 PR161 与 PR163，未合并。

独立完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261029_annual_report05_01`，manifest `6d42d5e0d277d0c97a81af8d611955131f6cd8dc61c7e69ac2673f9f20749208`，EXE `7ea921f0ea64cb097ae046fff0773a8f387da1256d37a08ce74527a3c4c8c59c`。固定 report05(54670d9/实际92cd5d2)+年薪f83组合，147依赖对象复用、3对象重编完整链接，5571资源保持05原字节；worker与养老金503保留。

新包与原05均前后5572/5572通过。年薪15P含88原始算例对照、报告16P含真实点击往返、匿名HTML/Word3P、实际EXE health与CHECK_COPY exit0，workflow11P及两项静态检查通过。实际新包PID26120出现响应主窗口后已结束；此前隐藏测试PID472已结束，原05 PID25332及旧入口未动。sky/cua native pipe不可用，未完成实际EXE交互或视觉验收，不把同源helper混称为实际UI通过。失败回执均保留。

独立桌面目录 `C:/Users/22865/Desktop/报告05+年薪内部试用_20261029` 已备，协调独立核验前不给用户新入口。源码f6的CI三次failure，无steps且日志404，原因未知；交付head即时CI另见PR164回执。尚未用户验收、干净Windows验证、合并或客户发布。详情见[组合记录](annual-report05-trial-20261029.md)；下方统一及报告05身份继续有效。

## 2026-10-29 年薪修复叠加报告中心 05：独立试用源码

本模块源码检查点 `checkpoint/20261029-annual-report05-trial-source`；base/回退 `54670d95572a04465e9d71b7b4b8e3e9ae59990f`。协调授权从报告中心05交付源码叠加 PR163 固定 `f83e1b9373f8739ad03f7f5877e8f375d9fbe114` 的三个文件；目标 `codex/report-center-batch-import-20261028`，依赖 PR161 与 PR163，均不合并。

源码阶段为 Runtime pending:`checkpoint/20261029-annual-report05-trial-source`，仅固定组合，尚未构建新包。原报告05已验收身份和入口继续保留，见下节。后续构建、运行和交付详见[组合记录](annual-report05-trial-20261029.md)。源码阶段新增说明因 PowerShell 管道默认编码产生问号，交付阶段已用 UTF-8 修正，不重写源码检查点或 runtime 身份。


## 2026-10-29 报告中心批量资料内部验收交付

交付检查点 `checkpoint/20261029-report-center-batch-delivery`，base/源码回退 `92cd5d289793cf71f933fad25a60fa8de04891bb`。本次仅测试及文档变更，Runtime unchanged：`92cd5d289793cf71f933fad25a60fa8de04891bb` / `checkpoint/20261029-report-center-period-pagination`；不以测试/文档head冒充EXE来源。[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)仍叠加160→159→158→157→155，未合并。Issue102保持待用户验收反馈，不代表客户发行。

唯一该模块交付候选：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261028_report_center_batch_05`，manifest `c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7`，EXE `63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc`。Qt5.9/MinGW5.3 i686 Release -O2无ffloat-store，worker和养老金503资源基线沿用已验收03。运行前、后、桌面实际启动后及协调独立5572项均通过；实际health/CHECK_COPY exit0。完整回退仍Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e，manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5，本轮后验5572项通过；旧候选与失败不删除。

桌面入口：`C:/Users/22865/Desktop/报告中心批量资料验收_20261029/启动报告中心.cmd`；同目录含校验入口、验收说明、匿名资料和真实/匿名HTML+Word样例。实际启动精确05 EXE并出现响应窗口，样例复制哈希核对通过。私有完整证据根 `C:/Users/22865/Documents/paseo/artifacts/report-center-batch-20261028/candidate05`。

最终：实际full/xlsx/pdf各3P；Excel6868原格、PDF1334原格190数字、HTML/Word8357展示格一致；参考快照9149格42图精确对账。首次Word与参考XML相同，完整资料39/42图字节一致，另3图为词云/液体/DOM复采差异另核语义。实际Word raw151页/WPS155页47表42图，目录2及保存重开；交付WPS副本再由Word保存重开155页，匿名交付副本88页，两软件结构保持。

WPS有限ship：73变化图全部实际读，82页追溯（22来自04、60来自01），155页页脚核验通过；标题首数据、空尾独立续页及发票期间修复已评分resolved。HTML实际Edge打印124页41横向，6517非空值找到；8页打印视觉有限ship。不是全155张新读或全124页视觉，也不是浏览器互动/Word原生打印验收。正文既有图内裁切/拥挤、孤立编号和原空网格空间占用保留为范围外限制，未改分析内容。

日期12P、Word20P0F0skip含实际取消；最终UI15P含1366×768/100%、十股东、授权变化和Qt默认打开失败保留文件/路径提示。UI首轮裸字符串章节计数被CSS误命中，改为真实section匹配后15P，旧失败保留。批量13P、投影7P、reader4P、03业务32P及ZIP真实等价按原来源记账；32P非独立oracle。92cd CI Source checks 40816699398两次failure，jobs123259339519/123273988905无steps，首日志404，原因未知；当前交付检查点CI须另查，不能沿用cc81成功。

实现与内部验收材料已备。下一步用户从上述桌面入口试用并反馈；不自动合并、客户发布、清理或扩改正文图表。逐项范围证据见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-29 最终验收期间与附件分页收尾

检查点 `checkpoint/20261029-report-center-period-pagination`，base/局部回退 `cc81c037c87bfea52b3d3739d01b6ea0fff98f15`，Draft PR161及未合入依赖不变。完整04已生成，Word150页/WPS152页，48表42图、目录2、保存重开；实际HTML/Word附件8357展示格对账通过，04及已验收回退03前后5572项通过。cc81 Source checks run40753938244成功，历史失败保留。

04视觉仍FIX：90变化页实际读、62按旧图映射复用；PDF附件标题只带元数据及空尾续页需收尾。HTML8页定向读取证明所选宽表/续页可读，但封面发票时间戳未识别期间。现仅私有元数据支持严格日期+有效时分秒，不截垃圾、不转换时区；十组真实reader→Build正反例12P，未知部分仍触发确认。Word源表将前置元数据/业务头与首行绑定，少量空尾与最后非空行绑定，保留所有源格；Word20P0F0skip，实际取消已跑。完整程序和原生生成helper重新编译通过；05实际生成/有限视觉和桌面入口尚待完成。

Runtime pending:`checkpoint/20261029-report-center-period-pagination`；04保留不交付，manifest `5948d812067bb6d6f4276b1fa0a0f012e5ea297a57ef7f3238eaae3bcd413ba1`，EXE `b430456f07d3ed67848fa6094ddc37b8242a70c26b9f3eff4fb6b81b513a790a`。下一候选独立batch_05，不复用04截图预算；完整回退仍已验收Word反馈03。正文旧图内裁切/重叠等范围外观察保留，不改财税计算或源文案；无合并、客户发布或清理。

## 2026-10-29 多层表头逐级证据修正

检查点 `checkpoint/20261029-report-center-header-ancestors`，base/局部回退f563528a5c81f60f65727d27950262503fd90d11，Draft PR161和依赖不变。协调P2续审指出三层表头仅顶层合并时仍可能丢中间层；现在每一上级关系均须有本列证据，任一级未知即重复原业务多行。Python/C++保持一致；投影7P新增完整/仅顶层/无合并对照，真实327原行不变；Word回归记录在ancestor-header-results.txt。03固定f563528的业务全套32P，默认模式非独立oracle。

Runtime pending:`checkpoint/20261029-report-center-header-ancestors`，下个候选04须等该P2固定复核再组装。03保留不交付：manifest f804b8e3a89521f29e19580fc839bf53adccb0cb7fc060f8a2def8c83b93318b、EXEc8edaf03e90f5d1014bf028ab507e5e49b9d9d57df5771fb7e91653c6923b1be；5572前验、health/full3P，WPS152页47表42图目录2及重开。新旧映射89变化/63匹配，未捕新图；Excel6868格、PDF1334格及9152格参考快照通过仍只属03。下一步P2复核、最终完整包/样例/变化页、实际Word/HTML、前后校验与桌面交付；完整回退仍已验收Word反馈03。

## 2026-10-29 续页父表头关系修正

检查点 `checkpoint/20261029-report-center-header-parent`，base/局部回退132456b3eb20ffba784421ec710ee0f150b7d854，继续Draft PR161。协调Spec P2发现合成贷方列缺上级期间，故候选02不交付、93张变化页未捕获。现仅依据XLSX明确合并范围传播显示父标题，原格不填；证据不足时Excel/PDF重复原业务多行表头，不猜填父子关系，原数据行不变。派生表头也应用公司掩码。

投影7P，Word19P0F0skip；真实余额表三组合并父标题核对通过，327原始行/3270含行号单元格与旧呈现器一致。Runtime pending:`checkpoint/20261029-report-center-header-parent`，下一候选独立batch_03。02保留：source132456b、manifest b1db690493562c23cb13adc340a2829743e334303d021dbcc7d8ceac52f8f16e、EXE3130795a575f4ad1cf7aa6d6163cdd714e5e0336affc6d5e8fb8149ee6373472；5572前验、实际health/CHECK_COPY、full/xlsx/pdf各3P，WPS155页46表42图目录2。旧170→02的93变化/62匹配仅供预算，不是视觉通过。CI132456b的Source checks40745451459 failure，job无steps、日志404，原因未确认，不沿用付款原因。下一步重建03并固定成品/页数/映射，再核有限捕获；完整回退仍已验收Word反馈03，无合并、客户发布或清理。

## 2026-10-29 附件表头与打印修正进行中

本模块检查点 `checkpoint/20261029-report-center-appendix-layout`，base/局部回退 `9a51b3dddf68bee2ac671c00086fce767c39801d`，仍Draft PR161叠加PR160及原依赖。附件合成业务列标用于续页，原始表头、元数据、空格及数据行原序保留；PDF数字采用最短往返表示，非发票列宽兼顾正文与表头，标题链绑定；HTML打印附件转外层横向表格。财税计算、正文及已确认删除范围不变。

Runtime pending:`checkpoint/20261029-report-center-appendix-layout`，下一完整候选独立batch_02。已有batch_01仍固定9a51b3d，manifest 44e9f2a2435d9f3fa9aafbbcfe52e7d1ae0687868528480807364cb2dd1da08d、EXE 831889200f24e19bd691a9335a5244ef992885dbdf0f635f3ce9e62438ea4702，不覆盖。完整回退仍已验收Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节身份。

新投影4P，Word完整19P后表头补充断言4P；原生完整资料生成3P。诊断03 WPS155页47表42图、目录2、保存重开；Excel6868格及PDF1334格/190数字与原模型、实际Word、冻结HTML一致，Word参考快照全部9152格/42图逐块通过。前版170页fix和171页六图fix保留；155页未视觉验收，不能宣称ship。下一步最终源码重建并固定新完整包，复跑Word/WPS/HTML和有限变化页复核、前后清单及桌面入口；不合并、客户发布或清理旧证据。详见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-28 报告资料核对窗口修正

本模块检查点 `checkpoint/20261028-report-center-batch-review-ui`，base/局部回退 `546253449064a33645b600e5a860b4e0ed1a5c91`，仍Draft PR161叠加PR160及原依赖。核对窗口直接显示原因、对应文件和处理方式，支持说明区局部滚动，按钮改为“确认核对／取消”。同源MainWindow在1366×768/100%默认、十股东和核对框三张已复核；FIX后仅核对框补1张，默认/十股东沿用旧图及几何回归。独立reviewer对F1/F2评分resolved，有限ship不等于报告或完整EXE验收。

Runtime pending:`checkpoint/20261028-report-center-batch-review-ui`，拟独立候选Caishui_20261028_report_center_batch_01；回退03包/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节固定manifest/EXE不变。旧03包曾仅sitecustomize.pyc缓存漂移；失败凭证/文件保留，从02取与原清单精确匹配字节恢复，清单未改，5572项复验通过，未查明写入源。下一步新包前后固定校验与真实Word/WPS/HTML长表排版、逐格和图形语义验证，再给桌面入口。无合并、客户发布或旧包清理。

## 2026-10-28 报告批量导入边界修正

本模块检查点 `checkpoint/20261028-report-center-batch-guards`，base/局部源码回退 `3fa75545ff0e1406275b00bcc013aa86161cdf3d`，继续[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)，目标PR160及未合并依赖不变。混合主体、逐表附件投影和导入权限三项协调评审问题已修正，新增冲突/缓存/冻结副本检查；详见[阶段记录](report-center-batch-import-20261028.md)。

本机批量13P、投影3P、生产reader4P、原生UI/权限14P、冻结/原表定向4P、实际发票reader与旧adapter exit0；Word取消定向3P。最终完整EXE、HTML/Word/WPS排版及桌面交付仍未完成，不能当作验收通过。Runtime pending:`checkpoint/20261028-report-center-batch-guards`；当前完整运行回退仍已验收03包/source f72945657a1a06806c8544af1fc1767641cd3e6e、manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5。Qt5.9/MinGW5.3 Release -O2、worker和养老金503资源不变。

下一步同源MainWindow三张定额Qt窗口截图（默认/十股东/核对框，1366×768/100%，不替代完整EXE验证），再完成实际报告和独立完整包；不合并、不客户发布、不清理旧包。

## 2026-10-28 报告中心批量导入进行中

检查点 `checkpoint/20261028-report-center-batch-foundation`，base/源码回退 `ad3461f1854e9e38ff54b3c37c1f65dcf32904cb`；分支 `codex/report-center-batch-import-20261028`，目标 PR160 分支，160→159→158→157→155依赖不变。关联[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102)和[实施证据及待办](report-center-batch-import-20261028.md)。用户已授权实施，尚未本阶段验收。

批量导入12P、投影2P、附件14P、原生界面10P、同源页面XLSX/PDF双格式各3P；Word17P/0F/1skip（实际取消待复跑）。完整business编译通过，最终新包未构建/交付；不把页面helper等同实际交付EXE。记录保留启动DLL失败、828高度两红、原税务随机图数导致的固定断言失败。

Runtime pending:`checkpoint/20261028-report-center-batch-foundation`。仍回退已验收03包/source `f72945657a1a06806c8544af1fc1767641cd3e6e`、manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`；Qt5.9/MinGW5.3 Release -O2及养老金503资源沿用。下一步完成导入边界/完整原表对账、实际Word/WPS和页面3张视觉，再准备新完整测试包与桌面入口；不合并、客户发布或清理旧包。

## 2026-10-28 Word 反馈修复内部验收入口

当前本模块交付记录检查点 `checkpoint/20261028-report-center-word-feedback-delivery`，base／实际Runtime均 `f72945657a1a06806c8544af1fc1767641cd3e6e`（`checkpoint/20261028-report-center-word-binding`）。本检查点仅收尾文档，不冒称用文档head重建EXE；Draft PR160目标及159→158→157→155依赖不变，均未合并。

独立完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_feedback_03`；manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`。5572项前后校验、实际EXE健康／CHECK_COPY、同源原生页面xlsx/pdf各3P通过；页面helper不称实际EXE UI自动化。worker、养老金503资源及Qt5.9/MinGW5.3 Release -O2基线沿用旧Word_01，旧01/02/统一包均保留。

桌面 `C:/Users/22865/Desktop/报告中心Word修复验收_20261028/开始报告中心验收.cmd`，同目录Word示例为已复核WPS保存副本，SHA `ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4`。原始UI导出另留，打开／编辑后更新整个目录；示例不是原始导出字节。WPS91页34表35图／目录第2页，Word原始88页、WPS副本转Word91页，均保存重开通过，Word普通打印未验。

最终有限 `ship`：F1/F2/F3评分resolved，45变化页新看，46页按有序文字／0.01pt几何／对象／原图流匹配旧已读页，逐页核新页脚；不是全91页重新阅读，也不是新旧同页号复用。完整旧93页fix、恢复评审事实及前期失败均保留。初报46变化/45复用已纠正；原表数据267坐标／350含表头、4表→6物理分列表，早期440误报不沿用。证据见[反馈交付](evidence/report-center-word-feedback-delivery-20261028.json)及[阶段记录](report-center-word-feedback-20261027.md)。

本机Word17P、流程11P通过；业务31P／附件14P／删文3P为此前1cfc验证，未改其算法与解析。Runtime源码三项云端failure均已核为付款／额度导致未启动，文档head另查。不将云端失败报通过。源码局部回退f729456，完整运行回退旧Word_01/source f902d8d及既定三hash；下一步用户验收本桌面版本，未授权合并／客户发布，干净Windows、全主题／全产品与Word普通打印仍未验。


## 2026-10-28 Word 语义分页修正

检查点 `checkpoint/20261028-report-center-word-binding`，base／局部源码回退 `1cfc974f71bc6eccf8d641b313e03e8ddcd3b9a5`，继续 Draft PR160 及原未合并依赖。反馈02已通过5572项完整清单前后、实际EXE健康和CHECK_COPY、同源原生页面Excel/PDF各3P；WPS固定93页复核为fix，不交付。旧reviewer未落盘的结论不追认，新reviewer只读已有93张完成正式复核，要求健康标签、税务指标单元及核查列表编号的三项绑定修正。

私有Word层完成集中修正，真实采集到原生OOXML回归先复现缺绑定，修正后Word17P／0F（包含三次实际取消）；三项Release构建通过。相同冻结诊断HTML的文字、表格、图形语义及图表数据／配置守恒，33图字节相同，两幅再次采集PNG不同，不称全图字节等价。原业务31P、附件14P、删文3P沿用1cfc阶段，本次不改计算／解析／删除边界。

Runtime pending:`checkpoint/20261028-report-center-word-binding`，独立候选 `Caishui_20261027_report_center_word_feedback_03`。02保留：manifest `825e30307c975f8d762fbc019b4d89f9fc2dde8ebb9e2a1fa385ae8dd2c1f7ff`、EXE `70b4d426decfcbccc525dd8d8633b38c83ec697fa8ba89b8e60c8caf7d614b8c`。完整运行回退仍旧Word_01及下节身份。下一步固定03运行与新页数／变化范围，协调核定有限补图后交同一reviewer评分，再准备桌面内部验收入口；尚无最终ship或用户验收，Word普通打印仍未验，不合并或客户发布。

## 2026-10-27 Word 原表合并范围复核修正

本节更新下节反馈阶段：源码检查点 `checkpoint/20261027-report-center-word-merge-notes`，base／局部源码回退0c821ed7296fc20f725e6619272bc11e0c804502，仍为[Draft PR160](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/160)，目标与未合并依赖不变。协调P2发现直写附件漏合并范围说明；现保留原合并范围、起始值／空格坐标及元数据未取得说明，不仿造物理合并。2项新增测试先3F，修正后附件14P、完整业务31P；图文采集代码未变，docer复核，未扩大局部ship。

Runtime pending:`checkpoint/20261027-report-center-word-merge-notes`，最终候选改独立 `Caishui_20261027_report_center_word_feedback_02`。01保留且不交付（0c821ed、manifest8eaf7b9d7752a49157b61020df0d2f9e2d7c5353041389eb1a5eaadeafb8e22f、EXEb1148042dbcb9c11f0eb3844fc306c18436630f3fed2cc73ff490a61ac70ced6）；其完整清单／实际EXE健康／CHECK_COPY通过，页面helper因缺测试Qt5Test DLL启动失败留档，已仅在helper旁补同工具链DLL，未修改01。完整运行回退仍旧Word_01及下节固定身份。下一步02原生Excel/PDF样例与整本有限视觉、前后校验。0c821ed三项云端failure的实际annotations均为付款／消费额度未启动，非源测试执行；新head另核。

## 2026-10-27 Word 用户反馈修复进行中

本模块本轮检查点 `checkpoint/20261027-report-center-word-feedback`，base／源码回退 `90cede0ee2655374fc55b6dec54d4abe26095102`。独立分支 `codex/report-center-word-feedback-20261027` 叠加 PR159，目标 `codex/report-center-word-20261026`，依赖159→158→157→155均不合并。修复圆环中心、六评分条图片和财务指标行；综合 HTML／Word 仅删指定两块，附件从冻结原表模型直写 Word，HTML 隐藏格式码。算法、公共 reader 和独立报告不变。详见[本轮记录](report-center-word-feedback-20261027.md)。

业务31P、Word16P、附件12P、删文3P及最小采集七信号通过；真实取消三次保留15秒门槛，原约63秒失败留档。三组同源 HTML／WPS 六图经 fresh review 仅局部 `ship`；整本分页和附件视觉待核定，不复用旧93页结论。

Runtime pending:`checkpoint/20261027-report-center-word-feedback`，新完整候选拟 `Caishui_20261027_report_center_word_feedback_01`，尚未固定清单和运行验收。旧 Word_01 回退 source f902d8d26faf234b36322cd6a3a2935a54b8e090、manifest0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3、EXEa60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b不变；两 worker／养老金503数据沿用。下一步固定源码交协调复核 Job 生命周期，完成有限整本视觉及新旧完整包前后校验，再交内部试用。Word普通打印仍未验，无合并、客户发布或旧证据清理授权。

本页维护统一源码、实际运行入口和协调地址。合并授权与来源见[Issue99](https://github.com/jmgim6276-arch/caishui-suiyue/issues/99)；此前各模块阶段保留在[整合前版本记录](current-version-pre-integration-20261023.md)，不据其历史状态选择当前源码。

## 唯一现役检查点与运行包

- 三模块整合工作区：`C:/Users/22865/Documents/CaishuiDev/worktrees/integration-three-modules-20261023`；分支`integration/three-modules-20261023`。待交付检查点`checkpoint/20261023-three-modules-evidence`，起点/整体源码回退`2030657e91e297396b04c0c3f53bd312278d2128`。是否已进入main以Issue99的远端合并回执为准；不得从源码分支名推定已交付。
- 固定来源：PR151 `f68f9d5af89f2fe0ee2e71dbf57cd8f1c37726ac`；PR152 `cc855d5bf77065f8933ffeeddff8ea55912608a6`及PR148依赖`557b82c865912b23e65a427836936c885bec2cf6`；PR153 `784d93b299376321faae870a3e24fc32a0f587af`。保留全部原提交，不squash或改写已验收历史。
- 本轮源码与旧统一Runtime已不同。尚未交付三模块整合运行包，现役完整包仍`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`；Runtime `33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。
- 旧统一包manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。5564项资料资源来源清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。源码合并不改变该包身份。
- 构建配置仍Qt5.9/MinGW5.3 i686、business_engine Release -O2，无全局-ffloat-store。报告reader需要与PR148的PDF worker配套，未来整合包不能仅替换EXE；模块包身份见各自说明。

## 当前功能与验证边界

本轮整合报告导入/内容修复、进销项生成后直接打开HTML，以及注销财报自动回填、行号排除、大额/舍入、紧凑布局和直接HTML。授权仅内部源码整合，未授权客户发布、生产部署或清理。

合并前审阅补齐两处边界：注销明确单位的短表头/长表不能默认成元；读取期间撤权后重新授权的旧结果仍须拒绝。规则审阅发现的旧版本入口已在本页纠正；金额上限重复定义为非阻断维护事项，未扩大重构。实际组合验证和遗留失败见[整合验证](integration-three-modules-20261023.md)。

模块原验收结论不自动成为整合验收。云端CI实际failure，不记通过；新整合运行包、干净Windows、全部格式与原报告严格等价仍待验。

## 历史批次恢复说明

1. 读取本页、[模块工作流](module-development-workflow.md)及Issue99最新回执，核对远端main、整合PR与检查点。新任务以合后已核验main固定SHA为起点；尚未取得合后回执时保留2030657历史基线，不猜测新SHA。
2. 源码与运行包分别核对。报告、票据、注销独立模块包仍保留作证据/回退，不当作三模块组合包。
3. 开工/交接执行文档门禁和流程测试；完整包首次/最后运行用独立固定source/manifest/EXE校验，不改清单消除漂移。

## 历史批次联系方式

该历史批次协调 threadId：`01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，已由环境及read_thread核实，登记于Issue95/PR150。旧协调`01a14461-d238-7520-8213-166ec1adb15f`仅追溯。本次整合同时把已验证新地址纳入版本入口，不再标接管待登记。

任务Issue96（注销）、97（进销项）、98（报告）与99（整合）保存最新状态。共享修改先按模块工作流协调；已确认范围连续执行，不重复索批。通知用真实会话ID，GitHub评论本身不保证唤醒。

## 回退与现场

源码回退2030657时另建工作区；运行回退整个旧统一02或各模块已记录候选。原分支、工作区、旧包、失败记录和私有样本全部保留。下一步完成整合PR合入及合后核对，再按实际整合提交准备配套候选运行验证；未验证前不得更新统一包身份。

本次交付文档/凭证base与局部回退5373bf935c44b0ec4bf671ed5f97142141a2bd86，业务源码同该提交；整体回退仍2030657e。测试生成的report-oracle-output、sample-contracts.json及scenario-registry.json留在本地，不提交为产品源码。

## 报告中心模块阶段 · 2026-10-25

本节仅登记 [Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100) 的独立源码阶段，不更新上方唯一完整运行包。协调已核验 PR154 合入后的固定起点 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`；本分支 `codex/report-center-20261024`，首阶段检查点 `checkpoint/20261025-report-center-integrated-html`，目标 `main`，整体源码回退同起点。当前审查修复阶段见下节。

六个跳转入口替换为统一导入／手工股权和单文件六章 HTML；缺资料按章标注，跨期间确认，各章列企业／期间。Qt5.9/MinGW5.3 business_engine 构建通过；生产引擎回归14P、独立进程固定随机整文对照14P、两种原生构建各7P、商品汇总8P；本机 PowerShell7 九项静态检查与工作流11项通过。证据、首轮失败和视觉四图额度见[本阶段记录](report-center-integrated-html-20261025.md)。

Runtime 仍为旧统一02的 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，manifest／EXE及完整入口沿用上方固定值；未替换旧包、未新建完整组合包、未合并／发布。新源码 PDF 测试使用报告模块配套 worker；未来整合包须带配套 worker，不能仅换 EXE。历史组合67P/14F/4skip及main云端两项失败保留，不能由本轮定向成功覆盖。

下一步核对本检查点远端 tag 和 Draft PR head、实际 CI，再交协调方按用户授权准备配套完整包和用户试用；干净 Windows、全部主题／XLS模板／扫描 PDF、PPTX 与全产品回归不属于本轮已验范围。协调thread `01a157d5-3dae-77d0-a7fa-9a2c58db1c86`；本模块thread `01a157d6-93df-7132-a8fa-1f20d20dda6f`。

## 报告中心审查修复阶段 · 2026-10-25

[Draft PR155](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/155) 保持未合并。修复base/局部回退 `afba7c875c7a38056ea97fa84a87fdbcbac2c758`，新检查点 `checkpoint/20261025-report-center-review-fixes`；首head及四图/首败记录保留。私有层纠正注销身份不应依赖财税Review、初始不可读资料不应阻止有效章节；生成中或发布前快照变化仍整份作废。原七源、公共接口、金额算法、页面布局未改。

生产与两新进程冻结全文回归各28P/0F（各含init/cleanup2项及26个函数/数据行）；壳／业务原生各7P/0F，最新六章HTML离线功能复测0脚本／资源错误、0新图。六行首红2P/6F→8P/0F、额外选表红灯及新边界日志见[审查修复记录](report-center-integrated-html-20261025.md#审查修复--2026-10-25)。旧四图只证明afba阶段布局；注销期间/初始失败章文案显示改变，本轮无追加视觉捕获。

Runtime仍旧02及上方固定三hash，无新完整包。首head三项云端检查因GitHub账号付款/消费额度未启动而failure，不算源码测试执行；修复head的实际CI在PR/Issue回填。下一步核对新标签与PR head后交协调方复核P1/P2，按具体授权再准备配套worker完整包。回退afba仅用于定位/比较，已知P1/P2不可当作修复完成版。


## 报告中心二阶段 · 2026-10-26

用户已通过一阶段独立包验收，并批准二阶段方案实施。本模块新分支 `codex/report-center-phase2-20261026`，base/源码回退 `b5885bc3a0640c3617dcf6807c2c1fc39706f34a`；检查点 `checkpoint/20261026-report-center-phase2`。按协调路由新建叠加 Draft PR，目标 `codex/report-center-20261024`、依赖 PR155，保留一阶段head，不据此声称main已合入。阶段说明见[二阶段记录](report-center-phase2-20261026.md)。

封面和二级可续页目录后，八章顺序为经营优势与亮点、税务健康度得分、财务、税务、进销项、企业科目建议、股权结构、上传数据附件。原总结/评分整块移动、其余分析内容保留；商品周转退出综合报告。原引擎标记默认关闭，Excel显示元数据可选，旧消费者协议保持。源码验证生产29P、独立oracle29P、六主题30份默认/标记全文对照、simple5份旧二进制对照、原生各7P、附件8P；详细边界/首败见阶段记录。

本次Runtime `pending:checkpoint/20261026-report-center-phase2`；候选目录 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_01`。固定身份与运行前后回执发布在 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026` 并回填Issue100/PR，以回执判断候选是否已验证。提交时不预填未知manifest/EXE，不变更上方统一02身份。

资源与完整运行回退为一阶段已验收包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261025_report_center_acceptance_01/开始报告中心验收.cmd`，source b5885bc3a0640c3617dcf6807c2c1fc39706f34a，manifest e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8，EXE fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11，PDF worker 369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。保留原资源基线和Qt5.9/MinGW5.3 business_engine -O2配置；新包须配新Excel worker，不只换EXE。

下一步核对远端检查点、叠加PR head/实际CI及独立候选固定身份回执，交用户二阶段验收。未授权合并/客户发布/清理；Word转换、干净Windows、全部模板和全产品回归仍未验。协调与模块thread沿用上节真实地址。

### 二阶段审查修复及候选03

当前模块检查点 `checkpoint/20261026-report-center-phase2-review-fixes`，base/局部回退 `787c7002066177f92e083d5f48e202e279be2c97`，仍为[Draft PR157](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/157)，目标/PR155依赖不变。修正附件空字符串公式缓存与午夜纯时间显示，两真实样例2F→附件10P；生产/独立oracle各29P、Rust3P复测通过。默认worker消费者不变；原图/ship只绑定787c700，本轮0新图，新边界视觉未验。

Runtime `pending:checkpoint/20261026-report-center-phase2-review-fixes`，候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03`，最终外部回执目录 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026/candidate03`。01/02未交付且保留，不当作修复版。协调核定资源底座为已验养老金完整包 `Caishui_20261026_pension_wage_01`，manifest3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44；程序source/新EXE与dataSourceCommit503f25f7db1cec531a21635e8a652fc7c699325b/PR156分别记录。两数据hash及完整边界见[二阶段记录](report-center-phase2-20261026.md#审查修复与数据组合)。不合PR156源码，不更新统一02。

下一步核对修复tag/PR head、协调复核与新03运行前后固定凭证，再交用户验收；首head云端三failure为额度未启动，新head实际CI另核对。完整运行回退仍一阶段验收包；787c700只用于定位比较，含已知P2不得作为修复完成版。

### 二阶段独立测试包交付回执

本节取代上节pending状态。文档交付检查点 `checkpoint/20261026-report-center-phase2-delivery`，base `a9efceeb6354f0b46ce3138bbe76157959e393b6`；本提交只登记验证，不重建程序。Runtime verified业务源码仍a9ef / `checkpoint/20261026-report-center-phase2-review-fixes`，不能把文档head称作重新构建的EXE。PR157仍Draft未合并。

独立候选03入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03/开始报告中心验收.cmd`；桌面 `C:/Users/22865/Desktop/报告中心二阶段验收_20261026/开始测试.cmd`，同目录有实际生成的匿名HTML预览和测试资料。manifest `3ce94092ec6a5d164eb3a90f901a843fd6d1195e87a6934a758b68724bc966ff`；EXE `01170d8264bd70daed1ffd0dd6cc6f3bfee8ba2e97098d94ea41ead16cf73171`；Excel worker `5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b`，PDF worker保持369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。养老金数据503/PR156、父包380037与两数据hash沿用上节显式组合，非源码合并。

新包与养老金父包前后5572项固定清单通过，一阶段旧包5571项前后通过；实际03 CHECK_COPY脚本exit0，绑定当前目录/固定manifest，脚本hash和输出在包外。实际EXE健康exit0；同源原生helper八章3P、PDF3P，养老金只读helper3P/74请求（河北6678），实际新HTML1280宽功能检查0脚本错误/0截图。首UI helper缺测试专用Qt5Test DLL未启动，仅在测试build目录补齐后复测；生产包未改。凭证见[交付证据](evidence/report-center-phase2-delivery-20261026.json)及外部candidate03/delivery.json。

协调已关闭a9ef两项P2，无新增阻断。a9ef三项云端failure仍由annotations确认付款/消费额度导致未启动；本次文档head状态在PR/Issue另核对。下一步用户二阶段试用与反馈；用户尚未验收本成品，未授权合并/客户发布。统一02不变，01/02失败或未交付候选原样保留。回退源码a9ef（文档回退）或完整一阶段包；干净Windows/全部模板/Word/全产品组合仍未验。

## 二阶段已验收与 Word 实施前分析

用户于本轮明确“当前验收已过”，二阶段03用户验收通过；[验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6415052948)绑定上节03及固定身份，不推断用户逐项测试覆盖。上节“尚未验收／下一步试用”为当时交付状态，现由本节更新；验收不构成合并或客户发布授权。

新任务仅准备[Word版实施分析报告](report-center-word-plan-20261026.md)，整案批准前不开发。用户已确认正文／标题／表格可编辑、图表图片、Microsoft Word与WPS均兼容。目录字段与更新、宽表、中文字体、渲染依赖、同快照内容对照和双软件验证均列入方案；本轮没有DOCX小样、Word／WPS运行测试或新产品截图，不能把HTML历史页数当Word页码。

文档分支 `codex/report-center-word-plan-20261026`，base/源码回退 `b3b1057fbfa9b3d65e9878743f5730fda187e14b`，检查点 `checkpoint/20261026-report-center-word-plan`。按协调核定，独立文档Draft PR目标 `codex/report-center-phase2-20261026`，依赖PR157→PR155，均不合并。本次只改方案与验收记录，Runtime unchanged仍 `a9efceeb6354f0b46ce3138bbe76157959e393b6` / `checkpoint/20261026-report-center-phase2-review-fixes`，03 manifest、EXE、Excel／PDF worker及养老金503数据身份全部沿用上节，未运行或替换程序包。

用户审阅入口 `C:/Users/22865/Desktop/报告中心Word实施分析_20261026/实施分析报告.html`；证据见[方案索引](evidence/report-center-word-plan-20261026.json)。这是HTML形式的开发前分析报告，不是产品Word样例。当时下一步为等待整案批准；后续实施由下节更新。当前统一02入口和已验03整包均保留。

## Word 推荐路线实施 · 2026-10-27

用户已明确批准整案并要求按推荐路线修改。分支 `codex/report-center-word-20261026`，base／源码回退 c0edc67ae4fd3cf7507d280e7bc06fd6f518fa2b，检查点 `checkpoint/20261027-report-center-word-export`；新叠加 Draft 目标 `codex/report-center-word-plan-20261026`，依赖PR158→157→155。范围和实测见[Word记录](report-center-word-20261027.md)。

原生DOCX、同冻结HTML采集、可编辑正文／表格、多级编号／二级目录、嵌入图片和格式UI已实现。业务30P、Word包与取消12P、业务UI9P、页面完整导出3P；同快照513段／284标题／34源表→36表／875格／29PNG对账通过。真实Word/WPS编辑、编号、TOC、保存互通已测。Word打印因本机未经授权仍阻塞，不能写双软件整体PASS。UI两尺寸＋WPS小样三页限定ship；样式修复后小样、完整84页视觉批次另列，不借图；全本初查发现转换编号与分页问题，修正及复核完成前不宣称全本通过。

Runtime pending:`checkpoint/20261027-report-center-word-export`；独立候选拟 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`，未建立固定清单前不填未知hash。运行完整回退仍03及上节3ce940/01170身份，Excel/PDF worker与养老金503数据不变；统一02和旧候选保留。下一步完成有限排版修复、逐页核对、独立包前后固定校验，再交内部试用；Word许可由用户处理后补打印核对。未授权合并／客户发布／清理。

### Word 有限修复与待交付状态

当前检查点 `checkpoint/20261027-report-center-word-layout`，base／局部源码回退3d29b9ebd304fc253d95b87dfc4d59b77586660f；仍为Draft PR159、目标Word方案分支，依赖158→157→155。补齐外层参数、每章状态／notice和免责声明，集中修正装饰编号、业务LI绑定及短标记分页；财税算法／reader／HTML默认未变。原HTML同级标题按协调明确ACK保留。完整源文本映射、源DOM数字清点、875格和29原PNG守恒及三case通过；最新Word封装13P，实际Word NoPdf88页、WPS PDF93页、均8章36表29图TOC2保存重开。首84页fix、第二93页fix均保留；最后35页有限补图已生成，视觉结论待回填，未预称全本通过。详见[实施记录](report-center-word-20261027.md)和[修复证据](evidence/report-center-word-layout-20261027.json)。

Runtime `pending:checkpoint/20261027-report-center-word-layout`，拟独立包word_01与包外证据位置沿用上一节；最新Release EXE SHA256 a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b，尚不视作已验证完整包。基线03固定清单5572项before已通过，接下来核对35页结论、固定提交及协调两P2，再建完整包，做前后固定身份与真实包内两种输入核验。完整运行回退仍已验二阶段03，保持3ce940/01170及两worker／养老金503身份；不会用已知有F1问题的3d29冒充修复完成运行包。

Word普通打印仍因本机环境阻塞，NoPdf不代打印通过。3d29三项云端failure经实际annotations确认均为付款／消费额度导致未启动；新head实际CI另核对。下一步固定修复提交并请求协调闭环，然后独立内部试用；Word许可就绪后补打印，干净Windows／所有主题及全产品组合仍未验。无合并、客户发布、旧包清理授权。

### Word 独立内部试用交付回执

本节取代上节pending状态。文档检查点`checkpoint/20261027-report-center-word-delivery`，base／文档回退f902d8d26faf234b36322cd6a3a2935a54b8e090；文档提交不重建程序，Runtime verified固定为f902／`checkpoint/20261027-report-center-word-layout`。PR159仍Draft，目标`codex/report-center-word-plan-20261026`，依赖158→157→155均未合并。协调两项内容P2已闭环，并通过最后35页有限ship及完整候选复核，允许内部试用；用户Word成品尚未验收。

完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`；manifest `0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3`，EXE `a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b`。Qt5.9／MinGW5.3 business_engine Release -O2、无-ffloat-store；资源底座为已验03的3ce940，程序和dataSourceCommit503分别记录，不合并PR156源码。Excel worker5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b、PDF worker369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d及养老金两数据hash继承上节03。Edge为本机外部依赖（已测156、最低120），不随包分发、不自动安装。

新候选和原03的before／after各5572项通过，真实CHECK_COPY exit0，实际EXE health exit0。同源码原生页面helper使用精确包runtime／匿名资料，xlsx、pdf各3P／0F，分别36／38表，均8章29图；helper不冒称实际EXE UI自动化。最新参考Word NoPdf88页、WPS PDF93页均TOC物理2，保存重开通过；最后35新页逐张读完并有限ship，58等价复用旧已读页，源图／HTML同级层级继承限制不变，Word打印仍未验。证据见[Word交付索引](evidence/report-center-word-delivery-20261027.json)和包外`C:/Users/22865/Documents/paseo/artifacts/report-center-word-20261027/candidate01/delivery.json`。

桌面`C:/Users/22865/Desktop/报告中心Word验收_20261027/开始测试.cmd`，同目录有实际匿名Excel生成的Word样例和9个资料文件；12文件拷贝均核hash。没有客户发布或合并授权。完整运行回退仍已验二阶段03：a9ef、3ce940、01170及原worker／503组合；统一02和所有旧包保留。下一步用户试用Word并反馈，许可就绪后补Word普通打印；干净Windows／所有主题和全产品组合未验。f902三项实际CI failure均账单／消费额度未启动，最终文档head状态在PR/Issue回填，不能当作源测试已执行。
# 2026-11-02 Word 全竖版内部验收收口

用户现已回复“好的，验收通过”。验收登记检查点 `checkpoint/20261102-report-word-portrait-accepted`，base/文档回退 `73a39b96cda1ed78452b7455ec54a04a14434d8a`，Runtime unchanged `a85c157685cb8303b810cbc50bbc651ee923af57`。已验收包及manifest身份沿用下述交付记录，不重编、不改包。下一步接收新阶段需求；既有未验证范围保留，PR167仍Draft，验收不代表合并、发布或清理授权。

本阶段文档检查点 `checkpoint/20261102-report-word-portrait-delivery`，base/文档回退 `a85c157685cb8303b810cbc50bbc651ee923af57`；Runtime verified 同一 a85，运行检查点 `checkpoint/20261102-report-word-portrait-fix`。文档提交不重建程序。PR167 Draft，叠PR166/162，未合并。完整证据及明确边界见[全竖版实施](report-word-portrait-20261102.md)。新独立包 Caishui_20261102_report_word_portrait_01 前后5581文件及桌面启动核验通过；旧04及入口保留。下一步用户验收，Word打印/干净Windows仍未验。无发布/合并/清理授权。


## Preserved invoice branch history at accepted bfdbca0

# 当前版本与下次续做

## 2026-11-06 纵向报销阶段用户验收通过／下一阶段准备

用户明确反馈：“好。目前这个阶段验收通过，准备下一阶段”。验收对应上一条交付bc234fec6341491998968adf8aa7a7b4e8bbcd69、独立02包运行e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31（0.2.0.917）；仅记录本阶段通过，不推断用户逐项操作细节。完整包、桌面入口及36图证据沿用下条，未重编、未替换统一版。

Issue124 / PR178，拟检查点checkpoint/20261106-invoice-portrait-accepted；本次文档base/rollback bc234fec6341491998968adf8aa7a7b4e8bbcd69，运行source及身份未变。下一阶段先由协调agent确认统一整合基线、依赖PR顺序与剩余票据任务；准备范围为已验票据模块整合与回归清单，不重复实现已完成四组功能/OFD。用户暂不需补充文件；若后续确定新的业务或真实OFD兼容性样本需求再列清单。此阶段不等于main合并或客户发布授权。

## 2026-11-06 纵向 Excel 报销修复独立验收交付（当前模块入口）

Issue124 / Draft PR178，目标codex/invoice-batch-feedback3-20261105，依赖PR177/175/171/169。拟文档检查点checkpoint/20261106-invoice-portrait-delivery；文档base/rollback及固定运行source e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31（checkpoint/20261106-invoice-error-lifetime），整阶段回退733ae06c22d17a6dd90a4077002fce7d35ea2544及旧04包。用户反馈旧纵向默认概要无法生成，本条取代11月5日当前入口；旧入口保留。

新完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_invoice_portrait_wrap_02`：manifest87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76、EXEd288b21338e15906f059afcf0d104d0a08f9b5b91cc49ded821854280acf74d5、worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee未变、6190项。固定父包旧feedback3_04 source75/manifestdf2f（完整身份见下文）；Qt5.9/MinGW5.3 business_engine Release O2，界面0.2.0.917。UI及嵌入Python重新构建，模型/worker未改；01诊断包不交付。

修复原因：旧纵向固定10票位已占787pt，默认概要换行即超800pt预算；现在按占用票行实际高度分页，仅隐藏必要空票位，保留完整概要、票号、金额与审批。原四票保持默认概要新成功51.50；单项超过整页明确拒绝并弹纯文本提示。错误提示显示前后都检查任务/授权/可见状态；成功文件发布后询问打开沿用。企业候选/重复全部计入/可选修正及其它已验功能不变。

验证：portrait3P/data13P，普通/账号Qt各22P无skip；实际文件夹→发布→询问、极长失败无最终/临时输出；显示前取消/换源/撤权/隐藏，显示后撤权/自然到期/换源/隐藏P。两轴首次发现显示后撤权不关闭P2，真实红测后修复，固定e3续审已关闭；Standards无新增。完整包health/install0（无开发QtPATH）、两Qt各22P、独立reader18P；前/后/采后6190P，协调独立6190P。Source checks42159588353 success（e3），文档远端检查另记交付回执。

Excel16实际打印原四票一页、短11两页、长11三页、单长一页；长11每页5/5/1、页合计12/12/2.4=26.4，完整三行概要/票号顺序/审批/页边界P。批准计划0fae2413e6969f6606b547d4f870e4886e6934cacdf96ddb22b4e891f87a4177一次5图，索引ef5957d7155e8b1d46551dd50d5eaa635386b4102f03f4b9abf33e221d39d94a，旧31+新5=36，无补拍。原四票、长首尾PDF120dpi整页993×1404；真实Qt生产类helper成功313×184、失败500×102，96dpi/DPR1。中页仅文字/边界验证；不声称同参数像素复刻、全部页视觉、高DPI或实际EXE全点击。fresh视觉portrait-visual-review-01.md SHA3430fb3e802fb5c4f7e7c4db6d1d6199d9f62199f055396f250d7f63d2dc0329 disposition ship仅五图范围，无material fixes。

新桌面入口 `C:/Users/22865/Desktop/纵向报销修复验收_20261106/开始验收.cmd`，附身份/完整校验与合成长11/短11/单长XLSX和打印PDF；无真实票据样本。实际CMD拉起固定02 PID42164，标题0.2.0.917、主窗响应、CloseMainWindow正常退出，ExitCode null；首次探针/路径斜杠比较失配，归一化后找到同一已启动进程，未重启或触碰原统一桌面进程。Qt首次目录driver断言、helper两次native目录驱动失败（均0图）、P2红测均保留。产品目录行为未变，helper才禁native便于驱动。

私有证据paseo/artifacts/invoice-portrait-wrap-20261106，交付receipt02；开工/收口门禁161链接10锚点P，UI detector[]。fresh文档portrait-documentation-01.md SHAa8fbc9f14d02e47bec3ada909a51e10a83e8653540307104036f3949fe723321确认ordinary extension，无需新增设计规则；协调采后独立6190P。下一步用户由新入口验收；不替换统一0.4.3.1105或安装器，不合main/客户发布。全局设计侧车/Platform/P0历史漂移不扩改。

## 2026-11-06 报销失败提示显示期失效关闭（候选 pending）

Issue124 / Draft PR178，拟 checkpoint/20261106-invoice-error-lifetime；base/rollback 19ac46c34a569db124554fb93960f55f7ceca5f9。baa两轴Standards无确定违规，Spec独立portrait3P但发现P2：错误弹窗出现后撤权不自动关闭。新增显示后撤权反例真实红；现在box所属100ms timer沿用成功询问的当前任务/授权检查，并检查页面可见性。普通/账号Qt各22P无skip，覆盖显示前取消/换源/撤权/隐藏，显示后撤权/自然到期/换源/隐藏；无最终或临时输出残留。仅panel提示生命周期及测试改变，分页/模型/worker不变；UI detector空结果。

诊断候选01保留不交付：source19ac46c34a569db124554fb93960f55f7ceca5f9，manifest40a2a391fd2aaa41b76df78760622a25983982dafe6dc24151d7edfa5693008a，EXEc6e45880e38ab035cd9254b12f62b71eace6b398db4b00eb0b216af74b822d76；6190前校验P、health/install0，后续runtime为修复主动停止，不能称完整通过。helper两次目录驱动失败0捕获，补原测试DontUseNativeDialogs属性后dry run通过；仅测试驱动，产品仍原生选目录。旧04/累计31图保留，新捕获0。

下一步固定P2续审、新候选02前后校验和精确5图计划。0.2.0.917重编中；运行用户入口仍旧04，不合main/客户发布。

## 2026-11-06 纵向报销修复完整包准备（pending）

Issue124 / Draft PR178，拟 checkpoint/20261106-invoice-portrait-runtime；base/rollback baa48017d7ecc06683a4438945eb7a8b47c00baf。产品逻辑固定baa，Qt22P各/portrait3P/data13P；0.2.0.917 business_engine Release O2构建0。仅新增固定feedback3_04父包基线（75e309908232571e712746cbba38edde7ce6cd98/manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b/6190），禁止添加组件，显式传入未变worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee；旧基线含义不变。README说明概要换行分页与极长提示。

新完整包pending，旧04保留；下一步固定身份封包、运行前后6190校验、独立review及绑定候选的5图计划。当前新图0/累计31，不合main/客户发布；整阶段回退733及旧04。

## 2026-11-06 纵向 Excel 概要换行生成修复（候选 pending）

Issue124，拟 checkpoint/20261106-invoice-portrait-wrap；base/rollback 733ae06c22d17a6dd90a4077002fce7d35ea2544，目标 codex/invoice-batch-feedback3-20261105，依赖 PR177/175/171/169。旧04完整包与入口保留，运行 source75e309908232571e712746cbba38edde7ce6cd98/manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b 未变。新0.2.0.917候选 pending，不含统一桌面版本更新。

原问题：10个固定票位占满787pt，默认概要换行超过800pt即拒绝，错误只在状态栏；原四票旧纵向失败、横向成功。现在 occupied rows 按实际概要高度分页，仅隐藏多余空票位；短10票位结构、金额/票号/审批不变。单项超过一整页仍明确拒绝，未截断概要或静默关闭选项。报销失败仅当前授权/当前任务/可见页面弹纯文本提示，四组成功询问沿用。

先红后绿：portrait3P、真实parser data13P，原四票默认概要纵向新成功51.50；Excel16实际打印短11两页、长11三页、单长一页，每页合计及审批完整。普通/账号Qt各22P无skip，含真实选文件夹→发布→成功询问、极长失败无输出、取消/换源/撤权/隐藏无过期提示。第一次Qt目录驱动选择不正确导致断言失败，保留日志并修正fileNameEdit后通过；产品无对应失败。UI detector空结果。私有证据paseo/artifacts/invoice-portrait-wrap-20261106，不提交原票/输出。

下一步固定head提交Draft PR及两轴review、固定04父包新完整候选校验、精确5图计划审批。累计31图不变，新捕获0；当前仅范围确认，尚未捕获。用户验收pending，不合main/客户发布。

## 2026-11-05 票据第三轮独立内部验收交付（当前模块入口）

Issue124 / Draft PR177，目标codex/invoice-batch-feedback-20261105，依赖PR175/171/169；拟文档检查点checkpoint/20261105-invoice-feedback3-delivery。文档base/rollback及固定运行source均75e309908232571e712746cbba38edde7ce6cd98（checkpoint/20261105-invoice-fourup-direction）；整阶段回退936d7501ec1cacef772d762e6289119715b2371a及原a87/feedback_02。旧统一桌面与安装器不替换，不合main/客户发布。

当前完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_feedback3_04`：manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b，EXE b04c9ee024403e6228ac90296f91fde41bdd48844c5f107ef14f0d9e1d9bfa23，worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee，6190项。Qt5.9/MinGW5.3 business_engine Release O2，界面0.2.0.916。仅worker在75重编；UI/probe复用ef60111同字节构建，模型/纵向报销模板未变。父包固定a87/manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef及607组件来源；新worker复制后/封清单前独立SHA核验。03及更早诊断包均保留不交付。

用户本轮四项：纵向四合一按4.pdf逆时针90度旋转有效横页并2×2排版，既有Rotate/CropBox和其他布局保留；纵向XLSX按用户XLS单栏10票位、两行四审批，横向双栏保留；企业候选NFKC/空白归一化，同名同税号合并、异税号显示区分，原记录/金额/审计不变；补齐分字表头商品列、备注和收款/复核，拆字正负号与小数留数值列。正常操作直接生成，修正识别信息可选；不把未知字段猜成数据，不承诺OCR或官方验真。重复票及购方异常仍提示且默认全部计入；四组成功保存后询问打开。

匿名模型5P（含独立-1/+1/.5续审）、真实parser数据13P、portrait结构1P、两消费者方向/Rotate/CropBox混合几何1P、原worker17P、merge11断言P、固定父包测试1P；普通/账号Qt各21P无skip。04实际health/install0（无开发QtPATH），独立reader18P；运行前/后/最终6190P，协调亦独立6190P。首次两轴发现近距跨列/备注同字、续审负号P2，分别先红后绿固定6d/ef；75方向修复定向两轴无新增确定缺陷。Source checks42020734497 success。原票四记录商品2/0/0/1→2/1/1/1，原软件额外商品块未照抄；私有原票/导出不提交。

实际Excel16纵向4票1页、11票2页，逐页标题/合计/审批完整；原参考90%与新fitWide1、配色/留白不同，按结构适配，不称同参数逐像素复刻。原六图计划3859ea5d96ce5de1136f82586c6e760dda32362224db12c094dfed379d89a83b，索引c34eb98988222e8f87989c417ead97cadd1f39cc2699f94e49ec09aabc696f89；方向增量计划28ad5ec1c8404e8d666762b983cbd1806b6f247d46bfa54de0ef74ee5cee30bc，索引7cf1d79508ea475a55913963ee5ce7505337c07b1344be4e829e6b606a7608a1，新四拼PNG5cf9941ef510b0e56d6412e7720a7b6b65d76f8e18b68a642863958d57cfafa8。旧23+本轮参考2+产品6=累计31，最终态参考2/产品5；旧方向图保留被替代。Qt真实类probe620×360/96dpi/DPR1、PDF120dpi整页，不称实际EXE全点击或高DPI全覆盖。首次捕获计数断言在渲染前失败0图，重准后6图一次完成，再获准方向1图；不隐瞒失败。视觉review01整体ship已被review02方向fix撤回；同reviewer最终review03确认F1 resolved并ship（SHA d5a0bdec8c31bc598cf1d638ea893e0a82cb1f385e4e4c73e37b5728fc87d68b），其余视觉结论沿用原范围，三份报告依序保留。

最终桌面入口 `C:/Users/22865/Desktop/票据批处理最终验收_20261105/开始验收.cmd`，附独立身份/完整校验与合成4票/11票XLSX及打印PDF。已从实际CMD拉起固定04 PID48076、主窗响应、CloseMainWindow正常退出，ExitCode null；保留03启动期首次Close未退出的诊断回执。旧入口保留。私有证据paseo/artifacts/invoice-feedback3-20261105。fresh文档feedback3-documentation-01.md（SHA1787fbec6d7403f12b85c485bab5f9d4ffb9a53833aaded2a799aa35d2fba2f3）确认ordinary extension及证据边界，未改全局设计规则；本条已更新review03限定ship。开工/收口门禁161链接10锚点P。下一步用户从最终入口验收；本次文档远端head/tag/CI另记交付回执，用户验收待反馈。项目历史设计侧车/Platform/P0漂移未扩改。


## 2026-11-05 票据第三轮：参考旋转方向修正（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fourup-direction，base/rollback ef60111d04d86d9fc1679a1d61601223eb4d38e3。获准六图已实际捕获并逐张查看：reference1/product5，累计24→30，索引c34eb98988222e8f87989c417ead97cadd1f39cc2699f94e49ec09aabc696f89。对4.pdf复查发现原候选为顺时针、参考为逆时针；worker仅将纵向4-up有效横页追加旋转由+1改+3。矩阵方向断言旧红新绿，直接合并/PDF附票均检查，混合Rotate/CropBox及原17worker回归P。UI/模型/模板字节未变，复用ef编译UI及原打印输出，不新增无关捕获。

03包保留诊断不交付：ef/manifest3456118fe744206c5c19c7bc250810162b7650d45b9d9df94067393164a38f34/EXEb04c9ee024403e6228ac90296f91fde41bdd48844c5f107ef14f0d9e1d9bfa23；前后6190P、health/install0、Qt21P各/reader18P。03桌面入口已实测PID32500响应，启动期首次Close未退出，稳定主窗Close后退出，ExitCode null；不称全点击验收。旧六图、首次计数断言失败脚本均保留。

下一步固定新worker04包，定向复核及唯一四合一增量图计划；其余五图同hash复用。当前累计30，尚未增量捕获。不合main/客户发布。


## 2026-11-05 票据第三轮：拆字负号边界（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-sign-boundary，base/rollback 6d69524debfa1ae52a2adeb6353eac2a49c5d6f6。6d续审确认备注P2关闭、归列仍有name尾负号被误吃的P2；新增拆字负数量反例先红后绿。名称跨界例外现仅下划线，不含正负号/小数标点，数量-1保留负号。匿名5P、数据13P、原四票worker→XLSX独立readerP，普通/账号Qt21P各，三构建0。worker和纵向模板未改。

6d诊断feedback3_02保留不交付：manifest291efb525d72766e067eb31027a03adb4951b53d4e0b12b1f359bd7c668c9482，EXE332a94f724971dfa2ceabae15dcff328878cb256d58601b0a34c9d1092090505，6190；运行前后6190P、health/install0、Qt21P各/reader18P。下一步固定负号修复复核、新feedback3_03包和更新视觉身份。旧计划保留，原参考路径已UTF8复核存在；当前仍累计24/产品0，六图未捕获。用户现行仍a87入口，不合main或发布。


## 2026-11-05 票据第三轮：独立复核边界修复（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fragment-boundaries，base/rollback 14da6f6184a068e7ed7f4bed3726221638457bf5。固定14da两轴：Standards无确定违规，Spec发现两P2，已用匿名反例先红后绿：相邻数量/单价不能跨列拼接；备注正文“注”不属于左侧标签。现在仅同列紧邻片段合并，名称尾部独立标点有限例外；备注标签限最左对齐列且须完整“备注”或成对“备/注”。匿名4P、原数据13P、原四票worker→XLSX独立readerP；普通/账号Qt各21P，三构建0。

14da诊断包feedback3_01保留不交付：manifest439cddcc29e9c6700689ce1daf9e2ea18284e6e1f3502ac1c98c8bd2189e2d7b，EXE06a8c64ca1cb3632db9f379c1c9dd6e98382521134cd4a205efa353c95c47c49，6190项；worker4d3d6d9139f72de94913eaaaf0dbc7ceb014136a82ef3289127dd5531f905d3a。本次worker和模板未变，沿用几何/打印证据。运行当前仍用户旧a87包；新feedback3_02候选pending，待固定修复复核/完整包运行/视觉核准。新产品捕获0，累计24，不合main或发布。


## 2026-11-05 票据第三轮：受控完整包准备（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-feedback3-runtime，base/rollback 35259ce923626f0efd3f806cfe8953f7730f5b38；整阶段rollback936d7501ec1cacef772d762e6289119715b2371a。新增固定feedback02父包（a87、manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef、6190项），旧p0/complete02不改。新worker路径与独立expected SHA必须同时提供；复制后和封清单前分别核验；清单replacements记录worker。普通/账号Qt21P各、model2P/data13P、portrait1P、geometry两消费者1P、merge11断言/worker17P、package固定身份1P。门禁161链接10锚点通过，界面detector空结果。

新业务EXE0.2.0.916构建中，运行候选pending，包身份和新视觉证据待回填。旧a87包入口保留。下一步完整父包→新UI/worker候选、运行前后6190核验、精确视觉计划和独立复核。不合main或客户发布。


## 2026-11-05 票据第三轮：纵向四合一（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fourup，base/rollback 86b7b14575ac5398ae171401ae5f4f18f9df23c7。仅perPage=4且纵向时按有效CropBox/Rotate后的宽高对横页追加90度旋转，保留纵页/原页/两拼/横向；原文件不写回。新worker定向几何先红后绿，独立pdfplumber验证混合尺寸、旋转、裁框、文字边界与方向；PDF报销附票smartCrop消费者通过。原合并11断言、批处理17测试通过，含批注/AP/表单多拼拒绝、裁切和哈希边界。API依据PDFium public/fpdf_edit.h。

运行包仍a87；下一步受控替换新worker及UI构建、固定候选/视觉计划/独立复核。已有包入口和24次捕获保留，新产品捕获0，视觉pending。


## 2026-11-05 票据第三轮：纵向单栏报销（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-portrait，base/rollback da72a6f0becde395c79a5b650ae4e6d4501c5c00。纵向XLSX独立23行单栏10票位、四行基本信息、两行审批，按用户XLS列宽/行高/合并区域实现；横向原模板保留。超长内容按高度分页/明确拒绝，金额与票号类型不变。独立reader回归1P覆盖11条含负值、页合计、文本票号、审批和来源批注；Excel16真实打印4票1页、11票2页，尚未新产品栅格捕获，视觉核验pending。私有证据invoice-feedback3-20261105/portrait-{4,11}.{xlsx,pdf}。

运行仍a87旧包；下一步worker纵向4-up旋转及两消费者回归、新worker受控打包和固定视觉计划。累计24捕获不变；不合并/发布。


## 2026-11-05 票据第三轮：企业候选去重（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-company，base/rollback e2c7bc5a0548587168f5dfa41ef960fb538abb53。仅候选使用NFKC及空白归一化；同名同税号合并，异税号保留并显示税号区分，返回首个原始名称。原records/审计/金额不变，不合并票据。普通/账号真实Qt各21P无skip，含归一化、不变性、取消、授权ABA和四操作成功询问。私有构建辅助脚本首BOM读取失败保留，修正后构建/运行0。

运行包仍a87/feedback_02未改；新包pending。下一步单栏纵向报销和纵向四合一、固定新worker包及视觉核验。独立内部用途，旧入口保留；不合main、不发布。


## 2026-11-05 票据第三轮：识别分片修复（实施中）

Issue124；新分支 codex/invoice-batch-feedback3-20261105，base/rollback 936d7501ec1cacef772d762e6289119715b2371a，拟检查点 checkpoint/20261105-invoice-fragments。依赖PR175/171/169，PR目标codex/invoice-batch-feedback-20261105。运行仍为上一条已钉a87/feedback_02，尚无新包。

原票分字表头导致商品遗漏；私有模型拼接完整表头并保留几何位置，连续文字片段先复原，备注区域与复核人别名补齐。匿名分字/续行及备注两测试先红后绿；现有真实parser/worker数据回归13P；私有四原票实际worker→XLSX独立reader通过，商品数从2/0/0/1变2/1/1/1，折扣空数量保留。原软件额外商品列不作为原票事实，不猜补不存在字段。真实公司票据未提交。

下一步企业候选归一化（不去重票、不改金额）、单栏纵向报销、纵向四合一worker定向修复；协调已批准局部worker和受控打包替换，须覆盖直接合并/PDF附票与Rotate/CropBox/混合页。默认直接生成、修正可选。旧23捕获加本轮参考1=24，产品新捕获0；新包与视觉验收pending，不合main、不替换旧入口。


## 2026-11-05 票据反馈第二轮独立内部验收交付（当前模块入口）

Issue122 / Draft PR175，依赖PR169/171，目标codex/invoice-batch-completion-20261104，不合main、不替换统一外测/Setup。拟交付文档检查点 checkpoint/20261105-invoice-feedback-delivery；本次文档base/rollback a87ecec0e3d2e56b42987d2836ddea3e71604e87，运行源码不变。整阶段回退为6a4bf11d38f22bb3f56ca0e15781524204360628及原complete_02完整包。

当前运行source a87ecec0e3d2e56b42987d2836ddea3e71604e87 / checkpoint/20261105-invoice-feedback-auth；完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_feedback_02`。manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef，EXE6c0876dfa4268c050100180c8a6d79c3c73e2c8a473bb0d199f3e59655f4f7d1，6190项。Qt5.9/MinGW5.3 business_engine Release O2，界面版本0.2.0.915不是唯一身份；继承已钉complete_02全部依赖和607组件来源，父manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，原包保持。feedback_01是发现授权P2前的诊断包，不交付。

四组操作独立：首列勾选仅影响合并；报销、Excel、图片处理全部导入文件。报销默认真实XLSX双栏/合计/审批区，可选PDF附票；多个购方选择只决定抬头，金额仍全量。传统29/数电19/自定义列分别设置。报销和Excel无强制核对，修正识别信息为可选；缺失金额指出具体文件，重复票及购方异常默认计入并在列表提示。底部常驻结果区删除，成功保存询问打开；合并勾选不丢财务修正，取消/失败/授权变更不发布旧结果。

实际新包health/install均exit0（无开发Qt路径），普通/账号Qt各20P无skip，包内parser/Python/Java及依赖独立reader18P。固定包运行前、桌面启动后及最终6190项均P，协调独立6190P。固定授权ABA反例原红测误弹成功，a87修复后绿测通过并经独立Spec复测；Standards无确定硬违规，Source checks41993559481 success。旧money测试默认PDF断言已显式区分格式，首失败保留。测试首Qt平台路径、首PowerShell构建包装返回1、本地probe BOM及桌面直接PS1策略拒绝均保留说明；后续正确环境/启动方式通过，未改系统执行策略。

plan-auth SHA8edb90c8aa77069935ad14b5bb0a0842ebd2c4f754130d494c12feda93a1b546一次捕获9图并逐张查看；新索引471e67f7f604f644d82abfd4ecc21aa6e90c9bfc0ecb87918052fbb96d3f48c3。5张Qt实际类probe（1240×720/960×640、企业选择、报销设置、长路径成功提示），3张真实Excel16输出打印页，1张私有原xls参考；Qt96dpi/DPR1、PDF120dpi。旧14捕获/13最终态保留，累计23捕获；本轮原参考不是产品输出。原xls90%与新fitWide1的参数差异已记录，结构参考不等于同输入逐像素还原。11票及长概要10票横纵均经Excel实际打印成2页，每页表头/合计/审批完整；Python输出在374→a87未变，沿用固定文件哈希。fresh视觉报告feedback-visual-review-01.md正式disposition ship，逐张original查看3用户参考和9图、核hash/尺寸，无material visual finding；英文原生按钮、竖向更紧凑等适配如实记录，不扩为实际EXE全点击/高DPI/所有打印通过。

桌面入口 `C:/Users/22865/Desktop/票据批处理改进验收_20261105/开始验收.cmd`，附固定身份/完整6190校验和合成PDF/OFD/横纵XLSX样例。实际CMD拉起精确02自有PID41800且窗口响应，随后CloseMainWindow正常退出；退出码未取得记null。UIA无子控件，不称实际EXE全点击已验。旧桌面入口保留。私有证据 `paseo/artifacts/invoice-feedback-20261105`，包含前后校验、runtime-feedback02、ABA红绿、Excel打印与9图索引及verification-notes。真实公司/发票样例未提交或公开。

fresh文档报告feedback-documentation-01.md（SHA a51da3b0cedd5eb74a2ce9eb62026209902d97fd590ba953e18379d4571c07e6）确认ordinary extension及证据边界一致，只读且未改系统文件；开工/交接门禁161链接/10锚点均通过。下一步用户从新独立入口验收；本次文档远端head/tag/CI在最终交付回执核对。用户本轮尚未验收；不能扩展为全部Office/打印机/供应商OFD兼容、OCR或官方验真，也不自动合并/发布。旧P0 surface、设计侧车/Platform历史漂移保持原状，未扩改全局UI。

## 2026-11-05 票据反馈第二轮实施中

授权边界修复检查点拟 checkpoint/20261105-invoice-feedback-auth，局部base/rollback 37458974e2d5d098f339f447a9affa977b5018ab。固定374两轴复核：规范无确定硬违规；需求轴发现保存目录对话框期间同授权对象Deny→Grant可发布旧records的P2。已用真实Qt测试复现成功弹窗误出现（aba-red），修复返回后RecordsCurrent检查及DataTask固定batch授权身份/revision，aba-green通过；普通/账号全回归各20P、三构建exit0。分页疑虑经Excel16实际11票及长概要10票横纵各2页、逐页完整表头/合计/审批证据撤回，未据文档猜测改分页。

374诊断候选feedback_01保留（manifest f80f7dcc6ee63b63e6231018d93bb92cdd9b0ca4b2be3778d267c84484f2ee82，EXE07d988213954b79e1d25b63f7e0b4fe7a5a90873a1a9007e87035ca210015ee9，6190项运行前通过、health/install0、Qt19P各），不得交付。完整reader18项首轮17P/1旧测试缺PDF显式格式，补默认Excel数值和显式PDF后money3P；失败日志保留。新运行候选pending，下一步新固定包、精准修复复核和更新9图身份计划；新捕获仍0，旧14保留。本次不改报销Python输出及打印样例，沿用相同哈希证据。

更新检查点拟 checkpoint/20261105-invoice-feedback-direct，局部base/rollback 12ce3c24207f154716b35a28248be39e0e374af0；Draft PR175已建立，整阶段base6a4不变。四组控件独立、默认Excel/可选PDF、无强制核对、多企业抬头选择、底部结果区移除已实现。合并勾选不会清除财务修正；异常在列表提示，缺金额明确指出文件；企业选择取消或授权revision变化不继续保存。模块打包脚本获协调扩围，仅新增固定complete02父包选择，旧P0固定身份保留，无增量模式保留原607组件来源。

本次实际Qt5.9/MinGW5.3 business_engine Release O2编译成功，普通/账号定向测试各19P无skip，独立reader13P，固定父包身份单测1P，手动设计检测[]。首Qt启动缺平台插件路径，修正测试环境后通过；首PowerShell构建包装返回1但EXE产生，随后用subprocess记录实际三构建exit0，不据旧包装结果冒称通过。本机Excel16只读导出初版横/纵样例各2页、原参考1页，文字和金额检查通过；新增长概要分页后最终样例及视觉待核。未捕获新图，已核定9图预算（5Qt/3输出/1私有参考），待固定身份批准一次执行。Runtime仍02，未制作/交付新包。下一步固定源码双轴评审、完整新包身份校验及9图验收；不替换统一版本。

Issue122：用户要求四组操作独立、报销默认 Excel、取消强制核对和底部冗余结果区。新树 invoice-batch-feedback-20261105，base/rollback 6a4bf11d38f22bb3f56ca0e15781524204360628，拟检查点 checkpoint/20261105-invoice-reimbursement-xlsx。依赖 PR169/171，新 Draft PR 目标 codex/invoice-batch-completion-20261104；不合 main、不替换统一外测包。

本阶段完成默认 Excel 报销后端：按用户私有参考结构生成双栏、每页十条明细、汇总和审批区，号码/账号保留文本，金额为数值；可显式选择 PDF 附票。真实样本仅本地只读分析，提交均为合成数据。实际包02的 Python/parser/dependencies 运行源码定向测试12项通过；首次测试发现新增测试文本通过 PowerShell 管道编码损坏及旧测试未指定 PDF，已修正后重跑。尚未新编译、视觉验收或交付，不能把数据测试当界面通过。

Runtime unchanged:516c6882e841e8c1ff126007cca07d2f5eb06a2a；包02及 manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda 保留。下一步实现独立控件、直接生成及企业抬头选择，随后编译、评审和新包验收。新阶段截图0张，旧14捕获/13最终态保留。

## 2026-11-05 票据完整功能02内部验收交付（当前模块入口）

Issue118 / Draft PR171，依赖PR169，拟文档检查点`checkpoint/20261105-invoice-batch-complete-delivery`，base/文档回退67d0dd89217683f75f8b398953a6bacdf4571ce9。当前仅票据独立内部验收，未合main或外发；统一外测0.4.2.1104及Setup入口不变，本包不含main9bd的新年薪/客户整合。用户本阶段验收待反馈，不能把原进销项验收扩大到本阶段。

Runtime verified且本次文档不改变：source516c6882e841e8c1ff126007cca07d2f5eb06a2a / checkpoint/20261105-invoice-batch-pixel-budget，完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_complete_02`；manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，EXE1a69596b66bada164baad383f435ddbc1ad26c9ad0f2bcefed9ac22dfac5b70d。新增组件607项清单23ad5176ec1b93b3f64a58e7c82e5ef977e64d036e491bd0269d694d38b56293，37JAR与Python锁/原许可证保留，原JDK release副本随组件附带。Qt5.9/MinGW5.3 business_engine Release-O2，无ffloat-store。旧父04缓存漂移首证据及原清单精确恢复快照保留，未写旧04；01仅诊断候选不得交付。

实际EXE无开发Qt路径health/install exit0，普通/账号同源Qt测试链接实际包运行组件各17P；包内parser/Python/Java/依赖的独立reader16P。源码像素低预算红绿及OFD字符位置2P另列，后者是测试fixture显式字距修正，运行代码未变。包运行前、运行后、桌面入口启动后均6190项P，协调另独立6190项P。Qt测试第一次缺Qt5Test.dll启动失败后补测试工具路径、桌面检测首次路径分隔符比较误判，均保留失败，不冒称首次全通过；实际桌面CMD拉起精确02自有PID46664且窗口响应，随后CloseMainWindow正常关闭，退出码未取得记null，不声称进程exit0。

视觉plan-v3首13图一次捕获并逐张查看，原index31fbfda9164441a170f22f4d3c142c28882fd96688125de1dc124c3519791622。OFD原合成样本未给DeltaX，原点无位移导致叠字；按官方表46语义修正合成字距并独立核72字形坐标，保留原图。获批仅替换1页，PNGd1a16b13cbfa0f6518112c170eee4743095c2cd7fb4309b7fc2bf6485f4f4770；累计14捕获/13最终态，fresh reviewer F1 resolved、disposition ship且无本范围material回归。只覆盖指定synthetic/Qt probe状态，不宣称转换器缺省字距bug修复、真实复杂OFD全面兼容、实际EXE全点击或Office/打印机验收。fresh documenter只读完成finish-documentation-independent-01.md，确认沿用既有原生Operate系统；旧P0 surface、根DESIGN/侧车及Platform枚举历史漂移保留披露，未旁修，仅同步本scope版本说明。

桌面独立入口`C:/Users/22865/Desktop/票据批处理完整验收_20261105/开始验收.cmd`，含固定身份快速校验、完整6190项校验、使用说明及合成PDF/OFD/Excel样例；实际完整校验已P。进入票据处理→票据批量处理：四组成功保存后询问打开，取消/失败/撤权不弹成功；报销/Excel/图片与OFD功能均可试用。扫描票未知字段需人工核对；重复票/购方异常默认计入；报销状态仅人工本批登记，生成不是审批或报销；OFD副本不保留原签名验证效力。

私有证据在paseo/artifacts/invoice-batch-finish-20261104（before/after、desktop02-start、原/补索引、fresh review及delivery-receipt02），未把真实票据写入GitHub。运行516c Source checks41960060691 success；本次文档head/远端tag/PR及CI在最终回执另核，不能据源码本地结果替代CI。下一步用户从独立入口验收，再按新授权协调与当前main整合；不自动合并、替换统一包、客户分发或清理旧包。

## 2026-11-05 独立票据02运行通过、OFD合成字距验收修正

当前模块交付仍待最后视觉复核；拟检查点`checkpoint/20261105-invoice-batch-ofd-fixture`，base/局部回退516c6882e841e8c1ff126007cca07d2f5eb06a2a。本次仅测试与记录，Runtime unchanged:516c6882e841e8c1ff126007cca07d2f5eb06a2a。02完整包Caishui_20261105_invoice_batch_complete_02，manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，EXE1a69596b66bada164baad383f435ddbc1ad26c9ad0f2bcefed9ac22dfac5b70d；运行前/后6190项均通过。实际EXE health/install均exit0，无开发Qt路径；两Qt测试exe首次缺Qt5Test.dll不能启动，保留runtime02失败记录，补仅测试工具依赖后普通/账号各17P。独立reader使用实际包parser/Python/Java/依赖目录16P（源码脚本与QRC同源），与实际EXE运行区分。像素P2及Standards已获协调独立续审关闭，516c Source checks41960060691 success。

批准plan-v3的13张均一次捕获并逐张查看，index SHA31fbfda9164441a170f22f4d3c142c28882fd96688125de1dc124c3519791622。发现OFD样本叠字，旧文字提取/页数通过不能作为版式通过。固定2.5.1官方源包ofdrw-core TextCode.java说明DeltaX缺省为X方向无偏移，converter TextLayoutEngine亦按delta推进；独立pdfplumber测原PDF文字x0均42.519pt，与原样本未声明DeltaX相符。问题是合成输入未表达预期字距，本次未修改产品或猜测缺省字宽，也不称转换器修复。

合成样本补显式Latin2.4mm/中文行4mm步进，新增独立PDF字符原点断言；旧样本真实红测第二字42.519 vs49.3228，修正后OFD2P通过。旧OFD/PDF/13图及红测均保留。实际02运行组件生成的新两页PDF每页36字形坐标逐个与独立预期相符，最小1页替换计划位于原artifact/ofd-spacing-fix/replacement-plan.json，尚未捕获，待协调核定；不能把样本修正扩大为真实供应商所有OFD兼容认证。

下一步执行获批单页替换、fresh视觉复核、独立桌面入口与最终包复核，文档交付检查点继续保持运行source516c。统一0.4.2.1104/原Setup不变，01保留诊断，父04缓存漂移首证据与精确恢复快照继续保留。

## 2026-11-05 票据后续恢复与图片预算修复（当前模块入口）

用户已恢复OFD后续验收与票据打包；本分支Issue118 / Draft PR171仍独立于main，依赖PR169，未合并或外发。协调核main为9bd2876d1a47378ca1816c61d9fc931765371662，当前统一外测版0.4.2.1104不变；本候选不含该main的新年薪/客户整合，不替换统一Setup或入口。以下为本模块当前权威状态；历史pending条目保留其当时证据。

拟检查点`checkpoint/20261105-invoice-batch-pixel-budget`，base/局部源码回退226e306da99586b63bf1ec3e252af21a9b43c005。Spec独立发现裁后放大漏计整批像素P2：2页1000×100pt细线页各输出1191×4610，而旧版仅累计裁前142920像素。最小真实PDFium红测复现后，整批512M计裁前渲染与裁后输出分配，在create/resize之前检查；每次分配16M上限保持，未通过运行参数放宽生产阈值。隔离测试仅替换模块常量，覆盖两页合计恰好、少1像素及首渲染前拒绝，并记录第二次resize未调用；未跑200页压力样本。红/绿为build/images-budget-red.txt、images-budget-green.txt。

普通/账号Qt本轮各17P、0skip；完整business_engine Release及探针重新链接成功。Python数据首次漏Qt运行目录导致parser不可启动，保留build/data-budget.txt，补实际依赖路径后结果另记，不覆盖失败。原OFD2P与金额3P在226的适用证据保留。NOTICE纠正jlink release不含vendor/+9完整身份，组件新增原JDK release副本；37JAR未变。打包脚本按最终program路径去重，独立模块范围与像素口径写入README。

Runtime pending: 新02。已生成的01仅诊断候选：source226e306da99586b63bf1ec3e252af21a9b43c005，manifest3d34e9ea01618f1918c35fbf58f204055fd3b6ad5dbf5923b134a4e0334f4652，EXEf17b631749c4552e66d3ed4b24388061c9f53046cc532f27e62bc072ca1286fa；运行前6189项通过，但尚未运行且有上述像素缺陷，不交付。父P0-04原manifest10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc未变，恢复时只有sitecustomize.pyc漂移，5582/5583一致，不能称全通过。已按协调许可在新parent-exact-recovery目录逐项恢复原5583精确快照，唯一缓存取旧P0-03同原hash5ed0bda1cff461bc6e80d3fffd97cefde27a7b317db53cc118b15cbece9013c0；旧04未写。失败/来源/恢复收据保留在paseo/artifacts/invoice-batch-finish-20261104，不改旧清单掩盖漂移。

新截图仍0，13图计划需更新修复源码/EXE/helper/组件身份并由协调核定后捕获。下一步固定本修复续审，另组02完整包，包前后核验、真实runtime和预算视觉后准备独立内部入口；不得借用统一包外测授权。

## 2026-11-02 竖版候选03修复待复核

[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108) / [PR167](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/167) Draft叠166；拟检查点 `checkpoint/20261102-report-word-portrait-fix`，base/源码回退a3b4dcc31ced8824b5d4794a17c740f32b1605ae。候选03修复余额表前两元信息竖排，实际native适配保留空公式保护，专用列宽拒绝不等长行签名。23P/1明确skip、真实render→Writer20场景、投影7P；9章/49表/9158格/42图有序通过；WPS120页/286种金额单行、几何无越界。最终重生DOCX各解压部件等同候选03，ZIP时间戳单列。

初轮16图review为fix，仅余额元信息F1；页脚疑似finding撤回。新替换计划/Word03/完整包待验，不称已交付。详见[实施记录](report-word-portrait-20261102.md)。Runtime pending：全竖版独立候选；已验收04 source1b4d793f62074ec3a10828c4424a9e61b065c17d及原入口不变，本轮5581文件只读核验P。下一步固定修复head供源码续审，核定F1替换图与包前后验证。

## 2026-11-02 综合Word全A4竖版实施中

用户已明确全部转换竖版；[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108)，独立树/分支 `report-word-portrait-20261102` / `codex/report-word-portrait-20261102`。base/源码回退cd31b67ef9835d2eeb74fab7b51e488387a46752，拟检查点 `checkpoint/20261102-report-word-portrait-source`，Draft叠PR166，旧依赖未合入。此前“待选择方向”是历史状态，本次已进入实施。

封面至交流统一A4竖版；全列纵向分页、样稿列宽、金额列最小宽度及安全元数据跨空格展示。候选02同冻结真实快照9章/49表/9158格/42图精确对账，全分节竖版；候选01实际Word/WPS保存重开通过。候选02实际Office、金额预检、有限视觉及完整包仍待完成，详见[实施记录](report-word-portrait-20261102.md)。启动门禁通过；初轮21P/1明确skip及新增金额测试3P。私有证据不进Git。

Runtime pending：全竖版新独立候选；当前已验收04仍source1b4d793f62074ec3a10828c4424a9e61b065c17d，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577，旧入口不变。下一步先核对候选02Office/金额及固定视觉计划，再新包前后核验。无合并/发布/清理授权。

## 2026-10-30 Word竖版宽表离线样稿

用户同意先看发票表、科目余额表竖版样稿，再选整份方向，未改产品。任务[Issue107](https://github.com/jmgim6276-arch/caishui-suiyue/issues/107)，独立`portrait-table-sample-20261030`树与`codex/portrait-table-sample-20261030`分支，base/源码回退ec9d87cef0391f703d1fdaf470d23d027f4783c1；拟检查点`checkpoint/20261030-portrait-table-sample`，Draft PR叠PR162分支，未合入链保持。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d，04完整包及原入口不变；manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577本轮只读核对，无重建或运行产品，不做新完整包回归声明。03/05/annual/客户管理不变。

两份匿名原生Word表，A4竖版、20mm边距、9.5pt；发票109×11含表头，余额328×10含表头。金融数值/全部行列/空格保留。余额仅前三个单值元数据行跨已证空格展示，物理格3280→3256，虚拟展开精确还原，其他325行10列不变，3个非空/公式/行号反例拒绝。实际Word/WPS编辑及保存重开通过，最终7/19页；4479虚拟格逐格对账，WPS26页文字几何及293不同金额单行预检通过。Word PDF仍受既有Office许可限制未验，不称普通打印通过。

原4图fresh review为fix，仅余额元数据竖排F1；协调批准2张余额替换，发票两图保留，共6捕获/4最终状态，不扩为全26页。同reviewer复评F1 resolved、disposition ship仅覆盖修复项，无该批可见回归；fresh documenter完成，DESIGN/sidecar不变，既有视频课程叙述漂移披露未修。[样稿实施记录](portrait-table-sample-20261030.md)含私有证据与脚本范围。桌面独立样稿目录`C:/Users/22865/Desktop/报告中心Word竖版样稿_20261030`已准备，待远程身份/协调交付核验及用户看样，不是整份报告全竖批准。

下一步核定远程head/tag/PR、实际CI及样稿清单后给用户看样；确认长编号换行、字号和页数取舍后，再明确全稿方向方案，不自动实施生产导出或合并发布。

## 2026-10-30 用户确认04本阶段验收通过

用户原话：“好的本阶段验收通过。准备下一阶段的修改”。本轮仅登记报告中心04（含核对流程修复）的用户验收，不扩为全产品验收、合并、部署或客户发行授权。拟检查点`checkpoint/20261030-report-center-review-accepted`，base/文档回退fde7e302526f496427ca3fc0a86ee4ca02c9d075；PR162继续Draft，状态为用户已验收、待具体整合授权。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`，完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。本轮只读核对这两项hash与交付tag，无重建、运行测试、新截图或旧证据改写。交付回执c570276919960a198ac599128a68ca4ac370b2302611a15c4bc76962d020ba07及原5581/原格/4态证据按原范围保留；桌面04、旧03/05和年薪入口均不变。

新阶段用户提出Word报告希望全横或全竖，不再混排。当前仅确认方向选择需求，用户询问竖版是否需重排，尚未选定方向/生成前可选方式。静态已定位reportwordwriter.cpp的分节、图形尺寸和表宽逻辑；现有A4、20mm边距下横版表宽约257mm、竖版约170mm，全竖须适配宽表/宽图及分页，不能仅替换方向值或缩小字号。下一步先确定统一方向及方案，再新Issue/隔离分支推进，不在本验收登记中改产品，不改客户管理基于fde7的新树。

原CI fde7 run41016550136为failure（job无steps、日志404，原因未知），本次文档head另查；用户验收不改写CI结果或原未验边界。04作为新报告修改的已验收运行基线保留；文档回退fde7，03/05归档保留，不自动合并/发布/清理。

## 2026-10-30 核对流程修复04内部验收收尾

拟文档交付检查点`checkpoint/20261030-report-center-review-delivery`，base/源码回退1b4d793f62074ec3a10828c4424a9e61b065c17d。Runtime verified且不随文档head改变：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`。独立完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577；Qt5.9/MinGW5.3 i686 Release-O2，无ffloat-store，worker/library/PPT及资料基线沿用已验收05。

用户03反馈的邻格表号污染、空编制单位元数据、空关联来源已修复；严格完整覆盖的发票Sheet自动采用，真正差异仍待选。默认仅待处理项，可展开全部，一次综合财报选择带出另一类未选表，应用后重算；权限/身份/来源冻结不绕过。模型25P、生产reader21P、UI20P；ffede的综合48P/1专用oracle skip按原提交继承，未冒称本次重跑。协调源审P2续审关闭。[反馈实施记录](report-center-review-feedback-20261030.md)包含各红绿与真实路径。

04自身5581项运行前/后/桌面启动后均通过，实际CHECK_COPY及桌面校验exit0，实际EXE health/install exit0。用户原7文件同源MainWindow路径HTML+Word3P（49表42图），匿名四表另3P（37表34图）；不是打包EXE报告操作自动化。实际Word/冻结参考XML相同、有序块/格/图对账通过，原随机图差异单列；Excel6868原格、PDF1334格/190数值、实际首HTML及DOCX8357展示格通过。PDF独立原reader模型为历史复用，仅在3原PDF SHA逐一不变后比较新04输出，不称本次新reader模型生成。

新4态均实际查看，capture-index SHAe50aed500d668bc2440c188822d71b29b56ae98737fd0a49dfb1d6ff88f5d5d7；fresh reviewer同时打开用户失败图，五段完整、disposition ship、无material fixes，仅新4个Qt态。documenter完成，仅同步PRODUCT本scope，DESIGN/sidecar不变，旧叙述漂移披露未修。4/4图一次完成，无追加，无新HTML/Word像素、非全文审查；旧03图只作不变样式证据。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate04`。

新桌面入口已备`C:/Users/22865/Desktop/报告中心核对修复验收_04_20261030/启动报告中心04.cmd`，含说明、校验、匿名资料及2份本次实际生成的匿名HTML/Word样例。原客户报告仅私有QA，不复制入匿名样例。实际桌面CMD拉起精确04自有进程36812、窗口响应，随后只结束该测试进程；旧03/05和annual未改。本包不含PR164年薪改动，保留原年薪入口。最终交付回执待协调核定后提供用户试用，Issue103仍待本阶段反馈。

PR162 Draft未合并、固定base54670d9及前序依赖保持。source1b4 CI41005191367实际failure，原因未知；本次文档head另核，不以本机结果替代CI。另一电脑/Chrome、正常打印、新全文Word/WPS排版仍未扩大验证，旧图裁切/拥挤保持。源码文档回退1b4，内部03冻结保留，完整已验收回退05。下一步协调核对最终head/tag/CI/桌面回执后，用户从独立04入口用原资料验收；不合并、客户发行或清理。

## 2026-10-30 空企业名元数据边界续修

拟检查点`checkpoint/20261030-report-center-review-empty-company`，base/源码回退ffede909e0f397554de1263d61cf3826a7281ab3。协调Spec续审复现P2：编制单位为空时取右侧独立表号仍伪混企。新增匿名红测覆盖独立表号/日期/期间/单位/币种9值，修复仅在标签值边界将明确元数据保持为未知，不继续抓其他列，不全局删合法名称子串。模型25P、生产reader21P、UI20P；综合48P/1专用oracle skip沿用ffede适用范围，不冒称本次重跑。

业务及验收helper重新编译，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。Runtime仍pending:独立04；03/05/annual不改，04尚未组、新图0。[反馈记录](report-center-review-feedback-20261030.md)补P2红绿。下一步固定新head续审，闭环后组04并提交实际身份/4态计划，不能将等待视为已通过源码审核。

## 2026-10-30 用户03反馈：自动采用与待选流程修复

用户反馈核对反复无法通过，03不视为用户验收。拟检查点`checkpoint/20261030-report-center-review-simplify`，base/源码回退5598ccf0770d6d3634f268130c7222dd49fc0ad1，同Issue103/PR162。真实本机复现：仅保留综合XLS仍混企，原因是编制单位邻格表号拼进企业名；冲突来源为空。现按单元格/明确边界识别；完整/基础发票Sheet仅在严格逐行全字段覆盖证明时自动采用完整表，原附件全保留，真金额/日期/ID/行数/方向等差异仍待选。

UI默认仅待处理项目，可展开全部；选择同一综合财报带出另一类未选表，应用后重算剩余项。发票人工选择按文件/方向绑定，冲突精确关联文件/Sheet，权限/身份/冻结/取消不绕过。[本次反馈记录](report-center-review-feedback-20261030.md)含红绿、范围与边界。模型24P、生产reader20P、UI20P、综合48P/0F/1原专用oracle skip；本机7份原输入选择综合财报后ready、全部7附件保留，源数据只本机。新截图0，尚未视觉通过或用户验收。

Release business EXE c6e2ab8892038c481f078571d34a1b080b1ebe057fd6f1b4e8bd7f547dbf2de9已编译；Runtime pending:candidate04，不能当新完整包。现行03 source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75/manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc/EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5冻结保留，旧05/annual不动。下一步固定head协调复核，再独立04及核对态精确截图计划；无新增截图许可、无合并/客户发行/清理。

## 2026-10-30 客户模板03内部验收收尾

拟交付文档检查点`checkpoint/20261030-report-center-template-delivery`，base7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75。Runtime verified且不随文档head改变：source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75 / `checkpoint/20261030-report-center-toolbar-navigation`，完整独立包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_03`；manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc，EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5。Qt5.9/MinGW5.3 i686 Release-O2无ffloat-store；资料/worker/library/PPT与已验收05清单继承，新增明确合成匿名示例，未集成并行annual。

03自身5581项前后校验、实际CHECK_COPY、实际EXE health/install均通过。四表/PDF/同簿进销/多版本分别同源MainWindow生成HTML+Word各3P；9个RCC资源与EXE静态精确匹配。每个Word按本次冻结HTML做有序块/格/图对账，实际与参考XML相同，图差异仅单列既有随机词云/液体等；原税务随机布局让不同生成表数/图数可不同，未拿02固定数冒充03。实际Microsoft Word87→93页，WPS91→93页，37表34图、目录第2页、9一级编号、保存重开和90段跨页通过。

HTML98391291dc5ca9f5930a9b695d860cd95817550047a8072910e5b9fa3f66a414；实际按钮下载并隔离重开048d51672098724e676239204557aea1d383c244b28c43f1465e0459f7a5dc6b，两个填写值保留、初始无未存提醒，原页发起下载仍dirty。另两次重开另存共三轮9章/29画布/41目录稳定，无外部script/link/img依赖；原件hash不变。成品原生HTML导航及下载副本125%长状态导航均通过。

有限视觉7态全部实际查看：3个原生1366×768状态、2个HTML交流状态、WPS Word格式91/93页。首次两张CLI全灰作废保留；协调只批准2次替换，CDP先无图预检后每态1图，累计9次捕获/7有效态，不扩大成全文。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate03`。独立finish-review五段完整，disposition ship且仅这7态、无material fixes；documenter完成对应比对，DESIGN/sidecar不变，仅PRODUCT本scope描述同步。既有设计文档旧布局/视频叙述漂移保留披露，不借机修复。

独立桌面内部验收入口已备：`C:/Users/22865/Desktop/报告中心客户模板验收_03_20261030/启动报告中心.cmd`，同目录含说明、校验入口、三个匿名示例文件夹及4个实际HTML/Word样例。样例复制hash一致；真实桌面CMD启动精确03自有进程，窗口响应，通过后只结束该测试进程，不动旧/annual。桌面校验exit0，启动后5581项再次通过；协调独立5581项亦通过。最终回执随文档head/tag/PR/CI核定，不把此阶段待用户试用记为已验收。

Draft PR162仍未合并，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。7cf8 Source checks40970506266实际failure，原因未确认；文档head检查另查。非另一电脑/Chrome实测，非Microsoft Word像素、全文视觉或正常打印验收，旧图裁切/拥挤保留。01/02均保留不交付，完整运行回退为已验收05（manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc）；旧桌面及annual入口不变。下一步协调核对最终回执后供用户从独立03入口试用并反馈；本包不含PR164年薪修改，两入口可同时保留，勿合并或客户发行。

## 2026-10-30 目录固定栏偏移收尾，准备独立03

拟检查点`checkpoint/20261030-report-center-toolbar-navigation`，base/源码回退8c372b773a15be0125c4878810e030c50272c915。协调复核已关闭全Sheet身份与选择P1/P2。完整02已固定并完成5581项前验、实际EXE health/install、四表/PDF/同簿进销/多版本各3P及静态9资源匹配；但目录跳转标题被新固定保存栏遮住，02保留不交付，03须独立组包。02 manifest3208c180b3796368613b0c277a4dcf9f94313617d9db4d90e655e794fe37b355，EXE4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d。

本次仅报告CSS/outline按实际保存栏高度计算一级/二级跳转偏移，监听栏高与窗口变化，打印CSS清零scroll-padding。DOM红证据标题47.5/13.5低于栏底71.25；修复默认119.5/85.5，窄窗换行、125%缩放、去栏、隐藏栏均通过。模拟隐藏不等同真实打印。完整成品嵌入资源与保存重开仍须03复核，7张视觉尚未捕获。

02实际Microsoft Word正文/表格可编辑、空白/90段填写保存重开通过，86→92页；WPS另存重开通过，PDF90→92页，90段逐项唯一且跨90—92页，COM末页范围不可靠故独立以PDF文字流验证。非另一电脑/Chrome实测，非全文视觉/原生打印通过。附件原格、参考快照及实际Word有序结构对账见[实施记录](report-center-customer-template-implementation-20261030.md)。Runtime pending:candidate03，完整回退已验收05及annual入口不变。下一步重建独立03、复核保存与导航、提交固定身份后按7张预算完成有限视觉及内部桌面入口；PR162依赖链和CI失败边界保留。

## 2026-10-30 全集合身份作用域及追加导入修复

拟检查点`checkpoint/20261030-report-center-identity-scope`，base/源码回退a8cce83bf6714ad7387925c2ffe7c4aa83acff38。继续P1剩余同名/空名不同税号：完整scan在worker内建立一次性匿名等价组，出进程仅scope/组/冲突/未知状态，无税号或税号哈希。新追加会重读完整集合建立新scope，不混用旧组；只按文件指纹重映射人工方向、Sheet、排除选择。同批唯一已确认主体且只匹配一方时可自动采用新文件，两方都匹配仍核对。select再次检查保留原件及冻结副本hash，纯附件也执行。

RequestToken绑定sourceIdentities，生成器在全不选及多组选择均拒绝已知冲突/跨scope，未知税号仅“未完全核验”确认，不能覆盖已知冲突或异名。追加失败保留旧选择，失败结果不自动重规划为成功。普通综合48P/0F/1专用oracle skip、UI18P（追加/人工方向/排除重入换向）、Python18P/生产reader19P；新增生成器多组合定向3P。去重别名也逐个绑定原件hash，第二来源改动使旧核验和发布失效，附件仍1份。具体红绿及当前oracle见[实施记录](report-center-customer-template-implementation-20261030.md)。

Release business EXE 4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d，batch源a21deb5e8151e57b66fdfd66b12aab94be5e47dd1fd7e4145d6f241dd9d009d8；尚未组新完整包。Runtime pending:candidate02，01继续停止交付；已验收05不变。下一步固定head给协调者P1续审，未核定关闭前不组02/不捕7张视觉。PR162及依赖链、CI失败/Office未验边界保持。

## 2026-10-30 HTML下载状态独立修复，P1仍待补齐

拟检查点`checkpoint/20261030-report-center-save-state`，base/源码回退df23c0b5b36b2f2eeb32be0fa3cbf977e79fa37e；仅exchange.js与阶段文档。下载发起不再清除原页dirty，副本中的提示按已包含的交流内容初始化。旧完整HTML仅替换本次JS的实际按钮路径：模拟阻止下载红→绿；真实Edge下载落盘39312251字节/hash1e421c267e02a18a7f77470b6b0a8e2661aaac919d565e4b610ad0659da2fffa，重开九章/31画布/41目录及填写文字保留，未修改时无关闭提醒。最终EXE嵌入资源验证仍待，不把注入测试等同最终包。

协调续审P2已关闭，P1仍有“同名或空名但税号不同”反例；原名称冲突修复不足，接下来在worker原始身份仍在内存时补全冻结集合的匿名等价组/冲突状态，不输出原税号/hash，并覆盖跨批追加、换方向/排除/缺ID。02与视觉仍等待；01保持修复前证据，已验收05不变。Runtime pending:candidate02，PR162/依赖链与CI失败边界保留。

## 2026-10-30 全Sheet冲突修复及工作表级选择

协调复核568e355发现全Sheet身份遗漏及同簿同类冲突漏提示，候选01停止交付/视觉并保留：manifest8dc5eea58ddb6dcc61ebdbfdabea80f7f7fffc6ba57156c0bf1d5486db5366a2、EXEcde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb。拟新检查点`checkpoint/20261030-report-center-sheet-selection`，base/源码回退568e355，Runtime pending:独立candidate02，已验收05与annual不变。

已补财报具体Sheet选择、每张发票Sheet方向与分析版本，支持同簿进销分别取分析副本；整簿附件仍1份，全部Sheet本方企业核验独立于正文勾选。XLSX仅过滤workbook表引用，选中Sheet/样式/共享字符串/公式缓存等part原字节保留；XLS副本只采用生产reader标量缓存值，不计算公式或替代原表附件。原件hash/Sheet索引名/角色/副本hash冻结到请求，分析前双hash核验与发布前fingerprint保留。均为报告私有改动，无公共reader/算法修改。

实际结果分别为Python17P、生产reader11P、UI17P；普通综合46P/0F/1skip（仅新增严格随机输入对照case须oracle）。既有oracle生成私有随机固定副本，新增Sheet→独立工作簿完整financial/tax/closure HTML对照3P/0skip；旧原报告独立对照另3P/0skip。脚本/原源/生成源hash见build/oracle/oracle-src/manifest.json。未删图表或排序放宽；产品随机行为不改。原两次随机对照失败、重用目录导致Publish保护失败与修正后新目录结果均保留。[实施记录](report-center-customer-template-implementation-20261030.md)有证据路径。

下一步固定提交供协调者P1/P2续审，复核后才准备02与7张预算的视觉；实际Word/WPS、完整包前后核验仍未完成，01不得作为可验收交付。

## 2026-10-30 客户模板核心实施，运行包仍待验证

用户已明确“确认进入实施”，授权[第二版及全Sheet补充](report-center-customer-template-plan-v2-20261029.md)。实施起点dd28ffa0de4246526c6a1eb4cf5dd7c31c9c71f8，拟检查点`checkpoint/20261030-report-center-template-core`，仍Issue103/Draft PR162，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。产品修改局限报告私有页、batch、生成/文档、Word桥/写入器和qrc私有资源；无公共授权/MainWindow/工资改动。

已实现六行统一全Sheet导入、五组正文选择且全部附件保留、横排参数/股权局部滚动、末尾两空白交流区、原生Word写入、完整HTML另存。分suite证据：综合44P；Word21P无跳过；界面16P含七个菜单真实Qt文件选择框导入四Sheet（未称系统原生选择器）；Python批量15P、生产reader6P。32空来源组合检查筛选及旧请求拒绝；另补实际数据选择及附件格对账，详见[实施记录](report-center-customer-template-implementation-20261030.md)。首轮失败及夹具超时不改写为通过。

完整HTML实际Edge九章/31画布/41二级目录，填写特殊文字后连续另存重开两轮通过，文件39322053字节；隔离配置/域名解析阻断不等同另一电脑或Chrome实际验证。实际Word/WPS、有限视觉、完整包前后固定检查仍待完成。私有Release business EXE已编译，SHA256 cde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb；此处尚无新包验收声明。

Runtime pending:客户模板candidate01。已验收05保持92cd5d289793cf71f933fad25a60fa8de04891bb，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc；未覆盖旧目录/桌面入口。源码回退dd28，完整运行回退05。下一步固定核心提交后完成native Word/WPS及候选包核验，并按协调者7张预算审查新增视觉；旧图表裁切/拥挤边界保持。

## 2026-10-29 第二版补充：任一入口逐Sheet识别，仍仅方案

用户明确为减少操作，从资产负债表行或任意行上传综合工作簿，也应识别全部Sheet并自动填到对应资料行。[现行第二版](report-center-customer-template-plan-v2-20261029.md)已补“工作簿→Sheet→资料类别”统一路由：入口不做类别过滤，正常识别不逐表确认，冲突才核对，文件只冻结一次、附件不重复，不自动改变正文勾选。现有分类器有逐sheets遍历基础，本轮仅运行旧合成三Sheet定向回归1P；四Sheet真实文件/所有入口及新UI仍待方案验收后实施验证。

检查点 `checkpoint/20261029-report-center-plan-all-sheets`，增量base/文档回退1aed90d25c3f79a45edae217d46466654b5420dc；PR162固定base仍54670d9，依赖161及前序不变。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，仅两份文档修改，未编译或改产品。桌面现行入口及“第二版”副本同步；下一步用户验收补充后的方案再实施。此前CI失败及未验范围保留，当前head检查另查。

## 2026-10-29 客户模板第二版：先核共用资料，方案仍待验收

用户最新修订覆盖第一版附件排除规则：[现行第二版方案](report-center-customer-template-plan-v2-20261029.md)明确五组勾选只控制正文，全部保留且可读取的上传表格进附件；现金流量表与科目余额表均有独立资料行且仅附件；参数横排于股权上方（建议位置）。源码只读核查：资产负债/利润共同进入CWBB，供财务与税务；资产负债期末另供现有科目建议；进销项单独InvoiceAnalysisResult，股权手填；税务当前无额外发票/现金流输入依赖。此为实际消费者清单，不是已实现的新布局。

检查点 `checkpoint/20261029-report-center-customer-template-plan-v2`，base/文档回退9cc013598d187d793335203fe61dd8a83aa19659；仍同分支Draft PR162/Issue103，目标批量报告分支及161→160→159→158→157→155未合依赖保持。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc。仅文档更新，未修改/编译/运行产品，无新功能或新视觉验证。第一版及其CI40850447716 failure原因未知保持历史；当前检查点CI另查。

桌面现行入口“报告中心客户模板_分析及实施方案_20261029.txt”同步第二版，另提供“报告中心客户模板_分析及实施方案_第二版_20261029.txt”；旧版保存为“报告中心客户模板_分析及实施方案_第一版_历史_20261029.txt”。下一步先核对共用关系及第二版方案，用户验收通过后再实施，不把方案修订当开工批准。

## 2026-10-29 客户模板第一版历史（已由第二版替代）

用户已明确上一阶段batch_05验收通过，记录于[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102#issuecomment-6491605309)。新的[Issue103](https://github.com/jmgim6276-arch/caishui-suiyue/issues/103)按用户要求先提交[分析及实施方案](report-center-customer-template-plan-20261029.md)，方案通过后才修改产品。已确认按财务/税务/进销项/科目建议/股权五组选择，未选正文及专属附件排除、共用资料保留，HTML交流可填写并另存完整文件；本期先离线文件分享。方案包含全宽资料区、下方参数与可局部滚动股权、统一导入菜单、末尾两空白交流子节及32种组合的验收范围。全不选生成交流空白模板等建议随本方案待整体验收，不视为已实施。

本分析检查点 `checkpoint/20261029-report-center-customer-template-plan`，base/源码回退54670d95572a04465e9d71b7b4b8e3e9ae59990f；独立分支codex/report-center-customer-template-20261029，文档PR目标codex/report-center-batch-import-20261028，161→160→159→158→157→155未合入依赖保持。Runtime unchanged：92cd5d289793cf71f933fad25a60fa8de04891bb / 已验收batch_05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7、EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc，本次两项哈希已只读核对。完整运行回退仍已验收05，旧Word反馈03继续保留。

本次只有文档和静态核查：已有真实HTML约37.9MiB，8内嵌章节、50处内嵌加载依赖，未发现外部script/link/img等加载地址；源码已有EmbedAssets，但Word桥/写入器等仍有八章假设。此为方案证据，不等同新增功能、另存持久化、跨电脑兼容或新UI视觉通过。此前CI失败和交互/打印未验等原边界保留；本检查点CI另查。本轮无编译、运行包修改、产品实现或部署。下一步用户验收桌面“报告中心客户模板_分析及实施方案_20261029.txt”；确认后再认领实施及安排原生布局/新报告验证。

## 2026-10-29 报告中心批量资料内部验收交付

交付检查点 `checkpoint/20261029-report-center-batch-delivery`，base/源码回退 `92cd5d289793cf71f933fad25a60fa8de04891bb`。本次仅测试及文档变更，Runtime unchanged：`92cd5d289793cf71f933fad25a60fa8de04891bb` / `checkpoint/20261029-report-center-period-pagination`；不以测试/文档head冒充EXE来源。[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)仍叠加160→159→158→157→155，未合并。Issue102保持待用户验收反馈，不代表客户发行。

唯一该模块交付候选：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261028_report_center_batch_05`，manifest `c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7`，EXE `63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc`。Qt5.9/MinGW5.3 i686 Release -O2无ffloat-store，worker和养老金503资源基线沿用已验收03。运行前、后、桌面实际启动后及协调独立5572项均通过；实际health/CHECK_COPY exit0。完整回退仍Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e，manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5，本轮后验5572项通过；旧候选与失败不删除。

桌面入口：`C:/Users/22865/Desktop/报告中心批量资料验收_20261029/启动报告中心.cmd`；同目录含校验入口、验收说明、匿名资料和真实/匿名HTML+Word样例。实际启动精确05 EXE并出现响应窗口，样例复制哈希核对通过。私有完整证据根 `C:/Users/22865/Documents/paseo/artifacts/report-center-batch-20261028/candidate05`。

最终：实际full/xlsx/pdf各3P；Excel6868原格、PDF1334原格190数字、HTML/Word8357展示格一致；参考快照9149格42图精确对账。首次Word与参考XML相同，完整资料39/42图字节一致，另3图为词云/液体/DOM复采差异另核语义。实际Word raw151页/WPS155页47表42图，目录2及保存重开；交付WPS副本再由Word保存重开155页，匿名交付副本88页，两软件结构保持。

WPS有限ship：73变化图全部实际读，82页追溯（22来自04、60来自01），155页页脚核验通过；标题首数据、空尾独立续页及发票期间修复已评分resolved。HTML实际Edge打印124页41横向，6517非空值找到；8页打印视觉有限ship。不是全155张新读或全124页视觉，也不是浏览器互动/Word原生打印验收。正文既有图内裁切/拥挤、孤立编号和原空网格空间占用保留为范围外限制，未改分析内容。

日期12P、Word20P0F0skip含实际取消；最终UI15P含1366×768/100%、十股东、授权变化和Qt默认打开失败保留文件/路径提示。UI首轮裸字符串章节计数被CSS误命中，改为真实section匹配后15P，旧失败保留。批量13P、投影7P、reader4P、03业务32P及ZIP真实等价按原来源记账；32P非独立oracle。92cd CI Source checks 40816699398两次failure，jobs123259339519/123273988905无steps，首日志404，原因未知；当前交付检查点CI须另查，不能沿用cc81成功。

实现与内部验收材料已备。下一步用户从上述桌面入口试用并反馈；不自动合并、客户发布、清理或扩改正文图表。逐项范围证据见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-29 最终验收期间与附件分页收尾

检查点 `checkpoint/20261029-report-center-period-pagination`，base/局部回退 `cc81c037c87bfea52b3d3739d01b6ea0fff98f15`，Draft PR161及未合入依赖不变。完整04已生成，Word150页/WPS152页，48表42图、目录2、保存重开；实际HTML/Word附件8357展示格对账通过，04及已验收回退03前后5572项通过。cc81 Source checks run40753938244成功，历史失败保留。

04视觉仍FIX：90变化页实际读、62按旧图映射复用；PDF附件标题只带元数据及空尾续页需收尾。HTML8页定向读取证明所选宽表/续页可读，但封面发票时间戳未识别期间。现仅私有元数据支持严格日期+有效时分秒，不截垃圾、不转换时区；十组真实reader→Build正反例12P，未知部分仍触发确认。Word源表将前置元数据/业务头与首行绑定，少量空尾与最后非空行绑定，保留所有源格；Word20P0F0skip，实际取消已跑。完整程序和原生生成helper重新编译通过；05实际生成/有限视觉和桌面入口尚待完成。

Runtime pending:`checkpoint/20261029-report-center-period-pagination`；04保留不交付，manifest `5948d812067bb6d6f4276b1fa0a0f012e5ea297a57ef7f3238eaae3bcd413ba1`，EXE `b430456f07d3ed67848fa6094ddc37b8242a70c26b9f3eff4fb6b81b513a790a`。下一候选独立batch_05，不复用04截图预算；完整回退仍已验收Word反馈03。正文旧图内裁切/重叠等范围外观察保留，不改财税计算或源文案；无合并、客户发布或清理。

## 2026-10-29 多层表头逐级证据修正

检查点 `checkpoint/20261029-report-center-header-ancestors`，base/局部回退f563528a5c81f60f65727d27950262503fd90d11，Draft PR161和依赖不变。协调P2续审指出三层表头仅顶层合并时仍可能丢中间层；现在每一上级关系均须有本列证据，任一级未知即重复原业务多行。Python/C++保持一致；投影7P新增完整/仅顶层/无合并对照，真实327原行不变；Word回归记录在ancestor-header-results.txt。03固定f563528的业务全套32P，默认模式非独立oracle。

Runtime pending:`checkpoint/20261029-report-center-header-ancestors`，下个候选04须等该P2固定复核再组装。03保留不交付：manifest f804b8e3a89521f29e19580fc839bf53adccb0cb7fc060f8a2def8c83b93318b、EXEc8edaf03e90f5d1014bf028ab507e5e49b9d9d57df5771fb7e91653c6923b1be；5572前验、health/full3P，WPS152页47表42图目录2及重开。新旧映射89变化/63匹配，未捕新图；Excel6868格、PDF1334格及9152格参考快照通过仍只属03。下一步P2复核、最终完整包/样例/变化页、实际Word/HTML、前后校验与桌面交付；完整回退仍已验收Word反馈03。

## 2026-10-29 续页父表头关系修正

检查点 `checkpoint/20261029-report-center-header-parent`，base/局部回退132456b3eb20ffba784421ec710ee0f150b7d854，继续Draft PR161。协调Spec P2发现合成贷方列缺上级期间，故候选02不交付、93张变化页未捕获。现仅依据XLSX明确合并范围传播显示父标题，原格不填；证据不足时Excel/PDF重复原业务多行表头，不猜填父子关系，原数据行不变。派生表头也应用公司掩码。

投影7P，Word19P0F0skip；真实余额表三组合并父标题核对通过，327原始行/3270含行号单元格与旧呈现器一致。Runtime pending:`checkpoint/20261029-report-center-header-parent`，下一候选独立batch_03。02保留：source132456b、manifest b1db690493562c23cb13adc340a2829743e334303d021dbcc7d8ceac52f8f16e、EXE3130795a575f4ad1cf7aa6d6163cdd714e5e0336affc6d5e8fb8149ee6373472；5572前验、实际health/CHECK_COPY、full/xlsx/pdf各3P，WPS155页46表42图目录2。旧170→02的93变化/62匹配仅供预算，不是视觉通过。CI132456b的Source checks40745451459 failure，job无steps、日志404，原因未确认，不沿用付款原因。下一步重建03并固定成品/页数/映射，再核有限捕获；完整回退仍已验收Word反馈03，无合并、客户发布或清理。

## 2026-10-29 附件表头与打印修正进行中

本模块检查点 `checkpoint/20261029-report-center-appendix-layout`，base/局部回退 `9a51b3dddf68bee2ac671c00086fce767c39801d`，仍Draft PR161叠加PR160及原依赖。附件合成业务列标用于续页，原始表头、元数据、空格及数据行原序保留；PDF数字采用最短往返表示，非发票列宽兼顾正文与表头，标题链绑定；HTML打印附件转外层横向表格。财税计算、正文及已确认删除范围不变。

Runtime pending:`checkpoint/20261029-report-center-appendix-layout`，下一完整候选独立batch_02。已有batch_01仍固定9a51b3d，manifest 44e9f2a2435d9f3fa9aafbbcfe52e7d1ae0687868528480807364cb2dd1da08d、EXE 831889200f24e19bd691a9335a5244ef992885dbdf0f635f3ce9e62438ea4702，不覆盖。完整回退仍已验收Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节身份。

新投影4P，Word完整19P后表头补充断言4P；原生完整资料生成3P。诊断03 WPS155页47表42图、目录2、保存重开；Excel6868格及PDF1334格/190数字与原模型、实际Word、冻结HTML一致，Word参考快照全部9152格/42图逐块通过。前版170页fix和171页六图fix保留；155页未视觉验收，不能宣称ship。下一步最终源码重建并固定新完整包，复跑Word/WPS/HTML和有限变化页复核、前后清单及桌面入口；不合并、客户发布或清理旧证据。详见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-28 报告资料核对窗口修正

本模块检查点 `checkpoint/20261028-report-center-batch-review-ui`，base/局部回退 `546253449064a33645b600e5a860b4e0ed1a5c91`，仍Draft PR161叠加PR160及原依赖。核对窗口直接显示原因、对应文件和处理方式，支持说明区局部滚动，按钮改为“确认核对／取消”。同源MainWindow在1366×768/100%默认、十股东和核对框三张已复核；FIX后仅核对框补1张，默认/十股东沿用旧图及几何回归。独立reviewer对F1/F2评分resolved，有限ship不等于报告或完整EXE验收。

Runtime pending:`checkpoint/20261028-report-center-batch-review-ui`，拟独立候选Caishui_20261028_report_center_batch_01；回退03包/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节固定manifest/EXE不变。旧03包曾仅sitecustomize.pyc缓存漂移；失败凭证/文件保留，从02取与原清单精确匹配字节恢复，清单未改，5572项复验通过，未查明写入源。下一步新包前后固定校验与真实Word/WPS/HTML长表排版、逐格和图形语义验证，再给桌面入口。无合并、客户发布或旧包清理。

## 2026-10-28 报告批量导入边界修正

本模块检查点 `checkpoint/20261028-report-center-batch-guards`，base/局部源码回退 `3fa75545ff0e1406275b00bcc013aa86161cdf3d`，继续[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)，目标PR160及未合并依赖不变。混合主体、逐表附件投影和导入权限三项协调评审问题已修正，新增冲突/缓存/冻结副本检查；详见[阶段记录](report-center-batch-import-20261028.md)。

本机批量13P、投影3P、生产reader4P、原生UI/权限14P、冻结/原表定向4P、实际发票reader与旧adapter exit0；Word取消定向3P。最终完整EXE、HTML/Word/WPS排版及桌面交付仍未完成，不能当作验收通过。Runtime pending:`checkpoint/20261028-report-center-batch-guards`；当前完整运行回退仍已验收03包/source f72945657a1a06806c8544af1fc1767641cd3e6e、manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5。Qt5.9/MinGW5.3 Release -O2、worker和养老金503资源不变。

下一步同源MainWindow三张定额Qt窗口截图（默认/十股东/核对框，1366×768/100%，不替代完整EXE验证），再完成实际报告和独立完整包；不合并、不客户发布、不清理旧包。

## 2026-10-28 报告中心批量导入进行中

检查点 `checkpoint/20261028-report-center-batch-foundation`，base/源码回退 `ad3461f1854e9e38ff54b3c37c1f65dcf32904cb`；分支 `codex/report-center-batch-import-20261028`，目标 PR160 分支，160→159→158→157→155依赖不变。关联[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102)和[实施证据及待办](report-center-batch-import-20261028.md)。用户已授权实施，尚未本阶段验收。

批量导入12P、投影2P、附件14P、原生界面10P、同源页面XLSX/PDF双格式各3P；Word17P/0F/1skip（实际取消待复跑）。完整business编译通过，最终新包未构建/交付；不把页面helper等同实际交付EXE。记录保留启动DLL失败、828高度两红、原税务随机图数导致的固定断言失败。

Runtime pending:`checkpoint/20261028-report-center-batch-foundation`。仍回退已验收03包/source `f72945657a1a06806c8544af1fc1767641cd3e6e`、manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`；Qt5.9/MinGW5.3 Release -O2及养老金503资源沿用。下一步完成导入边界/完整原表对账、实际Word/WPS和页面3张视觉，再准备新完整测试包与桌面入口；不合并、客户发布或清理旧包。

## 2026-10-28 Word 反馈修复内部验收入口

当前本模块交付记录检查点 `checkpoint/20261028-report-center-word-feedback-delivery`，base／实际Runtime均 `f72945657a1a06806c8544af1fc1767641cd3e6e`（`checkpoint/20261028-report-center-word-binding`）。本检查点仅收尾文档，不冒称用文档head重建EXE；Draft PR160目标及159→158→157→155依赖不变，均未合并。

独立完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_feedback_03`；manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`。5572项前后校验、实际EXE健康／CHECK_COPY、同源原生页面xlsx/pdf各3P通过；页面helper不称实际EXE UI自动化。worker、养老金503资源及Qt5.9/MinGW5.3 Release -O2基线沿用旧Word_01，旧01/02/统一包均保留。

桌面 `C:/Users/22865/Desktop/报告中心Word修复验收_20261028/开始报告中心验收.cmd`，同目录Word示例为已复核WPS保存副本，SHA `ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4`。原始UI导出另留，打开／编辑后更新整个目录；示例不是原始导出字节。WPS91页34表35图／目录第2页，Word原始88页、WPS副本转Word91页，均保存重开通过，Word普通打印未验。

最终有限 `ship`：F1/F2/F3评分resolved，45变化页新看，46页按有序文字／0.01pt几何／对象／原图流匹配旧已读页，逐页核新页脚；不是全91页重新阅读，也不是新旧同页号复用。完整旧93页fix、恢复评审事实及前期失败均保留。初报46变化/45复用已纠正；原表数据267坐标／350含表头、4表→6物理分列表，早期440误报不沿用。证据见[反馈交付](evidence/report-center-word-feedback-delivery-20261028.json)及[阶段记录](report-center-word-feedback-20261027.md)。

本机Word17P、流程11P通过；业务31P／附件14P／删文3P为此前1cfc验证，未改其算法与解析。Runtime源码三项云端failure均已核为付款／额度导致未启动，文档head另查。不将云端失败报通过。源码局部回退f729456，完整运行回退旧Word_01/source f902d8d及既定三hash；下一步用户验收本桌面版本，未授权合并／客户发布，干净Windows、全主题／全产品与Word普通打印仍未验。


## 2026-10-28 Word 语义分页修正

检查点 `checkpoint/20261028-report-center-word-binding`，base／局部源码回退 `1cfc974f71bc6eccf8d641b313e03e8ddcd3b9a5`，继续 Draft PR160 及原未合并依赖。反馈02已通过5572项完整清单前后、实际EXE健康和CHECK_COPY、同源原生页面Excel/PDF各3P；WPS固定93页复核为fix，不交付。旧reviewer未落盘的结论不追认，新reviewer只读已有93张完成正式复核，要求健康标签、税务指标单元及核查列表编号的三项绑定修正。

私有Word层完成集中修正，真实采集到原生OOXML回归先复现缺绑定，修正后Word17P／0F（包含三次实际取消）；三项Release构建通过。相同冻结诊断HTML的文字、表格、图形语义及图表数据／配置守恒，33图字节相同，两幅再次采集PNG不同，不称全图字节等价。原业务31P、附件14P、删文3P沿用1cfc阶段，本次不改计算／解析／删除边界。

Runtime pending:`checkpoint/20261028-report-center-word-binding`，独立候选 `Caishui_20261027_report_center_word_feedback_03`。02保留：manifest `825e30307c975f8d762fbc019b4d89f9fc2dde8ebb9e2a1fa385ae8dd2c1f7ff`、EXE `70b4d426decfcbccc525dd8d8633b38c83ec697fa8ba89b8e60c8caf7d614b8c`。完整运行回退仍旧Word_01及下节身份。下一步固定03运行与新页数／变化范围，协调核定有限补图后交同一reviewer评分，再准备桌面内部验收入口；尚无最终ship或用户验收，Word普通打印仍未验，不合并或客户发布。

## 2026-10-27 Word 原表合并范围复核修正

本节更新下节反馈阶段：源码检查点 `checkpoint/20261027-report-center-word-merge-notes`，base／局部源码回退0c821ed7296fc20f725e6619272bc11e0c804502，仍为[Draft PR160](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/160)，目标与未合并依赖不变。协调P2发现直写附件漏合并范围说明；现保留原合并范围、起始值／空格坐标及元数据未取得说明，不仿造物理合并。2项新增测试先3F，修正后附件14P、完整业务31P；图文采集代码未变，docer复核，未扩大局部ship。

Runtime pending:`checkpoint/20261027-report-center-word-merge-notes`，最终候选改独立 `Caishui_20261027_report_center_word_feedback_02`。01保留且不交付（0c821ed、manifest8eaf7b9d7752a49157b61020df0d2f9e2d7c5353041389eb1a5eaadeafb8e22f、EXEb1148042dbcb9c11f0eb3844fc306c18436630f3fed2cc73ff490a61ac70ced6）；其完整清单／实际EXE健康／CHECK_COPY通过，页面helper因缺测试Qt5Test DLL启动失败留档，已仅在helper旁补同工具链DLL，未修改01。完整运行回退仍旧Word_01及下节固定身份。下一步02原生Excel/PDF样例与整本有限视觉、前后校验。0c821ed三项云端failure的实际annotations均为付款／消费额度未启动，非源测试执行；新head另核。

## 2026-10-27 Word 用户反馈修复进行中

本模块本轮检查点 `checkpoint/20261027-report-center-word-feedback`，base／源码回退 `90cede0ee2655374fc55b6dec54d4abe26095102`。独立分支 `codex/report-center-word-feedback-20261027` 叠加 PR159，目标 `codex/report-center-word-20261026`，依赖159→158→157→155均不合并。修复圆环中心、六评分条图片和财务指标行；综合 HTML／Word 仅删指定两块，附件从冻结原表模型直写 Word，HTML 隐藏格式码。算法、公共 reader 和独立报告不变。详见[本轮记录](report-center-word-feedback-20261027.md)。

业务31P、Word16P、附件12P、删文3P及最小采集七信号通过；真实取消三次保留15秒门槛，原约63秒失败留档。三组同源 HTML／WPS 六图经 fresh review 仅局部 `ship`；整本分页和附件视觉待核定，不复用旧93页结论。

Runtime pending:`checkpoint/20261027-report-center-word-feedback`，新完整候选拟 `Caishui_20261027_report_center_word_feedback_01`，尚未固定清单和运行验收。旧 Word_01 回退 source f902d8d26faf234b36322cd6a3a2935a54b8e090、manifest0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3、EXEa60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b不变；两 worker／养老金503数据沿用。下一步固定源码交协调复核 Job 生命周期，完成有限整本视觉及新旧完整包前后校验，再交内部试用。Word普通打印仍未验，无合并、客户发布或旧证据清理授权。

本页维护统一源码、实际运行入口和协调地址。合并授权与来源见[Issue99](https://github.com/jmgim6276-arch/caishui-suiyue/issues/99)；此前各模块阶段保留在[整合前版本记录](current-version-pre-integration-20261023.md)，不据其历史状态选择当前源码。

## 唯一现役检查点与运行包

- 三模块整合工作区：`C:/Users/22865/Documents/CaishuiDev/worktrees/integration-three-modules-20261023`；分支`integration/three-modules-20261023`。待交付检查点`checkpoint/20261023-three-modules-evidence`，起点/整体源码回退`2030657e91e297396b04c0c3f53bd312278d2128`。是否已进入main以Issue99的远端合并回执为准；不得从源码分支名推定已交付。
- 固定来源：PR151 `f68f9d5af89f2fe0ee2e71dbf57cd8f1c37726ac`；PR152 `cc855d5bf77065f8933ffeeddff8ea55912608a6`及PR148依赖`557b82c865912b23e65a427836936c885bec2cf6`；PR153 `784d93b299376321faae870a3e24fc32a0f587af`。保留全部原提交，不squash或改写已验收历史。
- 本轮源码与旧统一Runtime已不同。尚未交付三模块整合运行包，现役完整包仍`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`；Runtime `33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。
- 旧统一包manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。5564项资料资源来源清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。源码合并不改变该包身份。
- 构建配置仍Qt5.9/MinGW5.3 i686、business_engine Release -O2，无全局-ffloat-store。报告reader需要与PR148的PDF worker配套，未来整合包不能仅替换EXE；模块包身份见各自说明。

## 当前功能与验证边界

本轮整合报告导入/内容修复、进销项生成后直接打开HTML，以及注销财报自动回填、行号排除、大额/舍入、紧凑布局和直接HTML。授权仅内部源码整合，未授权客户发布、生产部署或清理。

合并前审阅补齐两处边界：注销明确单位的短表头/长表不能默认成元；读取期间撤权后重新授权的旧结果仍须拒绝。规则审阅发现的旧版本入口已在本页纠正；金额上限重复定义为非阻断维护事项，未扩大重构。实际组合验证和遗留失败见[整合验证](integration-three-modules-20261023.md)。

模块原验收结论不自动成为整合验收。云端CI实际failure，不记通过；新整合运行包、干净Windows、全部格式与原报告严格等价仍待验。

## 历史批次恢复说明

1. 读取本页、[模块工作流](module-development-workflow.md)及Issue99最新回执，核对远端main、整合PR与检查点。新任务以合后已核验main固定SHA为起点；尚未取得合后回执时保留2030657历史基线，不猜测新SHA。
2. 源码与运行包分别核对。报告、票据、注销独立模块包仍保留作证据/回退，不当作三模块组合包。
3. 开工/交接执行文档门禁和流程测试；完整包首次/最后运行用独立固定source/manifest/EXE校验，不改清单消除漂移。

## 历史批次联系方式

该历史批次协调 threadId：`01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，已由环境及read_thread核实，登记于Issue95/PR150。旧协调`01a14461-d238-7520-8213-166ec1adb15f`仅追溯。本次整合同时把已验证新地址纳入版本入口，不再标接管待登记。

任务Issue96（注销）、97（进销项）、98（报告）与99（整合）保存最新状态。共享修改先按模块工作流协调；已确认范围连续执行，不重复索批。通知用真实会话ID，GitHub评论本身不保证唤醒。

## 回退与现场

源码回退2030657时另建工作区；运行回退整个旧统一02或各模块已记录候选。原分支、工作区、旧包、失败记录和私有样本全部保留。下一步完成整合PR合入及合后核对，再按实际整合提交准备配套候选运行验证；未验证前不得更新统一包身份。

本次交付文档/凭证base与局部回退5373bf935c44b0ec4bf671ed5f97142141a2bd86，业务源码同该提交；整体回退仍2030657e。测试生成的report-oracle-output、sample-contracts.json及scenario-registry.json留在本地，不提交为产品源码。

## 报告中心模块阶段 · 2026-10-25

本节仅登记 [Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100) 的独立源码阶段，不更新上方唯一完整运行包。协调已核验 PR154 合入后的固定起点 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`；本分支 `codex/report-center-20261024`，首阶段检查点 `checkpoint/20261025-report-center-integrated-html`，目标 `main`，整体源码回退同起点。当前审查修复阶段见下节。

六个跳转入口替换为统一导入／手工股权和单文件六章 HTML；缺资料按章标注，跨期间确认，各章列企业／期间。Qt5.9/MinGW5.3 business_engine 构建通过；生产引擎回归14P、独立进程固定随机整文对照14P、两种原生构建各7P、商品汇总8P；本机 PowerShell7 九项静态检查与工作流11项通过。证据、首轮失败和视觉四图额度见[本阶段记录](report-center-integrated-html-20261025.md)。

Runtime 仍为旧统一02的 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，manifest／EXE及完整入口沿用上方固定值；未替换旧包、未新建完整组合包、未合并／发布。新源码 PDF 测试使用报告模块配套 worker；未来整合包须带配套 worker，不能仅换 EXE。历史组合67P/14F/4skip及main云端两项失败保留，不能由本轮定向成功覆盖。

下一步核对本检查点远端 tag 和 Draft PR head、实际 CI，再交协调方按用户授权准备配套完整包和用户试用；干净 Windows、全部主题／XLS模板／扫描 PDF、PPTX 与全产品回归不属于本轮已验范围。协调thread `01a157d5-3dae-77d0-a7fa-9a2c58db1c86`；本模块thread `01a157d6-93df-7132-a8fa-1f20d20dda6f`。

## 报告中心审查修复阶段 · 2026-10-25

[Draft PR155](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/155) 保持未合并。修复base/局部回退 `afba7c875c7a38056ea97fa84a87fdbcbac2c758`，新检查点 `checkpoint/20261025-report-center-review-fixes`；首head及四图/首败记录保留。私有层纠正注销身份不应依赖财税Review、初始不可读资料不应阻止有效章节；生成中或发布前快照变化仍整份作废。原七源、公共接口、金额算法、页面布局未改。

生产与两新进程冻结全文回归各28P/0F（各含init/cleanup2项及26个函数/数据行）；壳／业务原生各7P/0F，最新六章HTML离线功能复测0脚本／资源错误、0新图。六行首红2P/6F→8P/0F、额外选表红灯及新边界日志见[审查修复记录](report-center-integrated-html-20261025.md#审查修复--2026-10-25)。旧四图只证明afba阶段布局；注销期间/初始失败章文案显示改变，本轮无追加视觉捕获。

Runtime仍旧02及上方固定三hash，无新完整包。首head三项云端检查因GitHub账号付款/消费额度未启动而failure，不算源码测试执行；修复head的实际CI在PR/Issue回填。下一步核对新标签与PR head后交协调方复核P1/P2，按具体授权再准备配套worker完整包。回退afba仅用于定位/比较，已知P1/P2不可当作修复完成版。


## 报告中心二阶段 · 2026-10-26

用户已通过一阶段独立包验收，并批准二阶段方案实施。本模块新分支 `codex/report-center-phase2-20261026`，base/源码回退 `b5885bc3a0640c3617dcf6807c2c1fc39706f34a`；检查点 `checkpoint/20261026-report-center-phase2`。按协调路由新建叠加 Draft PR，目标 `codex/report-center-20261024`、依赖 PR155，保留一阶段head，不据此声称main已合入。阶段说明见[二阶段记录](report-center-phase2-20261026.md)。

封面和二级可续页目录后，八章顺序为经营优势与亮点、税务健康度得分、财务、税务、进销项、企业科目建议、股权结构、上传数据附件。原总结/评分整块移动、其余分析内容保留；商品周转退出综合报告。原引擎标记默认关闭，Excel显示元数据可选，旧消费者协议保持。源码验证生产29P、独立oracle29P、六主题30份默认/标记全文对照、simple5份旧二进制对照、原生各7P、附件8P；详细边界/首败见阶段记录。

本次Runtime `pending:checkpoint/20261026-report-center-phase2`；候选目录 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_01`。固定身份与运行前后回执发布在 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026` 并回填Issue100/PR，以回执判断候选是否已验证。提交时不预填未知manifest/EXE，不变更上方统一02身份。

资源与完整运行回退为一阶段已验收包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261025_report_center_acceptance_01/开始报告中心验收.cmd`，source b5885bc3a0640c3617dcf6807c2c1fc39706f34a，manifest e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8，EXE fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11，PDF worker 369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。保留原资源基线和Qt5.9/MinGW5.3 business_engine -O2配置；新包须配新Excel worker，不只换EXE。

下一步核对远端检查点、叠加PR head/实际CI及独立候选固定身份回执，交用户二阶段验收。未授权合并/客户发布/清理；Word转换、干净Windows、全部模板和全产品回归仍未验。协调与模块thread沿用上节真实地址。

### 二阶段审查修复及候选03

当前模块检查点 `checkpoint/20261026-report-center-phase2-review-fixes`，base/局部回退 `787c7002066177f92e083d5f48e202e279be2c97`，仍为[Draft PR157](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/157)，目标/PR155依赖不变。修正附件空字符串公式缓存与午夜纯时间显示，两真实样例2F→附件10P；生产/独立oracle各29P、Rust3P复测通过。默认worker消费者不变；原图/ship只绑定787c700，本轮0新图，新边界视觉未验。

Runtime `pending:checkpoint/20261026-report-center-phase2-review-fixes`，候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03`，最终外部回执目录 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026/candidate03`。01/02未交付且保留，不当作修复版。协调核定资源底座为已验养老金完整包 `Caishui_20261026_pension_wage_01`，manifest3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44；程序source/新EXE与dataSourceCommit503f25f7db1cec531a21635e8a652fc7c699325b/PR156分别记录。两数据hash及完整边界见[二阶段记录](report-center-phase2-20261026.md#审查修复与数据组合)。不合PR156源码，不更新统一02。

下一步核对修复tag/PR head、协调复核与新03运行前后固定凭证，再交用户验收；首head云端三failure为额度未启动，新head实际CI另核对。完整运行回退仍一阶段验收包；787c700只用于定位比较，含已知P2不得作为修复完成版。

### 二阶段独立测试包交付回执

本节取代上节pending状态。文档交付检查点 `checkpoint/20261026-report-center-phase2-delivery`，base `a9efceeb6354f0b46ce3138bbe76157959e393b6`；本提交只登记验证，不重建程序。Runtime verified业务源码仍a9ef / `checkpoint/20261026-report-center-phase2-review-fixes`，不能把文档head称作重新构建的EXE。PR157仍Draft未合并。

独立候选03入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03/开始报告中心验收.cmd`；桌面 `C:/Users/22865/Desktop/报告中心二阶段验收_20261026/开始测试.cmd`，同目录有实际生成的匿名HTML预览和测试资料。manifest `3ce94092ec6a5d164eb3a90f901a843fd6d1195e87a6934a758b68724bc966ff`；EXE `01170d8264bd70daed1ffd0dd6cc6f3bfee8ba2e97098d94ea41ead16cf73171`；Excel worker `5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b`，PDF worker保持369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。养老金数据503/PR156、父包380037与两数据hash沿用上节显式组合，非源码合并。

新包与养老金父包前后5572项固定清单通过，一阶段旧包5571项前后通过；实际03 CHECK_COPY脚本exit0，绑定当前目录/固定manifest，脚本hash和输出在包外。实际EXE健康exit0；同源原生helper八章3P、PDF3P，养老金只读helper3P/74请求（河北6678），实际新HTML1280宽功能检查0脚本错误/0截图。首UI helper缺测试专用Qt5Test DLL未启动，仅在测试build目录补齐后复测；生产包未改。凭证见[交付证据](evidence/report-center-phase2-delivery-20261026.json)及外部candidate03/delivery.json。

协调已关闭a9ef两项P2，无新增阻断。a9ef三项云端failure仍由annotations确认付款/消费额度导致未启动；本次文档head状态在PR/Issue另核对。下一步用户二阶段试用与反馈；用户尚未验收本成品，未授权合并/客户发布。统一02不变，01/02失败或未交付候选原样保留。回退源码a9ef（文档回退）或完整一阶段包；干净Windows/全部模板/Word/全产品组合仍未验。

## 二阶段已验收与 Word 实施前分析

用户于本轮明确“当前验收已过”，二阶段03用户验收通过；[验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6415052948)绑定上节03及固定身份，不推断用户逐项测试覆盖。上节“尚未验收／下一步试用”为当时交付状态，现由本节更新；验收不构成合并或客户发布授权。

新任务仅准备[Word版实施分析报告](report-center-word-plan-20261026.md)，整案批准前不开发。用户已确认正文／标题／表格可编辑、图表图片、Microsoft Word与WPS均兼容。目录字段与更新、宽表、中文字体、渲染依赖、同快照内容对照和双软件验证均列入方案；本轮没有DOCX小样、Word／WPS运行测试或新产品截图，不能把HTML历史页数当Word页码。

文档分支 `codex/report-center-word-plan-20261026`，base/源码回退 `b3b1057fbfa9b3d65e9878743f5730fda187e14b`，检查点 `checkpoint/20261026-report-center-word-plan`。按协调核定，独立文档Draft PR目标 `codex/report-center-phase2-20261026`，依赖PR157→PR155，均不合并。本次只改方案与验收记录，Runtime unchanged仍 `a9efceeb6354f0b46ce3138bbe76157959e393b6` / `checkpoint/20261026-report-center-phase2-review-fixes`，03 manifest、EXE、Excel／PDF worker及养老金503数据身份全部沿用上节，未运行或替换程序包。

用户审阅入口 `C:/Users/22865/Desktop/报告中心Word实施分析_20261026/实施分析报告.html`；证据见[方案索引](evidence/report-center-word-plan-20261026.json)。这是HTML形式的开发前分析报告，不是产品Word样例。当时下一步为等待整案批准；后续实施由下节更新。当前统一02入口和已验03整包均保留。

## Word 推荐路线实施 · 2026-10-27

用户已明确批准整案并要求按推荐路线修改。分支 `codex/report-center-word-20261026`，base／源码回退 c0edc67ae4fd3cf7507d280e7bc06fd6f518fa2b，检查点 `checkpoint/20261027-report-center-word-export`；新叠加 Draft 目标 `codex/report-center-word-plan-20261026`，依赖PR158→157→155。范围和实测见[Word记录](report-center-word-20261027.md)。

原生DOCX、同冻结HTML采集、可编辑正文／表格、多级编号／二级目录、嵌入图片和格式UI已实现。业务30P、Word包与取消12P、业务UI9P、页面完整导出3P；同快照513段／284标题／34源表→36表／875格／29PNG对账通过。真实Word/WPS编辑、编号、TOC、保存互通已测。Word打印因本机未经授权仍阻塞，不能写双软件整体PASS。UI两尺寸＋WPS小样三页限定ship；样式修复后小样、完整84页视觉批次另列，不借图；全本初查发现转换编号与分页问题，修正及复核完成前不宣称全本通过。

Runtime pending:`checkpoint/20261027-report-center-word-export`；独立候选拟 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`，未建立固定清单前不填未知hash。运行完整回退仍03及上节3ce940/01170身份，Excel/PDF worker与养老金503数据不变；统一02和旧候选保留。下一步完成有限排版修复、逐页核对、独立包前后固定校验，再交内部试用；Word许可由用户处理后补打印核对。未授权合并／客户发布／清理。

### Word 有限修复与待交付状态

当前检查点 `checkpoint/20261027-report-center-word-layout`，base／局部源码回退3d29b9ebd304fc253d95b87dfc4d59b77586660f；仍为Draft PR159、目标Word方案分支，依赖158→157→155。补齐外层参数、每章状态／notice和免责声明，集中修正装饰编号、业务LI绑定及短标记分页；财税算法／reader／HTML默认未变。原HTML同级标题按协调明确ACK保留。完整源文本映射、源DOM数字清点、875格和29原PNG守恒及三case通过；最新Word封装13P，实际Word NoPdf88页、WPS PDF93页、均8章36表29图TOC2保存重开。首84页fix、第二93页fix均保留；最后35页有限补图已生成，视觉结论待回填，未预称全本通过。详见[实施记录](report-center-word-20261027.md)和[修复证据](evidence/report-center-word-layout-20261027.json)。

Runtime `pending:checkpoint/20261027-report-center-word-layout`，拟独立包word_01与包外证据位置沿用上一节；最新Release EXE SHA256 a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b，尚不视作已验证完整包。基线03固定清单5572项before已通过，接下来核对35页结论、固定提交及协调两P2，再建完整包，做前后固定身份与真实包内两种输入核验。完整运行回退仍已验二阶段03，保持3ce940/01170及两worker／养老金503身份；不会用已知有F1问题的3d29冒充修复完成运行包。

Word普通打印仍因本机环境阻塞，NoPdf不代打印通过。3d29三项云端failure经实际annotations确认均为付款／消费额度导致未启动；新head实际CI另核对。下一步固定修复提交并请求协调闭环，然后独立内部试用；Word许可就绪后补打印，干净Windows／所有主题及全产品组合仍未验。无合并、客户发布、旧包清理授权。

### Word 独立内部试用交付回执

本节取代上节pending状态。文档检查点`checkpoint/20261027-report-center-word-delivery`，base／文档回退f902d8d26faf234b36322cd6a3a2935a54b8e090；文档提交不重建程序，Runtime verified固定为f902／`checkpoint/20261027-report-center-word-layout`。PR159仍Draft，目标`codex/report-center-word-plan-20261026`，依赖158→157→155均未合并。协调两项内容P2已闭环，并通过最后35页有限ship及完整候选复核，允许内部试用；用户Word成品尚未验收。

完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`；manifest `0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3`，EXE `a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b`。Qt5.9／MinGW5.3 business_engine Release -O2、无-ffloat-store；资源底座为已验03的3ce940，程序和dataSourceCommit503分别记录，不合并PR156源码。Excel worker5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b、PDF worker369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d及养老金两数据hash继承上节03。Edge为本机外部依赖（已测156、最低120），不随包分发、不自动安装。

新候选和原03的before／after各5572项通过，真实CHECK_COPY exit0，实际EXE health exit0。同源码原生页面helper使用精确包runtime／匿名资料，xlsx、pdf各3P／0F，分别36／38表，均8章29图；helper不冒称实际EXE UI自动化。最新参考Word NoPdf88页、WPS PDF93页均TOC物理2，保存重开通过；最后35新页逐张读完并有限ship，58等价复用旧已读页，源图／HTML同级层级继承限制不变，Word打印仍未验。证据见[Word交付索引](evidence/report-center-word-delivery-20261027.json)和包外`C:/Users/22865/Documents/paseo/artifacts/report-center-word-20261027/candidate01/delivery.json`。

桌面`C:/Users/22865/Desktop/报告中心Word验收_20261027/开始测试.cmd`，同目录有实际匿名Excel生成的Word样例和9个资料文件；12文件拷贝均核hash。没有客户发布或合并授权。完整运行回退仍已验二阶段03：a9ef、3ce940、01170及原worker／503组合；统一02和所有旧包保留。下一步用户试用Word并反馈，许可就绪后补Word普通打印；干净Windows／所有主题和全产品组合未验。f902三项实际CI failure均账单／消费额度未启动，最终文档head状态在PR/Issue回填，不能当作源测试已执行。
# 2026-11-02 Word 全竖版内部验收收口

用户现已回复“好的，验收通过”。验收登记检查点 `checkpoint/20261102-report-word-portrait-accepted`，base/文档回退 `73a39b96cda1ed78452b7455ec54a04a14434d8a`，Runtime unchanged `a85c157685cb8303b810cbc50bbc651ee923af57`。已验收包及manifest身份沿用下述交付记录，不重编、不改包。下一步接收新阶段需求；既有未验证范围保留，PR167仍Draft，验收不代表合并、发布或清理授权。

本阶段文档检查点 `checkpoint/20261102-report-word-portrait-delivery`，base/文档回退 `a85c157685cb8303b810cbc50bbc651ee923af57`；Runtime verified 同一 a85，运行检查点 `checkpoint/20261102-report-word-portrait-fix`。文档提交不重建程序。PR167 Draft，叠PR166/162，未合并。完整证据及明确边界见[全竖版实施](report-word-portrait-20261102.md)。新独立包 Caishui_20261102_report_word_portrait_01 前后5581文件及桌面启动核验通过；旧04及入口保留。下一步用户验收，Word打印/干净Windows仍未验。无发布/合并/清理授权。

## 票据批量处理 P0 源码候选 · 2026-11-03

用户已批准[Issue113方案](https://github.com/jmgim6276-arch/caishui-suiyue/issues/113)，实现跟踪[Issue115](https://github.com/jmgim6276-arch/caishui-suiyue/issues/115)。本模块分支 `codex/invoice-batch-p0-20261103`，开发 base/源码回退 `67d231b0dda8832ed355904dede0a733c74b10b6`，检查点 `checkpoint/20261103-invoice-batch-p0-source`。按协调 ACK，Draft PR 叠向 `codex/report-word-portrait-20261102`、依赖 PR167 及其未合入链；不是 main 合入或客户发布。仅改私有 PDF panel/worker、定向测试、专用打包脚本及本节/PRODUCT 票据段落。

本次实现队列多选/拖入/移除/单项排序、逐项错误和重复内容提示、默认保留重复、源文件 SHA256 凭证、授权指针与 Revision 检查、真实文件进度/取消、打开结果、原页方向禁用；原有 A4 2/4 页拼版保留。智能裁剪默认关闭；开启时取全部页面对象边界并保留 12pt 留白，旋转、批注、边界不明或无明显空白明确回退原页。未按文字识别猜测发票区域，未修改输入。报销、Excel 明细、OFD 转换及票号/购方识别仍是后续阶段。

实测：新增 worker 10P（含印章/二维码形状/多票边界及旋转回退）、原 PDF 11P；普通/账号 panel 各 7P（包含 Qt init/cleanup，实际功能槽各5项），覆盖坏文件恢复、排序、重复保留、撤权再授权和替换对象、文件检查后变更及旧生命周期。Qt offscreen 字体目录警告属于非视觉 helper，不能作为界面视觉通过。首 helper 缺平台插件路径导致启动阻塞，仅终止自有进程并显式设置插件路径后复测通过。新脚本 PowerShell UTF-8 BOM 修复后语法检查通过；尚未实际打包。

完整 business_engine Release -O2 / Qt5.9 MinGW5.3 i686 编译 exit0，无全局 -ffloat-store。本轮 EXE SHA256 `b39c1489b215a39bae90c4b7a7b39e350bbb61f3499510a9aae756e8a309bdb2`，PDF batch worker `451fd7b45d05c89e8625fc0ab09d7ab3889bdbbd4aa91911e3a77582a158299e`。运行状态 `pending:checkpoint/20261103-invoice-batch-p0-source`；拟新独立包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_01`，没有预填新清单身份。构建证据在 worktree `build/invoice-batch-product/build-exit.txt`、panel/account results、worker `legacy-regression-02/results.json`；新增10P为本轮真实运行输出。

父包/完整运行回退固定 `Caishui_20261102_report_word_portrait_01`，Runtime source `a85c157685cb8303b810cbc50bbc651ee923af57`（不同于67d文档head），manifest `ee04c03d6d248c94cc505496c6ce67fc94cc011d879effd6b6614bb0237f0a54`，EXE `e4f9279ff4aa6761d1d36653699610220bf0d0faf0931bdf7b8edf7e885be9fa`。父包5581项已通过本轮 before，凭证 `C:/Users/22865/Documents/paseo/artifacts/invoice-batch-p0-20261103/parent-before.json`。专用脚本仅替换本模块主EXE/worker，其他父清单项逐一核同；保留父包数据503/PR156与外部Edge依赖。

下一步：固定远端 Draft/head/tag，协调两轴审查；再核定1248×828、1360×860及合成PDF精确页单的视觉预算，完成实际界面/输出内容核对、完整包前后固定身份和启动验证，再交内部试用。当前未截图、未完成视觉、未交付、未获本模块用户验收；不借用原模块的视觉或全产品验证结论。协调thread `01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，模块thread `01a162ad-1517-7df3-bf4f-2f8cf51aa973`。

### P0 审查修复候选

本节更新上一候选状态。首候选 `1127848d6e702d334e2c06fb5f155d07f1b567b5` 已提交 [Draft PR169](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/169)，Source checks 实际 success（run41615992793）。两轴审查发现批注印章在 N-up 中丢失、坏文件阻断有效项与打包复制后未核固定身份三项。新检查点 `checkpoint/20261103-invoice-batch-p0-review-fixes`，base/局部源码回退1127848；该回退含已知问题，不能作为修复完成版。原开发base、PR167依赖和完整运行回退不变。

修复：N-up 在最终输出前逐页检查批注，对任何批注/印章/表单明确拒绝，提示使用原页；Stamp/Widget/FreeText 原页外观流保留，Widget 直接字段值及对应文字外观定向核同（不声称完整交互式表单树/编辑兼容）。坏文件保留错误行，默认所有有效项勾选、所有重复有效项保留，参与数量/页数和不参与数量明确显示；只有用户勾选才排除有效项，追加、重排、移除保留同条目选择，参与0拒绝生成，选择变化取消任务并使旧结果入口失效。纠正首候选“先删除坏文件”的契约，PRODUCT与试用说明同步。打包复制后及写清单前将两目标EXE与Expected固定hash对照，任何漂移保留失败目录并拒写manifest。

红绿证据：`build/invoice-batch-worker/annotation-before.txt` 真worker印章反例首败；`build/queue-review-red/results.txt` 用112旧header+新增契约测试复现坏行阻有效项；`build/package-race-before.log` 用112打包逻辑、控制Copy-Item后篡改目标worker复现仍写manifest，修复 `build/package-race-after.log` 明确拒绝且无manifest。测试目录是隔离故障证据，不是运行包。

修复实测新增worker13P（含加密/OFD隔离、50MiB/100MiB/101文件边界）、旧PDF11P；普通/账号panel各8P（含init/cleanup，功能槽各6），`results-review.txt` 记录。完整业务版重编exit0，EXE `4b31a5e68219effba841b5820545bb00b895da5f1481b0ec2902e03ac0ebfb22`、worker `7def8409ca018acfcf64e4d1983f972a7db8a1b10856ba7692627cc99f13250f`；文档门禁161链接/10锚点通过。Runtime仍pending，新独立候选拟`Caishui_20261103_invoice_batch_p0_02`，未预填清单hash。

旧01已生成但未运行/未交付，绑定112、manifest `8629844dc80344b1a600ffff47d495e0aba11d3d6f062e66b6df16ed54719176`、5583项，只保留诊断。首视觉计划2主窗+7PDF共9图因审查阻断未获放行，实际0捕获；包外helper只做无截图几何验证（外层滚动0/操作按钮均可见），不能冒称视觉通过。下一步复审固定修复SHA，更新同预算身份、获核定后检查视觉，再02包前后清单/启动/输出验证并交内部试用。未合并、未发布、未用户验收，干净Windows/全产品未验。

### P0 错误定位修复

协调两轴已关闭 d28569f5a3584f00ab64ccb17f2f93e3b706731c 的上述三项，Spec独立复跑worker13P和两panel各8P；Standards检查受控打包证据但未独立重跑。另发现参与列表过滤后错误序号未回映：原列表[坏文件、正常、批注]会错误指向第2项。本检查点 `checkpoint/20261103-invoice-batch-p0-error-location`（base/局部回退d285）修复所有逐文件失败为结构化fileIndex/page，UI经jobRows显示原行号、文件名、页码；覆盖取消勾选、重排和相同路径重复项。

新增测试在原d285真worker上失败（`build/invoice-batch-panel/results-index-red2.txt`）；第一版测试误选隐藏组合框导致测到原页模式，已保留首失败记录并修正为点击真实2页单选按钮，该首失败不算产品反例。修复后普通/账号panel各9P（功能槽各7），worker13P，通过并重编完整业务版exit0。EXE `cdb8b45a6fe3b10f18d7dd182d0f21e9d34a366387e01fadacea7cd858507ceb`，worker `77533ed76e33e64f590070f9e2d92f21abd3ce4d3d255b187bdf5f611721086e`。

Runtime pending本检查点；拟03独立包。02绑定d285/manifest `bff9388447723218e1d43124952d022b97745538dd445f7c6689359b14ed699a`，5583项before通过，未运行验收/未交付，仅保留。d285远端Source checks run41623380711实际success。累计仍0截图，9图预算未放行；下一步固定本修复审查、同预算更新身份，完成03前后核验及视觉/实际启动后交试用。完整回退仍已验父包a85/ee04，不能把局部回退d285称最终合格包。

### P0 可见内容裁剪修订

当前检查点 `checkpoint/20261103-invoice-batch-p0-visible-crop`，base/局部源码回退 `c2be69934ddb95031665457620d3fce3e6841845`。实际样本暴露整页白色背景和已有紧CropBox使旧对象并集裁剪全部回退；新增144 DPI非纯白像素检测，交叉核对对象与文字范围，向外取整留12pt，保留内容流。已有紧CropBox但大MediaBox时规范到原可见区域。旋转/批注仍回退；单边2048pt、单页8M像素、整批512M像素上限明确回退，取消/撤权可终止子进程。

实测worker17P，普通/账号panel各10P（含init/cleanup，功能槽各8），新增200页裁剪中取消/撤权；完整business_engine Release -O2构建exit0。EXE `8152c5d4835e2c79d3358883a17057f4f4bff0dad8b6a419de80cb7a35c20407`，worker `73198a358dad675d059a2002e3f337e6acc6af6bdc546067bda99175d48973ad`。白色背景反例在旧worker失败后修复；覆盖浅灰细线、小字、透明图像、非零裁切框及超大页回退。4份私有原样本中2份页面面积约减少51%，另2份已紧保留；Poppler独立144/216 DPI共8次原CropBox可见区与输出像素完全相同，字符和原文件hash保持。只在内存比较，未保存/查看新页图；证据包外 `user-samples-private-03`，不提交客户信息。

Runtime pending新检查点，拟独立04包；03绑定c2，manifest `5b86ee46eb8644724a10bf344c1ea0ba836cb623bc41d4f608064e14c9d53fbd`，仅保留未交付。c2远端Source checks run41625580648 success，协调已关闭原定位问题；本裁剪修订仍需固定head审查。累计0捕获，原9图预算更新身份后核定。下一步审查新head、完成04完整包前后固定身份校验、预算内视觉及实际启动后交内部试用；父包完整回退a85/ee04保持。未合并、未客户发布、未用户验收。
### P0 独立04试用交付记录

文档检查点 `checkpoint/20261103-invoice-batch-p0-trial-delivery`，base/文档回退 `c42c2425ec5dc594df049740e9db620edfd0066b`。本次仅记录交付与局部surface契约，修正上一段worker hash誊写多一个d；业务/Runtime仍c42。原父包及统一入口不替换，PR169仍Draft叠PR167，未合并或客户发布。

内部试用入口：`C:/Users/22865/Desktop/票据批量处理验收_20261103/开始测试.cmd`；附试用说明、合成PDF与只读完整校验。完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_04`，manifest `10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc`，EXE `8152c5d4835e2c79d3358883a17057f4f4bff0dad8b6a419de80cb7a35c20407`，worker `73198a358dad675d059a2002e3f337e6acc6af6bdc546067bda99175d48973ad`；配置、资料503/PR156、外部Edge依赖与父包固定来源保持。

本轮04 before/after各5583项、父包before/after各5581项全通过；桌面完整检查5583项通过。实际包仅带包内DLL的清环境health及install exit0，worker17P；149文章/1506合同可读，合成财报完成财务/税务HTML和PPT四导出。桌面入口实际启动04精确EXE，PID39824主窗有响应；测试后仅对自有PID执行Stop-Process受控终止，不宣称正常用户退出。首次精简PATH找不到powershell，已改桌面cmd为系统绝对路径并复验通过。桌面原生自动化两入口均native pipe unavailable(os error2)，真实点击流程没有自动复核，交人工试用；不以probe冒称实际EXE操作。

c42本轮worker17P、两panel各10P、旧PDF11P；完整构建exit0、Source checks run41632271169 success。旧PDF首次parser路径误写失败，修正实际pdf-parser.exe后11P；初打包65位誊写hash在建目录前被校验拒绝，正确hash后04成功。首失败均保留。前序测试/审查只适用各自历史提交。

协调两轴c42无确定新增缺陷，独立Spec worker17P及15组合成浅色细线检查通过。plan04 SHA256 `8e441667f4375cb385e2a50883095883b1283071fe8aef72f18093fdd8f8a9bb`批准2主窗+7PDF，实际9/9无重试；独立fresh视觉review disposition ship，无P0 material finding。范围限96DPI/DPR1 probe主窗和合成页；Poppler Symbol/ArialUnicode警告已披露，样张文字可读；不认证真实扫码/高DPI/全状态。固定原plan保留捕获前0状态，最终index和receipt明确9/9消耗。局部契约见 `.impeccable/surfaces/app-invoiceprocessingpdfpanel-h.md`，历史DESIGN/侧车漂移未修。

证据根 `C:/Users/22865/Documents/paseo/artifacts/invoice-batch-p0-20261103`：`delivery-receipt-04.json` SHA256 `222c263a47e3cbcf1b87ec231f28b7fd6f56c2389d9980188fbf3a3621533096`绑定桌面全文件/运行/测试/9图证据；`candidate04-before.json`/`candidate04-after.json`、`parent-before.json`/`parent-after.json`、`runtime04/`、`visual-capture-04/finish-review-independent.md`。私有票据只留本地。01/02/03候选仅留追溯，不交付。

完整回退父包 `Caishui_20261102_report_word_portrait_01`（Runtime a85、manifest ee04，完整值见上）；源码回退按原67d开发基线或c42文档回退分别标明。协调最终独立复核04全部5583项bytes/hash无差异、桌面5文件和证据共43项hash全通过，核定固定c42包可供内部试用。下一步核对本次文档远端head/tag与实际CI后交用户P0试用；用户尚未验收。P1识别/Excel、P2报销、P3格式转换继续待办，重复/购方异常提示但默认全计入规则留给相应阶段。新包未验证干净Windows及全产品回归。
## 票据批处理后续 · 2026-11-04 完成后查看弹窗

用户明确四组生成完成均询问是否打开，并要求继续报销单、Excel明细及OFD转换。关联Issue118（续113/115），新独立树/分支invoice-batch-completion-20261104 / codex/invoice-batch-completion-20261104，base/源码回退5ac2767cecc55350d6e98cdd810b781b17f36272；拟checkpoint/20261104-invoice-batch-completion-prompt，Draft叠PR169未合链。协调认领私有invoicebatch*、panel/worker/测试/打包，以及必要.pro票据注册块，不混账号或全局样式。

新增四组共用私有完成对话框，当前PDF合并在原子发布成功并刷新状态后接入；一次询问打开查看/暂不查看，拒绝仍保留结果；失败/取消不弹，撤权或旧代次关闭且不执行打开。其余三组随下一阶段实际输出接入，不以共有函数称三组已经完成。进销项直接HTML范围不变。

Windows原生普通/账号panel各12P（含init/cleanup），实测拒绝、接受、过时、失败、取消和真实发布。新增弹窗在Qt5.9 offscreen字体缺失环境show阶段崩溃，gdb/分段定位记录在build/panel及debug-panel；同二进制Windows平台12P通过，移除诊断代码。没有把offscreen失败称产品已修，也未用它证明视觉；本阶段新增截图0，待固定身份最小弹窗计划。

Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，父P0完整04/source/manifest/入口保持上一节已验身份，新功能尚未重建完整包。下一步固定首阶段head/tag/PR，继续文本票据识别/核对和Excel导出，再报销和OFD；最终统一完整新包验证交付。旧04不覆盖；本轮继续实施不是P0用户验收或合并授权。

### P1 识别核对与 Excel 源码阶段

Issue118 / Draft PR171，检查点 `checkpoint/20261104-invoice-batch-data`；base/源码回退 f4a02dd8be733cead47738fc51b19f70eb9bf3c2。新增私有文本PDF位置识别、可编辑票头/商品/参与选择，原文和字段位置保留；未知为空，重复票/购方异常默认计入。当前识别针对数字票常见文本布局，传统票及扫描票未宣称完整自动识别，未识别可手动补全；同文件多票号要求拆分。

真实XLSX按导入记录一行，29/19字段独立设置，首商品/全部商品横向展开，最多5自定义列；长号文本、金额数字、固定值防公式解释。核对修改保留，来源变化拒绝输出。私有Python任务由Windows Job限制子进程生命周期，取消/撤权/旧代次无发布，验证后同卷目录原子发布并接入共用完成弹窗。

实测普通及账号原生Qt panel各14P（含init/cleanup），新增实际parser→脚本→XLSX发布、篡改来源拒绝和人工核对；Python6P覆盖合成PDF字段、折扣空列、长号/动态列/固定值、限额与一分钱差异。开发流程161链接/10锚点通过。截图0；不是视觉或完整包验收。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，04与父包身份不变。下一步提交远端检查点并继续报销PDF/Excel及图片/OFD转换，再构建独立完整包。

### P2 报销源码与 P1 验证补充

检查点 `checkpoint/20261104-invoice-batch-reimbursement`；base/局部回退196f2b7626f763c6ad8cde5871e825df69d52444，Issue118 / Draft PR171。报销按同一参与快照生成PDF封面、明细、页合计、四审批区及原PDF worker四合一附票，可选真实Excel封面。重复记录各计一次、多商品不重复累计，购方异常提示；缺失价税合计拒绝生成金额不明报销单，用户可核对补全。报销状态仅手动本批登记，更改队列清除。设置支持方向、概要、公司/人/部门/日期/事由/银行/账号/核定额，申请金额与附件页数按参与记录计算。

P1新增原始字段/商品快照和导出单元格来源、初始值、采用值注释，以及自定义列右键删除。独立openpyxl逐格对照合成预期、长号文本/数值类型、负折扣和固定内容。Python共10P，新增报销重复/取消参与、缺金额拒绝、11记录分页/负数；普通及账号原生panel各14P，均本树重编运行。首次独立reader测试把空字符串预期写为None，保留失败并改为真实空字符串语义后通过。此为程序/内容检查，视觉仍待预算固定，0截图，不称版式完全验收。

纠正P1时间顺序：196文档提前记账号14P；首次运行误用普通exe名，第二次漏MinGW运行路径无输出，最终精确account-test.exe及Qt/MinGW PATH复跑14P exit0，证据build/account/results-p1-runtime.txt。196 Source checks run41770406200 success。不改历史提交，不把先前环境失败当通过。

新增依赖锁app/invoicebatch-dependencies.json：reportlab4.0.9/pypdf4.3.1及chardet5.2.0，以本地独立目录加载，保留许可证和可替换源码；Pillow/typing_extensions/XlsxWriter复用原包。尚未写入旧04。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b；下一步图片/OFD真实转换与边界测试，最后完整新包及视觉验证。

### 千分位金额与商品追溯修复

检查点 `checkpoint/20261104-invoice-batch-money-audit`，base/源码回退737b228e9d5d30a1e6bd614cbe1fe5b2accf6aef。协调Spec在196发现真实PDF的12,000.00被截为12；737仍受影响，两个源码阶段均不得交付。当前真实PDF链红测复现后改为完整金额token解析，合法三位千分组、负数、括号、人民币前缀/元后缀支持；非法分组、非人民币符号、额外单位/后缀不猜。未知金额保留空与核对提示。

商品使用稳定标识，人工编辑保留原来源页/y，新增获得独立id；XLSX新增商品修改追溯表，按id记录逐字段初始/采用值及新增/删除状态，重排不串来源。独立测试3P：真实PDF→12000→openpyxl数值12000→报销PDF12000.00，金额token正反例及商品增删重排追溯对账。证据build/money-red.txt与money-green-final.txt；原测试没有覆盖千分位，不能称旧阶段无缺陷。

本检查点只修上述模型/导出/核对与测试；图片工作区尚未提交，未将其作为本检查点证据。Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，旧04不改，截图0。下一步固定修复复核，继续图片/OFD及完整包验证。

### PDF 图片源码阶段

检查点 `checkpoint/20261104-invoice-batch-images`，base/局部回退6b8b6b95c87cdb1b0299b43b22463f76fe396c62。复用原包PDFium在私有Python进程逐页渲染，PNG/JPEG、宽2382/1191、可选外围留白裁剪，文件名含导入序号/原名/页码，重复不覆盖；200页及单页16M/全批512M像素边界。共用暂存校验/目录原子发布和完成询问，打开为输出文件夹。授权切换清本次核对缓存并停止私有任务，启动合并检查全部任务忙状态。

实际Python数据11P（含图片尺寸、裁边、两格式与重复命名），另金额追溯3P；两原生panel各15P，新增真实商品编辑模态操作验证id/来源页未丢。构建与测试在build/panel、build/account、build/data-tests-images-final.txt。仍0新截图，未将尺寸/容器检查当视觉保真。协调已按固定6b8独立13P关闭千分位P1与商品追溯P2，旧196/737不倒写通过。

OFD仍下一阶段；独立Java/Maven工具下载遇HTTP/TLS/中断，保留日志并按官方摘要核验后才使用。Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b；旧04不改。下一步OFD真实离线转换与独立内容核对，再最终完整包和预算视觉。

### OFD 转换与四组流程源码阶段

检查点 `checkpoint/20261104-invoice-batch-ofd`，base/局部回退0b98abb9865b6090e49561157bdfc8d936c8b47b。OFD按钮另选文件及输出目录，经压缩包/路径/XML/资源边界检查后调用固定ofdrw2.5.1 + PDFBox3.0.8，生成独立PDF目录并询问打开。拒绝越界、外部资源、缺失资源、脚本/SVG、加密及超限；不上传本地票据。转换副本不保留原OFD签名验证效力，真实供应商复杂字体/签章兼容性未全面验证。

离线37个runtime JAR的版本/SHA256/许可证记录在app/invoicebatch-ofd/dependencies.lock.json；Maven原树及各原pom/notice留完整组件目录，JSON旧20141113由20240303 Public Domain替换并实测。UJMP LGPL3独立可替换jar及源码jar/许可证保留；Python的reportlab/pypdf/chardet与原包Pillow等依赖按前锁。Temurin17.0.21+9 x64官方ZIP SHA256 98518ecf554465057ee5509462631deeee374bc368c12a411d225cd29381f84b，jlink生成私有JRE，保留GPL/Classpath/assembly及来源；Maven3.10.0工具ZIP官方SHA512核验。首次网络403/TLS/断流和Maven插件解析失败均保留，续传校验与镜像解析成功后才使用。仅内部候选，非客户分发批准。

实际Python数据11P、金额追溯3P、OFD2P：手写合成OFD经独立ofdrw/PDFBox转换，再以pypdf核中文、金额、两页及物理尺寸，以PDFium/Pillow核红色印章图像；拒绝坏包/外部引用/缺资源/脚本/超页。首提取测试因固定字距产生空格失败，改为忽略提取空格后对照完整字符，非删除文字或改预期金额。私有原4份PDF本地货币基准、重复/购方提示、openpyxl、报销及源hash均通过，私有值/文件不入GitHub。

普通与账号原生Qt各17P，包括识别核对→Excel、报销、图片、OFD四种实际生成后各一次弹窗/拒绝保留，以及80份OFD处理中取消/撤权无发布且暂存清空。文件选择器由测试程序设定返回值，不冒称真实Windows选择器点击；早期helper误判Qt5.9 DirectoryOnly导致等待/一次错误目录，已纠正，首失败日志保留。并行账号首测暴露Windows退出后的短时文件句柄，任务Job退出后只对本次临时目录有界重试清理，普通/账号再测17P。授权修订变化不复用旧核对缓存。完整business_engine Release构建已exit0；最后SVG拒绝规则有独立2P，资源打包重编随后完成，最终EXE/完整包身份待下一阶段固定。

新增独立完整打包脚本scripts/invoicebatch-package.py，固定父04 source/manifest/5583项，验证源与复制后各文件、组件清单与新EXE，拒绝覆盖旧目录。当前Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，旧统一入口不变；此轮用户三项main整合明确排除票据169/171，本树未合新main。Impeccable机械检测[]，原设计侧车漂移未扩修；新增截图0，拟固定13图计划待核。下一步固定源码/两轴复核、重编最后资源，完整新候选前后核验、13图预算验收后交用户独立试用。

### 最终任务退出确认

检查点 `checkpoint/20261104-invoice-batch-termination`，base/局部回退6bc79faeeb86e93a8aac6c794153bfbe698fe3d0。Windows Job结束必须实际查询ActiveProcesses为0后才允许发布；查询失败或1秒等待超时明确失败并保留诊断暂存目录，取消同样不伪称清空。已停止进程后的短时文件句柄仅对本任务目录有界重试，仍不能清理时记录并保留诊断。未人为注入操作系统Job查询失败，异常分支为静态检查；实际取消/撤权回归普通与账号各17P、0skip。

最后QRC资源及business_engine完整Release重编exit0，EXE SHA256 f17b631749c4552e66d3ed4b24388061c9f53046cc532f27e62bc072ca1286fa。实际同源MainWindow对象探针在1248×828和1360×860、96DPI/DPR1均无外层滚动且全部动作在视口内，尚0截图；不是打包EXE自动点击。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，最终独立包待本提交后生成。下一步固定本head、组件清单和13图计划，完成新包前后核验与有限视觉，旧入口保持。
