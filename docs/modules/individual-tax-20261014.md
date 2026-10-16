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

## 阶段1历史待办（1–4现已完成，见阶段2）

1. 用户待答：参考图三个核定模式的公式文字写“减附加税”，但参考金额与现有算法没有减。算法和数字保持原样；文字按实际算法修正，还是保留原文并显示差异说明，需要用户裁决。当前只展示原引擎结果摘要及已有 notes，公式全文尚未完成。
2. 用户待答：本任务是否允许最多两轮集中原生截图。旧视觉预算不重置，未收到答复前不截图。当前几何断言不替代视觉验收。
3. 补齐获准公式和参考交互、帮助/税率表/原成本说明入口的逐项对照；完善 1360×860 与完整正文无滚动核验。当前不是最终布局验收。
4. 受影响完整共享回归尚未完成，原全套有无条件截图入口；不得仅凭 SYY_SKIP_CAPTURE=1 声称全套零截图。未运行范围与已通过定向范围分开。
5. 需要冻结最终源码后生成新的完整 business_engine 包、核对 manifest/EXE/资料/worker/PPT 运行环境，运行包级验证，再交本会话用户试用。没有用户验收结论，也不自行合并。

## Runtime、回退与既有未验

现役包未变：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`，runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。

2026-10-14只读复核5530文件：存在及长度全部匹配，5528 SHA256匹配，两份费用报销模板（横版3行、竖版6行）与manifest不符，未覆盖文件或改旧清单。新包如何继承需明确记录，不能隐去差异。新整合包整体验收独立待记；奖金额外压缩39px历史压力失败；干净Windows、生产账号、全部原报告等价仍未验。

运行回退选择整个 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/`，入口 START.cmd；runtime `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`。源码回退另建独立worktree于11d或本阶段检查点，保留当前工作树、旧包、未提交内容和失败证据。续做先读Issue65实际答复/本记录/current-version，核对分支、HEAD、工作树和远端PR/tag，再继续，不复跑旧Issue5261。


## 阶段2源码冻结（2026-10-14）

R10“2允许”授权最多两轮集中截图，R11“同意”确认按实际算法纠正三核定公式的“减附加税”，算法、金额和原oracle不变。查账说明使用实际输入与引擎结果，不硬编码参考图不一致数值。三核定示例67487.35/67685.24/94783.13保持；实际查账示例所得额5637810.40、税1590483.64。

补齐税率表、原成本资料入口、字段提示及禁用灰色状态；完整报告计算完成即缓存，避免保存时间戳变动。没有修改公共算法、Dialog或全局样式。

| 实际验证 | 结果及限制 |
|---|---|
| 初次无截图/公式定向 | 8/1/0及2/1/0，退出1；旧Makefile缺少新增头文件依赖，仍链接旧渲染对象。失败日志保留，所有目标重新qmake后构建。 |
| 私有功能重验 | 9/0/0，退出0；正式样式无截图定向亦9/0/0。 |
| 第1轮截图 | 私有10/0/0，共享77/0/2，退出0；私有未加载正式字体/样式，13图不作为正式视觉通过，仍计入预算。 |
| 第2轮截图 | 私有10/0/0，共享77/0/2，退出0；正式Fusion、Microsoft YaHei UI10、原qss。13图逐张复核：1248×828及1360×860空白、四结果、无扣除、万元、错误及3弹窗，正文无滚动无裁切。 |
| 共享全套 | 原3564函数例、8745 oracle、54场景、ABA及完整保存；2跳过是原按需batchPlanningLayoutCapture、salaryMeasurementCapture。原libpng iCCP警告保留。 |
| 构建/静态 | 完整business_engine Release -O2编译退出0，全局无-ffloat-store；九项原静态脚本重跑均退出0，diff --check通过。 |

截图2/2已用，不再追加。各轮私有原图及日志在同目录evidence；共享每轮22图保留于build/individual-tax-panel-test/round1-shared-capture及round2-shared-capture。SYY_SKIP_CAPTURE不能抑制这些原入口，已如实计入。最新三EXE与源文件hash见stage2-artifact-hashes.json。测试与完整EXE采用相同最终应用源码，之后仅文档变化；测试截图不是完整EXE自身截图。

源码提交ee93e75c7976c6abb8718b0686ae326b7cd6d336 / checkpoint/20261014-individual-tax-source；其文档追加曾经PowerShell管道编码损坏，首次push网络失败，本次独立文档修正保留历史、不改应用代码。修正文档检查点checkpoint/20261014-individual-tax-source-docfix。完整EXE SHA256 0a9de6f20e96e39d549db7316393a357b0c8f1ba36ab1be06b8d6621fb771c96。Runtime pending，下一步新目录完整包核验。已获准继承两模板实际文件并披露旧清单差异，不覆盖旧包。用户验收待新包交付；执行者不合并。


