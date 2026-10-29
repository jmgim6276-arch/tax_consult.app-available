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
  u2-brand-header: "#164B82"
  u2-brand-ground: "#EDF4FB"
  u2-brand-selected: "#DDEBFA"
  u2-brand-primary: "#1768B3"
  u2-brand-clear: "#EEF5FC"
  u2-brand-result: "#103D6B"
  u2-brand-result-empty: "#F7FBFF"
  u2-brand-result-empty-border: "#C7D9EE"
  u2-brand-text: "#163A5F"
  u2-brand-border: "#C7D9EE"
  u2-brand-result-text: "#F7FBFF"
  u2-brand-result-formula: "#A8D7FF"
  u2-brand-result-highlight: "#8EC9FF"
  financial-ink: "#174A7A"
  financial-theme-border: "#129AFF"
  financial-theme-label: "#8D1525"
  financial-fine-border: "#DDDDDD"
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
  financial-metric-value:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "28px"
    fontWeight: 700
  financial-metric-label:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "14px"
    fontWeight: 400
  financial-identity:
    fontFamily: "Microsoft YaHei UI"
    fontSize: "13px"
    fontWeight: 600
rounded:
  financial-theme: "2px"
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
  financial-theme-tile:
    backgroundColor: "{colors.surface}"
    textColor: "{colors.financial-theme-label}"
    rounded: "{rounded.financial-theme}"
    padding: "3px"
  financial-theme-tile-selected:
    backgroundColor: "#EEF7FF"
    textColor: "{colors.financial-theme-label}"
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

这套界面把财税文件分析呈现为一条清楚、可核对的操作路径：选择分析模块，导入当前模块的必需文件，查看校验与真实数据，再主动分析或导出报告。它采用财税从业者熟悉的 Windows 企业软件语法，不引入企业档案或企业切换流程。财税体检的指标总览与结果选择页按用户确认的参考图实现，是有边界的模块例外，不改变其他工作区的视觉契约。

整体气质专业、清晰。既有壳与其他模块保留浅灰应用底、白色内容面、深色中文和克制操作蓝；成功、警告、错误仍使用独立状态面。财税体检在白底上保留参考图的明亮波浪、环形与青绿利润示意，以加深的文字、青绿底和导出按钮保证正常文字至少 4.5:1 对比度；这些装饰色不表示税务风险等级。正式产品名称和品牌资产尚未确定，当前界面只使用功能性名称，不制造 Logo 或品牌主张。

当前智能算税首页按用户确认的原始录屏保留四列白色卡片及顺序，主框架、首页和开票加点／年薪规划样板采用用户选择的 B「稳重品牌蓝」。两张样板保留单列输入和下方结果区；U3 通用场景采用紧凑行式输入与独立结果区，逐页录屏外观仍待验。财税体检当前使用导入后指标总览与直接进入的完整结果页；旧四阶段记录仅作历史证据。票据处理保留四页签并明确三个缺业务接口的页签。各模块共用侧栏，输入结构服从各自业务；当前范围以 `docs/ui-redesign/U3_LEDGER.md` 和 `U4_LEDGER.md` 为准。

财税文库与合同下载延续现有白灰蓝工作区，用原版分类树、资料名称列表及原生文件动作组织查阅。真实文件名称与可用状态优先于格式信息；原版文档缩略图只在实际存在时显示。场景内的资料链接保持次级层级，供用户在填写参数时直接打开模板或进入相关分类。

账号入口延续同一白灰蓝操作面，以带标签的原生表单完成手机号注册、登录和密码重置，以状态说明、模块摘要和设备列表交代可用范围。账号与业务模块共用一个当前导航位置；账号页不增加独立视觉主题、动效或素材。

**The Financial Reference Scope Rule.** `.impeccable/surfaces/financial-review-20261010.md` 是财税体检的权威局部覆盖：该模块按已确认参考图使用指标卡、波浪、环形、利润示意、全宽正文与双导出动作，不受旧反看板或禁渐变条款误禁；此例外不推广到票据、智能算税、账号、资料或整个应用壳。

**Key Characteristics:**

- 固定侧栏与单一主内容面，模块选择和文件任务始终分离。
- 财税体检一次导入同期间报表，校验后立即显示八项源数据指标；其他文件工作区保留独立文件位及其缺失、就绪、错误与移除状态。
- 财税体检首页仅以“出具财税分析报告”进入结果，不自动导出；结果页分别以绿色财务与橙色税务按钮导出。票据和智能算税保留各自原主动作。
- 以浅色面、细边框和状态色表达层级，不依赖装饰性阴影。
- 中文文案直接说明输入要求、当前状态与下一步。
- 智能算税以 24 类有序业务卡片组织 54 个真实场景；U2 两张样板按录屏展示，U3 通用页已迁至行式字段但仍需逐页对照。
- 七项语义在固定侧栏直接可见；资料列表区分可打开文件与待接入正文，动作状态与实际可用性一致。
- 账号版在侧栏底部提供“我的”；当前账号页与业务模块只有一处选中，状态与动作说明登录、授权及设备使用边界。

## Colors

既有模块以浅灰与白色为底，深灰文字承载内容，标准操作蓝连接导航、流程与主动作；财税体检参考图配色是限定在该模块的补充，不替换既有配色系统。

### Primary

- **操作蓝**（`primary-blue`）：用于“生成报告”、已完成流程线和关键进度节点。
- **深操作蓝**（`primary-blue-hover`、`primary-blue-pressed`）：只用于主按钮的悬停与按下反馈。
- **次级操作蓝**（`secondary-blue`、`focus-blue`）：用于文件选择按钮、键盘焦点与次级交互边框。

### Secondary

