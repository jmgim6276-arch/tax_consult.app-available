---
name: "财税分析工具 UI 壳"
description: "面向财税从业者的文件分析、场景算税、报告生成与资料查阅操作界面"
colors:
  primary-blue: "#1F6FEB"
  primary-blue-hover: "#195FC9"
  primary-blue-pressed: "#124D9E"
  secondary-blue: "#185FAF"
  focus-blue: "#4C8DD9"
  selection-blue: "#E8F1FF"
  selection-border: "#C9DEFF"
  app-ground: "#F3F5F7"
  sidebar-surface: "#F8F9FB"
  surface: "#FFFFFF"
  text-strong: "#17212B"
  text-primary: "#1F2933"
  text-muted: "#596572"
  border: "#D6DCE3"
  divider: "#DDE2E8"
  disabled-surface: "#E1E5EA"
  disabled-text: "#7B8590"
  info-surface: "#F3F7FC"
  info-border: "#CEDDEC"
  success-surface: "#F1FAF4"
  success-border: "#9DCEAB"
  success-text: "#176B35"
  warning-surface: "#FFF9EB"
  warning-border: "#E5C674"
  warning-text: "#7A5700"
  error-surface: "#FFF4F3"
  error-border: "#E5AAA5"
  error-text: "#A32920"
  catalog-card-surface: "#F8FAFC"
  catalog-card-title: "#252B36"
  catalog-card-count: "#606B7A"
  catalog-icon-blue: "#397ACC"
  interaction-hover: "#EFF6FF"
  interaction-pressed: "#DDEEFF"
  field-border: "#BFC9D5"
  tab-surface: "#F3F6FA"
  library-border: "#E1E6EB"
  library-disabled-surface: "#EEF1F5"
  library-disabled-text: "#65717F"
typography:
  page-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "30px"
    fontWeight: 700
  product-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "22px"
    fontWeight: 700
  file-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "18px"
    fontWeight: 700
  action:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "15px"
    fontWeight: 700
  body:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "15px"
    fontWeight: 400
  status-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "14px"
    fontWeight: 700
  supporting:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "13px"
    fontWeight: 400
  caption:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "12px"
    fontWeight: 400
  catalog-card-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "16px"
    fontWeight: 600
  field-group-title:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "14px"
    fontWeight: 600
  library-body:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "14px"
    fontWeight: 400
  reading-body:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "12pt"
    fontWeight: 400
    lineHeight: 1.5
  reading-chapter:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "16.5pt"
    fontWeight: 600
  reading-subsection:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "13.5pt"
    fontWeight: 600
rounded:
  text-link: "4px"
  compact-control: "5px"
  library-panel: "6px"
  control: "7px"
  navigation: "8px"
  status: "9px"
  file-card: "12px"
spacing:
  tight: "4px"
  compact: "8px"
  control: "10px"
  content: "14px"
  section: "20px"
  grid: "22px"
  card: "24px"
  page: "48px"
components:
  button-primary:
    backgroundColor: "{colors.primary-blue}"
    textColor: "{colors.surface}"
    typography: "{typography.action}"
    rounded: "{rounded.control}"
    padding: "10px 22px"
    height: "46px"
    width: "168px"
  button-primary-hover:
    backgroundColor: "{colors.primary-blue-hover}"
    textColor: "{colors.surface}"
  button-primary-active:
    backgroundColor: "{colors.primary-blue-pressed}"
    textColor: "{colors.surface}"
  button-primary-disabled:
    backgroundColor: "{colors.disabled-surface}"
    textColor: "{colors.disabled-text}"
  button-secondary:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.secondary-blue}"
    typography: "{typography.supporting}"
    rounded: "{rounded.control}"
    padding: "7px 16px"
    height: "38px"
    width: "112px"
  file-card:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.text-primary}"
    rounded: "{rounded.file-card}"
    padding: "22px 24px"
  status-banner:
    backgroundColor: "{colors.info-surface}"
    textColor: "{colors.text-primary}"
    rounded: "{rounded.status}"
    padding: "14px 18px"
    height: "76px"
  catalog-home:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.text-strong}"
    padding: "28px 32px 30px"
  catalog-card:
    backgroundColor: "{colors.catalog-card-surface}"
    textColor: "{colors.catalog-card-title}"
    typography: "{typography.catalog-card-title}"
    rounded: "{rounded.navigation}"
    height: "94px"
  catalog-card-hover:
    backgroundColor: "{colors.interaction-hover}"
  catalog-card-active:
    backgroundColor: "{colors.interaction-pressed}"
  catalog-search:
    backgroundColor: "{colors.surface}"
    typography: "{typography.supporting}"
    rounded: "{rounded.control}"
    padding: "0 12px"
    width: "260px"
  scenario-tab:
    backgroundColor: "{colors.tab-surface}"
    textColor: "#3D4854"
    typography: "{typography.supporting}"
    padding: "0 12px"
    height: "36px"
  scenario-tab-selected:
    backgroundColor: "{colors.selection-blue}"
    textColor: "{colors.secondary-blue}"
  smart-tax-field:
    backgroundColor: "{colors.surface}"
    textColor: "#24313E"
    typography: "{typography.supporting}"
    rounded: "{rounded.compact-control}"
    padding: "0 9px"
    height: "34px"
  library-search:
    backgroundColor: "{colors.surface}"
    textColor: "#24313E"
    typography: "{typography.library-body}"
    rounded: "{rounded.compact-control}"
    padding: "0 10px"
    height: "36px"
  library-categories:
    backgroundColor: "{colors.catalog-card-surface}"
    typography: "{typography.supporting}"
    rounded: "{rounded.library-panel}"
  library-files:
    backgroundColor: "{colors.surface}"
    textColor: "#24313E"
    typography: "{typography.library-body}"
    rounded: "{rounded.library-panel}"
  library-save-disabled:
    backgroundColor: "{colors.library-disabled-surface}"
    textColor: "{colors.library-disabled-text}"
    rounded: "{rounded.control}"
  material-link:
    backgroundColor: "transparent"
    textColor: "{colors.secondary-blue}"
    typography: "{typography.supporting}"
    rounded: "{rounded.text-link}"
    padding: "5px 6px"
  account-primary:
    backgroundColor: "{colors.primary-blue}"
    textColor: "{colors.surface}"
    typography: "{typography.action}"
    rounded: "{rounded.control}"
    padding: "10px 22px"
  account-primary-disabled:
    backgroundColor: "{colors.disabled-surface}"
    textColor: "{colors.text-muted}"
  account-secondary:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.secondary-blue}"
    typography: "{typography.supporting}"
    rounded: "{rounded.control}"
    padding: "8px 14px"
  account-secondary-selected:
    backgroundColor: "{colors.selection-blue}"
    textColor: "{colors.secondary-blue}"
  account-secondary-disabled:
    backgroundColor: "{colors.library-disabled-surface}"
    textColor: "{colors.text-muted}"
  account-field:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.text-primary}"
    rounded: "{rounded.compact-control}"
    padding: "2px 10px"
    height: "38px"
  account-status:
    backgroundColor: "{colors.info-surface}"
    textColor: "{colors.text-strong}"
    rounded: "{rounded.control}"
    padding: "14px 18px"
  brief-reading-body:
    backgroundColor: "{colors.surface}"
    textColor: "#24313E"
    typography: "{typography.reading-body}"
    rounded: "{rounded.compact-control}"
    padding: "4px"
  reading-tool:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.secondary-blue}"
    rounded: "{rounded.text-link}"
    padding: "0 8px"
    height: "32px"
