# 报告中心 Word 导出扩展

Mode: Operate（报告中心）与 Read（原生 DOCX）。本轮是既有界面和已验蓝白报告的功能扩展，code-led，无新视觉世界或批准 comp。

用户已批准原生 DOCX 推荐路线：正文、标题、表格可编辑，图表嵌入 PNG，并要求 Word／WPS 核验。保留封面、二级可续页目录及八章顺序；分析正文仅按后文用户反馈指定的综合副本目标删除两处，其余内容保留，不恢复商品周转。首次打开或修改正文后更新整个目录。旧检查点的两软件原生结构与核心功能已分别实测，Word 普通打印／PDF 仍未验；本轮核验边界见末段。

报告中心只增加格式选择、Word 说明、对应生成状态与默认应用打开。HTML 默认。取消、格式变化、输入变化与撤权使旧结果失效。沿用原 Qt Widgets 版式、配色、按钮及滚动输入区；不扩大改造既有灰色分组或其他模块。

DOCX 沿用蓝色 163A5F、正文 17212B、淡蓝表头 EDF4FB 与边线 C7D9EE，Microsoft YaHei，A4／约20mm边距；正文11pt、一级／二级标题18pt／14pt，封面标题34pt、企业名20pt、表格9.5pt。原生标题分级编号；目录从物理第2页开始并可续页。横向宽表按列组展开并重复首列定位，数据不截断。实际 PNG 保持原字节和比例；财务／税务密集图块采用局部横向及216 PPI放置尺度，其余图块300 PPI，以真实纸面可读性判断。此为局部阅读适配，无新装饰图或全局视觉体系。

外层分析参数、章节状态／资料期间、notice、版权和全报告免责声明均进入原生正文。仅移除被原生编号替代的旧标题前缀与装饰徽号；业务 LI 序号、短场景／分录标记、财务值和附件坐标保留。短标记与相关正文绑定，版权／免责声明随有效内容收拢；范围端点与行业范围以分隔符表达关系。F1e 原 HTML 的“处置方式”及随后业务标题同为 H2，依协调 ACK 保留该源层级与次序；这不是源层级修复。

原五图限定 `ship` 保留：`.impeccable/review/word-format-1248.png`、`word-format-1360.png` 为真实 Qt 业务构建两原生尺寸；`word-sample-wps-cover.png`、`word-sample-wps-toc.png`、`word-sample-wps-wide-table.png` 来自 WPS 小样原生 PDF 的物理页1／2／4。UI 源未改，`build/word-layout-f1/small-parts-identity.json` 证明当前 writer 与 style-binding 小样全部9个解压 parts相同；不增加新小样视觉批准，不外推全本。

全本审查历史不覆盖：原84页 `build/word-full-finish-review.md` 为 `fix`；随后93页 `build/word-layout-final/finish-review.md` 为 `fix`，F2版权、F3图块尺度、F4范围分隔 resolved，仍有F1。最终 `build/word-layout-f1/finish-review.md`／`visual-review.json` 为有限 `ship`：F1a–d均resolved，未发现这些修复引入的材料回归。评审者新读35页（2、3、28、30、31、52–81），其余58页经 `page-comparison-footer.json` 的有序字符／几何／非文字对象／原图流0.01pt匹配复用前次完整93页审查；不称为全新独立全本阅读。F1e按已批准继承边界处理；F2／F3沿用等价旧页的resolved，F4由新31页再次确认。源PNG内既有平截、重叠和低对比度仍为继承限制。

历史固定 runtime/source 为 `f902d8d26faf234b36322cd6a3a2935a54b8e090`，标签 `checkpoint/20261027-report-center-word-layout`。有限结论绑定 `word-layout-f1` 的 pin／ledger／source-text-map／source-dom-inventory／page-comparison-footer／page-index：DOCX `d8f8497b…6b773`、PDF `03c38485…dfa65`、CLI `43a7c773…5311c`。当时源文件与冻结pin匹配；34源表→36原生表、875源格、29原PNG守恒。这组数值不描述本轮反馈修改后的源码或报告。13P（含实际取消）与HTML→snapshot→DOCX三case是独立功能／内容证据，不能替代视觉或财税算法验证。

