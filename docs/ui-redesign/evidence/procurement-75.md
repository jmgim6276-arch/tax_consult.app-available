# 采购比价 Issue75

## 2026-10-15：授权错误态单图执行结果

用户在本会话批准新增一轮、仅补一张错误态图；V1/V2初始态和完整结果态均未重拍。协调者 `Codex / 本机codex_tui / 01a13595-be84-7423-8a84-0296b2ee751e`，执行回邮 `Codex / 本机codex_tui / 01a135a3-027f-7202-933d-8c1193f02017`。

B01前后阶段分开记账：第一次哈希guard命令因期望源码SHA手输多一个`0`而退出，未创建进程。修正完整64位哈希后，协调者仍给B01一次启动；PID45148于`2026-10-15T06:44:46.084Z`启动、`06:44:54.863Z`以`-1073741515`（Windows `0xC0000135`，加载依赖缺失）退出，Qt runner未加载，无窗口、无slot、0张图。故障回执见 `build/procurement-panel-test/visual-error-only-round-03-b01-failure.txt`。协调者之后另分配B02，不能把两阶段合并或隐去。

B02 `I75-ERROR-ONLY-20261015-R3-B02`仅运行 `authorizedErrorStateOnly` 一次。启动前完整源SHA256 `7db1dfc29ccb9ca3a8fc48d28b9206821fb0fe2058ecb092c90afa10d357af7e`、runner SHA256 `14c929a5e89abbdff86538fc2ba7f730587b6405be79deac5954303ed8e8c9c4`均匹配；PATH加入Qt5.9/MinGW5.3 DLL目录，QPA=windows，唯一capture变量为此轮目录。PID41508于`2026-10-15T06:47:05.902Z`开始，`06:47:08.040Z`结束，2.14秒、exit 0。QtTest 3 passed / 0 failed / 0 skipped；日志 `build/procurement-panel-test/visual-error-only-round-03-results.txt`。两PID均已结束，桌面时段已释放。

只保存 `build/procurement-visual-error-only-round-03/03-inline-error-1248x828.png`（1248×828，94396 bytes，SHA256 `6da799b867c038f9fea4cdca90092af7c5608298a5d9cff14ba1cad379e5b575`）及94字节`round.txt`。只读检查图像：不考虑产品最终售价的模式的供应商报价行显示`not-a-price`及红色错误信息；下方考虑产品销售模式表格、有效结论、绿色最优项和保存按钮完整可见，无明显裁切。截图槽通过直接设置报价构造错误状态；双击打开报价编辑器由 `quoteEditorActivationWithoutCapture` 独立离屏验证。本图本身不证明双击或键盘编辑操作。未重拍其他状态，未扩写为用户包验收。

## 2026-10-15：授权错误态单图回合执行前记录（实际结果见上文）

用户在本会话回复“授权”，仅批准新增一轮错误态截图。此授权不重置V1/V2轮次，也不允许重拍初始态或双结果态。协调者为 `Codex / 本机codex_tui / 01a13595-be84-7423-8a84-0296b2ee751e`；执行回邮 `Codex / 本机codex_tui / 01a135a3-027f-7202-933d-8c1193f02017`。已直接请求新的一次性Windows GUI开始ID与时段，工具确认投递但尚无协调回执；未启动原生窗口。

冻结测试源SHA256 `7db1dfc29ccb9ca3a8fc48d28b9206821fb0fe2058ecb092c90a0fa10d357af7e`；Qt 5.9 / MinGW 5.3 i686 Release截图runner SHA256 `14c929a5e89abbdff86538fc2ba7f730587b6405be79deac5954303ed8e8c9c4`。离屏 `errorStateWithoutCapture` 3通过/0失败/0跳过，exit 0：非法报价使无销售模式结果失效，并保留考虑销售模式的有效结果及结论。此验证不等价原生截图观察。

收到全新ID后唯一允许运行 `authorizedErrorStateOnly` 一次，窗口1248×828，唯一输出目录 `C:/Users/10255/.paseo/worktrees/1j4cssp1/long-porcupine/build/procurement-worktree-75/build/procurement-visual-error-only-round-03`。目录在申请前核实不存在；预期只产生 `03-inline-error-1248x828.png` 与 `round.txt`，不得重拍前两种状态。若失败则保留输出/日志并停止，不自动重试。候选运行源码f9d5d870f2d888857e53d2646dad9159765a1edd、EXE05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c、manifest9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5不变；PR125 Draft，申请时核到head `fed3ba161b3f9c4abfe6b1a6373c09f767d9b009`。用户候选验收尚未发生。

## GUI-75-V2截图、失败及无图诊断