- **选择浅蓝**（`selection-blue`、`selection-border`）：用于当前模块和已选文件的安静强调。
- **交互浅蓝**（`interaction-hover`、`interaction-pressed`）：用于分类卡片与次级操作的悬停和按下；卡片、搜索与场景页签复用 `focus-blue` 焦点边框。
- **业务图标蓝**（`catalog-icon-blue`）：统一承载分类图标，不表示风险等级。
- **财税深蓝与主题蓝边**（`financial-ink`、`financial-theme-border`）：深蓝用于企业／期间文字和主题焦点，亮蓝用于主题组边框及选中描边；参考图中的波浪与环形保留明亮色相，数值文字使用同色相的加深版本。
- **财税主题标签**（`financial-theme-label`）：六个真实缩略图下的深红标签，不作为风险或错误标识。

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
- **财税细灰边**（`financial-fine-border`）：指标卡与主题缩略图边界及比率环底色，保留白色原生工作面。
- **目录浅灰**（`catalog-card-surface`）：用于白色工作面上的业务卡片，卡片通过细边框与页面区分。
- **目录文字**（`catalog-card-title`、`catalog-card-count`）：分别承载卡片标题与项目数；搜索占位提示复用不透明的 `text-muted`。
- **资料边界与禁用灰**（`library-border`、`library-disabled-surface`、`library-disabled-text`）：用于资料分类／阅读区域的细边框及不可用的次级保存动作；场景资料链接也复用禁用文字色。

**The One Primary Voice Rule.** 既有模块保留单一强主动作与次级文件、移除、保存及导航层级；财税体检首页只有“出具财税分析报告”作为结果入口，结果页按用户参考保留绿色财务／橙色税务两个独立导出动作，不另加旧简报入口。

**The State Means State Rule.** 状态条的绿、黄、红仍分别表达成功、等待和错误；财税体检的指标装饰、红色返回、绿色财务／橙色税务导出与报告主题是功能配色，不表示风险等级，不把普通信息包装成风险警报。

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

- **Brief Reading**（`reading-body` / `reading-chapter` / `reading-subsection`）：简报使用 12pt 正文、16.5pt 主章节与 13.5pt 子标题，沿用 Microsoft YaHei UI。正文块行高为 150%；正文、标题字号及段落上下间距共同随阅读缩放变化。此阅读层保留于财税体检完整正文，实际布局与局部样式以结果页实现为准，不扩展其他模块。
- **Financial Metrics / Identity**（`financial-metric-value` / `financial-metric-label` / `financial-identity`）：28px 粗体数值、14px 标签和 13px 半粗企业／期间信息；同一指标的金额或百分数与单位一起呈现，缺失值显示“—”。

**The Functional Name Rule.** 正式品牌未确定前，“财税分析工具”始终按功能性标题处理，不将其扩张为品牌标识或营销口号。

## Layout

应用采用横向双区结构：左侧导航固定为 248px，右侧是单一白色工作面，覆盖文件分析、智能算税分类与详情、财税文库及合同下载。当前 `app/mainwindow.cpp` 启动与最小窗口均为 1248×828，财税体检也覆盖 1360×860；旧记录中的 1120×720／1360×860 默认壳尺寸保留为历史，不再作为当前主窗约束。高度不足以容纳完整流程时仅工作面出现纵向滚动，侧栏和横向结构保持稳定。侧栏内边距为左右 18px、上 26px、下 22px，文件分析面内边距为左右 48px、上 38px、下 36px。

U7 框架及视口证据见[U7 布局记录](docs/ui-redesign/U7_LAYOUT_EVIDENCE.md)。年薪页 2026-10-10 的五行输入、必选配置、蓝白同屏和上移动画以[年薪台账](docs/ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)为准，不沿用早期的 1120×720 最小尺寸与滚动合同。

以下双文件位与三步流程描述保留为既有工作区样式，不是当前财税体检布局。财税体检按导入行、企业／期间／隐私行、4×2 指标、四组预设参数、状态与单一居中入口排列；结果正文独立滚动，模式、六缩略图与导出控制固定在下方。

既有工作区的标题、说明、分析参数、三步流程、文件区、状态条和右对齐主动作自上而下形成阅读路径。分析参数使用单行四列紧凑布局，默认展开；两个文件卡片使用等宽双列网格，列间距 22px，单卡最小高度 240px；状态条最小高度 76px，主按钮最小尺寸 168×46px。页面大间距使用 `section`、`grid`、`card` 与 `page` 节奏，控件内部使用 `compact`、`control` 与 `content` 节奏。

智能算税目录内边距为左右 32px、上 28px、下 30px，标题与固定宽 260px 的搜索框同排；下方状态说明与卡片网格之间使用 18px 垂直节奏。卡片网格间距 14px，每卡固定高 94px、最小宽 170px。网格可用宽度达到 860px 时四列，否则三列；实际窗口 1360×860 为四列六行，1120×720 为三列八行并纵向滚动。筛选后保留原顺序并连续排布。详情内边距为左右 36px、上 30px、下 28px，顶部同排提供“全部分类”、分类名称和金额单位，下一行显示本类场景页签。

详情以业务字段组作为表单单元：组间距 20px，组内横向间距 20px、纵向间距 14px，标签与控件间距 6px。14 个紧凑测算使用输入与结果 5:6 的左右布局，字段单列；12 个比较、19 个专题、5 个行表及 2 个时间类场景使用全宽上下布局，字段按各组配置排为一至三列。表格在对应参数下占满输入面，计算与重置动作跟随表单；参数由普通容器原生布局，随外层页面统一滚动。

资料工作区内边距为左右 32px、上 28px、下 24px，主布局间距 16px。标题、说明、带明确标签的搜索行及计数依次排列，下方由可拖动的横向分隔器组织分类树与资料列表；分类树宽度限制为 165–310px，初始分配 215px，分隔柄宽 14px，两区均不可折叠。资料名称列占剩余宽度，格式／状态列固定 72px；列表最小高 220px，行高提示 38px。树与列表分别原生滚动，说明及动作位于列表下方。说明允许多行并获得所需最小高度；无预览时不保留缩略图占位。

