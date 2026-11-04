# 报告中心批量资料与生成入口

Mode: Operate. Issue102，用户已确认桌面实施分析，2026-10-28。

## Direction contract

THESIS: 先看清资料归类及冲突，再填写参数股权并直接生成；所有主要动作在同一屏可见。

OWN-WORLD: 延续现役白底、蓝色操作、深色正文、细边框、Microsoft YaHei UI 的Qt桌面风格；使用现有原生控件。

STORY: 用户选择文件夹、ZIP或文件，查看六类资料状态，核对重复版本与方向，生成HTML或Word并自动打开。

FIRST VIEWPORT: 左列资料导入及分类摘要，右列参数与1—10股东；底部固定主题、隐藏公司名称和两个生成按钮。最低1366×768、100%缩放，错误与处理中不得挤走操作。

FORM: 用户已确认左右两列及底部操作区；沿用既有视觉世界，seed: none (user-pinned)。大量文件明细及冲突核对使用有明确任务目的的核对窗口。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## Verification status

实现仍在验收中。5462534同源MainWindow Qt截图覆盖1366×768/100%默认、十股东和920×560核对框；后续核对框原因说明/中文按钮修复只补1张，默认和十股东沿用原图及几何回归。独立reviewer对F1/F2有限ship；报告成品、实际完整EXE与交付仍待，不把helper截图视作整体完成。证据在本机artifacts/report-center-batch-20261028/ui-review.md、ui-verdict.md及ui-guards/ui-fix，不含客户数据。

## 候选05附件与保留边界 · 2026-10-29

Runtime/source：`92cd5d289793cf71f933fad25a60fa8de04891bb`。沿用已验收蓝白视觉体系，不新增设计系统。此节覆盖旧Word表面约定的附件横向分组描述，不修改普通正文表格规则。

- 原生附件不横拆列。财务原表保留读取范围内所有原格、空行、标题元数据及原表头；重复业务表头不替代原行。真实合并元数据决定父表头覆盖范围，缺证据时保留原多行表头，不猜填。发票保留既有专用列映射边界，不宣称展示全部源列。
- 标题、来源元数据及表头绑定首数据；短空尾绑定末条有效数据，不删空行以减少页数。Word当前短尾绑定限最多8个空尾行、估算高度不超过2500 twips，不外推长尾及过高单元格。
- 发票期间只接受完整合法日期或时分秒合法的时间戳，不截断任意尾缀、不跨日换算；无效值明确标注未识别。
- 仅equity的smart-tax-context参数面板整块删除；closure只删指定来源说明句，closure参数面板保留。其余正文、外层参数与声明保留，旧误判不得转为全局删除规则。

证据根：`C:/Users/22865/Documents/paseo/artifacts/report-center-batch-20261028/candidate05`。HTML的 `html-print-final/capture8/parent-review.json` 已对实际Edge打印页1、2、83、84、99、100、120、121有限ship；不是全124页或交互浏览器验收。WPS最终结论见同证据根的 `final-visual-review.md`：disposition为ship，仅覆盖已评分附件修复与期间显示。73张变化图全部实际阅读；其余82页按matchingOldPage追溯，其中22页来自候选04已读新图、60页来自候选01已读旧图，不能称155页全新阅读。155页页脚核对通过。R1在新143／145页确认标题、元数据、表头与首数据同页，R2在新149页确认空尾随末条有效合计收尾，均resolved。正文既有图内截字、拥挤、孤立编号与小标题分页仍为范围外限制，原空格占用空间保留，不宣称全本无缺陷、逐格视觉审计或Word与WPS分页一致。旧03结论只绑定旧源码。完整交付与阶段记录由主agent独立更新。
