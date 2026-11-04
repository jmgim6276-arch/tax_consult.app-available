---
version: 1
slug: "report-center-phase2-20261026"
primary_target: "app/integratedreportdocument.h"
related_targets: ["app/report-center-document.css","app/report-center-outline.js","app/integratedreportpage.h"]
---

# 报告中心二阶段

Mode: Read（综合报告）；输入页继续 Operate。
Authority: Issue100，用户已验收桌面《二阶段实施方案》及封面、两页目录设计稿，并明确允许推进。总结全块保留、目录二级可续页、所有工作表数据完整展示且不嵌原件已确认。

## Direction contract

THESIS: 用封面、二级目录和分级编号呈现既有完整分析；总结和完整评分前置，保留风险与建议，科目建议只改名称，商品周转退出综合报告，源表置于附件。

OWN-WORLD: A4蓝白正式版式，主色#163A5F、链接#1768B3、灰字#596572、细线#C7D9EE；微软雅黑，原章节主题、表格和图表继续隔离保留。

STORY: 读者先识别企业及两种资料期间，浏览目录，再定位分析、风险或附件原数据。缺失与失败明确显示。

FIRST VIEWPORT: 单页封面含两行48px标题、26px企业名、资料期间和出具日期；无虚构机构、Logo、印章。目录从打印第2页起，可续页。正文提供返回目录。

FORM: 用户批准的代码排版与SVG设计参考；无随机概念选择。普通正文四级样式为一、/（一）/1./（1）；原文更深子项以（1.1）延伸，保留父子关系。HTML真实目录不预造Word页码。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## Evidence scope

协调核准二阶段一次集中最多6图：原生上传页1248×828、HTML封面1000×1300、目录1000×1300、前置内容1280×1800、附件1280×1000、窄目录840×1000。绑定实际候选HTML、源文件hash和输入。旧一阶段4/4不重置、不重标。无图像装饰资产，截图只为取证。源码与包身份、检查结果见本阶段交付记录。