---

# Design System: 财税分析工具 UI 壳

## Overview

**Creative North Star: "专业财税操作面"**

这套界面把财税文件分析呈现为一条清楚、可核对的操作路径：选择分析模块，补齐当前模块的必需文件，查看校验状态，再主动生成报告。它采用财税从业者熟悉的 Windows 企业软件语法，但只保留完成任务所需的信息，不引入企业档案、企业切换、指标看板或装饰性数据展示。

整体气质专业、克制、清晰。浅灰应用底与白色内容面建立稳定分区，深色中文保证长时间阅读，蓝色只负责选中、焦点、流程进度和主动作；成功、警告、错误使用独立且低饱和的状态面。正式产品名称和品牌资产尚未确定，因此当前界面只使用功能性名称，不制造 Logo 或品牌主张。

智能算税分类首页延续同一白色工作面，以浅灰卡片、蓝色业务图标和深色标题组织入口。详情用一行页签直接呈现本类场景，参数按业务含义分组；简单测算并列展示输入和结果，比较、专题、行表与退休类使用完整宽度。各模块共用稳定的侧栏与操作色，输入结构服从各自业务。

财税文库与合同下载延续现有白灰蓝工作区，用原版分类树、资料名称列表及原生文件动作组织查阅。真实文件名称与可用状态优先于格式信息；原版文档缩略图只在实际存在时显示。场景内的资料链接保持次级层级，供用户在填写参数时直接打开模板或进入相关分类。

账号入口延续同一白灰蓝操作面，以带标签的原生表单完成手机号注册、登录和密码重置，以状态说明、模块摘要和设备列表交代可用范围。账号与业务模块共用一个当前导航位置；账号页不增加独立视觉主题、动效或素材。

**Key Characteristics:**

- 固定侧栏与单一主内容面，模块选择和文件任务始终分离。
- 两个文件位等宽并列；财务模块第一份工作簿必需、第二份为可选补充，发票模块按各自规则校验，缺失、就绪、错误与移除状态直接可读。
- 文件分析以“生成报告”为唯一强主动作，校验通过前保持禁用；智能算税对应“开始计算”或“生成分析报告”。
- 以浅色面、细边框和状态色表达层级，不依赖装饰性阴影。
- 中文文案直接说明输入要求、当前状态与下一步。
- 智能算税以 24 类有序业务卡片组织 52 个测算项目，一行场景页签与逐业务输入分组帮助用户直接选择和填写。
- 五个模块在固定侧栏直接可见；资料列表区分可打开文件与待接入正文，动作状态与实际可用性一致。
- 账号版在侧栏底部提供“我的”；当前账号页与业务模块只有一处选中，状态与动作说明登录、授权及设备使用边界。

## Colors

色彩以冷静的浅灰与白色为底，深灰文字承载内容，标准操作蓝连接导航、流程与主动作；状态色只在对应反馈中出现。

### Primary

- **操作蓝**（`primary-blue`）：用于“生成报告”、已完成流程线和关键进度节点。
- **深操作蓝**（`primary-blue-hover`、`primary-blue-pressed`）：只用于主按钮的悬停与按下反馈。
- **次级操作蓝**（`secondary-blue`、`focus-blue`）：用于文件选择按钮、键盘焦点与次级交互边框。

### Secondary

- **选择浅蓝**（`selection-blue`、`selection-border`）：用于当前模块和已选文件的安静强调。
- **交互浅蓝**（`interaction-hover`、`interaction-pressed`）：用于分类卡片与次级操作的悬停和按下；卡片、搜索与场景页签复用 `focus-blue` 焦点边框。
- **业务图标蓝**（`catalog-icon-blue`）：统一承载分类图标，不表示风险等级。

### Tertiary

