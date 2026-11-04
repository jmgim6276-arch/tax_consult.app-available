# 报告中心03核对资料反馈

Issue103，用户截图指出核对反复无法通过，希望已识别自动采用、只选择无法辨别的项目。本次从5598ccf0770d6d3634f268130c7222dd49fc0ad1继续PR162；03冻结保留，尚未获本阶段用户验收，annual和公共授权/MainWindow不改。

## 复现与根因

真实本机7份资料经生产reader扫描，排除其余6份、仅留综合XLS仍ready=false。XLS三个Sheet的“编制单位”与相邻“会小企01/02/03表”被行文本拼接，误成3个企业名。企业名冲突problem也没有file/candidates，“对应资料”为空。最小匿名夹具在6毫秒内复现名称污染及空关联两个失败；原始数据/截图/输出只在私有build/review-feedback，不进Git或Issue。

两份发票簿各有信息汇总与基础信息，分别108/108、18/18行；基础字段为汇总字段严格子集且逐行共同字段相同。旧完整记录hash因额外列不同，被当作两个版本。另有真实的Excel/PDF同类版本，缺少完整数值等价证明，仍需要用户为正文选版本，不能按格式/文件顺序任意替代。

## 修复

- 企业名只读明确标签所在单元格，支持同格值或右侧独立值；PDF同格尾部仅按明确元数据/表号边界处理，不全局删除“会小企”等合法名称文本。同簿真正异企和已知税号冲突仍拒绝。
- 发票仅在列名无重复歧义、关键日期/金额可比、每一行和全部子集字段严格相等、行数与重复次数一致时，自动选择保留全部字段的完整表。不以空值/缺列作通配，不按文件名猜，也不把重排行随意配对。无唯一完整覆盖证明仍让用户选择。方向和主体核验独立，所有原Sheet仍留附件。
- 手工发票分析选择绑定文件及方向，避免确认进项时把同簿未处理销项默认为不分析；追加仍按内容指纹重映射，不复用身份scope。原件/冻结副本/别名校验、权限、取消和发布前校验保持。
- 主面“选择待确认（n）”只计真正problem；已就绪时为“查看资料”。弹窗默认只显示待处理的财报版本、发票方向/版本或异常，可展开全部资料进行调整/移除。选择综合财报簿会带出其中尚未选择且唯一的另一类表。
- 应用后重新核验；有剩余项目则保留弹窗并重建待处理项，无剩余自动结束。明确占位项必须选择，或明确“不用于分析”；其他原表照常附件。冲突关联具体文件/Sheet，“移除此文件”明确同时排除附件，关闭按钮不冒称撤销已应用选择。

## 实际证据

- 本机真实原输入红/绿分开保存于build/review-feedback及build/review-feedback-green。修复后仅留XLS可继续；全7文件选择综合财报后ready=true、7附件保留，两发票簿自动选完整Sheet0。初始仅剩两项财报版本选择。
- Python模型24P（含表号污染、标签独立值、真异企关联、超集正例与金额/日期/ID/号码/行序/重复数/空值反例、单方向选择与追加重映射）；生产reader20P（新增匿名108/18行、完整/基础Sheet，原7Sheet均保留，原ID及比较记录不返回）。
- UI红：只有1个待选项却显示3个下拉框。修复后UI20P，含默认仅1项/展开全部、一次财报选择带出另一类、应用后关闭、旧方向/排除/追加/选Sheet、7入口、撤权/取消与布局。未捕新截图。
- 普通综合48P/0F/1skip；skip仍为需要专用随机固定oracle的原case，不是本次新增跳过。未改财税算法或Word渲染/报告内容。Release业务/验收helper编译通过；最终完整04自身与有限新视觉仍待。

拟检查点checkpoint/20261030-report-center-review-simplify，Runtime pending:独立candidate04；源码回退5598，内部运行回退03，已验收完整回退05。下一步固定head交协调源审，再新建04与只覆盖本次核对流程的有限视觉计划；不重用03的已完成预算，不合并或客户发行。

## 空编制单位的独立元数据边界

ffede909源审新增P2，空标签向右取首个非空值会把独立会小企01/02表等元数据作为企业，附件-only也误报混企。匿名red/green在build/review-feedback/empty-company-*，9个表号、日期/期间、单位/币种值的旧行为已实际为红。现在仅明确标签值的整体元数据不作企业名，保持未知，合法名称含表号文字子串不删除；生产reader同路径新增通过。最新模型25P、reader21P、UI20P，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。综合48P/1原oracle skip属于前个ffede，未重写范围。

新检查点拟checkpoint/20261030-report-center-review-empty-company，base/回退ffede909。04 staging与新截图仍0，须新head续审后再执行；4态计划当前仅登记，非捕获许可。

## 独立04内部验收证据

