# 税负率控制测算：双场景内联正文

## 2026-10-16 输入框下沿裁切补充

最终交付：源码`e95f911a6baa7feef4c3129fcadf122b36188951`、远端PR129及peeled input-frame标签一致，PR OPEN/Draft。共享VAT定向3/0/0。该head三个远端checks均FAILURE，jobs116799915172/116799903871/116799904148逐项annotation为账户付款/支出额度导致未启动。候选03完整入口`C:/Users/10255/Documents/财税分析工具验收/税负率控制_20261016_03/START.cmd`；5530项哈希/大小全部匹配，无缺失/额外文件，身份见candidate-03-identity.json。manifest `060bd5ec66008aa4a0fbd7c4db1c188ee708addbe6db358045c0904b6c963d35`，EXE `bf4c85bc04e9c81152b2a15cfc424a655c2c9e9b127941c3364a4034aedeb32e`。

协调ID `I79-CANDIDATE03-STARTUP-20261016-B01`，在核对命令文件SHA `b6f014967c6e43d0c4cd708637e4f9d01caefef1f2b91afd7e2c542e52b19140`和1712 runner后获准单次启动。UTC03:49:15.370–03:49:21.470，launcher12776/app39204直接父子；正式主窗响应WM_NULL，WM_CLOSE后双方OS exit0，forced_reap=false，overall_released=true。CIM精确路径及两PID/直接子进程剩余0。日志`candidate-03-startup-B01-run.txt` SHA `5bd5464500fea9d0e8b560f063f0e8cbde22b2491c20f7fe730237de6d3561a4`。0截图/输入/保存，其他包及旧02运行进程均未触碰。manifest保留生成时pending，后验日志单列；不是完整包交互/报告或用户页面验收。文档检查点`checkpoint/20261016-tax-burden-input-candidate`；下一步用户验收候选03输入框完整显示，绑定运行e95f911和最终PR head，未获验收前不合并。回退保留旧02完整目录，源码另树41f569c或固定11d，统一运行回退仍20261010_02。

用户截图SHA256 `4e38b7266430b1cd1c08d961aa24772b315be7dcdda118a36921b90970daddd3`，要求数字输入框完整显示，其余确认要求保留。协调者回执允许VAT双场景burden/outputRate/creditBase/credit/sales尺寸约束及私有pageLifecycle几何测试；不改公共QSS、金额算法、行业参考弹窗或其他场景。起点41f569c，检查点`checkpoint/20261016-tax-burden-input-frame`。

公共样式min-height:34px与VAT的固定26px冲突；焦点态样式需求38px、实际36px。五控件局部覆盖min-height:0后保留26px外框、继承原边框和焦点样式。原源码样式尺寸回归6通过/24失败，修复后最终私有7/0/0。测试覆盖1248×828、1360×860及两个入口，逐个正常/焦点状态，错误状态、完整可见区域差集为空、字体内容高度、完整结果、原金额、双轴0滚动和A→salary→A。没有放宽原判定。第一次仅visibleRegion.contains探针未复现，`input-clipping-20261016-red.txt`实际通过；有效失败证据为`input-style-20261016-red.txt`，初步green及最终严格区域检查分别在同目录green/final日志中保留。完整业务版Release编译exit0，EXE SHA256 `bf4c85bc04e9c81152b2a15cfc424a655c2c9e9b127941c3364a4034aedeb32e`。

本补充无截图，预算仍2/2。用户实际界面验收、新候选包启动另行记录；旧_02和统一包不覆盖，历史共享月薪1px失败、奖金39px失败、干净Windows/生产账号/全部报告等价未验继续保留。

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/79 。父任务Issue66。
固定基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；独立分支 `codex/next-79-tax-burden`，PR目标main。
执行工作树 `C:/Users/10255/.codex/worktrees/caishui-next-79-tax-burden`；原obscene-cobra工作树保留。

## 授权和共享边界

