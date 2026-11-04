# 报告中心批量资料与附件优化

## 2026-10-29 内部验收交付及逐项核对

交付检查点 `checkpoint/20261029-report-center-batch-delivery` 为测试+文档提交，base/runtime均92cd5d289793cf71f933fad25a60fa8de04891bb，产品源码不再变更，运行身份见current-version顶部。桌面 `报告中心批量资料验收_20261029` 含已实际启动的入口、校验、说明及真实/匿名HTML和Word精确副本。完整包内部试用待用户验收，不关闭Issue102或合并Draft PR161。

下表依据用户实施分析七部分及原修改文件逐项核对；证据根E为本机 `artifacts/report-center-batch-20261028`，真实资料不提交仓库。

| 要求 | 实际证据及边界 |
|---|---|
| 保留基线、独立分支/Issue/回退 | PR161叠PR160和前序依赖；独立05包；E/base-after-candidate05.json验证已验收03的5572文件。旧01–04和失败记录保留。 |
| 文件夹/ZIP/多文件、逐工作表分类、锁文件跳过 | 生产batch私有worker；批量13P、reader4P；E/zip-acceptance/result.json真实目录与等价ZIP均7文件、18/108票、原文件SHA不变；05 native-full/xlsx/pdf各3P，实际原生页面使用精确05 workers。 |
| 重复与冲突不静默采用、发票方向核对、不重复汇总 | 批量13P覆盖多版本/综合和分表/待定方向/混合企业；真实ZIP需要选择财报版本；invoice-records-edge等原回执验证记录粒度、源内重复、重叠与冲突；没有以文件名猜方向或放宽原校验。 |
| 限量、取消、冻结副本、权限变更拒旧结果 | 13P中越界ZIP、超限与取消；原生UI15P的权限启动/撤销/生成取消；冻结原件及副本同长篡改回归；200文件/512MB/2000ZIP项目/8层明示，不执行压缩内容。 |
| 单屏界面、取消旧上传位/名称框/下拉/打开按钮 | 既有有限Qt截图默认/十股东/核对框及修复框；最终同源MainWindow UI15P核1366×768和1600×900、10股东、无主滚动、参数和双按钮，程序其他页尺寸还原。不是完整EXE逐点击录制。 |
| 两种生成、自动打开、打开失败仍可找文件 | 05实际原生helper HTML/Word各捕获正确file打开回调；新增Qt openUrl真实失败返回路径3P、完整UI15P：已保存文件仍在且状态显示位置；不修改系统默认程序。实际桌面入口启动05 EXE响应窗口，E/candidate05/desktop-launch.json。 |
| 缺失章节、不同期间确认、手填股权、既有章序封面目录 | 既有业务32P/原生UI及05八章快照；十组时间戳reader→Build 12P验证月末/跨年/闰日/无效时间/部分未知与未确认Publish拒绝；实际资料封面/发票章显示2026-09-01至2026-09-30；股权纯手填原规则。 |
| 财税引擎复用、现金流/余额只附件、正文不改 | 生产调用原分析引擎，批量组合/显示层不改计算；03业务32P为默认集成模式，非新独立oracle；05同冻结HTML参考逐块对账9149格/42图，首次XML相同，39/42首次PNG字节相同，其余随机/动画/DOM另按配置语义核，不夸大像素同一。 |
| 附件原表完整、公式缓存、发票11列/别名/缺列、分析全字段 | 05 source-grid-and-graph-audit、pdf-source-audit、actual-html-source-audit：6868 Excel原格、1334 PDF原格、8357实际HTML/Word展示格；投影7P含别名/缺列/非发票辅助表/隐藏空格/父头掩码，缺缓存由批量测试证明报错；发票分析源字段未筛除。 |
| 不横拆列、紧凑列宽、真实续页表头、小表同页 | Word20P源表一张物理表、全部列/格；05 WPS73新图+82追溯复核，R1/R2及父头/数字resolved；HTML8页实际Edge打印首/续表可读。长金额可在格内换行，源空网格保留，不保证每张长表一页。 |
| 去附件实现说明、受限正文清理 | 05实际生成断言和视觉；closure参数面板保留，仅其指定来源句及equity整面板删除，DESIGN及surface同步纠正；不将旧F4误判扩展成删除整个closure面板。 |
| Word/WPS实际使用、可编辑原生正文表格 | 05 word-full151页/WPS155页47表42图，TOC2保存重开；交付的WPS保存副本→Word再次保存重开155页，匿名88页；原生OOXML和参考账本核对。未执行Word原生打印，不声称Word/WPS原始分页完全相同。 |
| HTML实际浏览器、数值及视觉 | 实际Edge headless打印124页41横向；6517非空值找到（仅存在性）；8页144dpi逐张读取有限ship。CUA及@oai/sky均native pipe不可用，交互浏览器未验，与打印证据分列。 |
| 完整包固定身份前后检查与桌面交付 | 05 before/after/after-desktop-launch及协调coordinator-verify-01均5572通过；实际health和CHECK_COPY exit0；desktop-files.json核对16个本地文件和准确报告副本。匿名及真实报告均本地保存，未上传Git。 |

