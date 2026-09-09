---
version: 1
slug: "app-smarttaxworkspace-cpp"
primary_target: "app/smarttaxworkspace.cpp"
related_targets: ["app/smarttaxworkspace.h","app/styles.qss"]
---

# 智能算税分类入口

- Scope: 智能算税首页、场景页签及全部 52 个功能的表单与结果空间适配；保留计算、输入校验、文件流程和其他模块。
- Visitor mode: Operate。
- Reference: 用户修正前版：原截图只提供业务分类参考，不再约束黑色底。视觉以本软件现有浅色工作区、蓝色交互、原生字体和控件为准。
- Path: 用户已指定的局部导航改造，直接沿用原生 Qt 控件实现，无概念竞选；字体与图标使用现有本地资源。

## Direction contract

THESIS: 分类入口融入本软件；场景直接平铺选择，输入与结果的结构服从每项业务。

OWN-WORLD: 白色工作面、浅灰业务入口、蓝色图标与明确焦点，沿用 Microsoft YaHei UI 和应用侧栏；取消独立的深色目录世界。

STORY: 查找业务、打开分类、选择子项、填写并计算；返回分类保留本次输入和结果。

FIRST VIEWPORT: 24 类入口沿用四／三列；详情顶部为返回与分类名称、金额单位，下面为一行场景页签，多项溢出时提供横向滚动。52 项均有明确业务字段分组；普通小型算税左右布局，比价／多人／股东／注销等宽内容上下布局，退休类突出日期和参保条件。整个参数区随页面滚动，宽表不再压进窄左栏。签名交互保留分类返回的焦点和当前数据。

FORM: 已建立视觉体系内的明确布局修正；seed 不适用，原生 Qt 实现。功能差异记录在逐场景展示配置，不修改计算元数据。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
