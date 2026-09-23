# 当前版本与下次续做

核对日期：2026-09-23。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物；全部版本限内部开发。

## 固定身份

| 对象 | 身份与用途 |
| --- | --- |
| 本次源码检查点 | checkpoint/20260923-startup-dialog-lazy；分支 feat/startup-splash-icon-20260923 |
| 本次候选状态 | pending:checkpoint/20260923-startup-dialog-lazy；源码编译与本机 UI 验证通过，待按本提交生成完整包 |
| 已验证运行源码 | f37eefb8c542cdf59de09ceaa396362be95fe692；checkpoint/20260923-startup-splash-icon；首轮完整候选通过资源／报告验收，实际启动 2.24 秒，待以下新候选替换 |
| 本提交起点／回退 | f37eefb8c542cdf59de09ceaa396362be95fe692；checkpoint/20260923-startup-splash-icon；整个功能回退仍用股权交付检查点 |
| PR 依赖／目标分支 | feat/equity-transfer-dialog-20260923；依赖 [PR #86](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/86) 及前序 PR |
| 已验完整包／资源基线 | 用户文档目录 财税分析工具验收/股权转让对话框_20260923_完整业务版；入口 START.cmd |
| 基线 manifest.json SHA256 | 7ed487409cdf20bd0e656779afd734aeff48f6e969293fa34700e57aae1e5987；5518 个程序文件 |
| 基线 EXE SHA256 | 9e82973e8791118f42a63a7a86d511273fd1b4e207767c4f0ecf8e8f8eb27460 |
| 首轮完整候选 | 用户文档目录 财税分析工具验收/启动画面与窗口图标_20260923_完整业务版；manifest 904f23b666628bb4ebeb2fcf9a1a9f8ee760992f4c3c0b35ef9c962c72cffa12；5518 文件 |
| 新包拟用目录 | 用户文档目录 财税分析工具验收/启动画面与窗口图标_20260923_完整业务版_2；当前待按新源码打包 |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、release business_engine、-ffloat-store、raster-widgets |

源码 PR 远端为 jmgim6276-arch/tax_consult.app-available（本机 available），Issue 留在 caishui-suiyue。[PR #87](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/87) 已提交，当前 OPEN / DRAFT，待更新本次源码和新包；基线 PR #86 为 OPEN / DRAFT，股权表单背景额外复核仍待用户答复，不因本阶段启动画面通过而改变。

**辨认要点**：窗口仍为 v0.2.0.914，不能仅凭版本号、EXE 名称或时间戳选包，须核对实际路径、源码 SHA、清单。此前文库缺失来自误开 UI 壳；完整包的 **149 篇文库、1506 项合同资料、54 个算税场景** 必须保留。library、Excel/PDF workers、PPT 模板及环境一起交付。

## 本次改变与验证

- 蓝色 QSplashScreen、现有字体图形生成的 32／64px 窗口图标；启动画面最短 1.5 秒，主窗口准备好后关闭，较慢初始化会延长。无新品牌资产，账号连接不变。见[本阶段记录](startup-splash-icon-20260923.md)。
- 资料模块消除重复列表构建和重复根目录解析，首次打开时填充列表，保留完整目录、文件存在性及路径检查。
- 业务程序实际编译成功；可选账号入口编译成功（不代表生产账号验收）；资料 QtTest 15 PASS，2962 个资料／图片哈希通过；UI 壳静态检查通过。
- 实包首轮启动为 2.24 秒，进一步定位到五个未打开的计税对话框提前创建。现已首次请求创建并复用，先检查授权，股权／分红共用实例，月薪入口保持连接。新股权套件 7 PASS；劳务 4、个体户 3、开票 3、工资综合 5 PASS（均含初始化／清理，旧套件选功能槽）。
- 新源码无截图探针：独立运行 scale 1 Show／Hide 为 1525／1712ms，scale 2 为 1510／1676ms。并发编译时的 3325ms 失败保留，不作为正常无负载测量；后续以实际新包事件复核为准。
- 两轮视觉预算内，最终有效证据覆盖 480×300／960×600、原生标题栏和大小 HICON；独立视觉结论 **ship**。硬件 DPI、Explorer 文件资源图标和旧固定快捷方式未验。
- 首轮完整包已验文件与四报告；第二候选待本次源码提交后构建，再验证全部文件哈希、Windows 自检、149／1506 资料及四份财务／税务 HTML／PPTX。
- 基线股权功能与运行包已验证，仍保留其外观 `fix`；原验收见[股权迁移记录](equity-income-dialog-20260923.md)。既有票据时间戳字形和历史彩色 PPT 页数问题见[报告缺口](report-gap-closure-20260921.md)。干净 Windows、断网、生产账号、会计核准样本和客户发布未验。

## 下一次与回退

1. 推送对话框按需创建检查点，以该 SHA 从已验股权包复制全部依赖并替换程序；完成完整包验证后登记真实清单和源码 SHA，不用 UI 壳替代。
2. 核对本次 PR head、固定标签与 PR #86 依赖；新包完成后只从其 START.cmd 打开。旧窗口不会自动切换程序。
3. 每次提交仍需 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step 及固定标签。合并、生产部署和客户分发未授权。股权表单额外视觉轮次继续待用户答复。

回退本阶段：另建 worktree 指向 checkpoint/20260923-equity-dialog-delivery，运行整套“股权转让对话框”基线包。更早报告内嵌预览检查点为 checkpoint/20260922-inline-preview-delivery，应用源码 1022097f2f9bb6700ef6100edae0678e850b7b35、清单 e51866fbbcb438416df7a851f781e1cf9f7b42bf3cb8f347ecad9d5e4d68fd01。

代码和本次局部文档已同步；规则沿用现有流程，未修改宿主记忆。旧包、worktree、失败证据和构建文件均保留，未清场。