账号页外边距为左右 48px、上 36px、下 32px，纵向间距 20px。标题、说明和状态先行，下面的表单／会话内容左对齐且最大宽度 660px；表单内边距为左右 20px、上下 24px，字段间距 16px。已登录时改为账号摘要、设备列表和次级动作，列表高限制为 120–200px、设备项高提示 36px。账号页沿用原生可伸缩 `QScrollArea`；当前手机号版已有 1120×720 与 1360×860 的真实 Qt 截图，视觉复核仍待完成；不新增移动端断点。

财税体检结果以完整正文作为主要纵向滚动区，阅读工具和底部模式／主题／导出区独立排列。该实例明确设置 `ReadingView.fullWidth=true`，正文使用当前可用宽度，不再居中限制为 840px；共享 ReadingView 未启用此属性时仍保留约 840px 默认。工具不足时换行，查找与字号功能保留；只有活动页面参与外层尺寸计算，隐藏上传页不撑大结果页。当前 1248×828、1360×860 的功能几何证据与六项视觉修复结论见财税局部契约，不等于逐像素参考图等价、全部 DPI 或完整产品验收。

**The Direct Path Rule.** 财税体检使用“导入—校验并显示源指标—核对预设参数—出具财税分析报告—读全文—按需导出”，不自动导出、不保留旧简报按钮、不插入企业选择；票据维持原文件与整包输出流程。智能算税使用“选分类—选本类场景—填参数—测算—查看及保存结果”，不要求无关的文件上传。

## Elevation & Depth

当前系统不使用阴影。深度完全由 `app-ground`、`sidebar-surface`、`surface` 的色面差和 1px 结构边框建立；文件卡片悬停或就绪时只改变边框与浅色背景。文件分析状态条和生成主按钮在状态切换时使用 180ms、OutCubic 的透明度淡入，动画只说明状态变化，不模拟浮起。

智能算税目录用白色工作面与浅灰卡片的细微色差、1px 边框建立层级；卡片悬停、按下仅换底色，焦点使用 2px 蓝色描边。分类、场景与返回直接切换，不加入入场动画或阴影。

账号页、原生页签和设备列表直接更新状态；本轮账号功能没有新增动画、阴影、图标或栅格资产。

财税体检的四张金额卡使用原生绘制的波浪与透明渐变，三个比率环使用灰底与彩色弧，利润卡使用青绿底白色示意；数值、波浪与弧在导入校验后以 1400ms OutCubic 动画出现。利润柱形／箭头是有工具提示的装饰示意，不是历史序列或增长证明。调整参数不清除解析预览、不重启动画；换文件清除旧数据并恢复默认参数。

**The Flat-by-Default Rule.** 静态界面保持平面；既有模块通过颜色、边框和短暂透明度反馈状态，财税体检按参考使用限定的波浪渐变与数值／环动画，不添加投影或悬浮层级。

## Shapes

形状语言是轻度圆角而非胶囊化。文件卡片使用 12px 圆角，状态条 9px，导航项 8px，主次按钮与文件名容器 7px，小型工具按钮 5px。所有区域仍保持明确的矩形边界和紧凑对齐，圆角只用于降低视觉硬度。

智能算税目录卡片复用 8px 圆角，搜索框使用 7px 圆角；“全部分类”返回按钮与输入字段复用 5px 的紧凑矩形控件。场景页签使用矩形轮廓和底部选中线。

资料分类树与文件列表采用 6px 圆角，搜索框沿用 5px 紧凑控件；场景资料文字按钮采用 4px 圆角透明底，仅在悬停或焦点时显示浅蓝反馈。

财税体检指标卡沿用轻圆角（6px），真实主题缩略图采用小圆角（`financial-theme`）；红色“返回”按参考使用圆润轮廓（15px），不推广到其他导航。

**The No-Pill Rule.** 既有模块操作控件保持 Windows 桌面工具的矩形轮廓；财税体检参考图的红色圆润返回按钮是明确的局部例外，不据此新增全局胶囊导航。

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

### Startup Appearance

按用户指定，启动画面为 480×300 逻辑像素的纯操作蓝色块，白色 Microsoft YaHei UI 文字依次呈现“财税分析工具”“风险分析与智能算税”和底部当前加载阶段。标题使用 28pt 粗体、副标题 13pt、状态 10pt；按设备像素比绘制，100% 与 200% 保持相同逻辑布局。最短显示目标为 1.5 秒，初始化计入该时间，并为主窗口曝光留出余量；整体体验目标为 1.5–2 秒，硬件负载或初始化较慢时可延长，不能提前关闭到空窗，也不能宣称严格两秒内关闭。

运行时窗口图标复用现有 FontAwesome 4 柱状图字形（f080），白图形置于蓝色圆底，提供 32px 和 64px 像素图；字体加载失败时使用“财税”文字。该图标仅识别程序，不建立新 Logo。第 2/2 轮视觉复核为 `ship`，范围仅为启动画面、原生标题栏和大小 HICON；不包含 Explorer 中 EXE 资源图标的验收。另行无截图功能测量已通过：本机两种缩放的启动画面 Hide 为 1813ms／1666ms；该结果不代表所有硬件的时长保证，主窗口 Show 与启动画面 Hide 仍须分别记录。证据与边界见[表面约定](.impeccable/surfaces/app-startupappearance-h.md)。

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

本节保留既有三步文件工作区样式；财税体检虽保留内部阶段状态，当前首页不显示旧阶段条。

- **Structure:** 三个直径 30px 的编号节点与 2px 连接线组成“上传文件 / 数据校验 / 生成报告”。完成节点填充操作蓝，当前节点用蓝色描边，未到达节点使用白底与灰色线。
- **Behavior:** 进度只随文件、校验和生成状态前进；它不作为可点击导航。

**The File Convergence Rule.** 每个文件位必须有独立状态；只有当前模块的必需文件全部就绪且校验通过后，流程、状态条和主按钮才共同进入完成态，可选补充文件不得单独阻塞财务分析。

### Analysis Parameters