用户明确额外批准1轮、最多3图；协调者分配 `GUI-75-V2-EXTRA-20261014-B02`。B01只在启动前的哈希字符串校验失败，未开窗口、未运行slot、没有生成文件，不消耗V2图片轮数。B02核对修复前截图runner EXE SHA256 `9559f3a082a88cd28b2851a300fec8b4d6da7cd0a3bd71da087a2a70e60d2df1`后仅运行 `authorizedRound`；Windows平台、Qt5.9/MinGW5.3、Fusion、微软雅黑UI10、产品QSS、DPI属性、图标、窗口1248×828。slot退出1且已释放；不重试。

保存两张图于新的绝对目录 `C:/Users/10255/.paseo/worktrees/1j4cssp1/long-porcupine/build/procurement-worktree-75/build/procurement-visual-round-02`：

- `01-initial-1248x828.png`：76104 bytes，SHA256 `ea2b5533406cd7969923e21ea9dc442d78ea09a82cdc58080a455949069e8`。
- `02-both-results-1248x828.png`：103324 bytes，SHA256 `1b69bcf73f2ed3a91d8927518a74ebee8ad689c65ad8e725bdf8ecec558bb526`。

只读评审中两张图均清晰：双结果状态下上下两表和全部原表数字/结论/保存按钮均在窗口内可见，无可见滚动条或裁切。原日志 `build/procurement-panel-test/visual-round-02-results.txt`：init/cleanup通过，`authorizedRound`在 `editor&&editor->isVisible()` 处失败；没有生成第三张错误图或 `round.txt`，不能将V2称为完整三态视觉通过。原生slot结束后无本程序剩余进程；坐席已释放。V1唯一图及原失败日志不覆盖。

离屏调查表明，这个失败由测试输入序列引起：只发一次 `QTest::mouseDClick` 时Qt 5.9没有进入单元格编辑；向同一索引(row0,column2)先发选择点击、再双击，并以事件循环等待编辑器可见后，隔离无图slot `quoteEditorActivationWithoutCapture` 通过3/0/0（exit0；`build/procurement-panel-test/visual-editor-no-capture-02.txt`）。截图runner已按此序列修正，但截图slot尚未重跑。新test源SHA256 `d200c87e0c375b4141ad964f0ad9dc57f0e26980786020219a70a07544ffe8ea`；新EXE SHA256 `747a91d97bb1ff8f6b1c01ea62f701b6e636bc8fdd378a24dc28abc9d96e6a49`。V1=1/1轮、V2=1/1轮；如需补拍错误态图，必须再获用户新授权及协调者新ID。用户对候选整体验收仍未进行。

## GUI-75-V1实际截图结果与无图复核

协调者在本轮分配一次性开始ID `GUI-75-V1-20261014-2037`，用户先前明确批准的唯一截图轮已执行并消耗。仅初始状态图写出：`C:/Users/10255/.paseo/worktrees/1j4cssp1/long-porcupine/build/procurement-visual-round-01/01-initial-1248x828.png`，1248×828，76104 bytes，SHA256 `ea2b5533406cd7969923e21ea9dc442d78ea09a82cdc58080a455949069e8`。原生测试在完整结果状态读取到滚动条最大值1而期望0，`authorizedRound` 因该断言失败退出1；具体日志 `build/procurement-panel-test/visual-round-results.txt`。没有保存结果态或错误态图片，不能把该轮称为完整视觉通过。

诊断为计算结果标签触发布局变化后，表格viewport resize通过零延迟事件安排 `FitTables()`；测试在同一同步调用栈立即读取滚动条，观察到布局完成前的过渡值1。原断言0保持不变，capture runner将读取改为 `QTRY_COMPARE(maximum(),0)`。冻结重编EXE SHA256 `9559f3a082a88cd28b2851a300fefc8b4d6da7cd0a3bd71da087a2a70e60d2df1`，只编译，未再次运行截图slot。无图复核：Qt 5.9 / MinGW 5.3 i686 离屏下完整 `procurement-panel-test.exe` 7通过/0失败/0跳过，退出0，日志 `build/procurement-panel-test/failure-followup-no-image-full.txt`。其中 `workspaceSwitchAndRestore` 在1248×828下viewport为1021×175、1021×243，精确滚动最大值0，证明稳定后的几何；不等价原生截图观察。

不重拍且不复用GUI-75-V1额度。任何额外截图轮均须用户新的明确授权及协调者新分配的开始ID；当前只有一张初始图，双结果图与错误恢复图未验。业务候选身份仍运行源码f9d5d870f2d888857e53d2646dad9159765a1edd、EXE05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c、manifest9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5；用户未验收。

## V1轮前冻结范围（历史计划）

V1轮开始前的批准范围为1轮最多3张、窗口1248×828：采购空结果初始页；调用原公式后的两张完整结果表；输入错误报价后的内联错误，同时看另一模式仍保留有效结果。V1实际只保存初始态，详见本文件上方执行记录；用户提供的两张图仅作参考，不计捕图。

