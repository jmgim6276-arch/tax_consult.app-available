---
version: 1
slug: "report-center-20261024"
primary_target: "app/reportcenterpage.h"
related_targets: ["app/integratedreportpage.h","app/integratedreportdocument.h","app/integratedreportgenerator.h"]
---

# 报告中心综合报告

- Scope: Issue100 的报告中心，不改变其他业务页、全局样式、原算法、完整包入口。
- Visitor mode: Operate；财税代账及咨询人员为同一家企业准备一份可本机查看、分享的综合报告。
- Reference: 现有 Qt 蓝白应用壳及原报告；没有新的品牌、插画或主题设计。
- Authority: [Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100)；用户确认允许部分章节，并允许跨期间经确认后生成。

## Direction contract

THESIS: 在报告中心完成资料选择和股权填写，再得到一份包含六章全文的 HTML。

OWN-WORLD: 复用原生文件位、分析参数和报告主题；保持中文、浅灰工作区、白色文件位和蓝色导航，不引入企业档案。

STORY: 选财报与发票，核对参数，按需填股权，生成；资料不齐则标章状态，已知不同企业阻止合并，期间不同先确认；成功直接打开本机 HTML。

FIRST VIEWPORT: 标题及说明、财报／补充文件、进项／销项文件、商品条件；其余参数和股权在同一滚动区，底部动作持续可见。

FORM: 原生 Qt Widgets；最小1248×828、宽窗口1360×860。HTML 综合封面／目录可换行；原章布局和固定图宽保留。

FINISH: [阶段记录](../../docs/report-center-integrated-html-20261025.md)分别记载原生截图、HTML渲染、内容对照、首轮失败和未验范围。

## States and review

四个文件位保留类型、长路径中部省略、重选与删除。股权默认未勾选，比例须100%；默认遮罩企业名称。生成在后台运行，可取消；更改输入、授权版本变化或确认期间改参使结果作废。确认框默认取消。按章状态为已生成／缺资料／未授权／不适用／生成失败，失败不能当作无风险。

一次最多四图的协调额度已用4/4，位于 `.impeccable/review/report-center-20261024/round1/`；后续不得自动重置额度。原生两图分别覆盖文件区与股权区，HTML两图为实际单文件普通／窄视口；逐章功能另由隔离渲染探针检查。截图复核确认输入和底部动作可见、中文正常、目录换行；原章固定宽图的横向滚动沿用原版。此为局部内部候选复核，不代表客户／干净机／全部模板验收。

审查修复检查点 `checkpoint/20261025-report-center-review-fixes` 保留上述afba阶段截图来源，不重新绑定为新构建。页面布局未变；注销期间现在来自实际余额表，初始不可读资料变为章内错误，相关文字显示发生变化但未新增视觉取证。新构建的原生功能／布局测试与无头HTML功能复测另记，不能当作第五张图或新一轮视觉通过。


本文件为一阶段历史契约及4/4截图预算记录；当前二阶段契约见[报告中心二阶段](report-center-phase2-20261026.md)，旧额度不重置。
