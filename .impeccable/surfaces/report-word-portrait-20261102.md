# 综合报告 Word 全 A4 竖版 · 2026-11-02

关联 [Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108)。用户明确选择整份综合 Word 全 A4 竖版；本契约是既有白纸、深蓝标题与原生可编辑报告的普通 Read 排版扩展，不建立新视觉体系。实现源码固定为 `a85c157685cb8303b810cbc50bbc651ee923af57`。

## 局部排版契约

- 全部分节采用 A4 竖版、四边 20mm 边距。正文与附件表格保持完整列结构，不横拆列；通过列宽分配、单元格换行和纵向续页承载，续页重复表头。
- 表格采用 9.5pt 宋体／Times New Roman。发票和余额表沿用已选样稿的表头签名识别与列宽分配，并为金额保留最小宽度；这一规则不扩展为所有输入金额均已目视验证。
- 仅对早期、明确的纯元信息行跨已证为空的相邻格展示，保留可追踪原始格内容、顺序和可编辑性；非空格不得覆盖，不扩大数据序号列，不通过删值、删列或缩小字号解决宽表。
- 原 PNG 字节与内容保持，完整图按 170mm 版心宽度显示，不裁图。既有图内截字、标签拥挤等限制保留。
- HTML、PPT、分析算法及全局 UI 沿用既有契约。此处不重设 PRODUCT、DESIGN 或 sidecar 的全局视觉规则。

## 已有证据与未验边界

私有证据根为 `C:/Users/22865/Documents/paseo/artifacts/report-word-portrait-20261102`；报告样本、截图和客户数据不得写入 Git。此文件只归档范围与证据定位，不复述客户内容。

`capture-plan.json` / `capture-index.json` 记录首轮16张 WPS 原生 PDF、200dpi 全页图；`finish-review01.md` 为 fix，要求修复余额表元信息逐字竖列。`replacement-plan.json` / `replacement-index.json` 新增5张：93、94、111、112、113，替换原93、94、112。合计21次捕获，最终18个代表页。

`finish-verdict02.md` 的独立复核结论为 ship，严格限定 F1 resolved 及这五张图的可见回归。其余13个旧代表页（1、2、7、10、11、18、20、31、77、78、114、116、120）依据 `candidate03/page-equivalence.json` 的解码页流、递归字体／图像资源及 MediaBox 等价复用旧视觉记录；并非新截图或重新目视。前后均120页，变化页93–113，其中95–110未逐页新审，不宣称120页全视觉通过。

本次为原生 OOXML、代码驱动的 Read refinement，无 approved comp，不使用 web detector。Word03 在本文归档时仍测试中，不记通过；WPS 图不证明 Word 像素或 Word PDF。既有 Office 许可导致的 Word 原生 PDF 限制保留，普通打印、完整双软件打印兼容性及所有输入／主题仍未验。实现、包身份和后续实测状态由[实施记录](../../docs/report-word-portrait-20261102.md)承接，不由本契约预填。