- **成功绿**（`success-surface`、`success-border`、`success-text`）：只表示校验通过或报告就绪。
- **等待黄**（`warning-surface`、`warning-border`、`warning-text`）：只表示文件尚未齐全等可继续处理的状态。
- **错误红**（`error-surface`、`error-border`、`error-text`）：只表示格式错误、校验失败、生成失败或危险的移除反馈。

### Neutral

- **应用浅灰**（`app-ground`）：主窗口外围底色；内容区保持 `surface` 白色。
- **侧栏雾灰**（`sidebar-surface`）：固定导航区域，与白色分析面通过 `divider` 分隔。
- **正文墨灰**（`text-primary`、`text-strong`）：分别用于普通正文与页面标题。
- **说明灰**（`text-muted`）：用于描述、提示与次级状态，不承载关键结论。
- **结构细线**（`border`、`divider`）：用于文件卡片、区域边界与分隔，不制造重型框架。
- **目录浅灰**（`catalog-card-surface`）：用于白色工作面上的业务卡片，卡片通过细边框与页面区分。
- **目录文字**（`catalog-card-title`、`catalog-card-count`）：分别承载卡片标题与项目数；搜索占位提示复用不透明的 `text-muted`。
- **资料边界与禁用灰**（`library-border`、`library-disabled-surface`、`library-disabled-text`）：用于资料分类／阅读区域的细边框及不可用的次级保存动作；场景资料链接也复用禁用文字色。

**The One Primary Voice Rule.** 同一视图由当前主动作使用饱和操作蓝：文件分析生成报告、智能算税计算或生成分析报告、资料模块打开文件或阅读原文、账号表单登录、注册或重置密码；选择文件、移除、保存与导航保持次级层级。

**The State Means State Rule.** 绿、黄、红只表达成功、等待和错误，不把普通信息包装成风险警报。

## Typography

**Display Font:** Microsoft YaHei UI

**Body Font:** Microsoft YaHei UI

**Character:** 单一系统中文字体保证 Qt/Windows 环境中的字形稳定与高可读性。层级依靠字号、字重与留白建立，不使用装饰字体、全大写或人为增加字距。

### Hierarchy

- **Page Title**（700，`page-title`）：30px 页面模块名称，是主内容面的最高层级。
- **Product Title**（700，`product-title`）：22px 功能性产品名称，只出现在侧栏顶部。
- **File Title**（700，`file-title`）：18px 文件类型名称，帮助用户区分两个输入位。
- **Action / Body**（700 或 400，`action` / `body`）：15px 主按钮、模块导航、页面说明和文件名。
- **Status Title**（700，`status-title`）：14px 状态条结论。
- **Supporting / Caption**（400，`supporting` / `caption`）：13px 输入提示与次级按钮；12px 状态细节和侧栏说明。
- **Catalog Card / Field Group Title**（600，`catalog-card-title` / `field-group-title`）：16px 分类卡片标题与 14px 业务字段组标题；卡片项目数沿用 12px 辅助层级，卡片标题和字段标签允许换行。智能算税页面标题复用 30px 页面层级。

- **Brief Reading**（`reading-body` / `reading-chapter` / `reading-subsection`）：简报使用 12pt 正文、16.5pt 主章节与 13.5pt 子标题，沿用 Microsoft YaHei UI。正文块行高为 150%；正文、标题字号及段落上下间距共同随阅读缩放变化。此层级目前只接入财务分析简报，阅读密度待用户试读。

**The Functional Name Rule.** 正式品牌未确定前，“财税分析工具”始终按功能性标题处理，不将其扩张为品牌标识或营销口号。

## Layout

应用采用横向双区结构：左侧导航固定为 248px，右侧是单一白色工作面，覆盖文件分析、智能算税分类与详情、财税文库及合同下载。窗口默认 1360×860，最小尺寸 1120×720；高度不足以容纳完整流程时仅工作面出现纵向滚动，侧栏和横向结构保持稳定。侧栏内边距为左右 18px、上 26px、下 22px，文件分析面内边距为左右 48px、上 38px、下 36px。

标题、说明、分析参数、三步流程、文件区、状态条和右对齐主动作自上而下形成唯一阅读路径。分析参数使用单行四列紧凑布局，默认展开；两个文件卡片使用等宽双列网格，列间距 22px，单卡最小高度 240px；状态条最小高度 76px，主按钮最小尺寸 168×46px。页面大间距使用 `section`、`grid`、`card` 与 `page` 节奏，控件内部使用 `compact`、`control` 与 `content` 节奏。

智能算税目录内边距为左右 32px、上 28px、下 30px，标题与固定宽 260px 的搜索框同排；下方状态说明与卡片网格之间使用 18px 垂直节奏。卡片网格间距 14px，每卡固定高 94px、最小宽 170px。网格可用宽度达到 860px 时四列，否则三列；实际窗口 1360×860 为四列六行，1120×720 为三列八行并纵向滚动。筛选后保留原顺序并连续排布。详情内边距为左右 36px、上 30px、下 28px，顶部同排提供“全部分类”、分类名称和金额单位，下一行显示本类场景页签。

详情以业务字段组作为表单单元：组间距 20px，组内横向间距 20px、纵向间距 14px，标签与控件间距 6px。14 个紧凑测算使用输入与结果 5:6 的左右布局，字段单列；12 个比较、19 个专题、5 个行表及 2 个时间类场景使用全宽上下布局，字段按各组配置排为一至三列。表格在对应参数下占满输入面，计算与重置动作跟随表单；参数由普通容器原生布局，随外层页面统一滚动。