## 完整候选交付（2026-10-14，用户验收待记）

入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261014_01/START.cmd`。运行源码 `ee93e75c7976c6abb8718b0686ae326b7cd6d336` / `checkpoint/20261014-individual-tax-source`；交付文档检查点 `checkpoint/20261014-individual-tax-delivery`，文档head不冒充运行源码。manifest SHA256 `c9277131079dc3203f1218e088831e09748c368c408532ff6494ba6b53d8b9dc`，EXE SHA256 `0a9de6f20e96e39d549db7316393a357b0c8f1ba36ab1be06b8d6621fb771c96`。源码冻结后无应用代码/样式更改，正式截图对应源文件hash在stage2-artifact-hashes.json，app树身份在package-identity.json。

由20261013_01完整包声明的5527运行文件和3辅助文件复制，加本模块说明共4辅助文件，替换仅新目录EXE；原资料、worker、Qt/PDF/PPT环境继承。两份模板旧expected/actual/sourcePackage记录见package-identity.json及新manifest，实际内容未还原旧清单；相关模板验收单列。生成后和运行后全部5531文件长度/hash匹配。旧包/旧manifest/旧进程43060未改。

实际命令（均本工作树运行，无截图）：

```text
python tests/verify-smart-tax-internal.py --package C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261014_01 --evidence build/package-verification --workbook C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261014_01/匿名示例.xlsx --platform windows
python tests/verify-integrated-exports.py build/package-verification/reports.json build/package-export-result.json
powershell -NoProfile -ExecutionPolicy Bypass -File build/verify-candidate-window.ps1
```

Python实际路径为 `C:/Users/10255/AppData/Local/hermes/hermes-agent/venv/Scripts/python.exe`。验证脚本移除开发工具PATH及SYY/PYTHON/QT/QML环境注入，加载包内qwindows.dll：health退出0、verify-install退出0；149篇文库/1506合同；financial/html、tax/html、financial/pptx、tax/pptx四类实际输出通过。财务17页及税务21页PPTX ZIP CRC、全部XML/rels与五模板逐页循环通过，导出结构脚本退出0。这些是匿名同机运行，不宣称全部原报告等价。

窗口首轮脚本误匹配启动splash，关闭等待失败退出1；经绝对路径核实仅终止候选PID50672，失败凭证保留。脚本改为版本标题匹配真实主窗口，候选PID43108实际创建窗口、响应WM_NULL、WM_CLOSE正常退出0。无产品代码更改、无额外截图。结束已通知协调者释放GUI槽。

证据：package-verification-result.json、package-export-result.json、package-window-round1.json、package-window-result.json、package-identity.json；原health/four-reports日志及实际匿名报告保留build/package-verification。完整包验证不替代用户验收。下一步用户通过上述精确入口试用四种计算、选项/编辑确认取消、单位/切页/保存/资料链接；验收记录日期、范围、候选身份与PR head，之后由协调者核对并合并，执行者不合并。

回退仍为20261010_02完整目录；源码另建11d或本次source标签工作树，保留本现场。新整合包整体用户验收、干净Windows、生产账号、全部原报告等价未验；奖金额外压缩39px历史失败及两报销模板差异保留。旧Issue5261不重做。


## 2026-10-15 用户补充：个体户页面只用元

用户新增文件 `C:/Users/10255/Desktop/模块增改说明/个体户税/个体户算税.txt` 要求在原任务基础上去掉四个个体户场景页头“全部分类”按钮和金额单位控件，固定元；月社保与专项扣除沿用原有两个弹窗。本次仅改 `app/smarttaxworkspace.cpp` 中精确个体户场景的可见性和单位守卫及私有测试；原社保/专项 Dialog、全局样式和税务算法没有改。

Qt5.9/MinGW5.3下完整business_engine、private和shared三个目标都重新qmake并串行构建通过。第一次调用缺工具链PATH、随后并行make因子进程环境和共用构建目录失败，之后串行重建成功。业务EXE SHA256 E45CFC84D085F9105AFA7257FB760743096C9BE1FCAA2C44615281F471916860；所有本阶段源/目标哈希在 `individual-tax-20261014-evidence/stage3-build-hashes.json`。

原1176个税务引擎oracle（元/万元）3/0/0退出0，只覆盖计算值。共享 `uiLifecycleAndCapture` 在操作号I65-SHARED-NOCAP-20261015-B01下3/0/0、退出0、22.677秒；app源F67D4680…、shared测试源FD3397E1…和EXE03337961…一致；PID未记，保留缺项。SYY_SKIP_CAPTURE=1，函数内全部grab受保护，实际0图。

私有导航及两个原生弹窗用例日志4/0/0：证明四模式隐藏返回/单位、试切万元仍固定元、切出/返回时万元草稿归一为元，并检查工资/business-income/individual-company返回显示；社保/专项确认取消和过期规则继续复用旧Dialog。日志实际源码SHA F2EC2AE8…、EXE283A1FBC0…；分配操作号前登记给协调者的是旧SHA F245AC64…，因此该日志不绑定批准时冻结版本，不能声称精确冻结验证通过。包装器漏采OS退出码，真实exit未知。进程49828已于2026-10-15 14:20:46+08退出；无截图；未重跑。截图预算仍2/2，旧截图不证明本次移除控件后的外观，新视觉未截图验收。

Coordinator paused further automatic GUI runs after withdrawing the exact-frozen-build claim. Its Issue65 receipt write was rejected by automatic review as "blocked by policy"; no alternate channel was attempted. The earlier `_20261014_01` candidate and PID 37024 were left unchanged. Source rollback uses a separate worktree at the PR117 base or common baseline; runtime rollback uses the full `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/` directory.

## 2026-10-15 supplement delivery record (user acceptance pending)

The code and tests are committed locally at `23e4b64357adc8c60bb33844c4e24d5d3e016bcf`, checkpoint `checkpoint/20261015-individual-tax-yuan-only`. Draft [PR117](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/117) targets `main`; its base is the prior PR head `1444bf712430cd4c32350c530062343cba10f413`. Push failed with connection reset. The remote PR and its three SUCCESS checks still refer to that old head and do not validate this commit. The Issue65 coordinator receipt write was rejected by automatic review as "blocked by policy"; no bypass was attempted.

Candidate package: `C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261015_01/START.cmd`. Runtime source is `23e4b64357adc8c60bb33844c4e24d5d3e016bcf`; EXE SHA256 `e45cfc84d085f9105afa7257fb760743096c9be1fcaa2c44615281f471916860`; final manifest SHA256 `d23b740ec693a71c57a2732e107f5cd56b1252f2c628491d49e2f25aacdf1375`. It contains 5527 runtime and 4 auxiliary files; all 5531 declared files passed hash verification after the metadata update. Health, install verification, and generation of four HTML/PPTX report types exited 0, with 149 articles and 1506 contracts. ZIP/XML/relationship/page-count report structure checks were not run. The runtime command read the pre-update manifest `8f2f9d949af1b7db34a1f2b89fa738bbfbb38ff567fd0140014127f5a3bd9149`; only verification-status metadata changed afterward. This establishes same-host health/install/four-report generation, not complete report parity, clean-Windows readiness, production-account behavior, or user acceptance.

Package verification start/end times and process PID were not recorded; log timestamps establish output-file creation only. The product main window was not started and screenshot count is zero. The private GUI log's source/EXE hashes differ from the registered frozen hashes, and its wrapper did not capture the OS exit code; it remains unverified for the exact registered build and was not rerun. The shared no-capture targeted result, 1176-case engine oracle, serial builds, and source hashes are documented above and in `individual-tax-20261014-evidence/`. The historical screenshot budget is 2/2; no further screenshots were taken.

The two expense-reimbursement templates retain their actual inherited content, which differs from the old manifest expected hashes; the new manifest records those differences. Neither the older `_20261014_01` candidate nor the old integrated package was modified. Source rollback: a separate worktree at PR117 base `1444bf712430cd4c32350c530062343cba10f413` or shared baseline `11d49319e2e39cd6be86ecff55def5d5366aa50e`. Runtime rollback: the complete `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/` directory. Next: resolve normal Git push, verify remote PR head/tag/checks, then user acceptance against the exact candidate and source identity; coordinator reviews dependencies and merges after acceptance. The execution agent does not merge.


### Remote checks after submission

The delivery commit `8aff0a202d9a7544e2d7b881c0a1a872845603d2` is the current remote PR117 head. All three `regression-checks` runs concluded FAILURE without starting a runner. GitHub's annotation says the job was not started because recent account payments failed or the spending limit needs to be increased. This is a CI billing/account blocker; these runs do not report source-test failures and must not be described as passing. Run IDs: `38694014875`, `38694007958`, `38694008338`. Existing source checkpoint tag peels to `23e4b64357adc8c60bb33844c4e24d5d3e016bcf`; delivery tag peels to `8aff0a202d9a7544e2d7b881c0a1a872845603d2`.

The documentation-only follow-up checkpoint `checkpoint/20261015-individual-tax-check-status` became the PR head. Its three checks likewise concluded FAILURE before runner startup with the same GitHub account billing/spending-limit annotation. No source test ran on that head. A later local documentation correction has not been pushed after repeated connection resets; the actual PR head remains `b2045989640c883910f63203a17ee4bd72642397`.
