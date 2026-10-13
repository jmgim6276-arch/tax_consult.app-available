---
version: 1
slug: "app-mainwindow-cpp"
primary_target: "app/mainwindow.cpp"
related_targets: ["app/mainwindow.h","app/analysisparameterswidget.cpp","app/analysisworkspace.cpp","app/smarttaxworkspace.cpp","app/fileslotwidget.cpp","app/styles.qss","app/caishui-ui-shell.pro","app/accountwidget.cpp"]
---

# 桌面应用主界面

- Scope: `app/mainwindow.cpp` 及其配套 Qt Widgets 应用壳和账号导航；报告结果详情另见 `app-analysisresultwidget-cpp.md`。
- Financial authority: [financial-review-20261010.md](financial-review-20261010.md) 是财税体检的权威局部覆盖，关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)。只更新财税当前行为；下面的账号、侧栏与旧内联预览证据继续保留，不改变其他模块契约。
- Visitor mode: Operate。
- Audience/job: 财税代账与咨询从业者选择文件分析或场景算税，核验输入并生成报告；本机联网账号版在“我的”接入后台预开通手机号的注册、自设密码登录、授权和设备管理，当前视觉复核与生产部署仍待完成。
- Reference: `.impeccable/mocks/decision/canon.png` 为既有方向依据；金蝶与云账房只作为完成度基准。账号扩展以 `build/desktop-account-verification/665fcdc73319/` 的最终 Qt 运行截图为证据。

## Direction contract

THESIS: 保留熟悉的企业软件应用壳及其他模块的反看板边界；财税体检按用户“确认这套方案”的白底指标／结果参考图局部覆盖，仍不引入企业档案或企业选择。

OWN-WORLD: 应用壳与其他模块保留浅灰底、白色工作面、深色正文、克制蓝色、细边框和紧凑中文。仅财税体检使用确认参考中的明亮波浪／环形、青绿利润示意及红返回、绿财务／橙税务导出；数值文字和 action 背景加深以满足正常文字至少 4.5:1，不扩大为全局主题。

STORY: 选择业务模块。财税体检导入校验后自动显示源指标，核对四组预设，用唯一“出具财税分析报告”直接进入完整结果页，不自动导出；按图文／PPT 模式、真实缩略图及独立财务／税务按钮导出。票据、智能算税、资料与账号保持原流程。

FIRST VIEWPORT: 左侧固定五个业务模块导航；账号版在底部提供“我的”，启动进入同名账号页且只显示该入口选中，进入获准模块后取消账号选中。以下双文件／折叠参数描述仅保留既有文件工作区契约；当前财税首页改为单导入行、企业／期间／默认隐私行、4×2 源指标、四组常显互斥预设及唯一居中入口。财税结果为全宽独立滚动的完整叙述，上方正文、下方固定模式／六真实缩略图／两个导出按钮；智能算税先显示分类首页，再进入场景页签与逐业务表单，资料模块显示分类和资料列表。当前财税结果与主题选择见财税局部契约及 DESIGN.md 的 Report Appearance。财税四组默认软件／互联网、小规模、小微、县城／镇，明确是预设而非自动分类；改参仅使分析失效，不清除解析预览或动画，换文件清空数据并恢复默认。其他文件工作区参数完整、文件就绪与校验边界保持原状。账号表单与会话内容最大宽度 660px；登录只填手机号和密码，注册与管理员凭证重置各有独立页签，见 `app-accountwidget-cpp.md`。

FORM: 应用壳保留原企业软件 canon 与历史 seed `42aa4989`；本次财税是确认用户参考的 code-led 局部复现，不新开 concept、seed、comp 或视觉世界。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## Current financial reference reconciliation · 2026-10-10

当前 `app/mainwindow.cpp` 启动与最小尺寸均为 1248×828，1360×860 为已覆盖宽窗口；下方历史 1120×720 记录不被改写，也不代表当前更小窗口支持。不新增移动端。财税结果实例启用 `ReadingView.fullWidth=true`，共享阅读视图的 840px 默认不变。

默认勾选的公司名隐藏只作用于显示／导出副本，原解析快照保留；分享明确未接入、保持禁用。现有五 PPT 模板按页循环组成“多彩绚丽”；不新增模板，不改源值、计算口径、原报告内容、票据或其他模块。

