---
version: 1
slug: "app-mainwindow-cpp"
primary_target: "app/mainwindow.cpp"
related_targets: ["app/mainwindow.h","app/analysisparameterswidget.cpp","app/analysisworkspace.cpp","app/smarttaxworkspace.cpp","app/fileslotwidget.cpp","app/styles.qss","app/caishui-ui-shell.pro","app/accountwidget.cpp"]
---

# 桌面应用主界面

- Scope: `app/mainwindow.cpp` 及其配套 Qt Widgets 应用壳和账号导航；报告结果详情另见 `app-analysisresultwidget-cpp.md`。
- Visitor mode: Operate。
- Audience/job: 财税代账与咨询从业者选择文件分析或场景算税，核验输入并生成报告；本机联网账号版在“我的”接入后台预开通手机号的注册、自设密码登录、授权和设备管理，当前视觉复核与生产部署仍待完成。
- Reference: `.impeccable/mocks/decision/canon.png` 为既有方向依据；金蝶与云账房只作为完成度基准。账号扩展以 `build/desktop-account-verification/665fcdc73319/` 的最终 Qt 运行截图为证据。

## Direction contract

THESIS: 熟悉的企业软件操作面，拒绝企业工作台、数据看板和装饰性仪表盘。

OWN-WORLD: 浅灰应用底、白色工作面、深色正文、克制蓝色主动作；细边框、小圆角、紧凑中文层级。

STORY: 选择业务模块；文件分析填写本轮参数并补齐文件，智能算税直接填写场景参数，再主动生成结果。

FIRST VIEWPORT: 左侧固定五个业务模块导航；账号版在底部提供“我的”，启动进入同名账号页且只显示该入口选中，进入获准模块后取消账号选中。两个文件分析工作区依次为标题、可折叠分析参数、三步流程、双文件上传位、校验条和右下主按钮；智能算税先显示分类首页，再进入场景页签与逐业务表单，资料模块显示分类和资料列表。财务分析完成后的简报与四类报告主题选择见 DESIGN.md 的 Report Appearance。文件分析参数初始展开，四项完整后可折叠并保留摘要；签名交互“文件汇合”由参数完整且当前模块的必需文件就绪共同触发校验，财务模块的第二份补充工作簿不阻塞校验，按钮随后平滑启用。账号表单与会话内容最大宽度 660px；登录只填手机号和密码，注册与管理员凭证重置各有独立页签，见 `app-accountwidget-cpp.md`。

FORM: 标准企业软件 canon，参考金蝶与云账房的专业密度；seed `42aa4989`，本次 code-first。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## Historical account extension evidence · 2026-09-14

以下为旧“账号与设备”版证据，不代表 2026-09-18 手机号版的视觉验收。

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。主窗口保持原生 Windows Qt Widgets、248px 固定侧栏、1120×720 最小尺寸和 1360×860 默认尺寸；账号页由同一主内容堆栈的原生滚动区承载。导航只反映当前页面；未授权模块与已失效的当前模块返回账号入口，设备释放和退出确认由账号页负责。

最终 2/2 轮 login/session 共四张 Qt 截图与 32 项检查的既有证据位于 `build/desktop-account-verification/665fcdc73319/`，本轮不新增截图、动效或素材。账号细节及工具的平台适用边界见[账号表面约定](app-accountwidget-cpp.md)，本机验证与生产待办见 [C 阶段记录](../../docs/desktop-account-phase-c-20260914.md)。

## Current account extension · 2026-09-18

“我的”替代旧入口名称；后台已开户且当前授权有效的手机号可注册、自设密码并登录。保留单一导航选中、原生 Qt 滚动区及两种窗口尺寸，不改业务模块布局。当前 `build/desktop-account-verification/17bdec5c1533/` 有登录／注册／重置／会话共 8 张 Qt 截图和 42 PASS；finish review 仍为 `fix`，手机号占位文字对比度待修正，空重置凭证提示已改源码但复测待记录。两轮自动视觉检查已使用，追加轮次尚未获准，不能视为完成交付。详情见[账号表面约定](app-accountwidget-cpp.md)和[手机号注册记录](../../docs/phone-account-20260918.md)。

## Sidebar module icons · 2026-09-22

本次局部 refinement 沿用既有主界面：智能算税、财务体检、票据分析、财税文库、合同下载依次显示，默认智能算税。按用户指定复用 FontAwesome 4，图标字形、颜色、24px 逻辑尺寸及调色板行为见 [DESIGN.md](../../DESIGN.md#sidebar-module-icons)。不新增栅格资产或整款应用的深色主题开关。

业务构建和 UI 静态回归通过。`build/sidebar-icons-verification/round1-scale1` 与 `round1-scale2` 保存最终八张 Qt 渲染截图（1360×860、1120×720；100%/200%；浅色及侧栏暗色覆盖）和各 36 项通过记录。第 1 轮因 offscreen 未加载 Windows 中文字体被判 `recapture`；修正截图工具加载系统雅黑后，第 2/2 轮 finish review 为 `ship`，应用字体设置未变。该结论仅覆盖侧栏图标，独立账号及报告旧阶段验收边界保持原状。完整运行包与源码身份统一见[当前版本入口](../../docs/current-version.md)。

## Inline report preview · 2026-09-22

本次独立局部扩展按用户指定布局，在 AnalysisWorkspace 底部增加初始隐藏、成功后展开的报告预览；不自动跳页。沿用上述企业软件方向、中文字体和表面配色，无新品牌、栅格素材或依赖。预览标题栏、正文滚动、200ms 折叠及完整页／浏览器入口以 [DESIGN](../../DESIGN.md#inline-report-preview) 和[流程记录](../../docs/inline-report-preview-20260922.md)为准。

本次视觉复核范围仅为新预览及往返页面，既有账号、阅读界面和报告等价阶段的未验结论不因此变成已验收。证据在 `build/inline-preview-verification/round1`，默认与最小窗口均使用实际 Qt 渲染、原业务适配器和合成工作簿；票据原报告时间戳字形问题沿用已记录的范围外缺口。

本任务第 1 轮复核为 `fix`（新票据全文表格间距和可访问名称）；修复后第 2/2 轮为 `ship`，仅覆盖所列修复，未新增历史阶段验收结论。最终图仍在上述 `round1`，首轮图另存 `round1-before-fixes`。四组 Qt 测试最终全通过。