截图专用源测试`tests/procurement-visual-capture-test.cpp`及`.pro`已冻结在`checkpoint/20261014-procurement-visual-ready-75`。编译环境沿用Qt5.9/MinGW5.3 i686 Release；专用EXE `build/procurement-panel-test/release/procurement-visual-capture-test.exe` SHA256 `471cc79d01ef5d91d7817e46ca29ddf4f3422d96edfb3867348a8a563b66b371`。应用运行源码f9d5d870f2d888857e53d2646dad9159765a1edd、候选EXE05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c、manifest9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5均保持。截图源码没有自动默认输出目录；需显式指定`SYY_PROCUREMENT_CAPTURE_DIR`并通过唯一授权slot运行。

V1的实际开始ID/状态/输出见GUI-75-V1记录；V2的独立额外许可、开始ID、部分输出和失败见GUI-75-V2记录。每轮独立记录，不把未生成的图计作通过，也不重置既有额度。

## GUI-75-N0实际完成

协调者明确73释放后授权本轮约5分钟Windows平台非截图验证。开始/结束已直接ACK；采购专测7通过/0失败/0跳过，全场景生命周期3通过/0失败/0跳过，均exit0。96 DPI、ratio1、Fusion/微软雅黑UI10/原QSS；私有测试使用两产品DPI属性和图标。共享仅执行`uiLifecycleAndCapture`，其captureImages为false，其他capture环境变量清空。54场景顺序运行、结果保存及采购双表验证完成；离屏工资12px未在原生复现，保留原失败日志，不放宽任何断言。

实际完整候选EXE 05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c，验证时manifest 5360db5df2d4308deae9222c9d369b9c5164bfb167986ca49e5e923883e55553；仅自有PID18336隐藏启动，主窗HWND33888804、实际程序路径符合候选，WM_NULL响应，WM_CLOSE正常退出0。不是可见画面检查。所有采购测试/该候选进程已退出，GUI时段明确释放，未触碰其他进程。日志为`procurement-75-native-results.txt`、`procurement-75-native-shared-results.txt`、`procurement-75-native-window.json`。

候选manifest仅追加这些实测元数据，最终SHA256 `9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5`；运行源码、EXE及5531声明文件不变并再次复核。用户仍未授权新增截图/未验收，本阶段不宣称视觉通过。最新证据检查点`checkpoint/20261014-procurement-native-75`；下一步核远端head/checks，等待视觉授权及绑定候选的用户试用结论。

2026-10-14原生就绪补充：源码检查点f9d5d870f2d888857e53d2646dad9159765a1edd已推送，Draft PR125已提交。私有测试main对齐产品`AA_EnableHighDpiScaling`、`AA_UseHighDpiPixmaps`及StartupAppearance图标；正式样式不变，离屏再次7/0/0。该测试入口变化不改变已构建应用，候选运行源码仍f9d5d87。私有测试EXE SHA256 `75b4241ba834d3960aa21f42e44007431be33e70b83147d62f2464664a065857`；共享测试EXE `b8b41db52707f5e0efaedae370331418eb32791115301b4ec4739d085e18b4fc`。

