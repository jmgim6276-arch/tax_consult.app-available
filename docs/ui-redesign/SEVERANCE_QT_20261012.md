# 补偿金测算模块阶段（2026-10-12）

任务：[Issue #60](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60)。本模块从固定 `checkpoint/20261011-knowledge-closeout`／`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 开始，独立工作树、分支 `shaggy-cheetah`；PR 目标为 `codex/integrated-financial-payroll-20261010`，依赖 OPEN／Draft、未合并的 [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)。不重复 cherry-pick PR101／102／98；PR101 历史检查 FAILURE 与 PR103 核对时三个 Source SUCCESS 均保留在 Issue 核对记录中。

用户已确认修改“补偿金测算”。原问题为通用表单缺少原版三组离职选项、解释布局、地区工资弹窗及六个帮助入口，结果仅展示摘要。本阶段按用户截图恢复页面结构，沿用 B 蓝白配色，直接展示原方法的完整结果正文，仅去除“原版计算过程与说明”标题；不删段落、不用摘要替换正文。

## 范围与共享协调

新增私有 `app/severancepanel.h` 与 `app/assets/severance/`；共享工作区仅在 `scenarioId == severance` 的表单、结果、单位和草稿分支调用私有逻辑。离开该页时恢复借用控件的原属性。`lastSalary` 仅在非 N+1 情形发送中性 0，原输入草稿保留；其他校验、权限、异步结果版本保护保留。隐藏字段全部归属私有表单，避免切换后遗留控件。

共享认领凭证：[首轮范围](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6121800660)、[条件工资桥接](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6121872879)。`docs/current-version.md` 只追加模块阶段；mainwindow、全局样式、公共接口、构建和资源清单均未修改。

## 数据、原方法与帮助材料

- 32 个地区值逐项采用用户两张弹窗截图，地区顺序与数值记录于 `SeveranceUi::Wages()`。用户明确要求页面不标“历史参考”；内部 [provenance.json](../../app/assets/severance/provenance.json) 记录截图哈希、年份未核实，不声明它们为最新官方工资。
- 原 `localAverage` API 实际接收年值，原方法 `/4` 为三倍月工资，`*3` 为三倍年工资免税限额。私有页面以元/月显示地区工资，转换一次为年值后传原 API；切换元／万元、切换页签和恢复草稿不会重复乘 12。原方法、日期分支、12 年上限及历史 oracle 全部未改。本阶段属于原版恢复，不是现行法规修订或法定规则认证。
- 七种说明直接来自 `qlzbcjdlg.cpp` 原常量文本，各有 7／10／8／7／9／6／12 段；只调整呈现样式。
- 四个帮助动画从现有 `seps` 材料恢复，原文件前六字节为 `PPPPPP`，恢复 `GIF89a` 后其余字节完全一致；帧数 256／69／143／213，原文件及恢复文件哈希均记录在 provenance。
- “不胜任工作”“客观情况变化”两个入口按原版非过错性辞退说明制作五步高亮演示，页面明确写“根据原版离职说明分步演示”。两者是本轮适配，不称已恢复原动画。六个窗口支持播放／暂停、从头播放、下一步、关闭；缺资源时显示完整包提示并禁用播放。
- 结果右键保留复制、保存、打开测算单及文库内两篇离职补偿文章。文章没有冒充原版动画。

## 本轮实际验证

Qt 5.9／MinGW 5.3.0 i686 真实编译智能算税测试程序及完整 `business_engine` Release；`-O2`、无全局 `-ffloat-store`，原单文件规则保留。进程内 ExecutionPolicy Bypass 仅用于仓库既有构建脚本，未改变系统策略。

智能算税定向及相邻回归 19 Pass／0 Fail／0 Skip（含 init／cleanup）；其中 6297 个独立原版函数／完整输出样例、54 个场景合同、22 行批量工资 oracle。新增三槽覆盖七种方式×元／万元完整正文相等、140 个边界组合、负数及非法小数、不重复年值转换、N+1 条件输入、清空保留输入、切页／草稿／过期异步结果、全部祖先内控件可见、真实文档高度、工资弹窗 32 行及六个帮助窗口实际播放。九项仓库静态检查另列，不能替代上述运行测试。

页面机械验证在 1248×828 和 1360×860 逻辑窗口运行；页、输入、说明、结果滚动最大值均为 0，文档实际内容完整容纳，字体不低于 12px。第一轮 19 张主页面／工资截图通过机械验证，帮助截图因 QMovie 不支持任意向后定位中断，保留失败记录。修复截图测试为实际连续播放后取帧，第二轮一次捕获 25 张主页面／工资／六帮助截图，未再扩增自动视觉轮次。第一轮发现页签首字和两组单选方向问题，第二轮修正；[最终评审](../../.impeccable/review/severance/final-verdict.json)结论为可评审候选，仍有页签键盘焦点边框对比不足、四个原 GIF 完整讲解帧未视觉核验两项。两轮预算已用完，额外一轮已向用户请求、尚待答复；仅继续独立装包／提交，不声称完整视觉通过或用户验收。

可复验命令（Qt／MinGW PATH 与包内 library 就绪后）：

```powershell
./build/smart-tax-test/release/smart-tax-test.exe severanceOriginalOutputAndLifecycle severanceViewportAndCapture severanceHelpPlayback sourceOracle restoredDialogOracle restoredWorkerOracle restoredTableOracle restoredPayrollOracle scenarioContracts boundaryAndValidation batchPlanningEngineAndWorkbook batchPlanningWorkflow monthlyPayrollWorkflow annualInlineResult annualAdjustedDeductions socialContributionIntegration sessionDraftsAcrossTemplates
```

本地原始构建／测试日志保留在 `build/severance/` 和 `build/smart-tax-test/severance-*.txt`；可提交证据摘要为 [severance-20261012.json](evidence/severance-20261012.json)，原用户截图不提交。

## 运行包、回退与续做

源码阶段 `ae34911cbd5976334d229857b9b2aef739181e63`／`checkpoint/20261012-severance-source`；包级交接 `checkpoint/20261012-severance-handoff` 仅更新文档，实际 Runtime 保持源码阶段 SHA。[PR112](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/112) OPEN／Draft，目标为约定整合分支。源码阶段远端 annotated tag 的 commit 及分支 head 已核对一致，push／tag 两个 Source checks SUCCESS；PR 与交接提交触发的 checks 另核对，不沿用旧结果。

独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261012_01/START.cmd`。候选 manifest SHA256 `1a6dd54133a73df7a4f2192c4b2ab94ea127954ca3942b78b474541107568700`；EXE SHA256 `e2a8acb687634befbd6a0f4c129bac91091207793c7ddf1aa744638ee0b66c24`。装包前基线 5523 项长度和哈希逐项通过；按清单复制，不带入未列出的本机运行状态；新增四 GIF 与 provenance，辅助目录新增验收说明，保留原 START.cmd。候选 5526 个运行清单文件、3 个辅助文件在实际运行后再次全量核对通过。

包内 `--update-health-check 0.2.0.914` 及 `--verify-install` 均 exit 0；使用候选自身的 library／workers／Python／PPT 配置，不靠外部文库路径。读取全部 149 篇文章和 1506 项合同，匿名示例 Excel 实际生成财务／税务 HTML 与 PPTX 四报告。既有 `tests/verify-integrated-exports.py` 核对四份报告非空、两个 PPTX ZIP／XML 与五风格按实际页面循环通过，财务 17 页、税务 21 页。本轮没有新增财税截图或全报告视觉等价声明。

已验收统一 `_02` 的 Runtime 保持 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，实际复核 manifest／EXE 哈希仍为 `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`／`9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。此模块候选不改写其统一交付结论。

用户验收操作：打开本模块候选 `START.cmd`，进入“智能算税 → 工资个税规划 → 补偿金测算”；依次选七种离职方式，查看解释、地区弹窗、测算／清空、元与万元切换和六个帮助入口。输入、解释、完整结果和底部入口须同屏，且无滚动；非过错辞退须显示上月工资；切页返回保留输入。

本模块源码回退从固定 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 另建工作树；运行回退用 `财税工资_统一整合_20261010_02` 整目录，不能覆盖单个 EXE。下一步先核对远端 PR112 head／交接标签及上述实际候选身份，按用户对额外视觉轮的决定处理剩余项，等待模块用户验收与整合负责人评审；未授权合并或客户发行。干净 Windows、生产账号、全部报告等价及截图工资适用年度仍未验。