两批原生财税捕获已使用 2/2，现有最终图在 `.impeccable/review/financial-review/`。首轮 disposition fix 六项；第二轮 VERDICT disposition ship 仅确认六项全部解决，不代表生产、完整产品、逐像素或全部报告等价验收。父代理确认真实匿名工作簿 controller 3 PASS、阅读 10 PASS、源数据测试与四份真实报告（含混合 PPT）导出通过，最终候选包及包内 EXE 健康检查／集成验证也已通过；详细验证文档由父代理负责。本 documenter 未重跑、未捕图／渲染，web detector 不适用于原生 Qt。

## Historical account extension evidence · 2026-09-14

以下为旧“账号与设备”版证据，不代表 2026-09-18 手机号版的视觉验收。

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。主窗口保持原生 Windows Qt Widgets、248px 固定侧栏、1120×720 最小尺寸和 1360×860 默认尺寸；账号页由同一主内容堆栈的原生滚动区承载。导航只反映当前页面；未授权模块与已失效的当前模块返回账号入口，设备释放和退出确认由账号页负责。

最终 2/2 轮 login/session 共四张 Qt 截图与 32 项检查的既有证据位于 `build/desktop-account-verification/665fcdc73319/`，本轮不新增截图、动效或素材。账号细节及工具的平台适用边界见[账号表面约定](app-accountwidget-cpp.md)，本机验证与生产待办见 [C 阶段记录](../../docs/desktop-account-phase-c-20260914.md)。

## Current account extension · 2026-09-18

“我的”替代旧入口名称；后台已开户且当前授权有效的手机号可注册、自设密码并登录。保留单一导航选中、原生 Qt 滚动区及两种窗口尺寸，不改业务模块布局。当前 `build/desktop-account-verification/17bdec5c1533/` 有登录／注册／重置／会话共 8 张 Qt 截图和 42 PASS；finish review 仍为 `fix`，手机号占位文字对比度待修正，空重置凭证提示已改源码但复测待记录。两轮自动视觉检查已使用，追加轮次尚未获准，不能视为完成交付。详情见[账号表面约定](app-accountwidget-cpp.md)和[手机号注册记录](../../docs/phone-account-20260918.md)。

## Sidebar module icons · 2026-09-22

本次局部 refinement 沿用既有主界面：智能算税、财务体检、票据分析、财税文库、合同下载依次显示，默认智能算税。按用户指定复用 FontAwesome 4，图标字形、颜色、24px 逻辑尺寸及调色板行为见 [DESIGN.md](../../DESIGN.md#sidebar-module-icons)。不新增栅格资产或整款应用的深色主题开关。

业务构建和 UI 静态回归通过。`build/sidebar-icons-verification/round1-scale1` 与 `round1-scale2` 保存最终八张 Qt 渲染截图（1360×860、1120×720；100%/200%；浅色及侧栏暗色覆盖）和各 36 项通过记录。第 1 轮因 offscreen 未加载 Windows 中文字体被判 `recapture`；修正截图工具加载系统雅黑后，第 2/2 轮 finish review 为 `ship`，应用字体设置未变。该结论仅覆盖侧栏图标，独立账号及报告旧阶段验收边界保持原状。完整运行包与源码身份统一见[当前版本入口](../../docs/current-version.md)。

## Historical inline report preview · 2026-09-22

当时财务自动导出／内联入口已被上方 2026-10-10 局部契约覆盖；票据现役内联预览与下述既有证据不变。该历史两轮结论不扩大当前财税六项修复结论，也不恢复旧财税流程。

本次独立局部扩展按用户指定布局，在 AnalysisWorkspace 底部增加初始隐藏、成功后展开的报告预览；不自动跳页。沿用上述企业软件方向、中文字体和表面配色，无新品牌、栅格素材或依赖。预览标题栏、正文滚动、200ms 折叠及完整页／浏览器入口以 [DESIGN](../../DESIGN.md#inline-report-preview) 和[流程记录](../../docs/inline-report-preview-20260922.md)为准。

本次视觉复核范围仅为新预览及往返页面，既有账号、阅读界面和报告等价阶段的未验结论不因此变成已验收。证据在 `build/inline-preview-verification/round1`，默认与最小窗口均使用实际 Qt 渲染、原业务适配器和合成工作簿；票据原报告时间戳字形问题沿用已记录的范围外缺口。

本任务第 1 轮复核为 `fix`（新票据全文表格间距和可访问名称）；修复后第 2/2 轮为 `ship`，仅覆盖所列修复，未新增历史阶段验收结论。最终图仍在上述 `round1`，首轮图另存 `round1-before-fixes`。四组 Qt 测试最终全通过。