任务：[Issue75](https://github.com/jmgim6276-arch/caishui-suiyue/issues/75)。输入为用户本轮 `C:/Users/10255/Desktop/模块增改说明/采购比价.txt`；图1为2026-10-14 175523，图2为175535。仅参考图2布局、文案、控件和交互，保留现有蓝白色、字体与业务数字。任务文本“请完成”授权实施、新候选运行入口及提交推送；未授权执行Agent合并、发布、清理或委派。

## 范围与联系

- 固定业务基点：`11d49319e2e39cd6be86ecff55def5d5366aa50e`；独立树 `long-porcupine/build/procurement-worktree-75` / `codex/next-75-procurement`。
- [SCOPE-75回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/75#issuecomment-6165955093)：采购进退、固定元、双表状态、结果保存及必要私有工程与本场景UI测试接入。其他公式／oracle不变。
- 协调：Codex / 本机codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`；执行者 `01a135a3-027f-7202-933d-8c1193f02017`；父Issue66。已直接ACK真实树/分支/基点；共享回执已收到，原生时段尚待安排。
- 原始工作树long-porcupine仍在 `ec74943edd7211c751d3be25b3997e9e71ba60b8`，未移除或覆盖其他树。PR115/116仅文档依赖；旧5261、64不承接本业务。

## 行为与数值来源

新私有面板持有两组独立七列报价，共享企业属性、纳税人类型和地区；固定元。双击或键盘编辑，Enter确认、Esc取消。每个模式直接调用原SmartTaxEngine，展示原HTML表格中的全部数字及原结论；绿色最优列来自原结果。输入错误使对应模式失效并保留另一模式有效结果，保存HTML包含双模式完整表格／结论及错误状态。工作区保留原HTML/CSV保存能力。

进入采购页隐藏全部分类、单位切换和帮助入口。退出恢复目标页面自身状态；采购再次打开保留双表输入及有效结果。同步计算改变工作区revision，旧异步回复不得覆盖采购结果。

## 实际验证

Qt5.9 / MinGW5.3 i686 Release `-O2`，全局无`-ffloat-store`；business_engine完整构建已成功，冻结源码后再核对EXE。普通测试可执行文件不当作完整交付包。

- 专测：7/0/0，324采购原版表格oracle；正式字体与样式；1248×828窗口两表及外层滚动范围0，文字边界检查；双表互不污染、非法/负数/超限/小数精度/零报价，权限失效；保存字节一致与失败路径；报价确认取消、保存取消重开；采购→借款→采购万元/元恢复、工资切页、异步过期回复隔离。
- 共享选定回归：17/1/0。3564原函数、8745对话框、1307完整对话框、414优化器、924原表格、88工资表和269报告oracle通过；54场景合同、金额单位、非法输入、边界、草稿和保存相关检查通过。`uiLifecycleAndCapture`在进入采购前的工资页面，离屏环境（100 DPI）测得横向滚动12px，断言期望0；保留失败，后续原生3/0/0已复核，未复现该离屏问题。
- 静态：header-syntax、python-reference、report-period、report-output-path、report-assets、business-adapter、input-pipeline、excel-parser-build、ui-shell九项退出0。
- 早期失败保留在本树build日志：键盘测试未等待Qt提交队列、测试误把固定元的开票页面当作单位切换页；修正测试操作后通过。正式样式下发现结论展示引起表格viewport改变未重新分配行高，已通过viewport Resize重排修复，原无滚动断言保留。
- 原生视觉尚未执行；没有新增截图，未消费额外视觉轮。全场景函数中不受SYY_SKIP_CAPTURE控制的捕图用例没有擅自运行；不声称全smart-tax套件通过。原生无截图队列与新增集中视觉轮分别申请；前者现已通过并释放，后者仍未授权，不能相互代替。

复现：`powershell -NoProfile -ExecutionPolicy Bypass -File tests/run-procurement-panel-test.ps1 -QtRoot C:/Users/10255/Qt/5.9/mingw53_32 -MingwRoot C:/Users/10255/Qt/Tools/mingw530_32`。默认离屏，不捕图；`-Native`仅在协调原生时段内使用。

## 包与验收

完整候选已装配：`C:/Users/10255/Documents/财税分析工具验收/财税工资_采购比价_20261014_01/START.cmd`。运行源码f9d5d870f2d888857e53d2646dad9159765a1edd，EXE 05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c，清单5360db5df2d4308deae9222c9d369b9c5164bfb167986ca49e5e923883e55553。健康退出0、匿名安装/财税分析/四报告导出退出0，5531声明文件长度及哈希匹配；两个HTML可UTF8解码，财务/税务PPTX分别含40/107个物理slide XML部件，presentation.xml中实际演示页序列为17/21页；其的ZIP CRC、865/1726份XML及关系文件解析通过。这是结构/实际导出验证，不等于所有原报告视觉等价。包级证据见`procurement-75-package.json`。

统一现役入口及身份保持 `docs/current-version.md` 的20261013_01记录；父包5528/5530文件匹配，2份费用报销模板实际字节与原清单不符。本任务不覆盖旧包或改父清单。新候选只从父清单列出的文件继承依赖，明确标识上述偏差；新清单匹配不等于模板原始等价已验。

提交与远端：Draft PR125已提交，源码f9d5d87和测试就绪7afbd34及各自annotated标签均已推送并核peeled对象。GitHub连接重置后仅针对本次命令以HTTP/1.1重试成功，未更改全局配置。7afbd34三个远端checks为FAILURE；annotation说明账户付款失败或支出上限导致job未启动（不是代码检查运行后失败），本机9项通过不能将远端改记SUCCESS。

现场保留：共享测试生成的根目录`capture/`（只有HTML，无PNG）、`report-oracle-output/`、`sample-contracts.json`、`scenario-registry.json`保持未提交，不清理；所有build日志、早期失败和本轮脚本保留在本独立树build下。未包含其他模块修改。

用户验收：未进行，须绑定本轮具体候选、运行源码SHA、PR head、日期及实际范围。保留统一整合包用户验收待记、奖金额外压缩39px失败、干净Windows／生产账号／全部原报告等价未验。

源码回退：新worktree固定11d；运行回退：旧 `财税工资_统一整合_20261010_02` 整目录。下一步：核最终远端head/标签/checks，获授权后集中视觉检查，记录用户对具体候选的试用结论；协调者按具体验收和head安排合并。