- **Financial override:** 财税体检始终显示四组互斥单选，初始为软件／互联网、小规模纳税人、小微企业、县城／镇，并明确标注“预设分析参数，请核对”。这是默认值，不是自动企业分类；改参只使分析与导出失效，保留已校验源指标及动画状态。换企业文件恢复默认并清空旧数据。
- **Structure (other file workspaces):** “分析参数”位于页面说明与三步流程之间，包含行业、纳税人类型、企业规模和地区四项必填选择。展开时使用单行四列，避免形成企业档案式表单。
- **Disclosure (other file workspaces):** 初始保持展开；四项完整后允许折叠，标题行始终显示中文参数摘要。缺项时保持展开并明确提示，不隐藏未完成的必填项。
- **Request scope (other file workspaces):** 参数只属于本轮分析，与所选文件一同参与校验和生成。完成报告后首次修改文件会清空全部旧参数；若先修改某项参数，则只保留该次明确改动并清空其余未确认项，不沿用上一家企业的上下文。

**The Request Context Rule.** 分析参数是请求级上下文，不得演变为企业档案、企业切换器或隐式持久化配置。

### Report Appearance

当前财税体检遵守 [2026-10-10 局部契约](.impeccable/surfaces/financial-review-20261010.md)，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)。首页“出具财税分析报告”直接分析并进入结果页，不自动生成 HTML/PPTX，不再先展开内联报告或显示旧简报按钮。

结果页顶部保留红色返回、企业／期间与默认勾选的公司名隐藏选项。上方全宽独立滚动区连续显示原版财务经营优势、风险与挑战、建议、综合分析及税务得分、结论、关注／优秀维度的完整叙述，非只列标题。下方固定图文／PPT 两种互斥模式、六个真实主题缩略图及绿色“生成财务状况分析报告”／橙色“生成税务风险评估报告”；每个按钮只导出对应报告，成功后调用默认程序打开并提供再次打开，生成中锁定选择与动作。

图文六项为活泼、暗黑科技、正式汇报、复古、简约与随机；PPT 六项为蓝色商务、暗黑科技、红色热烈、清凉薄爽、纯白简约与多彩绚丽。多彩绚丽是现有 commercial／dark／red／green／white 五模板按页循环混用，不是第六套原创模板；HTML 随机缩略图只代表一种可能结果。十二张现有匿名报告缩略图来源、哈希及既有渲染方法见 `app/assets/report-previews/provenance.json`；它们不承诺每份财务／税务报告的全部页面外观。

公司名隐藏默认勾选并同步首页与结果页，仅作用于显示／导出副本，原解析数据及分析快照不变。“分享该报告（尚未接入）”保持禁用，不承诺分享或上传。输入数值、计算规则、完整原叙述与原模板不因界面重设计而改写。

2026-09-11 简报导出与 2026-09-22 自动内联预览保留为[历史流程证据](docs/analysis-result-flow-20260911.md)及[历史预览证据](docs/inline-report-preview-20260922.md)，不再约束当前财税入口；票据整包输出／内联预览保持原状。输出报告的原版等价与兼容性仍按[原版恢复计划](docs/original-report-restoration-plan.md)及[分格式边界](docs/report-parity.md)记录，不继承界面复核结论。

### Brief Reading

当前财税体检直接进入完整结果阅读页；内联预览仅保留票据现役行为与下方历史证据。阅读工具仍复用共享 ReadingView，不改变其他模块默认宽度。

- **Scope:** 财税体检结果页连续显示完整原版财务／税务章节及各条详情、评分、空项说明与原文转义，不压缩为指标摘要。财税实例启用全宽属性；共享默认仍约 840px，智能算税与文库契约不变。
- **Typography and rhythm:** 字号使用 `reading-body`、`reading-chapter`、`reading-subsection`。段后 12px；主章节前后 26px／14px，子标题前后 20px／10px，首块取消顶部间距。150% 行高与逐段排版作用于显示文档；白底、深色正文和原有蓝色阅读工具保留，正文不新增动画或阴影；下方真实缩略图属于已记录来源的主题选择资产。
- **Navigation and find:** “财务分析 / 税务分析”以原生次级工具按钮跳转内部锚点并把焦点和键盘光标移至对应章节。“查找正文”或阅读区内 Ctrl+F 打开带可见标签的查找行；普通文本查找，不执行正则。Enter／Shift+Enter 和“下一处／上一处”定位并循环，无匹配与循环均有说明。只对当前匹配项使用临时浅黄高亮，选中复制仍保留原文。Esc 关闭并清空查找，将焦点还给正文；阅读区外不拦截 Ctrl+F。
- **Zoom and continuity:** 按 10% 步进缩放至 80%–200%，百分比按钮恢复 100%，边界处禁用对应缩放按钮。缩放保存段落附近的位置；同一非空分析标识且 HTML 完全相同时不重建正文，保留阅读位置和当前查找。标识或内容变化重置位置、查找与高亮。只将字号偏好保存到本机，不持久化正文、公司标识或查询词。
- **Controls and export:** 阅读工具采用 14px 字号、4px 圆角、最小高 32px 的次级控件，保留悬停、按下、焦点与禁用反馈。导出区使用当前图文／PPT 模式、六个缩略图和两个独立财务／税务按钮；显示排版、搜索高亮和字号偏好不回写业务结果或导出渲染器。

[2026-09-18 首批阅读记录](docs/brief-reading-20260918.md)及其各 10 PASS、两轮已用与追加未获答复状态保留为当时证据。当前 2026-10-10 财税参考重设计已使用原生两批捕获（2/2）：首轮 disposition 为 fix，共六项；第二轮 VERDICT disposition 为 ship，仅确认六项修复全部解决，不代表生产、完整产品或报告等价验收。父代理确认真实匿名工作簿控制器 3 PASS、阅读 10 PASS、源数据测试与四份真实财税 HTML/PPTX（含混合 PPT）导出通过，最终候选包及包内 EXE 健康检查／集成验证也已通过；本 documenter 只读取并记录，未重跑、未捕图、未渲染。Windows Qt 不适用 web detector，sidecar HTML/CSS 也不是原生渲染证据。

### Inline Report Preview