最终视觉报告 E/candidate05/final-visual-review.md disposition ship只覆盖本次附件和期间修复。73张新图全读，82页22→04、60→01；R1原140/142→新143/145同页，R2原147→新149空尾随有效合计。原正文8/42图标签截断、49/59拥挤、50孤立编号及部分原小标题分页未修、不冒称全书无缺陷。HTML8页记录在html-print-final/capture8/parent-review.json，未扩捕124页。

最终UI新增默认打开失败测试，首次全套14P1F是旧裸data-report-key计数误含CSS，实际section计数修正后15P0F；失败保留。运行源码92cd CI40816699398初次与重跑均failure/jobs123259339519及123273988905，steps=null，首日志404，原因未知；没有把旧cc81成功套到92cd或最终测试/文档head。Word交付副本初次PowerShell调用被本机脚本执行策略拒绝，未启动Office；随后单进程-ExecutionPolicy Bypass按原流程运行成功，未更改系统策略。所有这些边界写入交接，用户验收和新电脑环境仍由后续独立场景判断。

## 2026-10-29 候选04复核与05修正

04运行源码cc81c037，实际Word150页/WPS152页、48表42图、目录2并保存重开；匿名WPS89页保存重开。Excel6868原格、PDF1334原格/190数字、HTML/Word8357展示格对账通过。实际首份Word与同冻结HTML的参考Word正文XML相同；完整资料40/42图字节相同，另两图为原词云/液体图重复采集差异，图配置语义另审，不冒称42图像素一致。实际Edge打印123页41横向、6517非空值找到，仅证明值存在。04与旧回退03运行后5572项均通过，CHECK_COPY04 exit0；旧候选及历史失败保留。

协调授权04变化90页144dpi一次，原reviewer实际读取全部90图，另62页按旧170图映射及新页脚复用，结论FIX。余额续页父标题、PDF数字精度与列宽通过；剩余140/142标题仅带元数据、首业务数据到后页，以及147页仅续上一表48–50空行。closure整面板保留沿用F4范围更正；正文图内旧裁切/重叠等仍为范围外限制。HTML另获8页定向预算（1/2/82/83/98/99/119/120），实际读取，表格首续页完整，封面却显示发票期间未知。

检查点 `checkpoint/20261029-report-center-period-pagination`（base cc81c037）修复私有InvoicePeriod：完整日期+有效时分秒才提取日期，不静默截断尾随垃圾，不接受未定时区口径；原发票记录及分析不改。新增十组真实reader→Build测试覆盖月末/跨年/闰日、非法日期/时分秒、垃圾/时区及部分未知，12P；不同/未知期间仍阻止未确认Publish。Word仅附件将前置元数据和原业务头绑定到首数据，最多8条且估计2500twip以内的空尾绑定最后非空行，所有行格原序保留；源表断言5P，完整Word20P0F0skip，实际浏览器取消三次。完整business及native helper已重编译；05新包、实际Office分页复核、身份前后校验与桌面交付仍待，不把04FIX写成完成。cc81 CI40753938244成功，132/f563历史失败原因仍未知。

关联 [Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102)。用户已确认实施；本记录为进行中的源码检查点，不代表最终验收或新包交付。

基线 ad3461f1854e9e38ff54b3c37c1f65dcf32904cb；分支 codex/report-center-batch-import-20261028，目标 codex/report-center-word-feedback-20261027，依赖 PR160→159→158→157→155 未合并。检查点 checkpoint/20261028-report-center-batch-foundation。旧03包、养老金503资源和原始资料保留。

## 本次实现

私有批量导入接收文件夹、ZIP、多文件，冻结到任务专属目录，按内容归类并核对重复财报、发票方向及排除项。原文件哈希进入生成检查。所有保留的可读资料进入附件，分析只使用已选择版本；余额表本阶段仅作附件。

页面使用左右两区、底部 HTML/Word 两个按钮，去掉补充上传、企业名输入、格式下拉及独立打开按钮；成功仍自动打开。附件去实现说明、发票投影11列，Word原生可编辑表格不横向分列，保留纵向分页与重复表头，小表按估计高度绑定。

