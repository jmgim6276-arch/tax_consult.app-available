# 当前版本与下次续做

## 当前候选：注册即用的一天试用安装器

2026-09-23 按 [Issue #43](https://github.com/jmgim6276-arch/caishui-suiyue/issues/43) 更新桌面登录：客户以手机号和自设密码首次注册，服务端立即开通 24 小时，桌面端自动登录并进入完整业务主窗口；登录与注册入口分明，密码可点眼睛或按 Alt+V 查看。后台服务已部署并完成一次性账号线上验证。桌面源码本次起点 `b3e90d4a3440b67c5ed9a44f29146322b70b6c54`，应用源码 `19d3df3d4e34ec2a457158da6d5c27f034f9706b`，应用检查点 `checkpoint/20260923-one-day-trial-desktop`，交付记录检查点 `checkpoint/20260923-one-day-trial-installer-delivery`。依赖服务端 [PR #41](https://github.com/jmgim6276-arch/caishui-suiyue/pull/41)，桌面源码在 [PR #88](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/88)。

| 对象 | 固定身份 |
| --- | --- |
| 给用户测试的安装器 | `C:\Users\10255\Documents\财税分析工具验收\账号一天试用_20260923_安装器构建\delivery\CaishuiAnalysis-Hosted-Preview-20260923-Setup.exe` |
| 安装器 SHA256 / 大小 | `ADBE86D44C6B123D2E63F724CC2279DC17E60A086FCAE04DA660BE7C62A441B7` / 252757980 字节；同目录 `installer-identity.json` |
| 包内源码 / 清单 | `19d3df3d4e34ec2a457158da6d5c27f034f9706b` / `A5E28BDDE1F06AA84CFBDD32FDA400BF867A72CCD2362D27D30F4EB28566971F`；5518 个程序文件 |
| 程序 EXE SHA256 | `69E4511B74A6937561FC7D81ACAF877FC137B35149E064C3DFD6B4BD82674CAA` |
| 编译配置 | Qt 5.9.0、MinGW 5.3.0 i686、release `business_engine`、`-ffloat-store`、`hosted_account_client`；账号地址 `https://cwbg.tcintelligence.com` |
| 资源基线 / 回退 | 前一客户自主设密完整包 `65679dfdfeb76ebd77e468cf8e9114e1168fd3b0`；回退 `checkpoint/20260923-hosted-phone-only-installer-delivery` 及下一节旧安装器 |

新完整包通过 5518 文件哈希、Windows 无界面健康检查及未登录拦截。Qt 独立对话框验证了注册后自动登录和眼睛切换；本机隔离安装、安装文件哈希、可见登录窗口、随包 Qt/Python、桌面快捷方式和卸载均通过，证据为构建目录 `verification/installed-local-1/installer-result.json`。服务端一次性账号线上验证了 24 小时试用、到期、续期、单会话、停用和重设密码，测试账号已删除。干净 Windows、安装后的真实客户完整业务操作、四种报告及签名仍待验收。下一步：将**本节固定哈希的新安装器**拿到无开发工具的 64 位 Windows 10/11 测试注册、登录、试用到期提示、业务模块和卸载，并记录结果。交付前核对 PR #88 远端 head 与检查状态。

## 历史交付：客户自主设密 Windows 安装器

2026-09-23 按 [Issue #40](https://github.com/jmgim6276-arch/caishui-suiyue/issues/40) 和 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)，客户在软件中自行设置密码，后台只按手机号开通权限。应用源码 `65679dfdfeb76ebd77e468cf8e9114e1168fd3b0`，起点 `3880efe1ef0baf9970f21945c44f45a7ed6a3bb8`，应用检查点 `checkpoint/20260923-hosted-phone-only-ui`，本交付记录检查点 `checkpoint/20260923-hosted-phone-only-installer-delivery`。账号服务见 [PR #41](https://github.com/jmgim6276-arch/caishui-suiyue/pull/41)，桌面源码见 [PR #88](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/88)。

| 对象 | 固定身份 |
| --- | --- |
| 当时给用户测试的入口 | `C:\Users\10255\Documents\财税分析工具验收\账号审批单设备_20260923_客户自主设密_安装器构建\delivery\CaishuiAnalysis-Hosted-Preview-20260923-Setup.exe` |
| 安装器 SHA256 / 大小 | `136AD41E66AA4D7A78563A0BF6200277D020643FC1273484177FB2B83D8DACAA` / 252758463 字节；同目录 `installer-identity.json` |
| 包内源码 / 清单 | `65679dfdfeb76ebd77e468cf8e9114e1168fd3b0` / `EB6E25BA6F14C788E9873EC821076CB81C4AD5DB5D17A871CBE39C77B5FB7B4F`；5518 个程序文件 |
| 程序 EXE SHA256 | `9373049D0A0B2727E487ED8E296B9FCEE6465AADE807033014EE97DE87BBAC5F` |
| 编译配置 | Qt 5.9.0、MinGW 5.3.0 i686、release `business_engine`、`-ffloat-store`、`hosted_account_client`；账号地址 `https://cwbg.tcintelligence.com` |
| 资源基线 / 回退 | 前一账号完整业务候选 `f3ab3806f364364c5d593079d86604db0ea6b68f`；回退 `checkpoint/20260923-hosted-installer-delivery` 及下方旧安装器 |

此历史完整包通过当时的 5518 文件哈希、Windows 无界面健康检查、未登录拦截和本机隔离安装／卸载；证据为其构建目录 `verification/installed-local-1/installer-result.json`。它对应注册后等待后台开通的旧流程。现行的一天试用以本页首节的安装器和 SHA 为准。

## 历史交付：上一账号试用版 Windows 安装器

2026-09-23 按 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10) 和 [Issue #40](https://github.com/jmgim6276-arch/caishui-suiyue/issues/40)，从账号完整业务候选 `f3ab3806f364364c5d593079d86604db0ea6b68f` 构建首个单文件安装器。当时源码分支为 `codex/hosted-account-latest`，本阶段基点 `7cf3da5d05e0c8eb33e5bd6235b9fbfaf80749c0`，检查点 `checkpoint/20260923-hosted-installer-delivery`。账号服务 PR #41 和启动画面 PR #87 是分别维护的依赖。

| 对象 | 固定身份 |
| --- | --- |
| 当时给用户测试的入口 | `C:\Users\10255\Documents\财税分析工具验收\账号审批单设备_20260923_安装器构建_3\delivery\CaishuiAnalysis-Hosted-Preview-20260923-Setup.exe`（已由本页首节新安装器替代） |
| 安装器 SHA256 / 大小 | `FB702FB253E64C156CD70302BF61453E8B767F14C4D9D0CB3C6CC2FEB237D969`；见同目录 `installer-identity.json` |
| 包内源码 / 清单 | `f3ab3806f364364c5d593079d86604db0ea6b68f`；`B9EB1800C00AC7F6370B41DA25B5C3EB96F0D2A0D75DE96A0DBC537936F78BBD`；5518 个程序文件 |
| 编译配置 | Qt 5.9.0、MinGW 5.3.0 i686、release `business_engine`、`-ffloat-store`、`hosted_account_client`；含完整依赖和资料 |
| 回退点 | `checkpoint/20260923-hosted-account-latest-candidate`（上一阶段账号候选文档）；原候选目录和启动画面基线继续保留 |

构建前逐一核验了包内清单，Windows 无界面健康检查通过，旧的未登录报告命令被登录入口拦住。安装器包含手机号加密码登录、后台开通、一账号一会话；详情见[账号候选记录](hosted-account-preview-20260923.md)。本机隔离安装、可见登录窗口、随包 Qt/Python 与卸载通过，结果见旧安装器构建目录 `verification/installed-local-1/installer-result.json`。此段保留历史证据；当前试用与下一步以本页首节为准。

## 历史记录：手机号审批账号候选与未登录启动画面业务包

2026-09-23 从下述已验证启动画面完整业务版派生了单会话账号候选，源码 `f3ab3806f364364c5d593079d86604db0ea6b68f`，包入口 `C:\Users\10255\Documents\财税分析工具验收\账号审批单设备_20260923_完整业务版_候选\START.cmd`。账号服务来自 caishui-suiyue PR #41，本次桌面适配独立于启动画面 PR #87；完整身份、已运行检查与剩余验收见[账号候选记录](hosted-account-preview-20260923.md)。以下原记录仍是未登录完整业务版 `_2` 的已验证身份，不代表账号候选通过客户发布验收。

核对日期：2026-09-23。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物；全部版本限内部开发。

## 固定身份

| 对象 | 身份与用途 |
| --- | --- |
| 本次交付记录检查点 | checkpoint/20260923-startup-splash-icon-delivery；分支 feat/startup-splash-icon-20260923；本提交只登记运行包 |
| 已验证应用源码 | a9c58625d78dbdd47d92f61505bf9f3fe60418d3；checkpoint/20260923-startup-dialog-lazy |
| 本次运行状态 | verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3；完整依赖、原生启动与四种报告已验 |
| 功能起点／整体回退 | 4f1fd048f98b0572f716d6d897e14590ffdb9afe；checkpoint/20260923-equity-dialog-delivery |
| PR 依赖／目标分支 | feat/equity-transfer-dialog-20260923；依赖 [PR #86](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/86) 及前序 PR |
| 完整包／资源基线 | 用户文档目录 财税分析工具验收/股权转让对话框_20260923_完整业务版；基线应用 f55ce769cd5160af3536435b01016ce524d15ca2 |
| 基线 manifest.json SHA256 | 7ed487409cdf20bd0e656779afd734aeff48f6e969293fa34700e57aae1e5987；5518 个程序文件 |
| 当前完整运行包 | 用户文档目录 财税分析工具验收/启动画面与窗口图标_20260923_完整业务版_2；入口 START.cmd；包内标记 STARTUP-20260923-02 |
| 当前 manifest.json SHA256 | 90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f；sourceCommit 为上述应用源码，5518 文件 |
| 当前 EXE SHA256 | 1db920b2fc9bfeba6124a420e70f5b521911184741be7d5c2a007b3c962c78bc |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、release business_engine、-ffloat-store、raster-widgets |

源码 PR 远端为 jmgim6276-arch/tax_consult.app-available（本机 available），Issue 留在 caishui-suiyue。[PR #87](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/87) 为 OPEN / 非 DRAFT；交付时核对远端 head、checks 和固定标签。基线 PR #86 仍 OPEN / DRAFT，股权表单背景额外复核待用户答复；本阶段启动画面通过不改变该结论。

**辨认要点**：窗口仍为 v0.2.0.914，不能仅凭版本号、EXE 名称或时间戳选包，须核对实际路径、源码 SHA、清单。当前入口目录带 **完整业务版_2**。此前文库缺失来自误开 UI 壳；本包保留 **149 篇文库、1506 项合同资料、54 个算税场景**。library、Excel/PDF workers、PPT 模板及环境一起交付。

## 本次改变与验证

- 蓝色 QSplashScreen、现有字体生成的 32／64px 蓝圆柱状图图标；最短显示 1.5 秒，工作区准备好后关闭。无新品牌资产，账号连接不变。见[本阶段记录](startup-splash-icon-20260923.md)。
- 资料模块消除重复列表和重复根目录解析，首次打开时填充列表；计税对话框首次点击创建后复用。完整资料、路径与权限检查、股权／分红别名及月薪入口保持。
- 业务程序实际编译成功；可选账号入口编译成功（不代表生产账号验收）；资料 QtTest 15 PASS、2962 资料／图片哈希；股权及五类按需创建 7 PASS；劳务 4、个体户 3、开票 3、工资综合 5 PASS（PASS 含初始化／清理，旧套件选功能槽）；UI 静态与修改文档链接检查通过。
- 直接启动当前完整包 EXE，以 Windows 原生窗口事件观测：主窗口在 1530ms 出现、启动画面在 **1826ms 完全隐藏**；大／小原生图标均存在且窗口可出现在任务栏。无界面健康检查观测到 0 个可见窗口。证据：包内 acceptance/startup/packaged-window-events.json。
- 两轮视觉预算内，最终有效证据覆盖 480×300／960×600、原生标题栏和大小 HICON；独立视觉结论 **ship**。后续仅优化初始化，无新视觉改动。硬件 DPI、Explorer 文件资源图标及旧固定快捷方式未验。慢硬件／并发负载可能延长启动时长，保留各次失败观测。
- 当前完整包通过 5518 文件哈希、Windows 自检、149／1506 资料及四份财务／税务 HTML／PPTX；开发工具从验收进程 PATH 移除。5517 个依赖和资源与股权基线哈希一致，只有主程序改变。证据：包内 acceptance/bundled-windows/result.json。
- 首轮候选（目录不带 _2）对应 f37eefb8c542cdf59de09ceaa396362be95fe692、manifest 904f23b666628bb4ebeb2fcf9a1a9f8ee760992f4c3c0b35ef9c962c72cffa12，实包启动 2244ms；已被当前包替代，保留供回溯。
- 基线股权外观仍为 `fix`，见[股权迁移记录](equity-income-dialog-20260923.md)。历史票据时间戳字形和 PPT 页数问题见[报告缺口](report-gap-closure-20260921.md)。干净 Windows、断网、生产账号、会计核准样本和客户发布未验。

## 下一次与回退

1. 核对本次交付标签、PR #87 head／checks、PR #86 依赖和当前完整包清单；从带 _2 目录的 START.cmd 打开。旧窗口不会自动切换程序。
2. 本阶段可试用蓝色启动画面、窗口图标及五类计算器；财税文库和合同下载首次进入时装入完整列表。股权表单额外视觉轮次仍待用户答复，不擅自扩张复核预算。
3. 每次提交仍需 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step 及固定标签。合并、生产部署和客户分发未授权。

回退交付记录：checkpoint/20260923-startup-dialog-lazy（应用源码不变）。回退整个启动功能：另建 worktree 指向 checkpoint/20260923-equity-dialog-delivery，运行整套“股权转让对话框”基线包；只替换 EXE 不构成完整回退。

代码、运行包和本次局部文档 changed-and-verified；规则 verified-current，沿用现有逐提交流程；宿主记忆 not-applicable，未改写。生产／客户发布 out-of-scope。旧包、worktree、失败证据和构建文件均保留，未清场。