用户任务文件要求完成页面改版、自测、新完整运行入口和提交PR，已授权本范围实施。
协调回执：https://github.com/jmgim6276-arch/caishui-suiyue/issues/79#issuecomment-6168335927 。
协调者Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`；执行回邮 `01a135a7-d4bd-75e0-ba34-f8a4b46e5d2b`。
共享修改仅工作区vat-sales/vat-credit入口、表单、草稿、固定元和结果显示；共享测试仅对应UI合同和截图IO guard。引擎、mainwindow、全局样式、公共接口保持原实现。

## 本次行为与原文来源

两张用户参考图已移至 `C:/Users/10255/Pictures/Screenshots/第二阶段/税负率控制测算/`，文件名仍为 `屏幕截图 2026-10-14 200923.png` 和 `屏幕截图 2026-10-14 200939.png`。实际复核SHA256分别仍为 `73d6ab4b5ad17fab84732deae9386742e2c041e54e3d3ad28d72bb02c44f0a9e` 和 `46daa30e114aca0cb3bd7dde28586362bb12ecc666e48813c79d2d6408bc5f31`，未换参考版本。

- 两种倒算同屏，固定元；移除本页问号、全部分类和单位选择。
- 可选进项不含税金额只记录草稿，不加入引擎请求。原 `qsflkzdlg.cpp` 第189行读取该值，但203行计算未使用。
- 结果栏显示原calc1四段、calc2两段完整计算正文，不使用省略摘要。数值取不可变的引擎结果；原完整HTML保存及输入信息保留。
- 79-R1用户裁决：原价税合计说明 `不含税金额 ÷ (1 + 税率)` 改为 `不含税金额 × (1 + 税率)`；原算法一直为乘法，数字不变。除这一公式符号外不改写原计算正文。
- 参数变更使两组结果失效，两个清空操作各自独立；主计算保持worker及过期结果保护，次计算保持同步引擎。
- 两个底部说明使用原seps/zzssfl、zzssflyc动画；准备脚本只在新目录将前六字节PPPPPP恢复GIF89a，其他字节不变。新资源provenance记原始与恢复后的SHA。
- **79-R3用户裁定（2026-10-15，本轮续做委托）**：用户先说明复用开票加点中的企业毛利率弹窗；未指定该弹窗中毛利率数值要作为VAT税负率回填。用户随后明确“好 的 你 接 管 ， 继 续 未 完 成 的”，执行Agent据此采用先前建议：VAT页面取Issue84的行业增值税历史参考值，交互复用企业毛利率弹窗的选择/确定/取消模式，不复用毛利率数据。
- VAT数据来源：Issue84用户提供的行业增值税税负率参考图 `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-14 210914.png`，SHA256 `15dae44ba0a014371eadb37ac0fe92fcd50718d7aefae51e386a0be66d4f3263`，20项依次为农副产品加工3.5、食品饮料4.5、纺织品（化纤）2.25、纺织服装/皮革羽毛（绒）及制品2.91、造纸及纸制品5、建材产品4.98、化工产品3.35、医药制造业8.5、卷烟加工12.5、塑料制品业3.5、非金属矿物制品5.5、金属制品业2.2、机械交通运输设备3.7、电子通信设备2.65、工艺品及其他制造业3.5、电气机械及器材3.7、电力、热力生产和供应业4.95、商业批发0.9、商业零售2.5、其他3.5。数据作为历史测算参考，不宣称为现行官方行业税负率标准。
- 弹窗交互参考只读固定源码 `120e170d1b8c8e05eff2f534ad575f9e65a2f289:app/invoiceupliftpanel.h`，SHA256 `bbfd9b9ac1d6c3d384d485a4a72267f56e1846d96b3822285eeaa939806c7033`，其中`Margins()`含22项企业毛利率，`MarginDialog`提供选择/确定/取消交互。本任务只复用交互合同；不复制开票加点业务组件、不引入这22项毛利率。
- 新弹窗选择确认时回填对应VAT参考百分比；取消不改值；手工修改税负率时撤销行业选择标记；VAT双场景切换草稿记住行业索引，避免相同税率对应多个行业时恢复成错误行业。影响范围仅私有 `taxburdenpanel.h` 行业参考数据/弹窗，以及共享 `smarttaxworkspace.cpp` 的 VAT burden 字段行点击行为和该场景 `CaptureDraft`/`RestoreDraft` 的行业索引。唯一业务消费者为 `vat-sales` 与 `vat-credit` 双场景；没有新增公共接口或金额算法修改。新增选择/取消/重复值类型数据/手工改值/切换恢复测试已通过；精确Issue记录和协调者回执待回写。

## 验证及视觉预算

79-R2用户批准本次额外最多两轮集中截图，当前新增0/2，历史消耗保留。原生GUI须独立串行开始ID；offscreen检查不代替原生字体、画面或用户验收。

- 私有测试首轮建模问题：HTML渲染会折叠段首空格；原对话框oracle未提供引擎附加VAT行。修正测试为实际渲染全文及逐一比较全部原oracle字段，并独立验证VAT。首次失败日志保留，不改原oracle。
- 私有测试5Pass/0Fail/0Skip（含init/cleanup，offscreen）；两场景各108组原数值、完整正文及页面生命周期。offscreen字体缺失警告保持可见，几何仍待原生确认。
- 共享定向回归9Pass/0Fail/0Skip（含init/cleanup，offscreen）：sourceOracle 3564、dialogOracle 8745、54场景合同、calculationExamples、boundaryAndValidation、presentationContracts、recordingTaxBurdenDual。后者SYY_SKIP_CAPTURE=1只关捕图IO，全部断言和完整保存仍执行。
- 九项仓库静态回归通过；git diff --check通过。Impeccable layout detector输出空数组，不能认定其覆盖Qt/C++布局。
- 原生许可 `GUI-79-N0-20261014-2058`：private pageLifecycle 3Pass/0Fail/0Skip（含init/cleanup），9027ms，0图。1248×828/1360×860×两入口，实际文档高度、全部可见滚动区、固定元、独立清空、错误、salary往返草稿通过。测试EXE SHA256 `f3b78b41a8f0ab50669a089aa616a9b5e3f8deecf45ed02926e8d8e1378bad89`，已自然退出并回执释放桌面。
- 完整business_engine Release编译通过，Qt5.9/MinGW5.3 i686、-O2、全局无-ffloat-store；EXE SHA256 `49f3a405a48b53a6dc1819b7d3b76feefc5ca57ebcaedf5776f58a35e3afdb3b`。不是仅UI壳构建。包级运行及视觉仍待验。
- 两个原帮助资源共112/124帧均逐帧解码成功；实际弹窗播放、原生共享生命周期和新包运行待补。

### 参考对齐后的N1（尚未纳入候选_01）

补齐场景描述、分隔线、共同字段226px/金额字段320px对齐，并扩展主错误、过期回复及帮助重开测试。私有offscreen6/0/0通过。
原生许可 `GUI-79-N1-20261014-B01`：私有4槽合计6/0/0、exit0、12913ms；包括两个说明动画实际播放、关闭和重开。共享双VAT合同通过，但全页`uiLifecycleAndCapture`在年薪规划出现外层纵向滚动9px（原断言失败），合计3/1/0、exit1、63171ms。0截图，两自有进程自然退出，已回执释放。salary段原生水平滚动为0，离屏12px现象未复现；不放宽年薪原断言或越界修年薪。

诊断：全页测试函数体与11d经行尾标准化完全相同；应用原文件仅工作区双VAT分支改变。用 `python scripts/prepare-tax-burden-baseline.py` 导出固定11d的工作区源码，再以 `tests/tax-burden-baseline-test.pro` 构建差分目标，其他应用源保留同一11d版本。仅运行原`uiLifecycleAndCapture`并设置`SYY_SKIP_CAPTURE=1`，用于区别基线失败与本模块影响；原生执行单独排期，未执行前不认定年薪失败为历史问题。诊断原文件与证据保留，不修改其他工作树。

### 2026-10-15 接管后增补

用户“好 的 你 接 管 ， 继 续 未 完 成 的”授权执行Agent完成悬而未决的行业参考弹窗决策。采用Issue84行业VAT历史参考20项，复用Issue74毛利率弹窗的选择/确定/取消交互；不复用其22项毛利率。完整数据及图片/源码哈希见上文，值仅标作历史测算参考。

- 私有 `tax-burden-panel-test` Qt5.9/MinGW5.3 Release offscreen：7通过/0失败/0跳过；涵盖216原oracle例、原文、双页面、动画生命周期和VAT参考选择/取消/切换草稿/手工修改。进程PID 20732，exit0；日志含EXE SHA、源码测试输出与时长。`QT_QPA_PLATFORM=offscreen`、截图变量unset，0图。Qt offscreen字体目录缺失警告保留；动画和几何原生结论不从offscreen外推。
- 共享 `recordingTaxBurdenDual` 同Release/offscreen：3通过/0失败/0跳过；进程PID 18740，exit0；`SYY_SKIP_CAPTURE=1`，完整断言仍运行、捕图调用不执行、0图。日志含EXE SHA和测试输出。
- 完整 `business_engine` Release编译通过，Qt5.9/MinGW5.3 i686 `-O2`，全局无`-ffloat-store`。这是构建，不替代原生页面验收或完整包验证。
- `git diff --check`通过；测试目标发出Qt字体目录缺失及offscreen平台尺寸提示，不掩盖。两个测试进程均前台自然退出；无用户桌面GUI任务被本轮启动。
- runner第一次启动未设置Qt/MinGW运行库PATH，private EXE以Windows错误码`3221225781`（缺失运行库）退出，测试没有开始；失败记录保留在`offscreen-N2-private-runner-dll-failure.txt`。补齐`--qt-bin`和`--mingw-bin`后重跑成功，正式结论只引用后续日志。
- GitHub Issue首选GraphQL评论因`api.github.com/graphql` TLS handshake timeout失败；随后REST评论成功并可核验：[Issue79续做裁定](https://github.com/jmgim6276-arch/caishui-suiyue/issues/79#issuecomment-6191635286)。
- 有界无抓图runner为 `scripts/run-tax-burden-test.py` SHA256 `9bf1af7bdcbd6b57c91c829b9d45b946c3aedd26984eb491b11c0ff3d08144eb`；后续offscreen复核日志 `offscreen-N2-private.txt` 与 `offscreen-N2-shared.txt` 含具体PID、EXE SHA、QPA模式、退出码和原始测试输出。两次`window.show()`运行在offscreen平台，`SYY_SKIP_CAPTURE=1`、截图变量unset，证据目录PNG数0；这不是原生Windows GUI验收。
- native差分任务使用同一脚本的`--native --slot uiLifecycleAndCapture --timeout 90`单槽；脚本拒绝headless QPA并清除截图变量。基线与当前EXE、固定11d源码及测试源SHA已回报协调者，等待78/其他先行GUI释放和分别发放开始ID。未获开始ID前不声称原生差分已跑。
- 本轮再次离屏运行完整`uiLifecycleAndCapture`（PID 40436，exit1，0图）。它跑过双VAT场景，随后在独立月薪分页100行表的`verticalScrollBar()->maximum()`断言以实际1/期望0失败（`tests/smart-tax-test.cpp:3917`）。该月薪区域不属于Issue79范围，保留失败日志，不修改其他模块。它与N1原生年规划9px失败是两条不同证据，不能相互覆盖或归因。
- 最终两列按钮弹窗修订后重编并重跑N3：私有PID35052 `7/0/0`，EXE SHA `7b2a1872db95d8fbae36ef56edcf2fbc2a39b1a1ce2a765981335c76d47a2c31`；shared dual PID35916 `3/0/0`，EXE SHA `e9692116b10d00df668a2f8435e927311a3dfef05612dfdd758326ae6e1f0cb7`；N3 full-slot PID34844仍在月薪分页处`1 != 0`失败，日志保留。三者使用同一runner SHA，上述日志带PID和源程序SHA。QT offscreen，无截图变量，测试自身屏幕捕图入口被关闭；非原生视觉结论。
- N3完整业务构建EXE `build/business-engine/release/caishui-ui-shell.exe` SHA `30530d258977eebfed84a8600536cf4399623a62e77f62e4bec8d17ce888d19e`，使用Qt5.9/MinGW5.3 i686 `business_engine` Release `-O2`且无全局`-ffloat-store`。
- 给协调者复核后，无抓图runner再加固：当前 `scripts/run-tax-burden-test.py` SHA256 `09cb19c71fb85ea6b7a94b5fcc50e0115bff7eac9b8f615a7e83b1554c7b74ef`，启动前必须匹配预期EXE SHA且拒覆盖日志；最多90秒、超时终止并在有界等待后记录实际退出码/释放状态；native模式只允许Windows `windows` QPA，并显式设置Qt5.9官方 `plugins/platforms/qwindows.dll` 路径。插件SHA256 `1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f`。
- 以加固runner对最终两列选择弹窗二进制复核N4：私有PID40524，EXE SHA `7b2a1872db95d8fbae36ef56edcf2fbc2a39b1a1ce2a765981335c76d47a2c31`，7/0/0；共享PID36480，EXE SHA `e9692116b10d00df668a2f8435e927311a3dfef05612dfdd758326ae6e1f0cb7`，3/0/0。两次运行前精确SHA相符、QPA offscreen、截图路径unset、exit0、子进程释放，日志在`offscreen-N4-private.txt`与`offscreen-N4-shared.txt`。它们仍只是离屏结果。
- 协调者审查后补齐未启动/异常情况下的PID、子进程实际退出字段及有界清理；目前 `scripts/run-tax-burden-test.py` SHA256 `29a21207ddf328c137bd26416aab5ffdf3e19fdc90606308d1663370444a4a46`。N5最终EXE校验后offscreen复测：私有PID40308 7/0/0、共享PID32428 3/0/0，均`child_exit_code=0`且`process_released=true`，日志分别`offscreen-N5-private.txt`及`offscreen-N5-shared.txt`。Native两端同跑此脚本、同一`--qt-bin/--mingw-bin`路径和Windows QPA。
- 当前差分身份：11d基线EXE `build/tax-burden-panel-test/release/tax-burden-baseline-test.exe` SHA `8ff730ad45552a9aaf95bfd237b57fc6406bf57e54c68b9fdbf8e6277e48c673`；当前shared比较EXE `build/smart-tax-test-next/release/smart-tax-test.exe` SHA `e9692116b10d00df668a2f8435e927311a3dfef05612dfdd758326ae6e1f0cb7`，源`app/smarttaxworkspace.cpp` SHA `4e7890670d11f274ac9a35d3f40cf9b9dd6410d0e977682c8c7dc9ac030a08b1`。基线测试slot与当前相同；两次原生验证必须分开拿开始ID及释放回执。
- 原生N2差分已分别按独立ID执行。固定11d基线PID4008 exit0，当前比较PID3692 exit0；两侧`uiLifecycleAndCapture`均3/0/0、DPI logical96/ratio1/fontHeight19/available2560×1392、年规划outer=0，PNG=0。基线日志SHA `56f849e0c88d0912bce6492851abed7aeF44519ca1aeaf6f7dfa3fa4efe122dc`；当前日志SHA `db20dfb2202515a193673a8cb6759fb8d8521f0c8caf52877d61b33f9f57763c`。先前N1当前shared年规划9px失败完整保留；N2并未复现，不能把旧失败删掉或宣称所有桌面/环境无差异。
- 79-R2用户授权最多两轮集中截图，目前仍0/2。计划视觉轮1单次native private-all固定15张：1248×828和1360×860两个尺寸下vat-sales/vat-credit的空白与结果页各4张，加vat-sales两尺寸错误页2张；两种原始帮助弹窗各1张；行业VAT弹窗已选择、回填后主页面、取消状态各1张。当前截图入口在`tests/tax-burden-panel-test.cpp`，生成精确15张；runner要求明确`--visual-round 1`并拒绝已存在输出目录。协调者尚未发本轮截图开始ID，当前不拍。
- 截图用最终私有测试EXE SHA `e475b545f0a13c45363f4febc49b7f5c071144005b62a57ad20d626077249021`；offscreen仍7/0/0，PID37052，日志`offscreen-N6-private.txt`。截图runner目前SHA需在最终freeze后核对并回报协调者。

## 交付和恢复

现役统一包仍为 `财税工资_全模块整合_20261013_01/START.cmd`，runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。
新包另目录，冻结源码后再生成；不覆盖旧包。旧包两份费用报销XLS漂移保留记录，新候选可从回退包取得与原声明哈希一致的两份文件，仅在新目录恢复并记录来源。
源码回退另worktree使用11d；运行回退 `财税工资_统一整合_20261010_02` 整目录。
奖金额外39px历史压力失败、干净Windows/生产账号/全部原报告等价未验、新统一包用户整体验收待记均不变。
当前无用户验收结论，不自行合并、发布、部署、清理或委派。

### R1 原生视觉核验与修复（2026-10-15）

协调者启动ID `I79-VISUAL-20261015-R1-B01`；仅一次 `private-all` 原生运行，runner `63f241a739abc4d4cb639f67e601f157f9bd00f4ebdecaa75b206b354f6c5156`、测试源码 `48290fa2c891619a796f64577c2137dbbffdd79fea42e279637858f6285503fe`、EXE `af1e6bd7d21cd2153cc7c51924e9066ad99b68ebb6713b2982779334cd01f069`，PID26696、child exit0、process released true、15/15张。原图及清单均保留于 `evidence/tax-burden-20261014/visual-round-1/` 和 `visual-round-1-run.txt`。发现帮助计算 GIF 截图只有白帧，以及VAT双场景页底部帮助链接文字纵向重影；R1仍记作视觉发现，不判通过。

根因定位：双场景分支将帮助按钮直接设为 `m_inputForm` 的子控件，却把按钮挂在 `m_form` 的嵌套 `QHBoxLayout` 下；场景切换时旧布局被销毁、按钮仍留在输入表单中，随后新按钮与旧实例叠绘。协调者回执授权仅调整 `smarttaxworkspace.cpp` 中 vat-sales/vat-credit 专属 helpLinks 行（原3578–3587区段）及对应实例/几何断言；已改为带所有权的父容器加入主表单。GIF共有112帧（正常）与124帧（异常），每帧30ms；R1 350ms采集时仅为渐进动画初段。测试现等到完整帧后采图，离屏模式维持较弱播放断言，避免把offscreen计时波动当成产品失败。

修复后共享 `recordingTaxBurdenDual` 离屏3/0/0（日志 `offscreen-N9-shared.txt`，EXE `7b9647e60e9db04dfca47aad8bb4b24d0732978f6cd73eeda9b191736727e9b9`）；私有完整回归N9首次失败（只因把GUI完整帧门槛用于offscreen，日志保留），调整断言后N10通过7/0/0、child exit0、process released true（EXE `7b1eab64c03afeb9631736ad6b7d9219e99093ce74916c00ab1a27144ba7ac8d`）。build采用Qt5.9/MinGW5.3 i686 Release `-O2`；一次直接make未继承工具PATH而CreateProcess失败，原日志在shell输出中，随后补全PATH后全量重建完成。

N11把截图改为等固定帧、N12把信号回调改为值捕获movie/dialog之前，N10/N11/N12分别通过但后两者并不证明异步抓帧安全；它们的日志仍保留。修正为有界监听QMovie最后一帧并由dialog上下文自动断连、值捕获局部指针后，N12私有离屏完整测试最终EXE `ba3fdb57fdaa1ae64f25f7d9289fba3f7d3fabdf1fad34d4014d1ab83247584a`，7/0/0、child exit0、process released true。R2原生测试也使用相同测试EXE，验证末帧截图成功。

R2预算已使用2/2；每轮为15张，不再截图。原 build log 曾追加清理空白尾字符，首轮Issue评论中的SHA `27a3...` 是当时记录；当前规范化文件SHA为 `7ece84eed4e479acd0de9b39ac57567d16e0e4c410b3769b536c2600bf81dee`，两者时间序列均应如实保留。

### R2 修复后视觉与业务编译（2026-10-15）

协调启动ID `I79-VISUAL-20261015-R2-B01`；冻结runner `63f241a739abc4d4cb639f67e601f157f9bd00f4ebdecaa75b206b354f6c5156`、UI源 `173ac0667c6a967923fcb3d6b152bd5dce3de81e55ba59d936c54143ca0ad960`、测试源 `d0cbe9aaf971e2df53da2dfb74323697fe043a04322d768db48379f37477bb39`、私有EXE `ba3fdb57fdaa1ae64f25f7d9289fba3f7d3fabdf1fad34d4014d1ab83247584a`。原生测试PID29024，child exit0、process released true、Windows QPA，15/15 PNG；日志SHA `6b2b78d6178cbd9829a8cd8fd113332aa22d7620490ba79fb841e907de2a4832`。每张图SHA均记录在 runner日志。人工核查确认help-calculation/help-abnormal末帧完整、行业列表选中/取消/应用正常、VAT销售/抵扣两场景两尺寸空白/结果态和错误态布局清楚，链接不再重影。此为Issue79本轮模块视觉验收，不代表整包、其他模块或用户验收。

最后共享生命周期回归 `offscreen-N13-shared-ui-lifecycle.txt` 保留2 passed / 1 failed，`uiLifecycleAndCapture`仍在月薪分页行3917因滚动最大值实际1、预期0退出1；与本次仅VAT双场景helpLinks父子归属修复不同，既有失败不修改断言、不跳过，且VAT定向槽已通过。

业务版Release构建日志 `business-engine-build-R2-runtime-workers.txt` SHA `9ab99d99d5c59a9ebc69e4dd340550b7978424258c12394e0122f5fbe383893e`，输出EXE SHA `57a7248eb303ea1c56311e0980956c6d30f2b693b5bde6eb0859325ce2547e0c`。使用Qt5.9/MinGW5.3 i686 Release `-O2`；复用现役完整包中的Excel/PDF worker及PDFium（既有SHA/版本未修改）以绕过缺少MSVC `link.exe` 的Rust worker构建失败。没有运行部署，未生成新完整候选包，不能把应用编译当作包级验证。首次尝试脚本被执行策略拒绝；`business-engine-build-R2-retry.txt`保留后续缺 `link.exe` 的失败，UTF-8文件SHA `dba3517542985ac4bd1842c328e8992f80328e9cca4b481fbd11a81e1ebc59ae`。随后显式传入现役worker路径成功编译业务应用。

### 已提交源码阶段与候选_01

Draft [PR129](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/129) 初阶段head及远端peeled tag均为 `355a9bd46afa67257b84ee32bf2e7495b9f89cb2` / `checkpoint/20261014-tax-burden-inline-source`。实际三个Source checks为FAILURE，逐项annotation说明账户付款或支出限额导致job未启动，不能替换为通过。

保留候选 `C:/Users/10255/Documents/财税分析工具验收/税负率控制_20261014_01/START.cmd`，绑定355源码；manifest `fa9af33cdb05a3e0c8eff311eeecd54d7a34e82a229f6996de39535373d43661`、EXE `49f3a405a48b53a6dc1819b7d3b76feefc5ca57ebcaedf5776f58a35e3afdb3b`。5530文件长度/SHA256全匹配，移除开发工具PATH后的包内健康、匿名财务/税务HTML和PPTX生成offscreen通过，含149文章/1506合同。不是原生包试用或用户验收；新增参考对齐不在该候选内，后续另建目录。证据在[evidence/tax-burden-20261014](evidence/tax-burden-20261014)。

### 候选_02 与启动预检（2026-10-16）

从候选_01复制创建 `C:/Users/10255/Documents/财税分析工具验收/税负率控制_20261015_02/`，不覆盖现役统一包或旧候选。程序EXE替换为Issue79业务Release构建 `57a7248eb303ea1c56311e0980956c6d30f2b693b5bde6eb0859325ce2547e0c`；manifest SHA `ae34597af6b8df0fd7de3491c059a59b74fca4896c12348ad116635e99fddb2e`，START SHA `f73d1ac6191df15591f2c23561e313f94bd1c646d3ad7d93b6aad2a4528ec4d9`，声明源码commit `9dde146b8efd042bb02960abab788283ef10b33d`及对应checkpoint。静态清单核验5530条记录长度/SHA全匹配，文件无缺失、无额外未登记项；manifest runtime状态仍pending。

新增只读启动探测器 `scripts/run-tax-burden-package-smoke.py`，当前SHA256 `1712f0485263afdff478fca573b2ba39e8410946c21b852ac3431009db9c339c`。用途仅为精确身份预检、由START启动唯一候选进程、验证产品主窗可响应并发送WM_CLOSE，要求真实正常退出0；无截图、无业务输入、无保存，不验证页面或税务算法。协调者审查要求直接父PID核验、保留启动器句柄、异常时仍写日志、单一5秒monotonic清理期限；runner语法、Windows进程快照/OpenProcess自检及本地隔离子进程回收自检通过。B01使用的前一版runner `adbd5533…`在预检阶段未启动任何产品进程。

协调者批次 `I79-CANDIDATE-STARTUP-20261016-B01` 唯一尝试在runner预检阶段退出1：系统已有同名 `caishui-ui-shell.exe` PID31688，CIM路径指向 `财税工资_个体户算税_20261015_01`，不是候选_02。探测器因此拒绝启动；未操作该进程，候选未启动，预期run日志不存在。没有重跑。失败输出、已核进程路径/PID、包身份、截图/输入/保存均为0的事实记录于[evidence/candidate-02-preflight-collision.txt](evidence/tax-burden-20261014/candidate-02-preflight-collision.txt)。协调者裁定别处同名进程按精确路径排除；更新runner后B01不重放。

协调者批次 `I79-CANDIDATE-STARTUP-20261016-B02` 使用ACK中的manifest SHA时数字顺序错误，身份预检退出1，未启动候选且目标run日志不存在；该批不重试。错误参数、真实清单哈希和失败原因见[evidence/candidate-02-startup-B02-preflight-mismatch.txt](evidence/tax-burden-20261014/candidate-02-startup-B02-preflight-mismatch.txt)。协调者核对独立完整命令文件 `candidate-02-startup-B03-command.txt` SHA256 `60e5986be87fb7a2804ddcb31202764865fc9cce2e35082b01b0e3ab5cc23cb2`后分配B03并授权单次执行。

B03使用runner SHA `1712f0485263afdff478fca573b2ba39e8410946c21b852ac3431009db9c339c`及固定候选manifest/EXE/START/source身份。启动时间本地 `2026-10-16 00:54:32.974+08:00`，结束 `00:54:43.531+08:00`，耗时10.557秒。launcher PID23488，候选app PID39144，app直接父PID与launcher一致；可见主窗标题 `凯旋创智财税专家v3.  v0.2.0.914`，WM_NULL响应，WM_CLOSE后实际exit0；`forced_reap=false`，app与launcher均自然释放，launcher exit0。运行证据为[evidence/candidate-02-startup-B03-run.txt](evidence/tax-burden-20261014/candidate-02-startup-B03-run.txt)，SHA256 `448ce8e7c851b95eea67b153c0ddbc3cf8c1c06d8d18976d84a076cdbbdf262c`。runner显示截图/输入/保存均0，PID31688只列为另包excluded且未触碰。其后CIM只读检查显示候选EXE路径进程0、launcher/app PID不存在、二者直接子进程无残留。

B03只验证精确候选启动、可见主窗响应与自然关闭，不验证测算交互、计算结果、完整报告输出或用户验收。故候选包启动/关闭子项通过，但整体用户验收与干净Windows、生产账号、全部原报告等价仍待做；B01/B02预检失败保留，不算作候选产品运行失败。

### 源码提交与远端交接

本地HEAD `33a6add1cefc9137ee3502f55ac430d865c9c21f`，分支 `codex/next-79-tax-burden`；本地annotated checkpoint `checkpoint/20261016-tax-burden-startup-guard`（195783e）及 `checkpoint/20261016-tax-burden-candidate-smoke`（33a6add）均已创建。已核实源码remote别名为 `available`，但Git push至源码仓库仍以 `Recv failure: Connection was reset` 失败。GitHub REST核验PR129仍OPEN/Draft，远端head仍为旧 `355a9bd46afa67257b84ee32bf2e7495b9f89cb2`，两个新tag远端404；该旧head三个Source checks均FAILURE（workflow job未启动/账户限额），新本地HEAD没有远端checks。Issue79回执评论已记录上述精确状态。下一步是恢复Git HTTPS推送，逐个核对远端branch head、peeled tags和该head的checks后再请求用户验收；不合并、不发布。


### 2026-10-16 推送恢复与当前交接

上述网络阻碍已经解除：Git单次命令复用Windows已启用的本机代理，向正确源码remote `available` 推送成功；未改全局Git/系统配置。远端PR129 head已到a13fccf，五个阶段标签的peeled提交与本地一致。本次文档收尾标签为 `checkpoint/20261016-tax-burden-remote-handoff`，最终完整SHA与实际checks以PR129/Issue79交接回执为准。a13fccf上新触发的CI为FAILURE，annotation说明账户付款/支出额度导致job未启动；须账户问题解除后补跑，不以本地测试替代CI。未再启动产品或截图。

更正候选身份文字抄写：本页候选_02 manifest应为 `ae34597af6b8df0fd7de3491c059a59b74fca4896c12348ad116635e99fddb2e`（48ad）；B02错误输入记录保留原样。候选包未改，仍是源码9dde/EXE57a724，启动响应关闭仅B03已验，页面金额/选择往返引用源测试N12/R2而非包内交互验收。用户验收未发生。保留 `capture/` 未跟踪现场。
