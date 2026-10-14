# 当前版本与下次续做

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 企业注销算税界面（Issue #83）

- 独立任务工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/next-83-company-closure-ui`，分支 `codex/next-83-company-closure-ui`，固定业务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；PR目标`main`。源码阶段检查点为 `checkpoint/20261014-company-closure-ui`，回退仍为上述base。
- 此阶段把注销页面改为分组紧凑布局，固定元并保留原公式、原报告及保存内容；金额余额、条件、合计均保留。现役统一完整包仍是下方 `_20261013_01`，其source/manifest/EXE身份未改。独立用户试用候选为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：任务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；候选复用的现役包source `218e2d329171f54a4b756b75c89b1cad48f9b402` / manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。清单把先前九模块验收保留在 `baseModuleAcceptance`，明确其只适用于旧模块；`fixedModuleBase=7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 是继承元数据，不是Issue 83任务起点。企业注销UI用户验收、候选整合验收均为false。5,531个运行文件与3个辅助文件均通过长度校验；仅两份既有费用报销模板SHA偏差保留，其余声明文件哈希通过。候选文件校验通过；B01启动探测失败保留，后续B02候选START启动/正常关闭探测通过（详见下文）；尚未完成原生视觉验收和用户试用。源码回退使用独立worktree固定base；运行回退为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02` 整目录。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2` 全产品编译成功，日志有1,281条既有源代码warning、0 error；当前工作树生成EXE 19,585,536 bytes / SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。产物在源码提交固定前仅为本机编译证据，不冒充完整候选包。候选START探测B02通过；页面视觉与用户验收待完成。
- 本轮离屏验证和共享套件失败／跳过详见[Issue #83](https://github.com/jmgim6276-arch/caishui-suiyue/issues/83)。企业注销页候选视觉截图仍为0；首次共享测试产生的22张通用PNG保存在忽略构建目录中且未清理。结果正文继续使用现有计算来源，不编造图二缺失文字；现有结果展示动画保留，未新增动画。若结果内容或最小字号要调整，需用户给出有效来源/边界。
- 本轮原生Qt功能槽（与视觉截图/候选整包启动分开）：B01平台键错误失败且保留；按协调者B02重新分配后，`I83-NATIVE-UI-20261015-B02`四个指定槽+初始化/清理为6/0/0，真实子进程exit0；进程释放，PNG变化0。随后 `I83-NATIVE-IMPORT-20261015-B02` 两个指定槽+初始化/清理为4/0/0，真实子进程exit0；进程释放，PNG变化0。两段均用Qt 5.9 Windows平台插件（QPA key `windows` / `qwindows.dll`），严格0截图/0capture，非全套回归。候选包用户验收和原生视觉验收仍待完成。
- 候选启动检查 `I83-CANDIDATE-START-20261015-B01`（180秒上限、0 capture/grab/截图）实际失败：2026-10-15 00:29:45 +08 启动候选PID 25796，窗口仍为“财税分析工具·正在启动”，runner未核实到已加载的候选 `qwindows.dll`；CloseMainWindow等待15秒未退出，最终仅强停本次自有PID，实际子进程exit `4294967295`，已释放，PNG增量0。不得将其记为运行通过。其他目录同名进程PID 37024保留。B01完整失败记录见Issue #83。
- 已修订忽略构建目录中的探测runner：响应窗口标题必须离开启动态、真实加载插件路径与哈希匹配并连续稳定采样；若 `.Modules` 静默漏掉目标插件也回退Toolhelp32Snapshot；所有等待共用160秒截止时间。PowerShell静态解析通过，runner SHA256 `AB9776F44E4A75716D305D9A88CF8B89EE5C55F9A3B35BEBADD847E6EC7A6A7F`。B02使用该runner通过受限START探测：PID 23732、HWND 48108106、响应稳定2次，实际候选插件path/hash匹配，CloseMainWindow正常退出，子进程exit 0，未强停，PID释放，PNG增量0、日志增量0。只证明候选入口启动与退出，不是页面视觉或用户验收；失败B01仍保留。
- 候选页面视觉槽 `I83-VISUAL-20261015-R2-B01` 于2026-10-15 00:50:11 +08实际启动候选PID 30920；候选启动及插件身份通过后，首个UIA定位中空元素结果被runner错误包装，触发null-valued expression。未导航到业务页、未调窗口尺寸、0截图；CloseMainWindow成功、实际exit 0、自有PID释放、PNG数量1330不变、包日志变化0；同名其他包PID 37024保留。视觉槽结束，失败不得用同ID重跑。完整运行证据 `build/company-closure-ui-test/visual-r2-b01-result.txt` SHA256 `299883C3AD36075284668370F8C1C178E65779FC870E7E9CF8B843A7AC8D9F98`。
- 0-capture UIA诊断runner首版按独立槽 `I83-UIA-DIAG-20261015-B01` 实际启动候选PID 9800后，因PowerShell 5.1缺少 `LegacyIAccessiblePattern` 类型，在节点枚举前失败；0导航、0交互、0截图，正常CloseMainWindow，真实child exit 0，PID释放，37024保留。失败日志 `build/company-closure-ui-test/uia-diagnostic-20261015-005907.log` SHA256 `9066C02E5FCE3D1FE91A4B687A5A5EBC2382B129FCBA29270E54DFE9BD3E3`，详细记录见Issue #83。v2 UIA诊断槽 `I83-UIA-DIAG-20261015-B02` 于01:04 +08成功完成只读枚举：候选PID 45244，真实exit 0，PID释放，其他PID 37024保留；UIA与MSAA五个预定导航名匹配均为0，未调用交互、未读业务值、未截图。日志SHA256 `3681A5589B92367B7F509C430009E7D6294B0F2CD6995BBC2038FA677EEB18C1`，runner SHA256 `94FA7539C1491000F3AA5080D62E87B5F1EC2CCFF5A2AA4950C905D8BA79AE14`。故不再重复五名称查询；组合UIA结构汇总与MSAA受限导航名诊断runner尚未启动，等待协调者新诊断时段编号：`build/company-closure-ui-test/run-candidate-accessibility-diagnostic.ps1` SHA256 `128EED25BBA368525E899716519B6F83864DF1A96513CE4144333AFA7D3AC87F`，隔离枚举worker `build/company-closure-ui-test/accessibility-structure-worker.ps1` SHA256 `30BE8F99E5186781D33BAC57D00A4215D9A9771C348DEF4E01FE173BF908407D`。工作节点上限200（两种树合计）、深度6，worker内部15秒预算、父进程20秒硬停止上限，另受180秒总槽限制；跨PID跳过，MSAA仅输出精确五名称命中，其他名称脱敏。PowerShell语法及UIA/MSAA限额mock、UIA跨PID、MSAA名称脱敏和oleacc互操作类型编译通过，静态扫描未发现交互、业务值读取或截图API；离线记录 `build/company-closure-ui-test/accessibility-combined-offline-verify.txt` SHA256 `0E5AF8839C4A58273A8ED601342A5AEB40AFF65069221A2BDB589DCA3554B650`。视觉预算仍2/2，无新截图授权。
- runner已仅修正UIA空集合处理并增强下次诊断日志；新SHA256 `762B1E9279D8277FA15B4DC65F0EDE30667D04CF4D52AF4E1C3BBCD56841A199`。PowerShell语法解析通过；不启动应用的mock确认0匹配会明确失败，未生成图。当前截图历史按协调者记为2/2轮（首次共享套件的22张通用图计1轮，视觉槽失败0图仍计2轮）；Issue35旧注销导入对话框2轮×2尺寸单独统计。任何新候选视觉启动/截图都需用户额外批准及协调者新ID，本轮未重启。
- 候选完整包仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。现有候选运行身份未变；结果正文来源、最小字号及额外动画目标仍待用户明确，缺少来源时不编写新正文。用户试用时绑定确切候选、源码、manifest、EXE和PR head。新包不继承九模块整合包的用户验收状态。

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