以下保留 2026-09-22 的已实现历史与证据；其中财务自动导出／全屏入口已由 2026-10-10 局部契约覆盖，票据现役内联预览及其导出链路不变。

按 2026-09-22 用户要求，生成后留在文件工作区，在状态横幅与生成按钮下方自动展开报告预览。`inlinePreview` 为白底、1px `#D6DCE3` 边框、9px 圆角；头部 `#F8F9FB`，内边距 10px 14px、底边 `#E2E6EB`。标题、全屏按钮、文字加箭头折叠按钮形成约 52px 标题栏。正文为 300–500px 高的独立滚动 QTextBrowser，上方说明图表限制并提供浏览器入口；主体以 200ms InOutCubic 调整 maximumHeight，连续切换可中断。

初始隐藏，HTML 读取成功自动展开；未找到或空文件清空旧文档并在工作区显示错误。同文件改参保留其余选择；换企业清空参数与旧预览。财务全屏进入既有简报／导出页，票据进入同一组件的文档模式。完整图表仍由浏览器呈现，不改变原报告字节。实现、测试与边界见[流程记录](docs/inline-report-preview-20260922.md)。

### Smart Tax

智能算税模块先显示 24 类目录，进入后按场景显示业务字段组、原版口径及本次结果。首页和 U2 两处样板沿用录屏结构：四列原图案卡片、两张样板的单列参数和下方结果，主框架与全部通用场景使用 B 蓝白色。清空按钮及原有状态保留。U3 通用场景把字段收成行式布局，结果位于输入下方；股东表增加同状态只读预览。未计算、错误和失效显示白底浅蓝边框提示，实际成功结果才显示引擎内容。Qt 预览可映射旧报告配色，保存的引擎 HTML 不换色。日期、行表、股东表与文件流程仍走既有引擎契约；外层页面可滚动。逐页录屏视觉验收范围见 [U3 台账](docs/ui-redesign/U3_LEDGER.md)。年薪页是当前例外：空态保持白框但不绘制额外提示，主页只显示五行，社保配置必选且只读计算，扣除窗口可选并保留手填；完整主结果和链接同屏，上移动画为 240ms。细节与验证只在[年薪台账](docs/ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)维护。

- **Category card:** 整张卡片是原生 `QPushButton`；优先绘制原录屏卡片图案，缺失时使用本地 Font Awesome 4 图标回退。悬停和键盘焦点使用 B 蓝色描边。可访问名称包括分类名和项目数，说明与工具提示列出本类项目。
- **Scenario tabs:** 使用非等宽、单行 `QTabBar`，不省略页签文字；超过可用宽度时通过滚动箭头横向移动。单场景分类隐藏此行，多场景分类显示可选项。选中项使用 B 蓝底白字，键盘焦点保留可辨描边。
- **Business fields:** Qt 运行时核验 54 个场景；`app/smarttax-presentation.json` 记录各场景的标题、说明、字段组与布局模式，真实字段和选项见 `docs/ui-redesign/SCENARIOS.json`。采购按采购与销售条件组织，注销按余额性质分组，工资比较区分收入和扣除条件；多人、减资与股权场景将行表放在参数之后。条件变化时连同字段标签一起显示或隐藏，并重新排布当前组。
- **Field hints:** 原生文字编辑、选择及日期输入保留明确标签。文字输入空框提示由 Qt 控件绘制，输入法组合期间隐藏；空结果使用白底浅蓝边框提示，不填入假金额。
- **Search:** 主框架顶栏的原生 `QLineEdit` 检索算税分类和项目，工作区内的搜索控件保留接线但不重复显示；检索词去除首尾空白并忽略大小写。清除后恢复 24 类目录。此入口不宣称文库全文检索。
- **Empty state:** 检索无命中时不显示假业务卡片；清除顶栏查询后恢复完整目录。结果未计算时使用独立浅蓝边框提示。
- **Keyboard and return:** Tab 按原生焦点链移动，目录方向键按可见网格前后或上下行移动，Enter／Space 打开卡片。场景页签方向键逐项切换并将选中项保持在可见行内。“全部分类”恢复当前卡片焦点；若该卡片被查询隐藏，则焦点回到搜索框。进入详情时聚焦可见的场景页签；单场景分类聚焦返回按钮，页面滚动到顶部。
- **Task continuity:** 返回目录保留搜索词；再进入当前同一项目保留本次输入和计算结果。切换不同项目会使旧结果失效，但各场景字段、单位、记录与股东表在本次工作区会话内恢复；不持久化财务草稿，也不承诺跨启动恢复。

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

### Equity Transfer Dialog

“股权分红转让算税”卡片打开独立原生对话框，默认进入股权转让；另一个页签保留个人股东分红。对话框默认 940×760、最小 720×520，继承浅灰底、白色输入、细边框、蓝色主动作；输入区与结果区独立滚动，动作和返回按钮始终可达。

输入保留所得类型、个人／企业投资者身份、被投资主体与企业所得税口径，增加两列交易表单。价格与原始实缴投资均按本次转让部分填写；只将差额交给原模型，比例和双方关联关系用于复核记录。等宽输出字号固定 13px，沿用 StepPlainText 逐行输出、显示全部、清除与保存。修改任一交易信息使旧结果失效；关闭取消待回调与动画，权限失效清空交易信息和结果。详见[表面约定](.impeccable/surfaces/app-dialogs-qgqdlg-cpp.md)。

本机第 2/2 轮视觉复核结论为 `fix`：页签工作面和结果区已为白色，输入滚动表单仍呈暖灰，未达到既有浅灰／白色表面的约定。该差异是待修缺陷，不增加系统颜色 token，也不供其他对话框沿用。追加一轮已请求但尚未获用户批准；当前不能标记为外观验收完成。证据、剩余修复和下一次复核范围保存在上述表面约定中。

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

### Sidebar Module Icons

当前七项导航复用随程序嵌入的 FontAwesome 4 字体，保持 24×24 逻辑像素图标区域和原生列表文字垂直居中。图标颜色以 B 蓝白侧栏为准：智能算税 `#1768B3`，其余 `#91A8BF`；选中背景由 `styles.qss` 控制。下表记录现行字形：

