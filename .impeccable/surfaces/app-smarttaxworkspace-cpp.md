---
version: 1
slug: "app-smarttaxworkspace-cpp"
primary_target: "app/smarttaxworkspace.cpp"
related_targets: ["app/smarttaxworkspace.h","app/styles.qss"]
---

# 智能算税分类入口

- Scope: `app/smarttaxworkspace.cpp` 的业务导航与相应样式；保留计算、输入校验、文件流程和其他模块。
- Visitor mode: Operate。
- Reference: 用户提供的 24 类业务截图；约束卡片分类、排列顺序、深色底白卡和彩色图标，不要求替换应用侧栏或照搬装饰字体。
- Path: 用户已指定的局部导航改造，直接沿用原生 Qt 控件实现，无概念竞选；字体与图标使用现有本地资源。

## Direction contract

THESIS: 先看懂业务分类，再进入测算；首页不再展开 52 项长列表。

OWN-WORLD: 炭灰分类底、白色矩形卡片、深色中文标题、统一 Font Awesome 图标；详情保留既有浅色工作面。

STORY: 查找业务、打开分类、选择子项、填写并计算；返回分类保留本次输入和结果。

FIRST VIEWPORT: 左侧三模块导航不变；右侧标题及搜索，下方按截图顺序排列 24 卡，1360 宽四列、1120 宽三列。卡内左上标题、左下项目数、右下图标。详情顶部提供返回分类与本类项目选择。签名交互是分类进入与返回的焦点恢复，无入场动画。

FORM: 用户锁定的卡片网格；seed 不适用（精确指定的局部改造），原生代码实现。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
