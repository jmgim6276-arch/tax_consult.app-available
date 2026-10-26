# 报告中心 Word 导出扩展

Mode: Operate（报告中心）与 Read（原生 DOCX）。本轮是既有界面和已验蓝白报告的功能扩展，code-led，无新视觉世界或批准 comp。

用户已批准原生 DOCX 推荐路线：正文、标题、表格可编辑，图表嵌入 PNG，并要求 Word／WPS 核验。保留封面、二级可续页目录及八章顺序与全部分析内容；不恢复商品周转。首次打开或修改正文后更新整个目录。两软件原生结构与核心功能已分别实测，Word 普通打印／PDF 仍未验。

报告中心只增加格式选择、Word 说明、对应生成状态与默认应用打开。HTML 默认。取消、格式变化、输入变化与撤权使旧结果失效。沿用原 Qt Widgets 版式、配色、按钮及滚动输入区；不扩大改造既有灰色分组或其他模块。

DOCX 沿用蓝色 163A5F、正文 17212B、淡蓝表头 EDF4FB 与边线 C7D9EE，Microsoft YaHei，A4／约20mm边距；正文11pt、一级／二级标题18pt／14pt，封面标题34pt、企业名20pt、表格9.5pt。原生标题分级编号；目录从物理第2页开始并可续页。横向宽表按列组展开并重复首列定位，数据不截断。实际 PNG 保持原字节和比例；财务／税务密集图块采用局部横向及216 PPI放置尺度，其余图块300 PPI，以真实纸面可读性判断。此为局部阅读适配，无新装饰图或全局视觉体系。

外层分析参数、章节状态／资料期间、notice、版权和全报告免责声明均进入原生正文。仅移除被原生编号替代的旧标题前缀与装饰徽号；业务 LI 序号、短场景／分录标记、财务值和附件坐标保留。短标记与相关正文绑定，版权／免责声明随有效内容收拢；范围端点与行业范围以分隔符表达关系。F1e 原 HTML 的“处置方式”及随后业务标题同为 H2，依协调 ACK 保留该源层级与次序；这不是源层级修复。

原五图限定 `ship` 保留：`.impeccable/review/word-format-1248.png`、`word-format-1360.png` 为真实 Qt 业务构建两原生尺寸；`word-sample-wps-cover.png`、`word-sample-wps-toc.png`、`word-sample-wps-wide-table.png` 来自 WPS 小样原生 PDF 的物理页1／2／4。UI 源未改，`build/word-layout-f1/small-parts-identity.json` 证明当前 writer 与 style-binding 小样全部9个解压 parts相同；不增加新小样视觉批准，不外推全本。

全本审查历史不覆盖：原84页 `build/word-full-finish-review.md` 为 `fix`；随后93页 `build/word-layout-final/finish-review.md` 为 `fix`，F2版权、F3图块尺度、F4范围分隔 resolved，仍有F1。最终 `build/word-layout-f1/finish-review.md`／`visual-review.json` 为有限 `ship`：F1a–d均resolved，未发现这些修复引入的材料回归。评审者新读35页（2、3、28、30、31、52–81），其余58页经 `page-comparison-footer.json` 的有序字符／几何／非文字对象／原图流0.01pt匹配复用前次完整93页审查；不称为全新独立全本阅读。F1e按已批准继承边界处理；F2／F3沿用等价旧页的resolved，F4由新31页再次确认。源PNG内既有平截、重叠和低对比度仍为继承限制。

固定 runtime/source 为 `f902d8d26faf234b36322cd6a3a2935a54b8e090`，标签 `checkpoint/20261027-report-center-word-layout`。有限结论绑定 `word-layout-f1` 的 pin／ledger／source-text-map／source-dom-inventory／page-comparison-footer／page-index：DOCX `d8f8497b…6b773`、PDF `03c38485…dfa65`、CLI `43a7c773…5311c`。当前源文件与冻结pin匹配；34源表→36原生表、875源格、29原PNG守恒。13P（含实际取消）与HTML→snapshot→DOCX三case是独立功能／内容证据，不能替代视觉或财税算法验证。

真实 Word NoPdf为88页、WPS原生PDF为93页；本固定参考均8章／36表／29图，目录物理第2页、保存重开通过。Word显示未经授权，原生PDF仍阻塞，正式Word图0/3；WPS评分不代验Word普通打印或完整双软件打印兼容性。

独立完整候选 `Caishui_20261027_report_center_word_01` 的包身份与本机运行回执见 `C:/Users/22865/Documents/paseo/artifacts/report-center-word-20261027/candidate01/delivery.json`。包前后5572／5572、实际CHECK_COPY exit0、实际EXE health exit0；同源码MainWindow／ReportCenterPage helper使用精确包inputs／workers及外部已安装Edge，xlsx和pdf入口各3P／0F（分别36表与38表，均8章／29图）。这是helper入口验证，不是实际EXE的UI自动化或同输入oracle。旧03包前后5572／5572不变，503数据与两worker原样承接。协调最终复核通过并批准内部试用，依据为同目录 `coordinator-verify-01.json` 与直达授权 `coordinator-final-ack.json`；桌面 `C:/Users/22865/Desktop/报告中心Word验收_20261027` 已建立开始测试、Word样例、说明与匿名资料入口，共12文件，复制身份见 `desktop-handoff.json`。Word样例来自本次新包同源码Excel页面输出；用户尚未验收Word成品。PR159仍Draft，不构成合并或客户发布；拟文档检查点 `checkpoint/20261027-report-center-word-delivery` 与runtime固定提交分开，不预填未知文档SHA。

预算分批保留：小样WPS3/3、正式Word0/3、UI2/2；全本84页、93页和最终35页补图各按精确协调ACK登记，不重置或互相折抵。一次Word诊断调用自动输出2区域，实际2图，含账户仅私有，不作评审或公开依据。本documenter没有新截图或渲染。最终设计归档见 `build/word-documenter-final.md`。

本轮为 Windows Qt 原生界面，Impeccable HTML/CSS detector 无原生判定能力；由实际原生截图与 finish reviewer 核对。先前 sidecar 漂移和 Platform 不识别保持原样，不顺带修复。
