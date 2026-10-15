# 当前版本与下次续做

## 2026-10-15 采购比价错误态截图结果（Issue75，未合并）

- 本会话用户批准的错误态单图已在 `I75-ERROR-ONLY-20261015-R3-B02` 完成；B01 的guard输入失误与之后Windows loader退出单独记录，B02不得与之混号。B02 PID41508于`2026-10-15T06:47:05.902Z`开始，`06:47:08.040Z`结束，exit 0，QtTest 3/0/0。原生槽及B01具体证据见 `docs/ui-redesign/evidence/procurement-75.md` 和build日志。
- 唯一图 `build/procurement-visual-error-only-round-03/03-inline-error-1248x828.png`：1248×828，94396 bytes，SHA256 `6da799b867c038f9fea4cdca90092af7c5608298a5d9cff14ba1cad379e5b575`。画面中不考虑产品售价模式显示非法报价错误，考虑产品销售模式的有效表格、结论、绿色最优项及保存按钮可见。此图证明错误态呈现，不证明双击编辑或用户验收；没有重拍V1/V2图片。
- 独立测试源SHA256 `7db1dfc29ccb9ca3a8fc48d28b9206821fb0fe2058ecb092c90afa10d357af7e`、runner SHA256 `14c929a5e89abbdff86538fc2ba7f730587b6405be79deac5954303ed8e8c9c4`；运行产品身份仍 `f9d5d870f2d888857e53d2646dad9159765a1edd` / EXE `05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c` / manifest `9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5`。PR125为OPEN/Draft；提交本记录前已核head `c3cdc5d365fc9b47e8a9bfda68ca636f1ee00407`的3项checks均FAILURE、steps为空，注释说明账户付款/支出限制使job未启动，不是代码运行失败（[run 1](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38695352603)、[run 2](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38695347250)、[run 3](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38695347487)）。结果记录检查点 `checkpoint/20261015-procurement-error-only-result-75`，base `e2b3c8494136a1c6446c91e028750d6807244757`，运行状态 `unchanged:f9d5d870f2d888857e53d2646dad9159765a1edd`，回退 `checkpoint/20261015-procurement-error-only-75`。下一步：协调者按此单图范围联系用户绑定采购候选的整体验收；不再申请截图，用户整体验收仍未完成。
- 本handoff记录检查点 `checkpoint/20261015-procurement-error-handoff-75`，base `c3cdc5d365fc9b47e8a9bfda68ca636f1ee00407`，运行状态 `unchanged:f9d5d870f2d888857e53d2646dad9159765a1edd`，回退 `checkpoint/20261015-procurement-error-only-result-75`；下一步协调者登记用户对候选包的实际验收并绑定SHA/PR head。
- 结果证据检查点 `checkpoint/20261015-procurement-error-only-result-75`，base `e2b3c8494136a1c6446c91e028750d6807244757`，运行状态 `unchanged:f9d5d870f2d888857e53d2646dad9159765a1edd`，回退 `checkpoint/20261015-procurement-error-only-75`。下一步：推送并核对该提交的PR head、peeled tag及真实checks，协调者绑定整体候选验收。

## 2026-10-15 采购比价错误态截图准备（执行前快照，结果见上文）

- 用户已授权新增一轮“仅错误态”单图，不重拍V1/V2初始态或结果态。测试源 `tests/procurement-visual-capture-test.cpp` 增加 `errorStateWithoutCapture` 与 `authorizedErrorStateOnly`：离屏专测3通过/0失败/0跳过，exit 0；Qt 5.9/MinGW 5.3 i686 Release截图runner SHA256 `14c929a5e89abbdff86538fc2ba7f730587b6405be79deac5954303ed8e8c9c4`，测试源SHA256 `7db1dfc29ccb9ca3a8fc48d28b9206821fb0fe2058ecb092c90a0fa10d357af7e`。唯一拟输出目录 `build/procurement-visual-error-only-round-03` 已核不存在；槽位只保存 `03-inline-error-1248x828.png` 和回执文本。
- 已向Issue75协调者请求新的一次性GUI开始ID及原生时段；投递确认不等同协调回执。等待明确ID前不启动窗口。候选运行身份保持不变：源码 `f9d5d870f2d888857e53d2646dad9159765a1edd` / EXE `05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c` / manifest `9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5`；PR125仍OPEN/Draft，已核head `fed3ba161b3f9c4abfe6b1a6373c09f767d9b009`，其3项checks因账单限制未启动并显示FAILURE。
- 本检查点 `checkpoint/20261015-procurement-error-only-75`，base `fed3ba161b3f9c4abfe6b1a6373c09f767d9b009`，运行状态 `unchanged:f9d5d870f2d888857e53d2646dad9159765a1edd`；回退 `checkpoint/20261014-procurement-visual-status-75`。下一步：取得协调者新ID后仅运行错误态槽一次，检查唯一图并记录SHA；无论结果如何，不自动重拍。

