---
version: 1
slug: "app-mainwindow-cpp"
primary_target: "app/mainwindow.cpp"
related_targets: ["app/mainwindow.h","app/analysisparameterswidget.cpp","app/analysisworkspace.cpp","app/fileslotwidget.cpp","app/styles.qss","app/caishui-ui-shell.pro"]
---

# 桌面应用主界面

- Scope: `app/mainwindow.cpp` 及其配套 Qt Widgets 应用壳；不含报告编辑与结果详情。
- Visitor mode: Operate。
- Audience/job: 财税代账与咨询从业者登录后直接上传文件、校验并生成报告。
- Reference: `.impeccable/mocks/decision/canon.png`；金蝶与云账房只作为完成度基准。

## Direction contract

THESIS: 熟悉的企业软件操作面，拒绝企业工作台、数据看板和装饰性仪表盘。

OWN-WORLD: 浅灰应用底、白色工作面、深色正文、克制蓝色主动作；细边框、小圆角、紧凑中文层级。

STORY: 登录后选择分析模块，填写本轮分析参数，补齐所需文件，看清校验状态，再主动生成报告。

FIRST VIEWPORT: 左侧固定两项模块导航；右侧依次为标题、可折叠分析参数、三步流程、双文件上传位、校验条和右下主按钮。财务模块的底部动作区另含独立的财务 HTML 主题和税务 HTML 主题下拉框，规则见 DESIGN.md 的 Report Appearance。参数初始展开，四项完整后可折叠并保留摘要；签名交互“文件汇合”由参数完整且当前模块的必需文件就绪共同触发校验，财务模块的第二份补充工作簿不阻塞校验，按钮随后平滑启用。

FORM: 标准企业软件 canon，参考金蝶与云账房的专业密度；seed `42aa4989`，本次 code-first。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
