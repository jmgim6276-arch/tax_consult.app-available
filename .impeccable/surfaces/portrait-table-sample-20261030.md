# 报告中心竖版宽表样稿

Mode: Read。仅既有报告的两张表格排版实验，code-led，用户同意先看样稿再选全稿方向。无新视觉世界、无 comp 或概念抽签；不改生产导出。Issue107，固定起点ec9d87cef0391f703d1fdaf470d23d027f4783c1，产品04运行源码1b4d793f62074ec3a10828c4424a9e61b065c17d不变。

## Direction contract

THESIS：让读者在A4竖页上看到完整横向字段，以列宽和自然换行适配，不删列、不横向拆表、不把全部行压在一页。

OWN-WORLD：继承白纸、黑色文字、淡蓝表头及浅色交替行的财务表格语言；表格原生可编辑。此离线样稿使用宋体中文与Times New Roman数字9.5pt；保留现有A4、20mm边距和170mm表宽。新浅蓝/灰边数值只属于样稿，未批准为产品 token。

STORY：用户先检查发票长号码、企业名、金额，以及科目、借贷方向和续页表头，按100%显示或打印尺寸判断清晰度；再决定整份报告方向。

FIRST VIEWPORT：18pt标题、两行简短范围说明后直接进入表格。发票11展示列；余额10列含原行号列。9.5pt字不再缩小，数值右对齐，源空格保留，长表纵向延续。

FORM：用户指定的窄范围竖版适配，源表全部行列保留、身份等长匿名。长字段可自然换行。每页重复现有展平业务表头。无额外 UI、互动或装饰资产；不适用全新世界的 seed/comp 流程。

FINISH：unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## 验证边界

4479格源→匿名→生成DOCX有序对账，金融数值不变，身份等长替换。余额的前三个原始元数据行只有A列非空，其余8格为空；保留左侧定位行号，将该值跨相邻空白格展示。物理格由3280变为3256，按冻结gridSpan映射展开仍精确还原3280格，不能称物理格不变。仅这三行可合并，相邻非空、公式或行号不符写入前拒绝；无多值合并。其余325行保持10列。实际Word与WPS分别检查原生编辑、保存重开；仅WPS导出PDF，Word PDF受本机Office许可既有限制未通过。无新计算或业务口径证明。

原4图均有效并保留，fresh reviewer01为fix，仅F1余额元数据竖长条。前三行修正后的两张余额替换图需独立固定身份/预检/协调核捕；发票两图不重拍。其余页面仅结构及文字几何预检，不称全本视觉审查。既有 DESIGN 与 sidecar 不变；产品04/annual/客户管理入口不变。

最终协调核捕2张余额替换图后，同reviewer评分F1 resolved，`finish-verdict02.md`为ship，仅覆盖所评分修复项，无该批可见回归。replacement-index SHA0e1df655eaa8bdb94b1df9aa06a0ff310b3906f661c4c2f536cce2a725ff64a9；累计6次捕获、最终4态，原4图不删改。documenter完成，未修改DESIGN/sidecar，未将样稿数值或字体提升为产品规则，既有sidecar视频课程叙述漂移仅披露。