协调固定1b4d793续审P2关闭后才组04；source1b4d793f62074ec3a10828c4424a9e61b065c17d，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。私有证据根`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate04`。实际EXE health2.60s/install69.59s exit0；5581项before/after/after-desktop均通过，实际包/桌面CHECK_COPY exit0。9个RCC资源和EXE静态字节匹配，非运行证明替代。

本次原用户7资料路径43.47s HTML/Word3P，所有8分析资料章ready加交流模板，共9章，49表42图；匿名四表35.60s另3P，37表34图。方法是同源MainWindow/ReportCenterPage、实际包输入/worker/runtime和实际Edge，非打包EXE UI自动化。参考Word对本次冻结HTML全部有序块/格/图对账，实际Word XML与参考相同，真实3图/匿名2图既有随机采集差异单列，未放宽图数/顺序。

独立重新读取4份原Excel，6868原格及11列发票投影与新04 actual DOCX/冻结HTML一致；原件hash未变。3份PDF独立BusinessWorkbookReader原网格模型SHA6e58ac42ff5fc97375cbcbb0273422dcad6a9fd7c11f65f572e933c145a3bff4为历史复用，三原PDF SHA逐个重核不变后，对新04原生附件、actual DOCX和冻结HTML比较1334格/190数值精确一致，文本/空格坐标仅同一公司掩码差异；不是本轮新reader模型。另实际第一次UI HTML SHA b9c33cd60ccc96dc6f2b9f09999aeb76d77cea3d8d06a8d16edc5836a3df2442，12附件表8357展示格逐项等于actual DOCX原生格。不是跨次随机图像或视觉对照。

4态计划SHAec0f5bf5fa2123a10cae24446416f320804b59265fa27b59f0a912940942e07e，协调独立8输入+6产物+helper15hash一致后明确批捕。先无图4态preflight，再各1张，4/4无失败/无追加；主面自动就绪1366×768，其余财报版本/发票真版本/身份冲突展开920×560，均scale1及同源QWidget::grab。全4张实际查看且内容/尺寸正确，index SHAe50aed500d668bc2440c188822d71b29b56ae98737fd0a49dfb1d6ff88f5d5d7。没有新HTML/Word像素，旧03只能作不变样式证据。

Fresh reviewer无历史fork，打开用户原失败截图及4新图，完整五段ship、无material fixes，仅4Qt态；finish-review SHA c5294d21ee9cbe34f88fe417ebb6785de7229cdd18d271c3b5da2587eab72906。documenter同样开4图并比对源码/原系统，仅PRODUCT报告定位补自动采用/待选/展开全部；documentation-review SHA1e315f3f2e791f227c07a4315721c37ca8feaa8f594a00bb1982a6956e8d0307。DESIGN79d4ac…/sidecar30b106…保持，不修旧全局叙述漂移。native不运行web detector，没有新shipping raster。

桌面独立“报告中心核对修复验收_04_20261030”，2份本次匿名原生HTML/Word样例复制hash一致；不把真实客户QA报告复制或上传。实际桌面CMD启动精确04自有进程36812，窗口响应后仅结束该进程；desktop-entry/desktop-launch及after-desktop-runtime记录凭证。说明指导已识别直接生成，真实多版本才选用于正文版本、其他原表仍附件；移除整文件会同步移除附件。旧03/05/annual保持，本包无PR164，用户本阶段验收待反馈。

交付文档检查点拟checkpoint/20261030-report-center-review-delivery，Runtime verified:1b4d793，文档head不能冒充EXE来源。source CI41005191367 failure未知，最终文档head另核。实际Word/WPS03编辑证据只按不变写入器原范围继承，未重跑新全文Office/打印或另一电脑。下一步协调最终回执核定后用户试用，不合并/客户发行/清理。

## 用户验收结论（2026-10-30）

用户明确：“好的本阶段验收通过。准备下一阶段的修改”。认定报告中心04本阶段通过；不表示全产品、未覆盖主题/另一电脑/正常打印验收，也不附带合并、部署、客户发行或清理授权。协调已核定原04回执c570276919960a198ac599128a68ca4ac370b2302611a15c4bc76962d020ba07，桌面15文件/25证据/2样例及来源hash一致。运行source1b4d793、manifest810b5204…、EXE1fe6fd02…保持，交付文档fde7及原证据不变，本轮只新增验收登记。

新需求为Word整份报告统一全横/全竖；用户随后询问竖版是否需要重新设计表格排版，尚未选择方向。这里只做静态准备，未修改Word输出：当前分节会按宽表/宽图切换方向，表宽横14570/竖9638twips（约257/170mm），宽图同样要适配；保留全部列、不横拆列、长表纵向续页和可读性是新方案的约束。方向确定后独立立项/分支，不将未明确的新阶段工作混入Issue103验收或客户管理分支。

验收登记拟checkpoint/20261030-report-center-review-accepted，base/文档回退fde7e302526f496427ca3fc0a86ee4ca02c9d075，Runtime unchanged:1b4d793。状态为用户已验收、待具体整合授权/新阶段方向确认；旧CI failure与原验证边界保留。
