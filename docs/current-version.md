# 当前版本与下次续做

核对日期：2026-09-22。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10) 和 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。这是选择版本的入口；每次续做按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物。全部版本限内部开发。

## 源码与实际运行包

| 对象 | 固定身份与用途 |
| --- | --- |
| 本次交付记录检查点 | `checkpoint/20260922-inline-preview-delivery`；分支 `feat/inline-report-preview-20260922`；仅登记完整包，应用源码与下一行相同 |
| 已验证应用源码 | `1022097f2f9bb6700ef6100edae0678e850b7b35`；`checkpoint/20260922-inline-preview`；工作区底部报告预览 |
| 源码起点／回退点 | `f8e4869a2bb5cca4fd954a4052e7332c0227a2ab`；`checkpoint/20260922-sidebar-icons-delivery` |
| PR 依赖 | 目标 `feat/sidebar-module-icons-20260922`，依赖 [PR #84](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/84) 及其前序 PR；合并和检查以实时查询为准 |
| 资源与回退包基线 | 用户文档目录 `财税分析工具验收/侧栏彩色图标_20260922_完整业务版`；运行源码 `2336058c0f3ff0df5056229585b96c6f7412b897`，该包作为资源基线及回退入口 |
| 资源基线清单 | `manifest.json` SHA256 `9c673c72f461a87a4daa4cc1f5e19d2533286c49e80a9d648a76c8613c93cbd7` |
| 新完整运行包 | 用户文档目录 `财税分析工具验收/报告内嵌预览_20260922_完整业务版`，双击 `START.cmd`；程序 `program/caishui-ui-shell.exe` |
| 新包清单 | `manifest.json` 的 sourceCommit 为 `1022097f2f9bb6700ef6100edae0678e850b7b35`；SHA256 `e51866fbbcb438416df7a851f781e1cf9f7b42bf3cb8f347ecad9d5e4d68fd01`；5518 个程序文件 |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、`release business_engine`、`-ffloat-store`、`raster-widgets`，沿用资源基线 |

源码 PR 远端为 `jmgim6276-arch/tax_consult.app-available`（本机 `available`），Issue 留在 `jmgim6276-arch/caishui-suiyue`。用 `gh pr list --repo jmgim6276-arch/tax_consult.app-available --head feat/inline-report-preview-20260922 --state all` 定位本次 PR。

**辨认要点**：窗口仍为 `v0.2.0.914`，不能仅凭这个号码或 EXE 名称选版本。必须核对实际路径、源码 SHA 与清单。`program/library`、Excel/PDF workers、PPT 模板及运行环境随完整包一起保留。此前资料缺失来自误开 UI 壳，完整文库没有删除。

侧栏为智能算税、财务体检、票据分析、财税文库、合同下载，默认智能算税；五种彩色图标与模块 ID 保留。资源基线有 **149 篇文库、1506 项合同资料、54 个算税场景**。业务恢复与适用范围沿用[9 月 22 日验证](smart-tax-internal-validation-20260922.md)，不以独立账号版、自动更新演练版代替本业务版本。

## 本次改变与验证

- 生成财务或票据报告后，在原工作区下方展开文字／表格预览；显式全页和浏览器入口保留。完整图表由浏览器查看。同文件改参保留其他选择，更换文件仍清空企业参数与旧预览。详细行为与复跑命令见[本次记录](inline-report-preview-20260922.md)。
- 业务版实际编译、四组 Qt 流程／组件回归和 UI 壳静态检查通过；两种窗口尺寸的实际 Qt 截图与合成财报／票据生成记录在忽略目录 `build/inline-preview-verification`。视觉复核两项问题修正后，第 2/2 轮为 ship，范围见本次记录；旧完整阅读页和账号页的历史验收范围不因此扩张。
- 新完整包 `acceptance/bundled-windows/result.json` 已通过全部 5518 文件哈希、Windows 平台启动、149/1506 资料计数及财务／税务 HTML/PPTX 四份报告。开发工具已从验收进程 PATH 移除。除主程序外，5517 个依赖文件与图标资源基线哈希一致；预览 Qt 截图在 `acceptance/inline-preview`，四组测试日志在 `acceptance`。本交付记录只改文档，运行程序来自 `1022097…`。
- 本机 native-digit 导致的票据时间戳字形问题是[既有报告缺口](report-gap-closure-20260921.md)，本次未改输出正文。较早侧栏包曾出现一次彩色税务 PPT 页数异常，最终包和图标基线复验通过，根因仍未确认；原失败日志保留。
- 干净 Windows、真实断网、跨显示器硬件 DPI、生产账号、客户会计核准样本与客户发布未验。源代码 CI 和 Qt 截图不替代这些门槛。

## 下一次先做什么

1. 核对 `checkpoint/20260922-inline-preview-delivery`、远端 PR head、上述新包清单与 PR #84 依赖；从本交付记录检查点继续。
2. 使用“报告内嵌预览”完整包试读财务／票据结果，再按用户指定任务继续；不需要重新补文库。若处理既有票据时间戳或彩色 PPT 问题，保留同输入证据单独定位。
3. 每个提交继续填写 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step，并推送固定标签；核对远端标签与 PR head。合并、生产部署和客户分发尚未授权。

## 回退与知识收尾

- 回退本交付记录：源码 `checkpoint/20260922-inline-preview`，应用程序无需替换。
- 回退本次预览：新建独立 worktree 指向 `checkpoint/20260922-sidebar-icons-delivery`；运行整套“侧栏彩色图标”基线包。
- 再早的“侧栏顺序对齐”完整包运行源码为 `0c5f8cdf51bc3d45cd55e74d7c0b114763945e5d`，清单 SHA256 为 `05ce3df5d3f5e914265fb93e41fd1b3ee7c5f113588e9270a7d4c3eb3e624684`；保留供阶段回溯。
- 代码和当前流程文档已更新；规则沿用 AGENTS 检查点流程，未新增权限要求或写入宿主记忆。旧包、worktree、失败证据及构建文件保留，未执行删除清场。运行包已验证并登记；PR 待审阅／合并，不等于客户发布。