真实 Word NoPdf为88页、WPS原生PDF为93页；本固定参考均8章／36表／29图，目录物理第2页、保存重开通过。Word显示未经授权，原生PDF仍阻塞，正式Word图0/3；WPS评分不代验Word普通打印或完整双软件打印兼容性。

独立完整候选 `Caishui_20261027_report_center_word_01` 的包身份与本机运行回执见 `C:/Users/22865/Documents/paseo/artifacts/report-center-word-20261027/candidate01/delivery.json`。包前后5572／5572、实际CHECK_COPY exit0、实际EXE health exit0；同源码MainWindow／ReportCenterPage helper使用精确包inputs／workers及外部已安装Edge，xlsx和pdf入口各3P／0F（分别36表与38表，均8章／29图）。这是helper入口验证，不是实际EXE的UI自动化或同输入oracle。旧03包前后5572／5572不变，503数据与两worker原样承接。协调最终复核通过并批准内部试用，依据为同目录 `coordinator-verify-01.json` 与直达授权 `coordinator-final-ack.json`；桌面 `C:/Users/22865/Desktop/报告中心Word验收_20261027` 已建立开始测试、Word样例、说明与匿名资料入口，共12文件，复制身份见 `desktop-handoff.json`。Word样例来自本次新包同源码Excel页面输出；用户尚未验收Word成品。PR159仍Draft，不构成合并或客户发布；拟文档检查点 `checkpoint/20261027-report-center-word-delivery` 与runtime固定提交分开，不预填未知文档SHA。

预算分批保留：小样WPS3/3、正式Word0/3、UI2/2；全本84页、93页和最终35页补图各按精确协调ACK登记，不重置或互相折抵。一次Word诊断调用自动输出2区域，实际2图，含账户仅私有，不作评审或公开依据。本documenter没有新截图或渲染。最终设计归档见 `build/word-documenter-final.md`。

本轮为 Windows Qt 原生界面，Impeccable HTML/CSS detector 无原生判定能力；由实际原生截图与 finish reviewer 核对。先前 sidecar 漂移和 Platform 不识别保持原样，不顺带修复。

## 2026-10-27 用户反馈修正（当前源码）

仍为普通 Read 模式扩展，保留既有白纸、深蓝编号标题、Microsoft YaHei 与原生可编辑文字／表格；未选择新视觉世界、未新增系统 token 或装饰资产。

评分环现在将 canvas 与中心分数／满分说明一起合成为一张 PNG，修复此前中心文字缺失、落在图外的导出缺陷，不能将该问题归为继承源图限制。六个评分条分别合成得分、权重与比例进度图；每个小标题保留为独立的原生编号标题，在图外可编辑。财务 `data-card` 的名称、数值及可选累计说明依语义合成一个原生段落，保留符号、单位与来源文字；writer 为指标段落设置 keepLines。已有图表 PNG 仍按原字节放置；上述组合图是从同一源 DOM 的实际样式生成，非新主题设计。具体实现为 `app/report-center-word.js`、`app/report-center-word-visuals.js`、`app/reportwordwriter.cpp`。

综合 HTML 与 Word 共同使用 `IntegratedReportDocument::AudienceCopy` 的受限删除：仅 `closure` 移除精确段落“来源：cwtjzx.cpp::GenerateReport / qzxnewdlg.cpp::on_pushButton_calc_clicked。保留原版报告逻辑和措辞；未据此核准现行政策或个案适用性。”；仅 `equity` 移除 id 为 `smart-tax-context` 的“本次分析参数与口径”section。企业科目建议的其他口径、股权其他分析、外层参数与全报告声明保留。删除清单记录目标、字符数与哈希；`build/business-regression-final/direct-word-deletions.json` 为本轮两项记录。独立原报告、解析器与财税算法没有因此改动。