| 模块 | FontAwesome 4 字形 |
| --- | --- |
| 智能算税 | calculator，`f1ec` |
| 财税体检 | heartbeat，`f21e` |
| 票据处理 | ticket，`f145` |
| 财税文库 | book，`f02d` |
| 合同下载 | star-o，`f006` |
| 报告中心 | file-text，`f15c` |
| 我的 | user，`f007` |

使用 1×、2×、3× 像素图支持高 DPI。窗口调色板切换到深色时，对相同色相使用 `QColor::lighter(150)` 并刷新图标；字体加载失败或未知模块使用标准文件图标。此局部适配不新增整款应用的深色主题开关，不改变模块 ID、顺序、标题、权限或资料加载。

### Report Center Word Export · 2026-10-26

报告中心的 Word 格式是既有操作面与蓝白阅读版式的局部扩展，具体契约见 [Word 表面约定](.impeccable/surfaces/report-center-word-20261026.md)。HTML 仍为默认格式；“报告格式”下拉框、可换行的 Word 说明和隐私控件位于既有“企业与报告外观”分组，状态与生成／取消／打开动作继续固定在滚动输入区外。两种格式复用同一表单与原生 Qt 控件，不把此扩展提升为全局布局或主题改版。

原生 DOCX 延续 `u2-brand-text` 深蓝标题、`text-strong` 正文、`u2-brand-ground` 淡蓝表头与 `u2-brand-border` 细线，使用 Microsoft YaHei、A4 和约 20mm 页边距。打印字号以 `app/reportwordwriter.cpp` 为准：正文 11pt，一级／二级标题 18pt／14pt，封面标题 34pt、企业名 20pt，表格 9.5pt；不直接套用 HTML 的 px 字号。正文、标题与表格采用可编辑的原生结构，标题使用多级编号，真实目录列至二级并从物理第 2 页开始；首次打开或改正文后更新整个目录。宽表改为横向并按列组展开，保留原行列定位和重复首列；实际图表嵌入等比例、字节不变的 PNG。密集财务／税务图块允许局部横向放置，以纸面标签、单位和数值可读为准；当前 writer 对此类图块采用 216 PPI 的放置尺度，其余图块为 300 PPI，不将源 PNG 内既有叠压、平截或低对比度冒称已修复。保留八章内容与顺序，商品周转仍不进入综合报告。

正文同时保留外层分析参数、章节状态与资料期间、notice 和全报告免责声明。仅去掉由原生标题编号替代的旧标题前缀及装饰步骤徽号；业务列表序号、短场景标记、财务值与附件坐标保留，并按语义与后文绑定。版权／免责声明随有效内容收拢，不通过删声明减少页数。范围组件的端点与行业范围以分隔符保持关系；原 HTML 已有的同级业务标题按批准边界保留，不趁本次导出改造源层级。

**2026-10-27 用户反馈修正。** 当前综合报告另按用户指定移除企业科目建议中的一条来源说明，以及股权章节的“本次分析参数与口径”面板；其余正文、外层分析参数与全报告声明继续保留。删除仅作用于报告中心 HTML／Word 综合副本，独立报告及财税解析、算法不变。精确目标与源码依据见 [Word 表面约定](.impeccable/surfaces/report-center-word-20261026.md)。

Word 评分环改为包含中心分数与满分说明的完整 PNG，修复此前只截 canvas 导致中心文字缺失的导出缺陷；六个详细评分条分别输出包含得分、权重和进度的 PNG，小标题仍是原生可编辑编号标题。原有配色与图形关系保留。财务指标改为原生“名称：数值，累计说明”段落，保留标签、单位和负号，并使同一段落的各行保持在一起；不再沿卡片子元素拆散阅读顺序。

附件现在由同次只读工作表模型直接生成原生可编辑表格，Word 采集前去掉附件 iframe，并将已冻结的原表块交给 writer；不嵌原文件，也不经附件 HTML 转写。保留工作表、原行号／列号、空白单元格和已取得的隐藏状态；宽表继续采用既有横向分组规则。原合并区域以可编辑说明保留，值仍在原起始单元格，其他坐标保留空白；未取得元数据时也保留明确说明。“原表”指原始行列数据，不仿制 Word 物理合并或 Excel 字体、版式。公式使用文件缓存值，未缓存时明确提示且不重算；HTML 附件不再展示“格式：…”代码，仍保留单元格数据及公式详情。

本轮 fresh finish review 为局部 `ship`，只覆盖评分环、六个评分条和财务指标：评审者完整核对用户三张反馈图与 `build/paired-six-capture/` 六张 HTML／WPS 配对图，结论见 `build/feedback-finish-review.md`。配对图来自同一冻结 HTML，WPS 图仅为三个原生摘录的物理第 3 页；不是全本分页或 Microsoft Word 打印证据。下列旧报告及包回执继续只绑定原检查点；本轮完整报告分页、标题与图形跨页关系、直接附件视觉和 Word 原生打印仍待独立核验，不能沿用旧 `ship` 或从六图外推。

原五图限定 `ship` 继续仅覆盖 `.impeccable/review/` 中 `word-format-1248.png`、`word-format-1360.png` 两张 Qt 格式控件视口，以及 `word-sample-wps-cover.png`、`word-sample-wps-toc.png`、`word-sample-wps-wide-table.png` 三张 WPS 小样原生 PDF 的物理第 1／2／4 页。UI 源未改；`build/word-layout-f1/small-parts-identity.json` 证明当前 writer 小样的全部 9 个解压 parts 与 style-binding 小样相同。此等同性延续原五图结论，不增加全本视觉批准。

