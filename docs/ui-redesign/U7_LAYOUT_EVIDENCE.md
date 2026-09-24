# U7 录屏尺寸与结果展示：内部源码候选

## 2026-09-24 续做：收入形式四象限

用户允许继续逐页修正后，从本轮首个检查点 `fd66abc50bc790f57947442b8a66d3a575139717` 出发，预定 `checkpoint/20260924-qt-income-forms-quadrants`。`income-forms` 已将共同条件、工资与年终奖、劳务报酬、核定个体户和查账个体户恢复为录屏中的上方条件加四象限结构；每张卡的结果片段直接提取自原引擎四个 `<h3>` 分支，字段仍写回同一请求。真实 Qt [空态](screenshots/u7-income-forms-empty-1248.png)与[计算态](screenshots/u7-income-forms-result-1248.png)均为 1248×828，计算态可在卡内滚动。最终回归和构建日志分别见 `logs/u7-income-smart-tax-final.log`、`logs/u7-income-ui-shell-build.log`、`logs/u7-income-business-build.log`；旧证据保留作为前一检查点记录。

2026-09-24；[Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。源码起点 `0c2fb3e2b49fa63ae1ef416bc5fa9b3441b6586d`（U6）；视觉参考是用户指定的 281 秒、1248×828 原始录屏，色彩仍按用户选定的 B 蓝白方案。截图是 Qt 5.9.0 / MinGW 5.3 i686 在 Windows 上运行 `MainWindow::grab()` 的原生窗口图，合成输入不含客户资料。

## 已核对的运行事实

| 范围 | 结果 | 证据 |
| --- | --- | --- |
| 主窗口 | 初始和最小窗口均为 1248×828；请求 1120×720 实际钳制到 1248×828，另抓取 1366×828、1920×1080 | [首页](screenshots/u7-home-1248.png)，[完整测试日志](logs/u7-smart-tax-final.log) 中的 `NATIVE_WINDOW` |
| 54 个算税场景 | 每个场景通过原引擎请求、Qt 表单计算、保存测算单及首屏断言；整页与表单滚动最大值均为 0。表格和长结果允许各自区域内滚动 | [完整测试日志](logs/u7-smart-tax-final.log) 中 54 条 `SCENARIO_VIEWPORT`；29 Pass、0 Fail、0 Skip |
| 年薪、开票两样板 | 保留录屏单列字段和结果位置；计算后深蓝区使用高对比的白色主文与浅蓝辅助文，未计算仍是白底提示；年薪预览去掉无用横向滚动条 | [年薪空态](screenshots/u7-annual-empty-1248.png)、[年薪实算](screenshots/u7-annual-result-1248.png)、[开票空态](screenshots/u7-invoice-empty-1248.png) |
| 居间费 | 共同条件在上、六种真实计算说明各进独立结果卡；六卡结果取自原引擎 `detailHtml`，卡内可滚动 | [六卡实算](screenshots/u7-intermediary-result-1248.png) |
| 逐月工资 | 共同字段、实际预扣结果摘要、月份表格和操作在一个窗口；表格内部滚动，结果显示实际税额及结论 | [逐月实算](screenshots/u7-monthly-result-1248.png) |
| 股权架构 | 四种股东身份入口、10 个席位及选中股东编辑器同屏；席位数据仍写回原股东表和计算请求；60%／40% 触发原引擎报告 | [股权实算](screenshots/u7-equity-result-1248.png)，完整测试中的 `recordingViewportAndResultReveal` |
| 结果动效 | 计算成功后按 24 ms／3% 自上而下展示，约 0.8 秒；点击、滚轮或按键立即显示全部，`SYY_REDUCE_MOTION=1` 直接显示；更改参数中断旧结果。Qt 预览换色，保存的 HTML 仍由原引擎提供 | 完整测试中的动效进度、完成和失效断言；[年薪完成画面](screenshots/u7-annual-result-1248.png) |
| 构建 | UI 壳和 `business_engine` 源码均按仓库脚本实际 release 构建并部署成功 | [UI 壳日志](logs/u7-ui-shell-build.log)、[业务源码日志](logs/u7-business-build.log) |

## 与录屏仍有差异

- B 蓝白配色是用户确认的替换方案，原录屏的深灰底、黄绿标题、紫色选中态和金色按钮不作为本轮目标颜色。
- 54 个场景已通过同屏和计算回归，但录屏每一页的专属字段编组、插图、说明链接、局部高度及长结果视觉尚未全部做逐像素核对。增值税税负页的双场景块和原股权页的拖拽交互仍不同；当前股权席位用点击添加。六卡居间费保留原引擎内容，未伪造独立结构化税额。
- 本轮没有制作新的 5518 文件完整业务包、重跑四类财税报告同输入等价、生产账号或 125%／150% 系统 DPI。上述范围继续按 [验收缺口](GAPS.md) 和 [报告等价范围](../report-parity.md) 判断。

已验完整运行包仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，其 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`。本轮 Qt 截图和构建来自当前源码工作树，**不是该 U6 包的画面**。源码回退使用 U6 检查点 `checkpoint/20260924-ui-redesign-u6-internal-acceptance`；完整运行包回退使用 U6 整目录，不能只换 EXE。