协调负责人 01a157d5-3dae-77d0-a7fa-9a2c58db1c86 已 ACK 私有路径和新增资源/构建注册。另两项明确共享例外：InvoiceImportController 新增 AnalyzeRecords，旧文件入口读取后委托且原算法不变；MainWindow 工作栈 currentChanged 仅在报告中心允许最小高768，离开恢复828，最小宽1248不变，不主动缩小大窗口。

## 本机证据

- 批量导入 Python 12P；发票附件投影2P；生产解析器附件14P（旧parser对照使用已验收一期包）。日期、负数、前导零、空缓存与缺缓存区分、隐藏表/行值、合并空格坐标仍覆盖；技术说明断言按用户新要求更新。
- 原发票文件入口6场景输出指纹与扩展前一致，5个可读取场景 records/alias 路径一致；额外覆盖同发票多行、源内重复、跨文件重叠和跨企业失败。空输入/文件失败是预期失败结果，不称业务成功。
- Qt5.9/MinGW5.3 Release -O2 完整 business 编译通过。Word 17P/0F/1skip；skip为实际浏览器取消，须最终固定版复跑。
- 真实样表2个发票文件的5张工作表全部保留，所有附件行11列，行数含表头为109/110及19/20/2。结构核验不替代逐格或视觉验收。
- 同源码 MainWindow 页面测试10P：1366×768及1600×900、10股东、两按钮、纯股权、授权变化、取消/参数变更、模块和账号往返、已有大窗口不缩小。首次2项因外壳828下限失败已留档，修正后通过。
- 同源码原生页面 helper 分别以匿名XLSX/PDF财报和进销项资料，实际批量导入、HTML/Word生成、期间确认、自动打开回调各3P。八章、目录、11列与附件无横向重复通过；图数按本次Word冻结HTML再采集对账。原税务随机版式会改变图数，旧固定35图断言失败保留，不改随机算法来迎合测试。
- helper首次缺配套DLL停在loader，未进入测试；仅隔离build目录补旧03运行DLL和同工具链Qt5Test后通过。旧包未改。helper不是新完整EXE的端到端验收。
- 本地证据在 build/native-acceptance、build/word-tests、build/invoice-records*、build/appendix-results.txt、build/real-projection-results.json；原资料与报告不提交Git。

## 导入边界复核修正

检查点 `checkpoint/20261028-report-center-batch-guards`，base为foundation `3fa75545ff0e1406275b00bcc013aa86161cdf3d`，继续Draft PR161。协调评审指出的混合企业漏税号、整工作簿错误投影、导入缺权限门禁三项已修正：按已知税号/名称共同检查主体；逐工作表识别发票表头后才投影11列；双权限允许混合目录/ZIP，单权限只选择对应模块文件，无权限不创建读取任务。权限版本、到期及撤权在启动、读取和结果采用时检查，重新授权不恢复旧任务。

新增跨文件同一发票行金额/数量/状态冲突拒绝，保留源内重复、多价格行及子集重叠；冻结副本与原文件分别验证SHA256。缺公式缓存明确作为资料错误；手动指定发票方向后候选统计更新，其他附件计入分类。

本机当前源码：批量13P、逐表投影3P、生产worker读取4P、原生界面/权限14P、冻结副本及原表两项定向测试连同init/cleanup共4P；发票实际reader混合主体拒绝及同主体缺税号接受、重叠/冲突检查exit0；原LegacyBusinessAnalysisAdapter真实worker验证exit0。Word实际取消三次的定向测试3P（沿用未变Word引擎）。基础编译/生成证据仍属于3fa，最终完整包尚未重建。

证据：build/native-acceptance/final-guard-results-configured.txt、build/batch-reader-results.txt、build/integrated-guards/results.txt、build/invoice-records-edge.json、build/legacy-invoice/results-configured.txt、build/word-tests/cancel-results.txt。复跑时曾缺测试环境变量导致2F，配置后14P；legacy首次误填parser路径失败，改为实际excel-parser.exe后exit0，失败日志保留。新增边界测试不冒称全部先红后绿。

纠正foundation结构记录：发票文件中的非发票辅助工作表保留完整原格，不要求全部表都11列；上文“5表全部11列”是修正前证据，不能作为最终验收。实际每表每格、图形语义、Word/WPS与完整包仍待后续验证。

## 尚待完成

