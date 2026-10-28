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