资料工作区内边距为左右 32px、上 28px、下 24px，主布局间距 16px。标题、说明、带明确标签的搜索行及计数依次排列，下方由可拖动的横向分隔器组织分类树与资料列表；分类树宽度限制为 165–310px，初始分配 215px，分隔柄宽 14px，两区均不可折叠。资料名称列占剩余宽度，格式／状态列固定 72px；列表最小高 220px，行高提示 38px。树与列表分别原生滚动，说明及动作位于列表下方。说明允许多行并获得所需最小高度；无预览时不保留缩略图占位。

账号页外边距为左右 48px、上 36px、下 32px，纵向间距 20px。标题、说明和状态先行，下面的表单／会话内容左对齐且最大宽度 660px；表单内边距为左右 20px、上下 24px，字段间距 16px。已登录时改为账号摘要、设备列表和次级动作，列表高限制为 120–200px、设备项高提示 36px。账号页沿用原生可伸缩 `QScrollArea`；当前手机号版已有 1120×720 与 1360×860 的真实 Qt 截图，视觉复核仍待完成；不新增移动端断点。

分析简报以正文作为主要纵向滚动区，页面左右留白 32px、上下 18px，纵向间距 12px；阅读工具和底部导出区独立排列。正文控件在宽工作区以约 840px 为限居中，窄区随可用宽度伸展；这不是文本视口宽度，内部仍包含 4px 控件内边距与 18px 文档边距。六个章节入口保持一组，工具总宽度不足时将返回阅读位置、查找和字号工具移至第二行；查找输入与状态另占一组，阅读区最小高 160px。长项目名及来源文字按词边界或必要时按字符换行。外层布局仅由当前页参与尺寸计算。导出区内边距为左右 18px、上下 12px，行间距 8px：标题与次级文件动作同排，类型／格式与生成主动作同排，主题和状态各占一行。原生视觉复核与几何边界统一见[联合复核记录](docs/financial-visual-review-20260920.md)；几何检查不替代原生视觉验收。

**The Direct Path Rule.** 文件分析服务“选模块—填本轮参数—补文件—看校验—生成报告”，不得插入企业选择；最近一次成功分析以独立旧结果区呈现，不混入本轮待提交参数。智能算税使用“选分类—选本类场景—填参数—测算—查看及保存结果”，不要求无关的文件上传。

## Elevation & Depth

当前系统不使用阴影。深度完全由 `app-ground`、`sidebar-surface`、`surface` 的色面差和 1px 结构边框建立；文件卡片悬停或就绪时只改变边框与浅色背景。文件分析状态条和生成主按钮在状态切换时使用 180ms、OutCubic 的透明度淡入，动画只说明状态变化，不模拟浮起。

智能算税目录用白色工作面与浅灰卡片的细微色差、1px 边框建立层级；卡片悬停、按下仅换底色，焦点使用 2px 蓝色描边。分类、场景与返回直接切换，不加入入场动画或阴影。

账号页、原生页签和设备列表直接更新状态；本轮账号功能没有新增动画、阴影、图标或栅格资产。

**The Flat-by-Default Rule.** 静态界面保持平面；交互反馈通过颜色、边框和短暂透明度变化完成，不添加投影或悬浮层级。

## Shapes

形状语言是轻度圆角而非胶囊化。文件卡片使用 12px 圆角，状态条 9px，导航项 8px，主次按钮与文件名容器 7px，小型工具按钮 5px。所有区域仍保持明确的矩形边界和紧凑对齐，圆角只用于降低视觉硬度。

智能算税目录卡片复用 8px 圆角，搜索框使用 7px 圆角；“全部分类”返回按钮与输入字段复用 5px 的紧凑矩形控件。场景页签使用矩形轮廓和底部选中线。

资料分类树与文件列表采用 6px 圆角，搜索框沿用 5px 紧凑控件；场景资料文字按钮采用 4px 圆角透明底，仅在悬停或焦点时显示浅蓝反馈。

**The No-Pill Rule.** 不使用全圆角胶囊按钮、标签或导航；操作控件必须保持 Windows 桌面工具的矩形轮廓。

## Components

### Buttons

- **Primary:** 白字操作蓝，15px/700，7px 圆角，10px 22px 内边距；最小 168×46px。悬停和按下逐级加深，键盘焦点使用深蓝 2px 边框并补偿内边距。
- **Disabled:** 校验未通过时使用灰色面与灰字，不响应生成动作。
- **Secondary:** 白底蓝字细蓝边框，13px/600，7px 圆角，7px 16px 内边距；最小高 38px、最小宽 112px。悬停转为浅蓝底，焦点使用 2px 蓝边框。
- **Library secondary disabled:** 资料未选中、缺失或正文待接入时，“另存为…”使用资料禁用灰面、灰字与结构灰边框；不得继续显示可操作的蓝色状态。
- **Remove:** 透明小型文字工具按钮；只有悬停时使用浅红底与红字，避免平时制造危险感。

### Cards / Containers

- **File Slot:** 白色、1px 灰边、12px 圆角，内部边距 22px 24px，最小高度 240px。悬停略微转冷白并加深边框；已选文件使用浅蓝底与蓝灰边；格式错误使用浅红底和红边。
- **File Name:** 独立浅灰矩形，7px 圆角，12px 14px 内边距。已选择时回到白色并加深蓝灰边框；长文件名从中间省略，完整路径留在提示中。
- **Status Banner:** 9px 圆角、1px 状态边框、14px 18px 内边距，最小高度 76px。标题给出结论，细节说明缺少内容或下一步；信息、成功、警告、错误分别使用对应状态色组。

### Navigation