## 2026-10-14 采购比价独立阶段（Issue75，未合并）

- 视觉测试与证据检查点 `checkpoint/20261014-procurement-visual-editor-75` 已提交并推送：`1d477be9ee495ceecd897f165e2cae5a88971ea6`，base `8decf7837ecb79e5478b38e499383fff3ef33e19`，远端branch head及annotated tag peeled目标已核为同一提交。PR125为OPEN/Draft；该head的3个GitHub checks均FAILURE，jobs的steps为空，annotation说明账单/支出额度使job未启动，不是运行后的代码失败，也不是SUCCESS（[run A](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38572855869)、[run B](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38572805992)、[run C](https://github.com/jmgim6276-arch/tax_consult.app-available/actions/runs/38572846956)）。本阶段只改测试/证据，运行源码及候选身份不变 `f9d5d870f2d888857e53d2646dad9159765a1edd` / EXE `05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c` / manifest `9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5`。V2截图证据、失败及新一轮无图诊断见本节下一条。回退本阶段为 `checkpoint/20261014-procurement-visual-handoff-75`。下一步等用户决定是否另批一轮补错误态图；若批准，向协调者申请全新GUI开始ID，并继续绑定和记录候选验收。

- V2截图执行：用户额外批准的1轮最多3图已由 `GUI-75-V2-EXTRA-20261014-B02` 启动一次并结束，额度V1=1/1、V2=1/1分别记，不重置。B01仅因执行前hash字符串抄写错误在guard退出，未启动GUI/slot、0图、不计截图轮；B02运行修正前的frozen测试EXE SHA256 `9559f3a082a88cd28b2851a300fec8b4d6da7cd0a3bd71da087a2a70e60d2df1`，Windows/Qt5.9/MinGW5.3、1248×828，退出1。V2实际保存两张：`build/procurement-visual-round-02/01-initial-1248x828.png`（76104 bytes，SHA256 `ea2b5533406cd7969923e21ea9dc442d78ea09a82cdc58080a455949069e8`）；`.../02-both-results-1248x828.png`（103324 bytes，SHA256 `1b69bcf73f2ed3a91d8927518a74ebee8ad689c65ad8e725bdf8ecec558bb526`）。两图已只读评审：初始页及双表全结果清晰，表格/结论/保存按钮完整可见，没有可见滚动或裁切。第三张未保存；错误状态未验。原生日志 `build/procurement-panel-test/visual-round-02-results.txt` 显示 `procurementQuoteEditor` 未出现而slot失败。候选仍是f9/057/9783，未验收。

- 对B02失败的无图定位：测试之前只发 `mouseDClick`，没有先选中点击。修正test runner增加目标索引断言(row0,column2)、一次选择点击、再双击，并用 `QTRY_VERIFY` 等待编辑器可见。独立 `quoteEditorActivationWithoutCapture` 离屏专测3/0/0、exit0，日志 `build/procurement-panel-test/visual-editor-no-capture-02.txt`；不捕图，也不等价原生错误态视觉验收。最新测试源SHA256 `d200c87e0c375b4141ad964f0ad9dc57f0e26980786020219a70a07544ffe8ea`，测试EXE SHA256 `747a91d97bb1ff8f6b1c01ea62f701b6e636bc8fdd378a24dc28abc9d96e6a49`；本次新EXE只运行上述离屏slot，截图slot未重跑。其他既有未提交文件保持原样。

- 2026-10-14视觉轮实际结果：协调分配 `GUI-75-V1-20261014-2037`，用户已授权的1轮已消耗。初始态PNG已保存于原任务树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/long-porcupine/build/procurement-visual-round-01/01-initial-1248x828.png`（1248×828，76104 bytes，SHA256 `ea2b5533406cd7969923e21ea9dc442d78ea09a82cdc58040080a455949069e8`）。同轮完整结果态在布局事件稳定前读到垂直滚动最大值1，原0断言失败；错误态及其图未执行，未保存。失败原日志 `build/procurement-panel-test/visual-round-results.txt` 保留。原因是Calculate后标签变化触发表格viewport Resize，`FitTables()`通过排队的零延迟事件重排；同步立刻读值时仍是过渡态。截图slot现用 `QTRY_COMPARE(...maximum(),0)` 等待稳定，仍要求精确0；修改后测试EXE SHA256 `9559f3a082a88cd28b2851a300fefc8b4d6da7cd0a3bd71da087a2a70e60d2df1` 已编译。独立无图 `workspaceSwitchAndRestore` 在Qt5.9离屏运行3/0/0，1248×828下两表viewport分别1021×175及1021×243，均最大值0，日志 `build/procurement-panel-test/failure-followup-no-image.txt`。没有重拍；下一次截图需用户新增明确授权及协调者新发桌面开始ID。该视觉结果不构成用户验收。

- 轮前冻结的截图范围为1轮最多3张、窗口1248×828，计划状态为初始、双模式完整结果、一个模式报价错误且另一模式保留结果。初始测试EXE SHA256 `471cc79d01ef5d91d7817e46ca29ddf4f3422d96edfb3867348a8a563b66b371`；实际开始ID、实际图片和轮次结果见本节首条，不以原计划替代执行证据。截图预算不因会话或重编重置。

- 按上述诊断重编后，另以Qt5.9/MinGW5.3 i686 `QT_QPA_PLATFORM=offscreen`运行完整私有 `procurement-panel-test.exe`（不运行任何截图slot）：7通过/0失败/0跳过，退出0；输出 `build/procurement-panel-test/failure-followup-no-image-full.txt`。新capture EXE仅编译未执行；SHA见首条。

- 证据释义补正检查点 `checkpoint/20261014-procurement-slide-count-75`：冻结manifest的reports.slides=40/107指物理slide XML部件数；实际演示页序列为17/21页。仓库证据增加physicalParts/activeSlides，原报告hash复核匹配，候选/manifest/报告均不修改或重跑。运行仍f9/057/9783，源码回退11d、运行回退20261010_02整目录；下一步仍为视觉授权及用户验收。

- 最新本机验证阶段 `checkpoint/20261014-procurement-native-75`：GUI-75-N0已获协调许可并结束释放；采购原生专测7/0/0、共享全场景生命周期3/0/0（96 DPI，ratio1），此前离屏工资12px失败未在原生复现，原失败日志保留。自有候选隐藏主窗实际响应、正常关闭exit0；未截图。运行源码/EXE仍为下述f9/057，清单仅补原生证据后最终SHA256 `9783effd7a3b57cc3b180e4c570231aff9705fabcdf39879c2c8339d2f440ef5`；5531文件再次逐项匹配。新增视觉轮尚待用户明确回复，用户试用验收未进行；本机功能通过不扩写为用户或全部报告视觉验收。

- 包级证据阶段 `checkpoint/20261014-procurement-package-75`；应用源码 `f9d5d870f2d888857e53d2646dad9159765a1edd`，原生测试冻结 `7afbd34eb6d219cf40f89fe25d38517107eeb0c6` / `checkpoint/20261014-procurement-native-ready-75`，仅测试main对齐产品两项DPI属性及图标。Draft [PR125](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/125)。新候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_采购比价_20261014_01/START.cmd`；EXE SHA256 `05766967d0e7f71bb0132576eecfaa698895d109176974c5aae17944e843a73c`；manifest SHA256 `5360db5df2d4308deae9222c9d369b9c5164bfb167986ca49e5e923883e55553`。5531声明文件长度/哈希匹配；健康、匿名安装/分析/四份HTML/PPTX导出退出0，PPTX CRC/XML/关系文件通过。该包级阶段后原生结果见首条，视觉及用户验收待完成，见[包级凭证](ui-redesign/evidence/procurement-75-package.json)。

- [任务75](https://github.com/jmgim6276-arch/caishui-suiyue/issues/75)；本阶段检查点 `checkpoint/20261014-procurement-source-75`，业务基点 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；分支 `codex/next-75-procurement`，PR目标main。采购双表同屏、固定元、原版数字、独立报价编辑及完整结果保存；共享范围见任务中的SCOPE-75回执。
- 本模块候选完整包已装配并完成本机功能/原生验证；下方统一现役包入口与运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` 保持原身份，不以本阶段替代统一交付结论。
- 实际采购专测7通过/0失败/0跳过，含324组原版表格对照、Enter/Esc、保存取消重开、金额错误、权限失效、跨页单位恢复和过期结果隔离；正式字体／样式下1248×828离屏几何通过。9项静态检查通过。共享选定回归17通过/1失败：离屏工资页横向滚动12px，后续原生生命周期3/0/0未复现；保留离屏失败，不放宽断言，不将离屏结果写作原生视觉通过。
- 完整 `business_engine` Release 编译已通过，最新源码增量构建通过。新增截图未授权；用户模块验收未进行。原生验证由当前协调者 `codex_tui` / `01a13595-be84-7423-8a84-0296b2ee751e` 串行安排；执行者回邮 `01a135a3-027f-7202-933d-8c1193f02017`。
- 2026-10-14实查现役包两份费用报销模板（横版3行、竖版6行）与原manifest不符，旧包／原清单均保留。本候选原样继承这些字节，在manifest的`inheritedResourceDeviations`记录父包期望与实际差异；新清单匹配不表示历史差异已修复。新整合包用户整体验收、奖金额外压缩39px失败、干净Windows／生产账号／全部原报告等价未验仍保留。
- PR125在7afbd34的三个远端检查均FAILURE；GitHub annotation明确付款或支出额度问题导致job未启动，本机静态检查不替代远端SUCCESS。远端head/peeled标签与7afbd34已核一致；包级证据提交后仍须核新head和实际checks。
- 源码回退另建worktree至 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；运行回退使用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02` 整目录。下一步：核最终远端head/标签/checks，取得新增视觉轮授权后集中捕图；用户试用结论须绑定具体候选/源码/PR head，再由协调者核验合并条件。详见[本阶段证据](ui-redesign/evidence/procurement-75.md)。

以下为承接的统一交付记录；其验收及历史检查数字不计为本轮通过。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 唯一现役检查点与运行包

- 下一批固定基线／本次文档交接检查点：`checkpoint/20261013-module-integration-closeout`，起点为已合入且本机重新验证的主线 `d9677cca84f80dead0c98295f4bc3da38beeb213`。收尾短期分支 `codex/module-integration-closeout-20261013` 的文档PR目标main；最终head／标签／checks和合并状态由远端及Issue52核对。不要把附注标签对象SHA当成提交SHA。
- 文档PR的main合并使用检查点 `checkpoint/20261013-module-integration-closeout-main`，基点／回退为 `d9677cca84f80dead0c98295f4bc3da38beeb213`；Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`，其实际提交由远端标签解析，只记录事实，应用源码与包不变。
- 当前统一内部包入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`。
- Runtime运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。文档／merge提交不冒充运行源码。
- 资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`；5527运行文件、3辅助文件，包括Qt、PDFium、Excel/PDF workers、149篇文库、1506合同、原PPT环境、工资扣除／社保／最低工资JSON和补偿金帮助素材。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2`，全局无`-ffloat-store`，原注销报告单文件例外保留。窗口版本仍0.2.0.914，必须用源码／manifest／EXE身份区分完整包与普通UI壳。
- 本机包内健康、安装及四类实际财务／税务HTML/PPTX验证通过，17页财务PPT与21页税务PPT的ZIP CRC、全部XML／关系文件及五模板逐页循环通过；所有已声明文件长度／SHA256匹配。隐藏进程实际创建主窗口、响应原生消息、正常退出。详见 [包级凭证](ui-redesign/evidence/module-integration-package-20261013.json)。
- 用户已验收九个模块；新整合候选本机验证通过，整合包用户试用验收独立待记，未推定客户或干净Windows就绪。

## 本次实际验证与限制

源码整合回归（Pass/Fail/Skip）：smart-tax-test 77/0/2；salary-measurement-test 51/0/0；salary-raise-test 12/0/1；multi-source-income-test 22/0/1；bonus-planning-test 13/0/1；monthly-employee-test 8/0/0；monthly-payroll-panel-test 6/0/0。真实匿名财税Controller 3/0/0、阅读10/0/0、状态／结果／票据链路退出0，9项静态检查通过。工资原oracle、完整HTML保存、单位、过期回复、54场景、年度／批量和真实鼠标补偿金／逐月导航保留。

PR103合main后再次重编完整业务和共享测试，退出0；主线应用源码树与Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`完全一致，EXE SHA256相同，完整共享回归再次77Pass/0Fail/2按需捕图Skip。见 [主线验证](ui-redesign/evidence/module-integration-main-verification-20261013.json)和 [整合记录](ui-redesign/MODULE_INTEGRATION_20261013.md)。Source checks、本机构建／运行、用户模块验收、整合包用户验收分别记录，不互相代替。

已修复整合发现的老板纵向splitter、退出横向策略恢复、年薪输入底部2px滚动；既有测试按已验收私有面板选择活跃控件，生成时间跨秒仅对齐唯一经过格式和运行时间范围验证的字段，其他HTML逐字比较。双轴评审Standards／Spec发现均已处理，无剩余范围或规范阻碍。

**保留限制**：奖金实际最小窗口通过，但再人为压缩39px的历史压力用例仍失败，本次复现且源用例／失败日志保留，不宣称原完整bonus套件零失败。未验干净Windows、生产账号和全部原报告等价；分享及票据未接入的其他三页不推定完成。本轮不追加截图或重置视觉预算。

## 来源、依赖与新Agent启动

九模块及协调PR104–113均已合入原整合分支，并随PR103进入main；准确冻结SHA／最终远端状态见 [收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)。PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包括串页修复；旧9504及其包保留。旧PR98、PR101仍OPEN/Draft，PR102仍OPEN/Ready，目标为各自旧来源分支；其年度／财税／批量源码早已在7ed祖先内并已进入main，此次不重复合入或改动旧PR状态，它们不再是本批运行依赖。PR101历史三个FAILURE保留，不改写为成功。

本轮模块源码／PR103依赖已解除。本次文档收尾PR不增加业务或运行依赖，其最终状态核对远端和Issue52，不因旧待合入快照停工。新任务从上述固定收尾标签在独立worktree开短期分支，PR目标main，遵循 [模块工作流](module-development-workflow.md)，使用 [本轮可发给Agent的启动说明](module-agent-start-20261013.md)。原 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 与 [2026-10-11启动快照](module-agent-start-20261011.md)仅保留已完成批次，不再作为新批默认起点。

协调入口仍为原slick-emu Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，当前整合核验工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。此ID不是Paseo Agent ID；模块登记Issue精确范围后用`codex_tui.send_message_to_thread`直接通知，GitHub评论不会自动唤醒会话。已确认范围内继续工作，仅协调实质差异，不沿用历史等待记录。

## 回退与现场

源码回退可在另一个独立worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed；仅回退本次文档使用主线整合标签 `checkpoint/20261013-module-integration-main` / `d9677cca84f80dead0c98295f4bc3da38beeb213`。保留现有目录和未提交工作，不重写main历史。

运行回退用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**，源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`未变。各模块候选、旧包、工作树、分支和测试输出全部保留，未清理；全局记忆／客户发行／部署不在范围。

交接时先核对本标签、远端PR/head/checks、Issue52与模块Issue，确认本轮已合入事实。后续新功能按其Issue与本固定基线另开任务；新整合包试用验收独立记录。全部历史快照见 [历史版本](current-version-history.md)。