界面复核补充：源码5462534的三张Qt QWidget同源截图及身份在本机artifacts/report-center-batch-20261028/ui-guards；独立review提出F1核对原因仅tooltip、F2英文按钮。检查点 `checkpoint/20261028-report-center-batch-review-ui` 修正为只读可滚动原因/文件/处理说明和中文按钮；ui-fix只补核对框1张（协调ACK），默认/十股东不重拍，几何与说明可见性helper3P。ui-review.md保留FIX，ui-verdict.md将F1/F2评为resolved、有限ship，非完整报告或EXE结论。

03回退包首次本轮前校验发现唯一sitecustomize.cpython-38.pyc长度/hash漂移，原manifest和其余5571文件不变。保留base-before.json与base-drift-sitecustomize.pyc，从02包取与03清单SHA256精确相同的原字节恢复，仅修复该缓存，base-restored-before.json为5572项通过。未将重算manifest当修复，具体触发进程尚未认定；后续测试明确PYTHONDONTWRITEBYTECODE=1。

1. 导入边界、冻结/授权、混合主体、冲突及原legacy adapter回归已完成上述定向验证；最终固定完整包再运行端到端资料组合。
2. 核对目录跳过记录可读性、公司/期间展示及状态视觉；重复财报不能在无法证明等价时自动任选。
3. 实际Word/WPS宽表、长表重复表头、窄序号列、完整数值与小表分页视觉验证；PDF表头及附录行距一并复核。HTML浏览器实看和原表逐格对账。
4. 完整新包固定源码/manifest/EXE身份，前后清单校验、实际EXE健康及报告入口；桌面入口、样例和使用说明。当前无新交付包。
5. 最终实际浏览器取消测试、Impeccable finish review/verdict/DESIGN.md及文档交接。页面3张预算已ACK：默认/10股东/核对对话框，在1366×768/100%；CUA原生pipe两通道不可用，尚未捕获，不将其算产品失败。报告页数固定后另核变化页范围。

原规则/金额单位不变；RAR/7z/加密及嵌套压缩包、扫描PDF OCR不在本期承诺。最终交付前保持Draft，不合并、不发布给客户。

## 2026-10-29 成品复核与进行中修复

候选01已构建，源码9a51b3dddf68bee2ac671c00086fce767c39801d；manifest 44e9f2a2435d9f3fa9aafbbcfe52e7d1ae0687868528480807364cb2dd1da08d、EXE 831889200f24e19bd691a9335a5244ef992885dbdf0f635f3ce9e62438ea4702。首次5572项校验和实际EXE健康检查通过，尚未最终交付；后续修复须新候选，不能覆盖01。

候选01同源页面匿名XLSX、PDF和完整资料分别生成HTML/Word各3P；完整业务32P、Word18P（包含三次实际取消）。完整资料Excel附件6868源格与HTML/Word逐格一致，PDF三表源模型逐格比较仍待完成。第二次同冻结采集与实际Word正文XML一致；42图中40图字节相同，两幅wordcloud/liquidFill再次采集不同，图数据/配置审计另保留，不称全图字节相等。实际WPS完整报告170页、Word166页，均46表42图、目录第2页并保存重开；不是Word普通打印验证。

独立reviewer完成170/170页实际阅读与图片哈希校验，结论fix，私有记录artifacts/report-center-batch-20261028/report170-review.md。阻塞为附件续页业务表头、PDF浮点长尾/空列宽度、附件标题分页。原F4把closure参数面板判为应删，经协调重读用户原文更正：整面板删除仅equity，closure仅删指定来源句；保持原FIX和追加更正，不擅删正文。

当前未提交修复：私有附件排版helper选择真实多行表头、按内容分配非发票列宽、使用Qt最短往返数字格式并绑定附件标题链；发票11列样式保留。Word定向4P后完整19P/0F/0skip，原生页面helper编译通过。HTML打印将附件表格放入外层横向打印页；初版123页中40横向页、6492个非空展示值文本均找到，但余额表业务表头只出现于第100页，不能据此声称重复表头已通过。保留fixed02/03诊断失败记录；正调整只重复业务列名以避免过高表头，尚待新打印、Office成品与视觉复验。上述自动检查不替代实际交互浏览器或成品排版验收。

HTML fixed04诊断续验：125页、42横向页，6492个非空展示值全部找到；余额表业务表头文本出现在99–114连续16页。此为Edge无界面实际打印的文本证据，仍不是视觉或交互浏览器验收。打印仅克隆业务表头，原始表行全部保留；fixed02/03高表头抑制重复的失败不覆盖。后续须用新源码生成PDF附件短数值原生报告，检查Word/WPS表头是否因元数据行过高导致版式问题，再固定新候选和有限变化页捕获。

