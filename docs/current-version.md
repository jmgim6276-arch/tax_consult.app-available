# 当前版本与下次续做

核对日期：2026-09-23。关联 [Issue #16](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16) 和 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物；全部版本限内部开发。

## 固定身份

| 对象 | 身份与用途 |
| --- | --- |
| 本次源码检查点 | checkpoint/20260923-equity-dialog；分支 feat/equity-transfer-dialog-20260923 |
| 本次运行状态 | pending:checkpoint/20260923-equity-dialog；新完整包待生成并验证 |
| 源码起点／回退 | 46c1d1a03b0d5004bd66304b7bc74bd6373b8957；checkpoint/20260922-inline-preview-delivery |
| PR 依赖 | 目标 feat/inline-report-preview-20260922，依赖 [PR #85](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/85) 及前序 PR |
| 已验完整包／资源基线 | 用户文档目录 财税分析工具验收/报告内嵌预览_20260922_完整业务版；入口 START.cmd |
| 基线应用源码 | 1022097f2f9bb6700ef6100edae0678e850b7b35；checkpoint/20260922-inline-preview |
| 基线 manifest.json SHA256 | e51866fbbcb438416df7a851f781e1cf9f7b42bf3cb8f347ecad9d5e4d68fd01；5518 个程序文件 |
| 新完整包计划目录 | 用户文档目录 财税分析工具验收/股权转让对话框_20260923_完整业务版；尚未登记为已验 |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、release business_engine、-ffloat-store、raster-widgets |

源码 PR 远端为 jmgim6276-arch/tax_consult.app-available（本机 available），Issue 留在 caishui-suiyue。以本次分支名查询 PR，实时核对状态和 head。

**辨认要点**：窗口仍为 v0.2.0.914，不能仅凭版本号、EXE 名称或时间戳选包，须核对实际路径、源码 SHA、清单。此前文库缺失来自误开 UI 壳；完整包的 **149 篇文库、1506 项合同资料、54 个算税场景** 保留。library、Excel/PDF workers、PPT 模板及环境必须一起交付。

## 本次改变与验证

- 股权卡片和分红搜索入口打开独立 QGQDlg，含主体、双方、价格、对应实缴投资、比例与关联关系。金额按本次转让部分填写，不重复乘比例；原计算规则和说明未改，见[迁移记录](equity-income-dialog-20260923.md)。
- 实际业务构建、新股权 6 PASS（含 162 组原文基准）、劳务 4 PASS、个体户 3 PASS、开票 3 PASS、工资综合 5 PASS、UI 壳静态回归通过。PASS 数含初始化／清理；旧对话框只运行相关功能槽。证据在忽略目录 build/equity-dialog-verification。
- 两轮新对话框 Qt 截图覆盖 940×760、720×520，合成输入、几何零失败、Consolas 13px。最终复核 **fix**：页签工作面已白，输入滚动表单仍暖灰。额外一轮已询问但未获答复，暂停该外观修正与捕图；功能、包验收独立继续，不标为视觉通过。
- 基线包曾通过 5518 文件哈希、Windows 启动、149/1506 资料及四份财务／税务 HTML/PPTX。本次新完整包尚待验，不混用历史证据。
- 既有票据时间戳字形和历史彩色 PPT 页数问题见[报告缺口](report-gap-closure-20260921.md)，本次不改原报告。独立账号／旧阅读界面的结论不扩张；干净 Windows、断网、硬件 DPI、生产账号、会计核准样本和客户发布未验。

## 下一次与回退

1. 核对本次标签、PR head、PR #85 依赖及完整包清单；勿打开同版本号的旧壳。
2. 先将本检查点构建的 EXE 放入新完整包，核对资料和全部文件，运行 Windows 随包验收。外观追加轮次待用户答复；拟在控件创建及命名完成后应用局部样式，再仅复核背景。
3. 每次提交仍需 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step 及固定标签。合并、生产部署和客户分发未授权。

回退对话框：另建 worktree 指向 checkpoint/20260922-inline-preview-delivery，运行整套“报告内嵌预览”基线包。更早 checkpoint/20260922-sidebar-icons-delivery 对应“侧栏彩色图标”包，应用源码 2336058c0f3ff0df5056229585b96c6f7412b897，清单 SHA256 9c673c72f461a87a4daa4cc1f5e19d2533286c49e80a9d648a76c8613c93cbd7。

当前代码、设计及流程记录随阶段同步；未新增权限要求或宿主记忆。旧包、worktree、失败证据和构建文件均保留。
