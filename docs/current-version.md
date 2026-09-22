# 当前版本与下次续做

核对日期：2026-09-22。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10) 和 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。这是选择版本的入口；每次续做按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物。全部版本限内部开发。

## 源码与实际运行包

| 对象 | 固定身份与用途 |
| --- | --- |
| 本次源码候选 | `checkpoint/20260922-inline-preview`；分支 `feat/inline-report-preview-20260922`；工作区底部报告预览，完整包待登记 |
| 源码起点／回退点 | `f8e4869a2bb5cca4fd954a4052e7332c0227a2ab`；`checkpoint/20260922-sidebar-icons-delivery` |
| PR 依赖 | 目标 `feat/sidebar-module-icons-20260922`，依赖 [PR #84](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/84) 及其前序 PR；合并和检查以实时查询为准 |
| 当前已验证运行包／资源基线 | 用户文档目录 `财税分析工具验收/侧栏彩色图标_20260922_完整业务版`；运行源码 `2336058c0f3ff0df5056229585b96c6f7412b897`，不是本次新预览源码 |
| 基线清单 | `manifest.json` SHA256 `9c673c72f461a87a4daa4cc1f5e19d2533286c49e80a9d648a76c8613c93cbd7` |
| 待交付预览包 | `Runtime: pending:checkpoint/20260922-inline-preview`；预定新目录 `财税分析工具验收/报告内嵌预览_20260922_完整业务版`，以本源码实际 SHA 打包后验证，不能把预定目录视为已完成 |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、`release business_engine`、`-ffloat-store`、`raster-widgets`，沿用资源基线 |

源码 PR 远端为 `jmgim6276-arch/tax_consult.app-available`（本机 `available`），Issue 留在 `jmgim6276-arch/caishui-suiyue`。用 `gh pr list --repo jmgim6276-arch/tax_consult.app-available --head feat/inline-report-preview-20260922 --state all` 定位本次 PR。

**辨认要点**：窗口仍为 `v0.2.0.914`，不能仅凭这个号码或 EXE 名称选版本。必须核对实际路径、源码 SHA 与清单。`program/library`、Excel/PDF workers、PPT 模板及运行环境随完整包一起保留。此前资料缺失来自误开 UI 壳，完整文库没有删除。

侧栏为智能算税、财务体检、票据分析、财税文库、合同下载，默认智能算税；五种彩色图标与模块 ID 保留。资源基线有 **149 篇文库、1506 项合同资料、54 个算税场景**。业务恢复与适用范围沿用[9 月 22 日验证](smart-tax-internal-validation-20260922.md)，不以独立账号版、自动更新演练版代替本业务版本。

## 本次改变与验证

- 生成财务或票据报告后，在原工作区下方展开文字／表格预览；显式全页和浏览器入口保留。完整图表由浏览器查看。同文件改参保留其他选择，更换文件仍清空企业参数与旧预览。详细行为与复跑命令见[本次记录](inline-report-preview-20260922.md)。
- 业务版实际编译、四组 Qt 流程／组件回归和 UI 壳静态检查通过；两种窗口尺寸的实际 Qt 截图与合成财报／票据生成记录在忽略目录 `build/inline-preview-verification`。视觉复核两项问题修正后，第 2/2 轮为 ship，范围见本次记录；旧完整阅读页和账号页的历史验收范围不因此扩张。
- 当前图标基线包已有 5518 文件哈希、Windows 启动和四份财务／税务 HTML/PPTX 报告通过记录。本预览候选仍需另建完整包并运行相同验收，不能把基线证据归给候选。
- 本机 native-digit 导致的票据时间戳字形问题是[既有报告缺口](report-gap-closure-20260921.md)，本次未改输出正文。较早侧栏包曾出现一次彩色税务 PPT 页数异常，最终包和图标基线复验通过，根因仍未确认；原失败日志保留。
- 干净 Windows、真实断网、跨显示器硬件 DPI、生产账号、客户会计核准样本与客户发布未验。源代码 CI 和 Qt 截图不替代这些门槛。

## 下一次先做什么

1. 核对本候选标签、实际分支与 PR #84 依赖，然后从本源码检查点续做，勿退到旧图标分支猜测最新版本。
2. 本次下一步是以真实候选 SHA 新建预览完整包：保留基线 5517 个依赖，只替换编译主程序；验证 149/1506 资料、Windows 启动和四份报告后记录新源码与清单哈希，再做带检查点的交付记录提交。
3. 每个提交继续填写 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step，并推送固定标签；核对远端标签与 PR head。合并、生产部署和客户分发尚未授权。

## 回退与知识收尾

- 回退本次源码：新建独立 worktree 指向 `checkpoint/20260922-sidebar-icons-delivery`；运行整套“侧栏彩色图标”基线包。
- 再早的“侧栏顺序对齐”完整包运行源码为 `0c5f8cdf51bc3d45cd55e74d7c0b114763945e5d`，清单 SHA256 为 `05ce3df5d3f5e914265fb93e41fd1b3ee7c5f113588e9270a7d4c3eb3e624684`；保留供阶段回溯。
- 代码和当前流程文档已更新；规则沿用 AGENTS 检查点流程，未新增权限要求或写入宿主记忆。旧包、worktree、失败证据及构建文件保留，未执行删除清场。运行包待本阶段最后验证登记，不冒充已发布。
