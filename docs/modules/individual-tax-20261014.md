# 个体户算税四模式同屏：Issue65 开发阶段

任务：[Issue65](https://github.com/jmgim6276-arch/caishui-suiyue/issues/65)，父任务：[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。本文件记录开发阶段，不是用户验收或完整包交付。

## 目标、授权与范围

用户需求 `C:/Users/10255/Desktop/模块增改说明/个体户算税.txt` 明确要求完成界面修改、交付新运行入口和提交 PR。参照截图 `屏幕截图 2026-10-14 114739.png` 的布局、控件、交互和文字，保留现有配色、字体、计算逻辑及数字；禁止结果滚动或裁切。现役截图为同目录 `114536.png`。验收窗口先核对为 MainWindow 最小 1248×828，另需覆盖 1360×860。

四种征收方式共用总收入、地区、取得方式和期间，各自计算、失效、保存。经营所得单项入口继续可达，`individual-company` 不纳入本面板。金额由原 SmartTaxEngine 计算，不改税务算法或原数值 fixture。

协调者：Codex / 本机 codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`；执行者真实 threadId `01a1359c-ac50-7242-92f8-c51dea3aaa57`。共享范围已有[实际回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/65#issuecomment-6160704901)：四个精确 individual 场景的 Workspace 路由、草稿、单位、失效、结果及保存；MainWindow 对应资料条目；私有面板/测试和工程登记；current-version 的模块条目。没有获得公共算法、公共 Dialog、全局样式等修改权。本阶段未修改这些公共实现，也未启动其他 Agent。

## 固定基线与现场

- 源码仓库 `jmgim6276-arch/tax_consult.app-available`，PR 目标 `main`。
- 业务 base `11d49319e2e39cd6be86ecff55def5d5366aa50e`，标签 `checkpoint/20261013-module-integration-closeout`。
- 独立工作树 `C:/Users/10255/.codex/worktrees/caishui-next-65-individual-tax`，分支 `codex/next-65-individual-tax`。
- 原工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/needy-snail`、分支及已有现场保留。
- 已读取文档快照 `checkpoint/20261013-next-round-launch-kit` → `acb29b26a1fcd561842793abad6f16bb71a9064e`。PR115/116 核对时均 OPEN/Draft，分别指向 main 和文档前置分支；它们是文档依赖，不改变 11d 业务起点。远端状态交接时再查。
- 本阶段检查点 `checkpoint/20261014-individual-tax-panel-stage1`，实际提交、远端核验和 PR 由 Issue65 登记。

## 本阶段实现和合同

私有 `app/individualtaxpanel.h` 保持四个独立 CalculatorController、结果和配置快照。共享字段变化失效四种结果，局部字段只失效对应结果；离页或权限失效清除结果并使过期回复无效；输入和单位在返回时保留。保存时复用 Workspace 原完整结果渲染，包含所有结果行、说明、口径及不可变归一化参数，不只保存可见摘要。

社保和专项扣除调用已有原生 Dialog。确认回填，取消保留原输入；重开恢复已选状态，规则指纹不再有效时拒绝计算及保存。`monthlySpecialCents` 才是本页面的月专项扣除，不使用 `previewMonthlyCents`、其他月扣除或年度折算合计。默认样本的预览合计 10500 与专项 8900 是不同定义，不能互换。

## 本轮实际验证

Qt5.9 / MinGW5.3 i686，测试 release；完整业务版另行构建，不能拿测试程序当完整交付包。原数值 oracle 未改；差值判定保持 `< 0.000001`。

| 运行 | 实际结果 | 内容和证据 |
|---|---|---|
| 私有 round1 | 4通过 / 6失败 / 0跳过 | 新增适配错误地投递跨场景输入并要求 fixture 不存在的 balance 键；原 fixture 未改。测试退出码当时未独立保存，不能从包装命令的0推断成功。 |
| 私有 round2 | 6 / 0 / 0，退出0 | 12组原fixture税额、完整保存、1248×828正文适配、个体→工资/经营所得/个体公司→个体、单位/权限/过期回复。 |
| 私有 round3 | 已完成2项通过，弹窗断言失败；整轮被终止，退出-1 | 1176组双单位已通过；原Dialog重开只恢复state，confirmed需要本次重新确认，测试误读契约且断言返回使模态等待。只终止经路径核实的测试进程26272。 |
| 私有 round4 | 7 / 1 / 0，退出1 | 测试误将预览10500与专项8900比较；通过阅读原Dialog Refresh及DeductionResult字段核对定义。 |
| 私有 round5 | 8 / 0 / 0，退出0 | 原1176组逐项以元/万元两单位核对；弹窗确认/取消/重开选择与预览、专项回填、规则失效及前述界面合同。 |
| 共享定向 round1 | 10 / 0 / 0，退出0 | sourceOracle 3564组、dialogOracle 8745组、54场景合同、calculationExamples、boundaryAndValidation、presentationContracts、sessionDraftsAcrossTemplates、salaryMeasurementIntegration。 |

证据位于本工作树 `build/individual-tax-panel-test/`：`test-results.txt`、`test-results-round2.txt` 至 `test-results-round5.txt`、`shared-regression-round1.txt`，原失败记录保留；归档副本见本目录的 `individual-tax-20261014-evidence/`。测试程序不是交付程序。各轮 GUI 串行向协调者登记/释放，未截图，未干预用户现役包进程。

完整业务版实际编译退出0：在 `build/business-engine` 执行 `qmake.exe ../../app/caishui-ui-shell.pro CONFIG+=release CONFIG+=business_engine CAISHUI_APP_VERSION=0.2.0.914` 和 `mingw32-make.exe -j4`。生成 EXE SHA256 `ce41f58b989fc67a6fba8a063ed0fdf375d27be73679e61c8b0b4d14a24e27a8`；CXXFLAGS含 `-O2`、无全局 `-ffloat-store`，原注销源码单文件 `-fno-float-store` 规则保留。此处仅声明编译通过，未生成新完整运行包、未作包级运行验证。

九项本轮静态脚本均退出0：header-syntax、python-reference、report-period、report-output-path、report-assets、business-adapter、input-pipeline、excel-parser-build、ui-shell 的 `tests/*-regression.ps1`。`git diff --check` 通过；impeccable layout机械检测返回空列表，不能由此推定C++原生视觉通过。

本工作树新编的私有测试 EXE SHA256 `819acc0b8d158b1a405aaedb59954aff34864d1d33ca9414a7dc55f5880533da`；共享测试 EXE SHA256 `6b627a660452f53f54be552a032cfaf11761e509ef5fe0204364725525a976bd`。共享目标在同一构建目录执行 `qmake.exe -o Makefile.regression ../../tests/smart-tax-test.pro`、`mingw32-make.exe -f Makefile.regression -j4`，复用本树当轮编译的公共对象；没有拿旧整合二进制当新源码验证。测试产生的根目录 `sample-contracts.json` / `scenario-registry.json` 保留、不纳入本提交。

共享回归实际命令：

```text
smart-tax-test.exe sourceOracle dialogOracle scenarioContracts calculationExamples boundaryAndValidation presentationContracts sessionDraftsAcrossTemplates salaryMeasurementIntegration -o shared-regression-round1.txt,txt
individual-tax-panel-test.exe -o test-results-round5.txt,txt
```

## 待决策与剩余验收

1. 用户待答：参考图三个核定模式的公式文字写“减附加税”，但参考金额与现有算法没有减。算法和数字保持原样；文字按实际算法修正，还是保留原文并显示差异说明，需要用户裁决。当前只展示原引擎结果摘要及已有 notes，公式全文尚未完成。
2. 用户待答：本任务是否允许最多两轮集中原生截图。旧视觉预算不重置，未收到答复前不截图。当前几何断言不替代视觉验收。
3. 补齐获准公式和参考交互、帮助/税率表/原成本说明入口的逐项对照；完善 1360×860 与完整正文无滚动核验。当前不是最终布局验收。
4. 受影响完整共享回归尚未完成，原全套有无条件截图入口；不得仅凭 SYY_SKIP_CAPTURE=1 声称全套零截图。未运行范围与已通过定向范围分开。
5. 需要冻结最终源码后生成新的完整 business_engine 包、核对 manifest/EXE/资料/worker/PPT 运行环境，运行包级验证，再交本会话用户试用。没有用户验收结论，也不自行合并。

## Runtime、回退与既有未验

现役包未变：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`，runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。

2026-10-14只读复核5530文件：存在及长度全部匹配，5528 SHA256匹配，两份费用报销模板（横版3行、竖版6行）与manifest不符，未覆盖文件或改旧清单。新包如何继承需明确记录，不能隐去差异。新整合包整体验收独立待记；奖金额外压缩39px历史压力失败；干净Windows、生产账号、全部原报告等价仍未验。

运行回退选择整个 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/`，入口 START.cmd；runtime `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`。源码回退另建独立worktree于11d或本阶段检查点，保留当前工作树、旧包、未提交内容和失败证据。续做先读Issue65实际答复/本记录/current-version，核对分支、HEAD、工作树和远端PR/tag，再继续，不复跑旧Issue5261。