全本证据分批保留：原 84 页完整审查为 `fix`，随后 93 页完整审查为 `fix` 且 F2／F3／F4 已解决；最终有限 Verdict Pass 为 `ship`，仅确认 F1a–d 及修复引入的回归，证据定位见 [交付证据索引](docs/evidence/report-center-word-delivery-20261027.json)，私有原评审为 `build/word-layout-f1/finish-review.md`。评审者逐张新读 35 页，其余 58 页以有序字符、几何、非文字对象和原图流在 0.01pt 精度的匹配复用前次已读记录；这不是全新独立阅读 93 页。F1e 同级 HTML H2 关系依明确协调 ACK 归为继承边界；F2／F3 保留旧 93 页 resolved，F4 在新第 31 页再次确认。结论绑定 runtime/source `f902d8d26faf234b36322cd6a3a2935a54b8e090` 对应的固定报告，不覆盖后续源码变更。

真实 Word NoPdf 核心为 88 页、WPS 原生 PDF 为 93 页；固定参考均为八章、36 表、29 图、目录物理第 2 页并保存重开通过。Word 本机许可仍阻塞原生 PDF，正式 Word 图为 0/3，普通打印与完整双软件打印兼容性未验。独立完整包已完成本机限定验证并获协调批准内部试用，桌面入口已建立；PR159 仍为 Draft，用户尚未验收 Word 成品，不构成合并或客户发布。文档检查点与 runtime/source 分开。实际对照源码、图像与包回执边界见 [最终 Word 设计归档](build/word-documenter-final.md)，旧 [五图归档](build/word-documenter.md)保留为历史。


### 2026-10-28 Word 语义分页修正与有限视觉结论

本轮仍为既有白纸／深蓝原生报告的普通 Read 延伸，沿用现有 world 与 token。`build/final93-finish-review.md` 的新完整93页 `fix` 记录保留，不恢复未落盘旧签发。源码将健康标签设为 lead-in 绑定解释，tax stat-card 非末段形成 keepNext 链，LI 数字与 P 说明同段并设 keepLines；`build/binding-word-full.log` 为17P／0F。

正式五节 `build/feedback03-verdict.md` 为有限 `ship`：F1／F2／F3均 resolved，无本批新增 material 回归。评审者逐张新看45张变化页，其余46页按 `build/feedback03-page-comparison.json` 的 matchingOldPage 复用旧93页视觉证据；匹配包括0.01pt精度的文字／字符几何、页尺寸、非文字对象与图流，页脚另核连续。不称本轮全新阅读91页。冻结身份见 `build/feedback03-capture/batch-pin.json` 与 page-index.json：source `f72945657a1a06806c8544af1fc1767641cd3e6e`，exact WPS DOCX `ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4`，PDF `95563fbbf8b18434caae2b98d6235abbee43f607456c22891d46e24896416273`。

Office回执分别位于 `build/feedback03-wps/result.json`、`build/feedback03-word/result.json`、`build/feedback03-wps-to-word/result.json`：WPS91页、34表、35图、目录物理第2页；trueWord raw88页、WPS副本转Word91页，均保存重开。NoPdf 不证明 Word 原生打印；有限结论不覆盖全部输入／主题、算法或法规审计。评分图、八章、原图、受限删除与附件坐标约束及继承源图边界保持。Runtime完整03仍绑定上述source，本轮最后文档提交不重建或改变runtime；不预填交付完成或未知文档SHA。本documenter未截图、渲染或读取客户文件，不修sidecar及Windows平台历史漂移。归档见 `build/binding-documenter-final.md`。
### 2026-10-29 候选05附件与保留边界（当前局部覆盖）

当前实现绑定 runtime/source `92cd5d289793cf71f933fad25a60fa8de04891bb`，沿用蓝白报告与原生可编辑表格，不新增设计系统。本节覆盖上述旧Word阶段的附件横向分组与格式下拉框描述；旧阶段视觉结论仍只绑定各自源码。当前界面采用[批量入口约定](.impeccable/surfaces/report-center-batch-20261028.md)中的两列与底部HTML／Word双按钮，普通正文宽表规则不因此改变。

原生附件表格保持整表列结构，不横拆列，以列宽分配及单元格换行承载宽表。财务原表保留读取范围内所有原格、空行、原始元数据及表头行；重复业务表头不替代原始行。父表头覆盖关系仅来自真实合并元数据，缺少证据时保留原多行表头，不猜填父级。发票沿用专用列映射，不以此承诺所有源列都展示。

标题、来源元数据与表头绑定首数据行；短空尾绑定末条有效数据，不通过删空行压缩页数。Word当前短尾绑定限最多8个空尾行且估算高度不超过2500 twips，不外推为所有长尾或高单元格均不分页。发票期间严格识别完整合法日期或时分秒合法的时间戳，不截断垃圾尾缀、不跨日换算；有无效日期时明确标注部分未识别。

受限删除必须区分章节：仅删除 `equity` 中整个 `smart-tax-context` 参数面板，以及 `closure` 的指定来源说明句。`closure` 的“本次分析参数与口径”面板保留，其余正文、外层参数及声明保留；旧审查若误判closure面板应删除，不构成系统规则。此约束只适用于综合副本，不推广至独立报告。

证据根为 `C:/Users/22865/Documents/paseo/artifacts/report-center-batch-20261028/candidate05`。`html-print-final/capture8/parent-review.json` 对实际Edge打印页1、2、83、84、99、100、120、121有限ship，覆盖封面期间、目录、发票整列、借贷父表头和财报元数据／续页；不是全124页或交互浏览器验收。WPS最终结论见同证据根的 `final-visual-review.md`：disposition为ship，仅覆盖已评分附件修复与期间显示。73张变化图全部实际阅读；其余82页按matchingOldPage追溯，其中22页来自候选04已读新图、60页来自候选01已读旧图，不能称155页全新阅读。155页页脚核对通过。R1在新143／145页确认标题、元数据、表头与首数据同页，R2在新149页确认空尾随末条有效合计收尾，均resolved。正文既有图内截字、拥挤、孤立编号与小标题分页仍为范围外限制，原空格占用空间保留，不宣称全本无缺陷、逐格视觉审计或Word与WPS分页一致。旧03结论只绑定旧源码。