- **Module List:** 15px 中文、56px 项高，导航项左右 14px 内边距、8px 圆角。默认透明，悬停浅灰，选中使用浅蓝面、蓝色文字和 1px 浅蓝边；键盘焦点将边框强化为亮蓝。
- **Sidebar:** 固定 248px，顶部为功能性名称和一句用途说明，底部保留专业复核提示；启用账号客户端的构建在其下提供“我的”次级按钮。
- **Account selection:** 账号页显示时清除业务模块选中，并将账号按钮设为浅蓝选中态；进入已获准模块时取消账号按钮选中。未授权模块或当前授权失效返回账号页，导航与当前页面保持一致。

### Account and Devices

- **Forms:** 侧栏入口与页面标题均为“我的”。原生 `QTabWidget` 分为“登录 / 注册 / 重置密码”三个页签：登录只填手机号和密码，注册填手机号、设置密码和确认密码，重置填手机号、管理员提供的重置凭证、设置密码和确认密码。当前表单只有对应的“登录”“注册”或“重置密码”一个蓝色主动作；不显示本机名称输入，登录使用默认设备名“我的电脑”。输入框最小高 38px，白底、细灰边、5px 圆角；焦点为 2px 蓝边框并补偿内边距。字段保留可见标签及可访问名称，密码与重置凭证使用原生隐藏输入。
- **Registration and reset:** 手机号限定 11 位中国大陆号码。只有后台先开户、当前授权有效且尚未设置密码的手机号可首次注册；注册自行设置至少 12 位密码，无需激活凭证，不自动开通模块。成功后回到“登录”、带入手机号并聚焦密码。忘记密码时联系管理员取得一次性重置凭证，已有账号不能通过再次注册修改密码；当前没有短信验证码。
- **Account actions:** 账号主按钮复用 15px/700、7px 圆角及操作蓝，使用恒定 2px 边框；焦点边框为深色，禁用为灰底和说明灰文字。账号次级按钮为 13px、7px 圆角、8px 14px 内边距，焦点加粗蓝边框并补偿内边距；选中为浅蓝面，禁用为浅灰面和说明灰文字。它们不继承文件分析主按钮的最小宽度。
- **Status and entitlement:** 账号状态始终位于表单上方，使用信息浅蓝面、细边框、7px 圆角和 14px 文字；允许换行，错误与恢复办法在同一位置说明。成功登录后，状态给出后台返回的有效期（转为本地时间），下方摘要显示手机号与已开通模块；表单由会话内容替换。请求期间禁用相关动作；密码不一致时说明原因并将焦点移到确认密码。空重置凭证单独提示“请输入管理员提供的重置凭证。”，已由无截图功能回归验证。
- **Devices and confirmation:** “已登记设备（最多 4 台）”下方使用原生列表，当前设备追加“（本机）”，所选设备为浅蓝底蓝字；无选中项时禁用释放。释放其他设备先以原生确认框说明需要重新登录且本地文件不受影响，默认选择“否”；确认目标在打开对话框前固定，期间列表刷新不改变该目标。释放本机复用“退出并释放本机”的确认，提示先保存，并说明重新登录或切换账号需关闭后重新打开软件。
- **Recovery and local files:** “重新连接”和“打开本地文件…”保持次级层级；后者调用原生文件选择框和本机默认程序。页面底部说明财务文件与报告保存在本机，登录不上传或跨电脑同步文件。退出后保留本地文件入口，表单与重新连接禁用，等待重新启动。

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)，当前流程见[手机号注册记录](docs/phone-account-20260918.md)，原账号基础与运行边界见 [C 阶段记录](docs/desktop-account-phase-c-20260914.md)，视觉证据及轮次见[账号表面约定](.impeccable/surfaces/app-accountwidget-cpp.md)。本实现为 Windows Qt Widgets；Impeccable 平台枚举未覆盖 Windows Qt，HTML/CSS 组件片段只预览 QSS 外观，不代表网页实现，也不作为原生布局、页签或确认框的验证证据。

**Current review status · 2026-09-18:** 视觉证据为 `build/desktop-account-verification/17bdec5c1533/` 的登录、注册、重置与会话共 8 张 Qt 截图（两种窗口尺寸）及 42 PASS。finish review 判定仍为 `fix`：截图中的手机号占位文字对白底实测对比度 3.059:1，低于 4.5:1，尚未修改或完成视觉复核。两轮自动视觉检查已使用，追加轮次已请求但尚未获准；文档同步不代表界面验收通过。空重置凭证提示已修正，`build/desktop-account-verification/efb86c148770/` 的无截图功能回归为 43 PASS，未增加视觉轮次。

### Step Indicator

- **Structure:** 三个直径 30px 的编号节点与 2px 连接线组成“上传文件 / 数据校验 / 生成报告”。完成节点填充操作蓝，当前节点用蓝色描边，未到达节点使用白底与灰色线。
- **Behavior:** 进度只随文件、校验和生成状态前进；它不作为可点击导航。

**The File Convergence Rule.** 每个文件位必须有独立状态；只有当前模块的必需文件全部就绪且校验通过后，流程、状态条和主按钮才共同进入完成态，可选补充文件不得单独阻塞财务分析。

### Analysis Parameters

- **Structure:** “分析参数”位于页面说明与三步流程之间，包含行业、纳税人类型、企业规模和地区四项必填选择。展开时使用单行四列，避免形成企业档案式表单。
- **Disclosure:** 初始保持展开；四项完整后允许折叠，标题行始终显示中文参数摘要。缺项时保持展开并明确提示，不隐藏未完成的必填项。
- **Request scope:** 参数只属于本轮分析，与所选文件一同参与校验和生成。完成报告后首次修改文件会清空全部旧参数；若先修改某项参数，则只保留该次明确改动并清空其余未确认项，不沿用上一家企业的上下文。

