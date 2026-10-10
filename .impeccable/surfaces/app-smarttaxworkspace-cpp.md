---
version: 1
slug: "app-smarttaxworkspace-cpp"
primary_target: "app/smarttaxworkspace.cpp"
related_targets: ["app/smarttaxworkspace.h","app/styles.qss"]
---

# 智能算税分类入口

- Scope: U2 最初只覆盖首页与 `invoice-uplift`、`annual-planning` 两张样板；当前通用场景已按 U3 接入，验收范围见 `docs/ui-redesign/U3_LEDGER.md`。保留计算、输入校验、文件流程和其他模块。
- Visitor mode: Operate。
- Reference: 用户确认 4 分 41 秒原始录屏为 U2 布局与内容基准，随后从色板中选择 B「稳重品牌蓝」替换界面颜色；所有原有控件和状态保留。
- Path: 沿用原生 Qt 控件与原卡片图案，Qt 绘制裁掉素材旧深灰边缘，悬停和焦点换蓝；引擎及导出 HTML 原文不改。

## Direction contract

THESIS: 录屏决定首页与两张样板的结构，B 蓝白色决定顶栏、工作区、选中、按钮及结果预览的呈现。

OWN-WORLD: `#164B82` 顶栏、`#EDF4FB` 工作区、白色卡片／表单、`#1768B3` 主动作和 `#103D6B` 结果区；保留原卡片图案与可见状态，沿用 Microsoft YaHei UI 和应用侧栏。

STORY: 查找业务、打开分类、选择子项、填写并计算；返回分类保留本次输入和结果。

FIRST VIEWPORT: 首页 24 类按录屏顺序在 1248px 四列展示，窄窗口三列并滚动。两张 U2 样板保持录屏中的单列输入、下方全宽结果和年薪页双层细框；场景页签横向溢出时可滚动。其他场景按 U3 台账维持各自布局。年薪主页现在只显示五行，结果出现时上移并完整同屏，不需滚动。分类返回仍保留当前数据与焦点。

FORM: 已有 Qt 结构的定向调色；数字与说明来自未改动的原计算引擎，Qt 预览单独换色，保存 HTML 保留原文。通用场景保留已有空态。年薪未测算、清空、失效时只显示空白结果框，不绘制额外提示；蓝白配色保留，用户深色截图只作排列参考。两个互斥模式均弹社保配置、取消恢复原方案；社保必选且只读回填，单社保模式公积金手填，双联动自动回填；专项扣除可选且手填入口保留。

FINISH: U2 历史证据留在 `docs/ui-redesign/TEST_RESULTS.md`；当前入口只在 `docs/current-version.md` 维护，年薪状态与证据见 `docs/ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md`。同方案月表与原动态说明仍待实现；现有逐月链接仅打开独立录入页。保持 Draft，提交不代表合并、客户发行或全原版等价。

## 批量规划（Issue #51，2026-10-10）

用户确认：保留蓝白主题，十列表的输入与输出都用现有浅蓝 `#EDF5FE`；前五列可编辑，后五列只读。空页没有假人员；模板下载／导入、人数、汇总与测算／Excel 导出／清空留在页面，仅多人表格滚动。最多 200 人，固定 12 个月和固定月社保／公积金，企业税负比较不纳入。结果文字同时 300ms 淡入，不动画背景与输入；减少动画设置时立即显示。详细行为与验证边界见 `docs/ui-redesign/BATCH_PLANNING_QT.md`。
