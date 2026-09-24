---
version: 1
slug: "app-smarttaxworkspace-cpp"
primary_target: "app/smarttaxworkspace.cpp"
related_targets: ["app/smarttaxworkspace.h","app/styles.qss"]
---

# 智能算税分类入口

- Scope: 当前 U2 只覆盖智能算税首页与 `invoice-uplift`、`annual-planning` 两张真实计算样板；24 卡映射实际 54 个场景，其余 52 个场景不批量迁移。保留计算、输入校验、文件流程和其他模块。
- Visitor mode: Operate。
- Reference: 用户确认 4 分 41 秒原始录屏为 U2 布局与内容基准，随后从色板中选择 B「稳重品牌蓝」替换界面颜色；所有原有控件和状态保留。
- Path: 沿用原生 Qt 控件与原卡片图案，Qt 绘制裁掉素材旧深灰边缘，悬停和焦点换蓝；引擎及导出 HTML 原文不改。

## Direction contract

THESIS: 录屏决定首页与两张样板的结构，B 蓝白色决定顶栏、工作区、选中、按钮及结果预览的呈现。

OWN-WORLD: `#164B82` 顶栏、`#EDF4FB` 工作区、白色卡片／表单、`#1768B3` 主动作和 `#103D6B` 结果区；保留原卡片图案与可见状态，沿用 Microsoft YaHei UI 和应用侧栏。

STORY: 查找业务、打开分类、选择子项、填写并计算；返回分类保留本次输入和结果。

FIRST VIEWPORT: 首页 24 类按录屏顺序在 1248px 四列展示，窄窗口三列并滚动。两张 U2 样板保持录屏中的单列输入、下方全宽结果和年薪页双层细框；场景页签横向溢出时可滚动。其他场景保持现有布局。分类返回仍保留当前数据与焦点。

FORM: 已有 Qt 结构的定向调色；数字与说明来自未改动的原计算引擎，Qt 预览单独换色，保存 HTML 保留原文。两样板未测算、清空、失效、错误时白底显示浅蓝边框提示，成功后才用深蓝结果框。

FINISH: `docs/ui-redesign/TEST_RESULTS.md` 留存构建、回归和真实 Qt 截图；用户确认 U2 前保持 Draft，不进入 U3。