**The Request Context Rule.** 分析参数是请求级上下文，不得演变为企业档案、企业切换器或隐式持久化配置。

### Report Appearance

财务报表分析完成后进入“分析简报”：顶部为标题、企业／期间、本轮参数和次级“返回首页 / 新分析”；白底正文按关键指标、财务分析、资产负债明细、收入利润明细、依据、税务分析六章连续阅读，底部为浅蓝灰导出区。指标展示单位、口径、来源和无法核准的原因；结论沿用原版摘要。导出标题与再次打开、打开所在文件夹或忙碌时的取消同排，类型／格式与“生成并打开”同排，主题单列一行，状态保持可见；次级动作沿用原生白底蓝边按钮。

财务首页在新分析表单上方显示本次运行的“最近一次成功分析”，以浅蓝灰底、细灰边框、14px 文字及可复制指标表区分旧结果与新输入，独立标注企业、期间、分析时间和参数。无历史结果明确显示空状态；新任务修改、失败或取消不替换旧结果。退出账号清空会话内容，已有文件保留。本功能原始实现与验证见[阶段记录](docs/recent-analysis-20260920.md)；结果页本次联合视觉复核以[2026-09-20 记录](docs/financial-visual-review-20260920.md)为准。

“报告类型”和“文件格式”并排，下方只显示当前财务／税务、HTML／PPTX 组合的主题。四类偏好独立保存；原版 PPT 配置启用后提供商业、暗黑、红色、绿色、白色五套模板及“彩色（混合）”，按页循环原配色。下拉框保留蓝色焦点与灰色线形 [SVG 箭头](app/icons/report-select-chevron.svg)，无新增栅格资产。

“生成并打开”为唯一蓝色主动作，交给默认浏览器或演示程序；成功后显示次级“再次打开报告”和“打开所在文件夹”，同一简报可继续导出。生成中显示“正在生成…”，锁定报告选择、主题、返回及文件动作，同时显示可操作的“取消本次导出”；状态说明持续可见。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，见[界面约定](.impeccable/surfaces/app-analysisresultwidget-cpp.md)及[2026-09-11 导出流程历史复核](.impeccable/review/analysis-result-20260911/finish-verdict.md)。本节约束桌面界面；输出报告的布局、图形和配色按[原版恢复计划](docs/original-report-restoration-plan.md)处理。

### Brief Reading

- **Scope:** 财务报表分析的阅读层保留既有结论、评分、条目、空项说明和原文转义，并接入关键指标、资产负债与收入利润明细及依据关联。智能算税与文库本轮未接入；后续按[已确认方案](docs/in-app-reading-plan-20260918.md)在首批试读后推进。
- **Typography and rhythm:** 字号使用 `reading-body`、`reading-chapter`、`reading-subsection`。段后 12px；主章节前后 26px／14px，子标题前后 20px／10px，首块取消顶部间距。150% 行高与逐段排版作用于显示文档；白底、深色正文和原有蓝色交互保留。只有一个收入利润分节时省去重复子标题，保留期间、独立单位、比较口径与表头。
- **Navigation and return:** 六个原生次级章节按钮依次为“关键指标 / 财务分析 / 资产负债明细 / 收入利润明细 / 依据 / 税务分析”。章节、结论依据及金额来源链接只跳转文档内部锚点，并转移正文焦点与键盘光标；不打开外部网址。跳转前保存最多 32 个阅读位置；“返回阅读位置”或阅读区内 Alt+左箭头恢复光标／选区、段落位置和横向位置，没有记录时禁用。
- **Find:** “查找正文”或阅读区内 Ctrl+F 打开带可见标签的查找行；普通文本查找，不执行正则。Enter／Shift+Enter 和“下一处／上一处”定位并循环，无匹配与循环均有说明。单个临时浅黄高亮不改正文，选中复制保留原文。缩放及查找行布局完成后重新显示当前匹配项；显式跳转或替换文档使延迟定位失效。Esc 关闭并清空查找，将焦点还给正文；阅读区外不拦截 Ctrl+F。
- **Zoom and continuity:** 按 10% 步进缩放至 80%–200%，百分比按钮恢复 100%，边界处禁用对应缩放按钮。无当前匹配项时缩放保存段落附近的位置；有匹配项时保持匹配文字可见。同一非空分析标识且 HTML 完全相同时不重建正文，保留阅读位置、查找与返回历史；标识或内容变化重置这些状态。只将字号偏好保存到本机，不持久化正文、公司标识或查询词。
- **Controls and export:** 阅读工具采用 14px 字号、4px 圆角、最小高 32px 的次级控件，保留悬停、按下、焦点与禁用反馈。显示排版、搜索高亮和字号偏好不回写业务结果或导出渲染器。

### Source Details and Basis

资产负债与收入利润明细复用三列文字表：项目名称、来源定义的比较列与当前列；金额只占后两列。项目名加粗，分组仅在改变时显示；原项目名与显示名不同时另列原文。下一行跨三列显示差额、变动率或不可计算原因，以及两列各自的来源。表格占正文宽度、单元格内边距 5px，长文本换行；不以截断来源或省略金额换取紧凑。期间、单位和比较口径放在表前，收入利润的累计比较保留其原始说明，不改写为同比或环比。

显示层直接呈现 Adapter 提供的值与状态：零值、缺失、无法核准和不可计算分别保留原说明；单位随各报表独立展示，不在界面把缺失补成零或自行换算。依据按结论／建议／指标逐项展示说明、期间与本轮参数、取数计算口径、可跳转金额及来源、现有行为依据和核准状态。未确认的来源关联与核准缺口明确显示；源码行为参考不充当已核准规则。