后续诊断02 WPS171页，协调批准124/125/144/145/150/170六张144dpi，已固定diff、新文件、helper、输入、原始DOCX/WPS/PDF及索引身份并逐张阅读。结论fix：余额表元数据挤成竖列，表头跨页；PDF元数据重复占大半页。不是最终交付。遂改为紧凑合成业务列标，仅此行重复；Excel原坐标装饰列标增补业务名，PDF增补同样表头。所有原始业务/元数据行保持原序，未删行、并列或改变原始金额。

诊断03同源helper真实资料3P，WPS155页47表42图、目录第2页及保存重开通过；业务表头文本覆盖余额表123–143页，没有10位以上小数尾。47表与前次46差异来自原税务随机版式，不固定随机算法。独立原模型审计：Excel6868格与原表展示一致；三PDF1334格、190个数值精确往返、三处同一公司掩码，其余文本/空格坐标一致；实际DOCX和冻结HTML逐格一致。参考快照9152格/42图片/八章逐块对账通过，不把第二次图片采集等同首次全部PNG字节。诊断目录均私有，不上传源资料。

新增投影4P；Word完整19P0F0skip，随后补充标签断言先失败，修复统一标签识别后4P通过。曾因新增私有头未进入旧qmake依赖而仍执行旧二进制，失败保留，重新qmake并把头加入reportword.pri，最后4P为新构建。原生生成首轮失败因CSS选择器使裸字符串章节计数多1，改为统计实际section标签后3P通过。独立PDF模型probe首轮缺MinGW DLL，补正确进程PATH后成功；未改完整包。155页尚未新视觉验收，后续固定新包重新核定变化页，不自动重用六图预算。

## 续页父表头关系修正

固定132456b后候选02首5572项校验、实际EXE健康/CHECK_COPY通过，匿名XLSX/PDF及完整资料各3P。最终WPS155页46表42图，目录2及保存重开；旧170页保守字符/0.01pt几何/对象/图流比较得到93变化、62匹配，尚未批准捕获。协调双轴Spec发现P2：贷方列只拼本列非空内容，丢失上级期间；因此02保留不交付，未花费93图预算。CI Source checks run40745451459/job123017895149 failure，steps=null、日志404，无已确认原因。

检查点 `checkpoint/20261029-report-center-header-parent` 修正为仅依据明确source merge范围传播装饰父标题，多级合并保留各级；冲突非空源格不覆盖，未合并空列不填。无可靠合并证据的Excel/PDF方向多级头保留原业务多行重复，不把公司/期间元数据纳入。表格携带repeatHeaderRows，Word重复对应头行；所有原始行原序保持，公司掩码覆盖新增显示标签。新投影7P覆盖多级/无合并/空列/冲突/隐私；Word19P0F0skip。实际生产worker读取余额表D4:E4/F4:G4/H4:I4元数据，三组父标签及借贷完整、327原始行/3270含行号单元格与旧呈现器一致，文件SHA未变。证据build/parent-header-real-result.json及build/word-tests/parent-header-results.txt。下一候选必须新03，最终生成/Office/视觉/包后验/桌面入口仍待完成。

协调后续三层反例：仅顶层有明确merge、中间层为空时，any-parent判断仍合成，故03也保留不交付。检查点 `checkpoint/20261029-report-center-header-ancestors` 改为逐层all-parent证据，任一未知回原多行；Python完整merge/仅顶层merge/无merge三组和C++有/无中间层对照补齐。投影7P、真实327原行不变，Word新回归ancestor-header-results.txt。不扩大到财税计算或源格填充。

03实际来源f563528、manifest f804b8e3a89521f29e19580fc839bf53adccb0cb7fc060f8a2def8c83b93318b、EXEc8edaf03e90f5d1014bf028ab507e5e49b9d9d57df5771fb7e91653c6923b1be；5572前验/健康/full3P通过，WPS152页47表42图目录2保存重开。Excel6868格、三PDF1334格190数值、参考9152格42图对账通过，数据源SHA复核不变。旧170到03映射89变化/63匹配；预算尚未批准，没有捕89图。综合业务32P（03worker，非独立oracle），章节测试由裸字符串计数改实际section标签，原格对账按明确repeatHeaderRows跳过装饰头后覆盖全部源格。02运行后5572项通过、Word151页保存重开；03后验仍待归档。f563528 CI40750708698 failure/job123036319050 steps=null，原因未确认。最终候选04必须等待固定P2复核，再做新包/样例/视觉，不把已通过结构证据提升为完成。
