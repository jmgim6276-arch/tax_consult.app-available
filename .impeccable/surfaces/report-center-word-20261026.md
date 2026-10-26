# 报告中心 Word 导出扩展

Mode: Operate（报告中心）与 Read（原生 DOCX）。本轮是既有界面和已验蓝白报告的功能扩展，code-led，无新视觉世界或批准 comp。

用户已批准原生 DOCX 推荐路线：正文、标题、表格可编辑，图表嵌入 PNG；Word/WPS 均核验。保留封面、二级可续页目录及八章顺序与全部分析内容；不恢复商品周转。首次打开允许更新整个目录。

报告中心只增加格式选择、Word 说明、对应生成状态与默认应用打开。HTML 默认。取消、格式变化、输入变化与撤权使旧结果失效。沿用原 Qt Widgets 版式、配色、按钮及滚动输入区；不扩大改造既有灰色分组或其他模块。

DOCX 沿用蓝色 163A5F、正文 17212B、淡蓝表头 EDF4FB 与边线 C7D9EE，微软中文字体，A4/约20mm边距。原生标题分级编号；目录物理第2页；横向宽表分列并重复首列定位，数据不截断。图片来自实际图表，无新装饰图。

本轮证据：`.impeccable/review/word-format-1248.png`、`word-format-1360.png`，真实 Qt 业务构建的两原生尺寸；`word-sample-wps-cover.png`、`word-sample-wps-toc.png`、`word-sample-wps-wide-table.png`来自 WPS 原生 PDF 的物理页1/2/4。Word 实际编辑、目录与编号核心通过，但本机显示未经授权，PDF导出未完成，未形成 Word 正式三图；不借 WPS 代验。全报告逐页 QA 单列，不由小样推定。

预算：小样 WPS3/3、Word0/3；UI2/2。一次 Word 诊断调用自动输出2区域，实际2图，含账户仅私有，不交评审/不公开。全报告批次另按协调 ACK。

本轮为 Windows Qt 原生界面，Impeccable HTML/CSS detector 无原生判定能力；由实际原生截图与 finish reviewer 核对。先前 sidecar 漂移和 Platform 不识别保持原样，不顺带修复。
