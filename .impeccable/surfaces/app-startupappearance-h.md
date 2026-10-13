---
version: 1
slug: "app-startupappearance-h"
primary_target: "app/startupappearance.h"
related_targets: ["app/main.cpp", "app/mainwindow.cpp"]
---

# 启动画面与窗口图标

- Scope: 2026-09-23 用户指定启动显示和窗口／任务栏图标，关联 Issue #10。
- Mode: Operate；继承 PRODUCT.md、DESIGN.md 的既有企业软件方向，主界面 seed `42aa4989`。
- Pinned brief: 480×300 逻辑像素纯色文字启动画面；主色 #1F6FEB，白字 Microsoft YaHei UI；产品名“财税分析工具”、副文案“风险分析与智能算税”。最短显示目标为 1.5 秒，初始化计入该时间，并为主窗口曝光留出余量；进度文字反映当前阶段。用户提出的 1.5–2 秒体验目标仍须以实际 Hide 事件验证，硬件负载或初始化较慢时可延长，不能仅由计时器或 Show 事件推定，也不能提前关闭到空窗。
- Icon: 复用已打包 FontAwesome 4 的 fa-bar-chart (f080)，白图形、蓝色圆底，32×32 与 64×64；字体加载失败用“财税”文字。仅为程序识别图标，不创作新 Logo、品牌或主张。

## Direction contract

THESIS: 启动时提供清晰的程序身份与准备状态，完成后交还原工作区。

OWN-WORLD: 既有操作蓝、白字、微软雅黑，纯文字色块；图标来自已有字体库，不增加品牌素材。

STORY: 蓝色启动画面显示初始化状态，准备完成并达到最短显示时间后关闭，用户进入原工作区或账号页。

FIRST VIEWPORT: 标题、副标题和底部加载文字明确分层且不重叠；主窗口有原生小／大图标。100% 与 200% 缩放均覆盖。

FORM: 用户指定的局部扩展，继承既有 seed `42aa4989`；无新概念抽签、comp 或外部栅格素材。代码绘制已有字体，不适用 web detector 或移动平台规范。

## Verification boundary

本任务两轮自动视觉预算已使用。第一轮因桌面遮挡和焦点调用失败，证据不完整，结论为 `recapture`；原图保留于 `build/startup-verification/round1-invalid-desktop`。第二轮有效证据覆盖相同的 `build/startup-verification/round1` 路径：`splash-1/2.png` 为实际 Qt 控件图像，`titlebar-1/2.png` 与 `native-icon-large/small-1/2.png` 来自 Windows PrintWindow／WM_GETICON。100% 启动画面为 480×300，200% 为 960×600；大小原生图标与标题栏均已查验，无他窗遮挡。

最终视觉 disposition 为 `ship`，仅覆盖固定文字布局、色彩、字形和运行时窗口图标。白字与操作蓝对比度约 4.63:1；不将已有 FontAwesome 图形称为新 Logo，也不宣称已验证 Explorer 中的 EXE 资源图标。绘制与布局未因后续初始化策略调整而改变，本次记录不新增截图轮次。

旧时长证据保留为失败记录：第二轮目录中的计时记录包含初始化过慢的失败，不能视为通过；`timing-final/result-1/2.json` 的 1906ms／1807ms 测量的是主窗口 Show，不能证明启动画面已关闭。随后 `timing-hide/result-1.json` 记录初始化准备完成 2175ms、主窗口 Show 2270ms、启动画面 Hide 2562ms，未满足两秒目标。因此撤回先前评审中仅据 Show 作出的“启动时长 match”；功能结论以同时记录 Show 与 Hide 的最新探针为准。

当前实现已将最短显示时间从 1800ms 调为 1500ms 并重新编译。最新无截图功能验证在 `build/startup-verification/timing-accepted`：`result-1.json` 的 Show 为 1623ms、Hide 为 1813ms；`result-2.json` 的 Show 为 1505ms、Hide 为 1666ms，均 `splashClosed=true`、`failures=0`。本机本轮验证达到 1.5–2 秒体验目标，不宣传所有硬件均在两秒内完成。此项只调整启动时序，不改变已复核的绘制布局，也未新增视觉轮次。

既有股权表单底色的额外复核仍待用户答复，本任务不消耗或扩张其预算，也不改变其 `fix` 结论。

首轮实包额外观测为 2244ms，随后将五个计税对话框改为按需创建，原绘制与布局无变更。新代码独立测量 scale 1 Show／Hide 为 1525／1712ms，scale 2 为 1510／1676ms；并发编译时 3325ms 失败另保留。最终完整包的事件验证见当前版本入口和包内 acceptance/startup，不新增视觉轮次。

最终完整业务版 _2 的原生窗口事件：Show 1530ms、Splash Hide 1826ms，大小 HICON 存在，窗口可在任务栏显示；无界面自检期间 0 个可见窗口。该实包证据以应用源码 a9c58625d78dbdd47d92f61505bf9f3fe60418d3 为准。