**The Source Context Rule.** 金额、单位、比较期间和来源作为一组呈现；阅读布局、查找与缩放不得改变值或核准状态。

[2026-09-18 首批阅读记录](docs/brief-reading-20260918.md)中的默认／1.25／1.5 QtTest 各 10 PASS 及历史两轮视觉检查保留为历史证据。2026-09-20 用户明确“批准追加两轮，统一复核 #23#25”，覆盖 #23–25 联合结果页；追加第 1 轮（累计第 3 轮）检查 13 张原生截图，结论为 `fix`。追加第 2 轮（累计第 4 轮）复核 13 张修正后原生截图，查找缩放定位、长文本换行及重复收入标题已解决，最终视觉结论仍为 `fix`：最小窗口资产负债明细的正文高度虽增加 44px 且外层滚动溢出已消除，首屏仍只到“流动资产”分组，未展示完整项目／金额行。当前正文高度不是可继承的验收标准；下一步拟合并期间／单位／比较口径的呈现并保留必要说明，先增加无需截图的首个金额行可见性断言，再在新增视觉授权后复核。两轮追加额度已用完。

修正后原生阅读测试在默认、1.25、1.5 配置各 13 PASS，真实 Adapter 合成夹具的 MainWindow 几何检查 13 项均无外层纵向或正文横向滚动溢出，查找匹配完全可见；这些检查不单独构成视觉通过，也未覆盖“首个金额行可见”的未决验收项。证据及范围以[联合复核记录](docs/financial-visual-review-20260920.md)为准。1.25／1.5 是 Qt 缩放因子，Windows 系统 DPI 仍为 96、原始 DPR 为 1；sidecar HTML 预览不能验证 Qt 原生排版。本结论不代表完整产品、安装包或 Windows 系统 125%／150% DPI 验收。账号页复核状态保持独立，用户阅读密度试用仍待完成。

### Smart Tax

第三个模块“智能算税”先显示分类目录，进入后按场景显示业务字段组、原版口径及本次结果。日期使用日历控件，工资批量／多人／减资使用可增删、命名和导入的行表，股权设计使用股东表；参数随外层页面滚动，结果宽表允许横向滚动。输入变化立即使旧结果失效，生成、打开及保存动作保持可访问。结果可保存离线 HTML 或 CSV 表格，原版静态说明与随包合同模板有独立入口。

- **Category card:** 整张卡片是原生 `QPushButton`；左侧为 24px 本地 Font Awesome 4 蓝色图标，右侧上方为可换行业务标题，下方为“n 个测算项目”。默认浅灰底与细灰边框，悬停和按下使用交互浅蓝色，焦点描边不改变几何。可访问名称包括分类名和项目数，说明与工具提示列出本类项目。
- **Scenario tabs:** 使用非等宽、单行 `QTabBar`，不省略页签文字；超过可用宽度时通过滚动箭头横向移动。单场景分类隐藏此行，多场景分类直接显示可选项。选中项使用浅蓝面、蓝字与 2px 操作蓝底线，键盘焦点强化为 2px 蓝边框。
- **Business fields:** `app/smarttax-presentation.json` 按 52 个场景分别记录标题、说明、字段组与布局模式，覆盖 345 个普通字段。采购按采购与销售条件组织，注销按余额性质分组，工资比较区分收入和扣除条件，退休与养老金突出日期和参保条件；多人、减资与股权场景将对应行表放在参数之后。条件变化时连同字段标签一起显示或隐藏，并重新排布当前组。
- **Field hints:** 原生文字编辑、选择及日期输入保留明确标签。文字输入空框提示用不透明 `text-muted` 绘制，输入法组合期间隐藏；空结果以两个自然段显示“尚无当前参数的计算结果。”与当前主动作说明。
- **Search:** 原生 `QLineEdit` 同时匹配分类名和项目名，去除查询首尾空白并忽略大小写；保留原生文字编辑、清除按钮及输入法行为。空框提示为“搜索业务或测算项目”，在 Qt 5.9 中以不透明 `text-muted` 绘制，输入法组合期间隐藏该提示。匹配时显示业务类数；只匹配子项时，点击卡片直接选中本类第一个匹配项目。
- **Empty state:** 隐藏网格并显示“没有找到对应业务，请换个关键词或清除搜索。”；搜索框与清除入口仍可操作，清除后恢复完整目录。
- **Keyboard and return:** Tab 按原生焦点链移动，目录方向键按可见网格前后或上下行移动，Enter／Space 打开卡片。场景页签方向键逐项切换并将选中项保持在可见行内。“全部分类”恢复当前卡片焦点；若该卡片被查询隐藏，则焦点回到搜索框。进入详情时聚焦可见的场景页签；单场景分类聚焦返回按钮，页面滚动到顶部。
- **Task continuity:** 返回目录保留搜索词；再进入当前同一项目保留本次输入和计算结果。选择其他项目会重建参数区并使旧结果失效；这不是各分类之间的独立草稿存储，也不承诺跨启动恢复。

当前目录按用户参考图从左到右、从上到下排列，24 类唯一覆盖 52 个已接入场景；映射源为 `app/smarttaxworkspace.cpp` 的 `categories`，仅组织入口，不改变税务计算或报告口径。