附件由 `app/report-center-appendix.py` 在同次只读解析中同时产出 HTML 与原生 Word 块，二者共享单元格值处理；Word 使用原生块，不读取附件 HTML 生成表格。`app/integratedwordrenderer.cpp` 在渲染前冻结块数组、移除附件 iframe，之后直接写入附件章节；缺失模型或章节时失败，不回退到 HTML。表格保留全部已读取工作表的行列范围、空白单元格、原行号／列号及已取得的隐藏标记，空表也保留标题与状态；宽表沿用既有横向分组与重复首列。协调P2修正将原合并区域说明及“隐藏状态、合并与显示格式未取得”的既有说明同时写入原生块；合并值留在原起始单元格，其余坐标仍为空白，不模拟 Word 物理合并。原表数据可编辑，但不复刻 Excel 字体或打印版式，Word 不保留可计算公式。公式展示缓存值，无缓存明确提示“公式无缓存值（未重算）”；HTML 继续提供公式详情，去掉自动生成的“格式：…”显示代码，不删除普通业务文字。文本型 PDF 附件仍是原读取器重建的行列，不能称为原页版式。

源码／功能证据已查阅：`build/presentation-final.log` 为3P／0F，初轮附件12项通过；协调P2修正后 `build/merge-native-full-green.log` 为14项通过，覆盖无合并／单合并／多合并坐标及元数据未取得说明，`build/business-merge-final.log` 重跑31P／0F。`build/native-appendix-green-02.log` 确认附件绕过HTML且使用冻结模型，`build/minimal-final-02/checks.json` 七项通过；这是已有记录，本documenter未重跑。P2只补附件说明，未改图形、指标或布局，不扩展原局部六图结论。证据不替代真实全本视觉、所有Excel格式或财税计算有效性验收。

本轮 fresh finish review `build/feedback-finish-review.md` 为 `ship`，严格限定评分环、六评分条与财务指标。评审者完整读取用户三张反馈图及 `build/paired-six-capture/` 的六张配对图，并核对冻结输入、摘录与20个源码／测试哈希。HTML与Word摘录来自同一冻结HTML；原独立Word和HTML时间不同，不能断言二者重算值相同。配对HTML实际CSS视口1256×808（图像1280×900）；WPS12.1.0.29161原生PDF摘录仅物理第3页，144dpi。局部环中心64／满分100分、六条分值与权重、四项财务名称／数值／累计说明均通过配对核对，原深浅色与图形模式保留。完整报告分页、封面／目录、真实跨页标题绑定、直接原表附件版式、综合删除／格式代码的视觉检查及Microsoft Word原生打印均不属于六图结论，仍待独立核验。本documenter未开浏览器、未渲染或增加截图；后续源码或布局变化须重查对应证据。

### 2026-10-28 Word 语义分页修正与有限视觉结论

本轮仍为既有白纸／深蓝原生报告的普通 Read 延伸，沿用现有 world 与 token。`build/final93-finish-review.md` 的新完整93页 `fix` 记录保留，不恢复未落盘旧签发。源码将健康标签设为 lead-in 绑定解释，tax stat-card 非末段形成 keepNext 链，LI 数字与 P 说明同段并设 keepLines；`build/binding-word-full.log` 为17P／0F。

正式五节 `build/feedback03-verdict.md` 为有限 `ship`：F1／F2／F3均 resolved，无本批新增 material 回归。评审者逐张新看45张变化页，其余46页按 `build/feedback03-page-comparison.json` 的 matchingOldPage 复用旧93页视觉证据；匹配包括0.01pt精度的文字／字符几何、页尺寸、非文字对象与图流，页脚另核连续。不称本轮全新阅读91页。冻结身份见 `build/feedback03-capture/batch-pin.json` 与 page-index.json：source `f72945657a1a06806c8544af1fc1767641cd3e6e`，exact WPS DOCX `ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4`，PDF `95563fbbf8b18434caae2b98d6235abbee43f607456c22891d46e24896416273`。

Office回执分别位于 `build/feedback03-wps/result.json`、`build/feedback03-word/result.json`、`build/feedback03-wps-to-word/result.json`：WPS91页、34表、35图、目录物理第2页；trueWord raw88页、WPS副本转Word91页，均保存重开。NoPdf 不证明 Word 原生打印；有限结论不覆盖全部输入／主题、算法或法规审计。评分图、八章、原图、受限删除与附件坐标约束及继承源图边界保持。Runtime完整03仍绑定上述source，本轮最后文档提交不重建或改变runtime；不预填交付完成或未知文档SHA。本documenter未截图、渲染或读取客户文件，不修sidecar及Windows平台历史漂移。归档见 `build/binding-documenter-final.md`。
