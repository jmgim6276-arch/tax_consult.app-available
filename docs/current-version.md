# 当前版本与下次续做

核对日期：2026-09-22。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。这是本仓库选择版本的入口；历史记录只证明对应阶段。每次开始工作仍须按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端和实物，不能把旧分支里的本文件当成全局最新状态。全部版本仍限内部开发。

## 源码与实际运行包

| 对象 | 固定身份与用途 |
| --- | --- |
| 本次交付记录检查点 | `checkpoint/20260922-sidebar-icons-delivery`；分支 `feat/sidebar-module-icons-20260922`；仅登记下述完整包，应用源码与图标源码检查点一致 |
| 已验证图标业务源码 | `2336058c0f3ff0df5056229585b96c6f7412b897`；`checkpoint/20260922-sidebar-icons`；源码起点 `0d68f3b5b99f01f898a4a1e9480dd12ec905d8af`（PR #83） |
| PR 依赖 | 图标 PR 目标为 `docs/version-checkpoints-20260922`，依赖 [PR #83](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/83) 和此前侧栏 [PR #82](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/82)；按下方分支命令查询本次 PR，合并与检查状态以实时结果为准 |
| 完整包 | 用户文档目录 `财税分析工具验收/侧栏彩色图标_20260922_完整业务版`，双击 `START.cmd`；程序为 `program/caishui-ui-shell.exe` |
| 完整包清单 | 根目录 `manifest.json`，源码 SHA 必须为上面的 `2336058…`；SHA256 为 `9c673c72f461a87a4daa4cc1f5e19d2533286c49e80a9d648a76c8613c93cbd7` |
| 资源与回退包基线 | `0c5f8cdf51bc3d45cd55e74d7c0b114763945e5d`；用户文档目录 `财税分析工具验收/侧栏顺序对齐_20260922_完整业务版`；清单 SHA256 `05ce3df5d3f5e914265fb93e41fd1b3ee7c5f113588e9270a7d4c3eb3e624684`；除主程序外，其余 5517 个程序资源哈希未变 |
| 编译／打包 | Qt 5.9.0、MinGW GCC 5.3.0 i686、`release business_engine`、`-ffloat-store`（沿用原验收包编译记录）、`raster-widgets`；5518 个程序文件 |

源码 PR 远端是 `jmgim6276-arch/tax_consult.app-available`（本机 remote `available`）；Issue 仍在 `jmgim6276-arch/caishui-suiyue`。本次图标 PR 以 `docs/version-checkpoints-20260922` 为基线，依赖 [PR #83](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/83)；可用 `gh pr list --repo jmgim6276-arch/tax_consult.app-available --head feat/sidebar-module-icons-20260922 --state all` 定位，状态以实时查询为准。

**辨认要点**：应用窗口仍显示 `v0.2.0.914`，不能单凭这个号码或 EXE 名称选版本。完整包的 `program/library`、Excel/PDF workers、PPT 模板和运行环境必须一起保留。此前误开缺少资料的 UI 壳，导致两资料模块无内容；完整资料没有删除。普通源码构建目录不自动等于完整验收包。

侧栏为：**智能算税、财务体检、票据分析、财税文库、合同下载**，默认智能算税，模块 ID 不变；分别使用蓝色计算器、橙色柱状图、绿色票据、紫色书本、青色合同图标，定义见 [DESIGN.md](../DESIGN.md#sidebar-module-icons)。完整包保留 **149 篇文库、1506 项合同资料**；智能算税 54 个场景及迁移范围沿用[9 月 22 日业务验收记录](smart-tax-internal-validation-20260922.md)。自动更新演练版、独立账号验证版各有自己的阶段记录，不用它们的版本号替代本业务包身份。

## 验证与边界

- 图标源码实际通过 Qt 5.9 / MinGW 5.3 业务构建、UI 壳静态回归及 100%/200% 缩放下各 36 项 Qt 检查：五种非空字形、24px 逻辑区域、选中态颜色、明暗调色板刷新和模块切换。八张 Qt 渲染截图覆盖 1360×860、1120×720 与两档缩放，视觉复核为 `ship`（第 2/2 轮；首轮因截图环境未加载中文字体而重拍）。暗色仅验证侧栏调色板覆盖；实际多显示器硬件 DPI 切换未验。
- 新包 `acceptance/bundled-windows/result.json` 实际验证通过：5518 个文件哈希、Windows 平台启动、149/1506 资料计数，以及合成财报生成财务／税务 HTML/PPTX 四份报告。最终图标截图和 Qt 检查在 `acceptance/icons-scale1`、`icons-scale2`。此次交付记录提交仅更新文档，运行程序来自 `2336058…`。
- 四类算税对话框弹出与资料分类列表的原生窗口检查沿用侧栏源码 `0c5f8cd…` 的记录；本次未修改它们的连接或逻辑，不冒充重跑该组人工操作。
- 前一侧栏包初次普通编译的税务彩色 PPT 曾出现 `source slide order/count mismatch`；当时复验、最终构建及本次新包报告均通过，根因仍未确认。失败证据在旧包 `acceptance/bundled-windows`，当时复验为 `bundled-windows-recheck` 与 `final-bundled-windows`，不覆盖成新包证据。
- 干净 Windows、真实断网、跨 DPI、正式账号登录、客户会计核准样本和生产部署仍未在本包验收；源代码 CI 成功不代替这些验证。签名及客户发布门槛见 [Windows 构建说明](build-windows.md)。

## 下一次先做什么

1. 先读本页和检查点流程，核对 Git 分支／标签、PR 状态与完整包清单；从 `checkpoint/20260922-sidebar-icons-delivery` 继续，保留 PR #83 的依赖关系。
2. 验看新图标时启动上述“侧栏彩色图标”完整包，先确认 149/1506 资料，再按用户指定任务继续；无需重新补文库。尚未授权合并、生产部署或客户分发。若复现彩色 PPT 页数异常，保留同输入日志后单独定位。
3. 每个新提交都更新本页、填写提交提示并推送固定检查点标签；文档或规则变更注明运行包未变。更换实际运行包后，再更新其源码 SHA、清单哈希、资源基线、验证证据和回退入口。

## 回退位置

- 回退交付记录：源码 `checkpoint/20260922-sidebar-icons`；应用程序无需替换。
- 回退彩色图标：源码 `checkpoint/20260922-version-governance`；运行上表的“侧栏顺序对齐”完整包，应用源码为 `0c5f8cd…`。
- 更早的算税迁移完整包仍为 `24f3216c809524c2283821f4055fcef97df73ae7`，见[当时验收记录](smart-tax-internal-validation-20260922.md)；它与源码父提交的身份分别记录。
- 取源码时新建独立 worktree 指向标签／SHA；恢复程序时使用整包并核对清单。保留现有 worktree、提交和原验收包，不通过覆盖目录或只换 EXE 来猜测恢复状态。

## 本次知识收尾状态

| 事实面 | 状态与依据 |
| --- | --- |
| 代码 | `changed-and-verified`：图标源码业务构建、静态回归、72 项 Qt 检查及视觉复核通过 |
| 运行态 | `changed-and-verified`：新完整包哈希、Windows 启动与四份报告实际通过；新环境验证范围仍如上所列 |
| 文档 | `changed-and-verified`：当前入口、图标约定及导航描述已同步；新增链接有效，DESIGN 中旧报告复核链接在本工作树缺少文件，属原有范围外记录 |
| 规则 | `verified-current`：沿用 AGENTS 的检查点、回退点和下次提示要求 |
| 记忆 | `not-applicable`：未发现项目级独立记忆入口；未写入宿主生成记忆 |
| 工作区 | `pending`：PR 尚待审阅／合并；现有 worktree、旧包、构建和失败证据保留，未执行删除清场 |

本轮范围是五模块侧栏图标；生产发布和其他工作树的内容审计为 `out-of-scope`。本次验证凭证保留在忽略目录 `build/sidebar-icons-verification`，既有版本盘点保留在 `build/checkpoint-governance`，不把构建成品、私有资料或个人路径提交到源码仓库。