| 顺序 | 业务分类 | 项目数 | 顺序 | 业务分类 | 项目数 |
| --- | --- | ---: | --- | --- | ---: |
| 1 | 工资个税规划 | 13 | 13 | 居间费算税 | 1 |
| 2 | 退休年龄 / 养老金 | 2 | 14 | 开票加点测算 | 1 |
| 3 | 个人代开发票算税 | 5 | 15 | 税负率控制测算 | 2 |
| 4 | 劳务报酬算税（互联网） | 1 | 16 | 税负率倒算成本 | 2 |
| 5 | 个体户算税 | 5 | 17 | 开票缴税测算 | 3 |
| 6 | 个体 / 公司缴税对比 | 1 | 18 | 采购比价 | 1 |
| 7 | 合伙创业股权评估 | 1 | 19 | 借款利息算税 | 2 |
| 8 | 股权分红转让算税 | 2 | 20 | 建筑业挂靠算税 | 1 |
| 9 | 开公司类型选择 | 1 | 21 | 个人卖房算税 | 1 |
| 10 | 出资方式评估 | 1 | 22 | 房屋出租算税 | 1 |
| 11 | 企业减资算税 | 1 | 23 | 租车租金算税 | 1 |
| 12 | 企业注销算税 | 1 | 24 | 买车 / 卖车算税 | 2 |

业务图标来自工程已有 `:/historical/fontawesome4/fonts/fontawesome-webfont.ttf`，本界面没有新增栅格视觉资产。业务分类与逐场景布局见[适配记录](docs/smart-tax-adaptive-ui-20260909.md)及[方向约定](.impeccable/surfaces/app-smarttaxworkspace-cpp.md)。

### Resource Library

- **Category and search:** 原生分类树保持原版分类及计数；合同下载按资料组展开分类，文库直接列文章分类。可见分类名省去原编号前缀，完整分类留在工具提示。搜索明确标注“搜索资料”，在当前分类中匹配标题和分类名，去除首尾空白并忽略大小写；“查看全部”清空查询并恢复全部分类。
- **Document list:** 名称与格式／状态分列，长标题保留完整文字工具提示；格式／状态列保持 72px，名称列伸展。白色列表和浅灰分类面使用细边框，行选中为浅蓝底蓝字，键盘焦点显示蓝边框。列表字号沿用 `library-body`，分类与条目说明采用辅助字号，表头使用细节字号。
- **Selection detail:** 说明以可选择的纯文本展示完整标题、分类和原版注释，允许换行并为多行分配高度。仅有实际缩略图时显示 114×138px 预览框，图像保持宽高比；无选中项、无结果或没有预览时恢复紧凑的左对齐说明与动作。
- **Availability:** 未选中、文件缺失或正文待接入时，主动作和“另存为…”同时禁用。可用合同通过双击、回车或“打开文件”交给本机默认程序，“另存为…”调用原生保存对话框生成工作副本；打不开时在说明区给出检查文档软件或保存副本的下一步。
- **Articles and reader:** 正文缺失时，列表及动作如实显示待接入状态。可用 HTML 进入带返回按钮、21px 半粗标题和本地阅读区域的正文页；PDF 通过本机阅读器打开。实际资料覆盖和交付验证统一见[正文复核记录](docs/article-batch-audit-20260910.md)。
- **Recovery:** 无搜索结果时保留搜索与“查看全部”，计数位置提示缩短关键词或查看全部。资料目录不可读或文件缺失时说明重新复制完整资料包；状态文案保持可见，不以缩略图或空白区域替代。

### Contextual Material Links

智能算税在参数表单前用“本场景资料”组织两列次级文字链接：具体文档显示真实标题及原生文件图标，相关分类以“浏览”加分类名呈现。透明底蓝字，悬停浅蓝底并加下划线，键盘焦点显示 1px 蓝边框；缺失文档链接使用灰色禁用态。没有关联资料时隐藏整组。

具体文件调用本机默认程序打开；分类链接进入合同下载并选中对应原版分类。模块切换保留原智能算税工作区，因此返回后当前输入与计算结果继续保留；不同场景及跨启动行为仍遵守智能算税的现有边界。资料工作区和关联路径见[方向约定](.impeccable/surfaces/app-libraryworkspace-cpp.md)，样式以 `app/styles.qss` 和原生 Qt 控件为准。

**The Resource Availability Rule.** 资料标题、缩略图和压缩包的存在不等于正文可读；可用状态决定打开、阅读与保存动作，未接入正文必须给出明确说明。

## Do's and Don'ts


### Do:

- **Do** 保持财务报表分析、进销项发票分析、智能算税、财税文库和合同下载五个模块在左侧导航中直接可见；各模块使用适合其任务的工作区。
- **Do** 让每个文件位明确显示类型、格式要求、文件名、当前状态、选择/重选和移除动作。
- **Do** 使用状态条解释按钮为何可用或不可用，并在生成中、成功和失败时更新同一位置。
- **Do** 在参数未完整时保持参数区展开，并让“生成报告”继续禁用。
- **Do** 保持风险文案为需要专业复核的提示，不把界面颜色当作违法结论。
- **Do** 保留键盘焦点、可访问名称、工具提示和长文件名中部省略行为。
- **Do** 让智能算税入口融入白色工作面，以一行页签显示本类场景，并按业务含义组织字段和宽表。
- **Do** 让资料名称占列表主要宽度，完整显示多行状态说明，并使打开与保存的视觉状态符合实际可用性。
- **Do** 让账号页与业务模块保持单一当前导航状态，并在设备释放、退出和重新登录前说明实际后果与下一步。

### Don't:

- **Don't** 增加企业档案、企业切换或企业选择流程；当前产品由用户直接上传文件生成报告。
- **Don't** 把主界面改造成 KPI 看板、图表墙、营销页或报告结果页。
- **Don't** 在同一视图增加第二个饱和主按钮，或让“选择文件”与“生成报告”等权。
- **Don't** 使用渐变、玻璃拟态、霓虹、3D、装饰插画、照片或大量投影。
- **Don't** 虚构正式产品名、Logo、企业名称、客户案例、效果数据或商业承诺。