## Do's and Don'ts

### Report Center · 2026-10-25（一阶段历史契约）

报告中心局部契约见[综合报告界面](.impeccable/surfaces/report-center-20261024.md)。保留原生 Qt、蓝白侧栏、中文字体与 1248×828／1360×860 窗口边界；页面依次呈现财报、进销项、参数、企业／主题／隐私、手工股权。输入区独立滚动，生成、取消与结果状态固定于底部。上传是本机文件选择，不上传服务器。

财报与补充财报复用文件位，进／销项保留独立文件位，支持只提供一侧。股权表明确 1–10 位、身份、比例合计及合伙企业 GP。默认隐藏公司名称。生成中可取消；改输入、撤权或权限到期使旧结果失效；期间确认默认取消。成功后自动打开唯一 HTML，失败显示保存位置或逐章原因。

HTML 封面、目录和章状态为综合层；六章保留原报告全文、图表和口径，以独立嵌入文档隔离同名样式／图表 ID，资源内嵌。窄视口目录换行，原报告固定宽图仍按原尺寸保留，不改内容来伪装响应式。一次四图额度已用完，原生两尺寸与 HTML 普通／窄视口各一张；复核结论和局限见[阶段证据](docs/report-center-integrated-html-20261025.md)。既有财税、账号等捕获预算和未验结论保持原记录。


**当前二阶段局部契约（2026-10-26）**见[二阶段综合报告](.impeccable/surfaces/report-center-phase2-20261026.md)及[阶段交付与证据](docs/report-center-phase2-20261026.md)。这是已批准蓝白视觉体系的正式阅读版式延伸；上面六章与四图记录仅描述一阶段历史。综合层采用白色 A4 封面、二级目录和八章编排，原生输入页继续既有操作布局。财务总结全块与完整税务评分前置，保留风险、建议、图表与原口径；原位置不重复正文。企业科目建议只改综合报告标题，商品周转退出综合编排。完整原文副本继续以独立 iframe 隔离主题、表格和图表 ID，固定宽图保留原尺寸与滚动。

综合层复用既有深蓝文字、链接蓝、灰字和细线色（分别对应 `u2-brand-text`、`u2-brand-primary`、`text-muted`、`u2-brand-border`），白纸与浅灰阅读背景沿用 `surface`、`app-ground`，正文沿用 `text-strong`，分隔线沿用 `border`；不提升为全局主题改版。字体为 Microsoft YaHei UI／Microsoft YaHei／sans-serif，正文 15px／1.75；封面标题 48px、企业名 26px，目录标题 32px，章节标题 26px。宽度不超过 700px 时，封面标题 34px、企业名 22px、章节标题 23px；这只约束综合层，不宣称旧报告全面移动适配。封面分别列企业、财报期间、发票期间和出具日期，不虚构机构、Logo 或印章。

正文按实际标题树编号“一、／（一）／1.／（1）”，更深层级以“（1.1）”延伸；目录仅列前两级，打印从第 2 页开始并允许续页，HTML 提供真实定位与返回目录，不预造 Word 页码。附件按文件、工作表和原行列呈现全部可提取数据，保留空表与隐藏表说明，不嵌入原文件。历史报告块标记和 Excel 展示元数据均为默认 false 的显式 opt-in，仅综合路径启用；独立原报告的默认导出不因此改变。

二阶段有效视觉证据共六张：round1 的封面、原生上传页，加 round2 的目录、前置内容、附件、窄目录。首轮另四张无效空白锚点图及 hash 保留且不计通过；协调者明确追加四张替换额度后取得 round2 四张，一阶段 4/4 不重置。证据目录为 `.impeccable/review/report-center-phase2-20261026/round1` 与 `round2`；finish review 为 ship，限于 `787c700` 阶段这六图及绑定的候选 HTML，后续附件空字符串公式缓存与午夜时间边界修正未新增截图或视觉验收，也不代表全部主题、97 页打印结果或 Word 的逐页验收。无新增装饰位图，截图只作取证。

### Do:

- **Do** 保持智能算税、财税体检、票据处理、财税文库、合同下载、报告中心、我的七项语义在侧栏中直接可见；默认智能算税，各模块使用适合其任务的工作区或准确的不可用状态。
- **Do** 让每个文件位明确显示类型、格式要求、文件名、当前状态、选择/重选和移除动作。
- **Do** 使用状态条解释按钮为何可用或不可用，并在生成中、成功和失败时更新同一位置。
- **Do** 让其他文件工作区的未完成参数保持可见、原生成动作禁用；财税体检显示四组明确标注的默认值，用户改参只使分析失效而不清空已解析指标。
- **Do** 保持风险文案为需要专业复核的提示，不把界面颜色当作违法结论。
- **Do** 保留键盘焦点、可访问名称、工具提示和长文件名中部省略行为。
- **Do** 让智能算税入口融入白色工作面，以一行页签显示本类场景，并按业务含义组织字段和宽表。
- **Do** 让资料名称占列表主要宽度，完整显示多行状态说明，并使打开与保存的视觉状态符合实际可用性。
- **Do** 让账号页与业务模块保持单一当前导航状态，并在设备释放、退出和重新登录前说明实际后果与下一步。

### Don't:

- **Don't** 增加企业档案、企业切换或企业选择流程；当前产品由用户直接上传文件生成报告。
- **Don't** 把应用壳或其他模块改造成 KPI 看板、图表墙、营销页或报告结果页；财税体检按已确认参考图的指标总览与完整结果页是限定例外。
- **Don't** 在既有模块无授权增加第二个饱和主按钮；财税结果页按参考保留绿色财务／橙色税务独立导出，首页不增加旧简报入口。
- **Don't** 在既有模块新增渐变、玻璃拟态、霓虹、3D、装饰插画、照片或大量投影；财税参考范围内的波浪渐变与标注为示意的利润图例外，不据此添加虚构趋势或新视觉世界。
- **Don't** 虚构正式产品名、Logo、企业名称、客户案例、效果数据或商业承诺。
