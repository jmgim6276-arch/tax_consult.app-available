# 年终奖规划模块阶段（Issue #53）

关联 [Issue #53](https://github.com/jmgim6276-arch/caishui-suiyue/issues/53)，父任务 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。执行者 stoic-baboon；[slick-emu 已确认共享范围](https://github.com/jmgim6276-arch/caishui-suiyue/issues/53#issuecomment-6117153789)。本阶段完成源码接入及验证；独立完整候选的清单和包级验证在后续本模块文档阶段记录，不改写统一交付结论。

## 结果与口径

- 六行纵向输入，金额右边界一致，同宽单位和图标槽；三种工资下限同排，保留蓝白配色。地区模式显示编辑图标，选择地区第一档更新括号；自定义金额仅该模式可编辑。
- 最低工资读取程序旁 `minimum-wage/regions.json`，与现有参数文件机制一致，支持 `SYY_MINIMUM_WAGE_DATA`。32 个地区、四档、空档 null 来自用户截图，资料日期 2026-10-12；此日期不是政策生效日，现行适用期待核实。资料缺失、格式错误、版本/内容变化均显式处理，确认才回填，取消保持旧值。
- 社保直接复用 `SocialContributionDialog`；确认回填最低基数预览的个人承担金额，本场景仍是固定月度扣除，不启用年薪工资联动。专项直接复用 `DeductionItemsDialog`，按用户确认仅回填 `monthlySpecialCents`，不摊入其他或年度项目。手改对应字段解除配置快照。
- 原 `SmartTaxEngine::Calculate(bonus-planning)`、税率、50 元搜索步长和预算算法均未改。后台请求有独立输入版本，改参或权限失效不发布过期结果；草稿和配置快照独立，不污染年薪。元/万元换算校验到分。
- 完整原说明直接显示在结果框，按正文高度展开，无内滚动、省略或截断；拷贝/保存/报告使用同一次原引擎结果。结果展示只转换颜色和段距。
- 八条侧栏和四条页脚链接映射既有真实文库 ID，权限和可用性沿用现有判断；相近主题的显示别名在 tooltip 中标明实际文章标题，不新增伪造文章。

## 固定基线、范围和依赖

固定起点 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`；标签解析提交，不使用附注标签对象 SHA。分支 `stoic-baboon`；PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 PR103 OPEN/Draft、未合入。PR101/102/98 所需源码已在起点，不重复 cherry-pick；PR101 历史三个 FAILURE 保留，PR103 核对的三个 Source SUCCESS 属于历史起点证据。

共享 diff 仅 `smarttaxworkspace.h/.cpp` 的 bonus-planning 入口、退出、草稿/单位/失效/装配与私有状态，以及 `mainwindow.cpp` 的该页文章映射；`current-version.md` 只末尾追加本模块阶段。私有路径见[机器证据](evidence/bonus-planning-20261012.json)。未改公共引擎、公共弹窗、共享测试、全局样式、构建或资源清单。PR105/#56 的 salary/annual 与 #55 的 salary-raise 保持；后续共享插入位置存在文本冲突，由 slick-emu 按 diff 组合，不称无冲突、不覆盖整文件。

## 本轮实际验证

- Qt 5.9 / MinGW 5.3 i686 `business_engine` Release 完整构建退出 0，`-O2`、无全局 `-ffloat-store`；保留既有注销报告单文件规则。不是只构建 UI shell。
- 专属 Qt 测试 **12 Pass / 0 Fail / 1 Skip**；Skip 为按需视觉捕获槽。三下限×1/6/12 月、元/万元完整说明等价、草稿/社保快照恢复、确认/取消、可空扣除/负值/非法输入、无权限/异步失效、主窗口 salary/annual/batch 切页、保存和失效均实际执行。退出到多处收入的回归覆盖原表单布局伸展和无内滚动。
- 原共享 `smart-tax-test` **56 Pass / 0 Fail / 1 Skip**；Skip 是按需批量截图。设置真实 Excel worker 路径，完整原测试文件未修改。覆盖所有既有场景、Controller、年度/批量、导出和页面生命周期。几何检查不当作视觉验收。
- 截图示例（工资100000、奖金1000000、12月、社保2486.77、公积金2396.88、月度专项444）输出当月工资440000、奖金660000、税648900.69、税负29.50%、税后年收入1492495.51、节税88250；上涨340000和提前6月每月56666.67说明完整，匹配原引擎。
- 视觉总计 **3/3 轮**：原两轮预算后，用户明确批准仅追加一轮修灰底/间距/页脚裁切。Round3 一次批量12图覆盖1248×828、1360×860的空态/结果/地区/自定义，社保/专项弹窗及最低工资表首尾。独立 finish reviewer 逐张复核通过，未见明确残留项。截图来自真实 MainWindow 的专属测试进程，主程序 EXE 编译/包级验证另列；这是本机视觉复核，仍待用户验收。
- 本轮复核已验收 `_02` manifest/EXE 哈希。任务0 的5523件逐件核对及历史用户验收属于旧包证据，不当作本轮新候选验收。

初次回归曾因错误工作目录、未设置Excel worker和减弱动效测试环境出现失败/跳过；修正运行条件后保留日志。新增页曾遗漏公共 widget 查找名称、借用滚动容器的尺寸策略和归还时原伸展系数，原测试真实报错后修复，未降低判定。另一次新增头文件后旧 qmake 依赖未刷新产生单位测试失败，刷新依赖后通过。首次脚本运行受 PowerShell 进程策略限制，后续仅用进程级 Bypass；编译中的历史 Qt private-header、unused-variable、libpng iCCP 告警保留。

复跑命令（在对应 build 目录，Qt/MinGW bin 已加入 PATH）：

```powershell
qmake ../../tests/bonus-planning-test.pro CONFIG+=release
mingw32-make -j2
./release/bonus-planning-test.exe -o test-verified-source.log,txt
# build/smart-tax-test：SYY_SKIP_CAPTURE=1，设置真实 Excel worker，勿设置 SYY_REDUCE_MOTION
./release/smart-tax-test.exe -o bonus-full-regression-verified-source.log,txt
# 完整程序：qmake ../../app/caishui-ui-shell.pro CONFIG+=business_engine CONFIG+=release CONFIG-=debug
mingw32-make -j2
```

原始日志在 `build/bonus-planning-test/`、`build/smart-tax-test/`、`build/bonus-business/`；三批原图在 `.impeccable/review/bonus-planning/round1..3/`。以上为本工作树保留证据，Git忽略；机器记录保存文件哈希、命令及计数，可按专属 target 复跑。视觉预算用完后未再截图；退出布局修复不改变年终奖表面。

## 检查点与续做

源码阶段 `checkpoint/20261012-bonus-planning-source`。独立候选已从统一完整包复制资源并增加最低工资数据，主程序编译成功；阶段提交后将以其完整 SHA 标记候选 Runtime，替换本模块暂存 EXE并做全清单、健康和安装验证，再创建文档检查点。该暂存当前不作已验收入口。

统一入口和 Runtime 保持 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` / `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`；manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。源码回退在固定起点另建 worktree；候选运行回退选择 `_02` 整目录，不能只换 EXE。

尚未验干净 Windows、生产账号、所有原报告同输入等价；没有用户新模块验收、合并、客户发行或清理。原 worktree、分支、旧包和测试输出保留。下一步：完成独立候选包验证，更新同一 Draft PR、远端 head/标签/checks 和 Issue #53；统一组合回归由 slick-emu 后续协调。

## 独立候选与文档检查点

[Draft PR107](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/107)源码阶段完整SHA `d91fd4982c6e109a1ef487b7c21c05e7d33304db` / `checkpoint/20261012-bonus-planning-source`，已核远端分支和 peeled tag 一致，三个 Source checks SUCCESS。后续文档阶段为 `checkpoint/20261012-bonus-planning-candidate`；实际最终 PR head/checks 在Issue与PR交付记录核对，不沿用源码阶段成功结果。

本模块候选入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/stoic-baboon/build/bonus-planning-preview-20261012/START.cmd`。候选 Runtime **d91fd4982c6e109a1ef487b7c21c05e7d33304db**，文档追加不改 Runtime。manifest SHA256 `abfc9865955b7d06f9b4e03177ab95df99d555e0a97fbf642e72f578093dfb2b`；EXE SHA256 `9837705b00c5872da70511144e438cedb1d037a6a38fcf3097ea0fa7b0c2400d`。复制统一完整资源并仅替换本模块EXE、增加最低工资资料及候选说明；5522个运行文件、3个辅助文件实际逐项核对，运行日志作为可变文件保留、不纳入不可变清单。资源基础manifest `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，直接复制基准manifest是统一 `_02` 的cf1072…；不是新客户发行。

实际调用候选EXE：`--update-health-check 0.2.0.914`、`--verify-install <同目录匿名示例.xlsx> <新证据路径>`，退出均0；包内Python/PPT运行环境和149篇文库/1506项合同检查通过，财务/税务HTML/PPTX四份报告生成成功。另对两份PPTX做ZIP CRC及全部XML解析，对HTML检查完整文档；此为生成/结构验证，不是同输入原版报告等价或新增报告视觉验收。健康/安装原凭证保留在本工作树build阶段目录，哈希和四报告结构结果见机器记录。

包级第一次PowerShell调用GUI子系统EXE没有等待进程，未取得退出码，不能算健康成功；改为`Start-Process -WindowStyle Hidden -Wait -PassThru`后取得实际0。初次全清单发现基准目录保留的可变日志不在原manifest内，明确分类保留，未清理。统一 `_02` manifest/EXE仍为原hash。

下一步：用户从独立候选验收本页，重点地区表滚动/取消/第一档回填、社保/专项月度回填、三下限、自定义编辑、示例完整结果、切页草稿/改参失效。确认后仍由slick-emu处理PR105等共享插入冲突、组合构建与回归；任何合并/发行另需授权。干净Windows、生产账号和全部原报告等价仍未验。

## 2026-10-12 最小窗口用户反馈修正 — 实际范围与额外失败

用户13:44截图显示底部资料链接被裁切。前阶段只验证1248×828/1360×860的测试客户区，未覆盖截图1232×789；此前视觉通过结论保留为原尺寸历史证据，用户本次反馈不算验收通过。继续同一Issue53/PR107，共同来源固定7edebb…不变，续做head是 `95d9bc3c33243cfb246a8f2be6c80f5b1c81cbbd`，本源码阶段 `checkpoint/20261012-bonus-planning-minimum-source`。

私有布局收紧垂直边距/标题段距/六行行距，空态结果从224降至200；真实结果仍按全文高度展开，保留14px正文、所有说明和控件尺寸。只修改bonusplanningpanel、专属test和模块文档，不改共享主窗口/侧栏、算法或编译配置。真实外框1248×828对应客户区1232×789的测试，以及原两尺寸，本批各四状态经独立reviewer逐张复核通过；用户吉林2120示例完整显示2150/68050/151189.73/17.99%/677242.71/17077.62/67850/11308.33及说明。实际最小客户区结果页脚余量55px（旧基本几何检查只有9px）。

新测试显式核对客户区/外框尺寸、三下限和元/万元、空态/错误、所有祖先矩形包含关系，真实界面仍用默认主窗口最小尺寸；仅测试夹具允许小客户区。原源码用同一额外占用39px检查真实失败，未改共享测试判定。最初仅父级/viewport几何数据声称额外场景余量15px，却被截图反证；现在补所有祖先检测，真实定位smartTaxBodySplitter高594，页脚top584/high24，越界14px。临时诊断代码已移除，原失败日志保留。

**本轮完整专属默认套件13 Pass/1 Fail/1按需截图Skip**：原用例和新增`observed-client`全部通过；失败行`extra-height-loss39`模拟在该最小客户区中再减少39px模块高度，仍裁切，明确保留默认失败判定，不删除/跳过此用例。原共享完整56 Pass/0 Fail/1按需截图Skip；九项本地源码检查通过；完整business_engine Release编译退出0。未将源码CI或直接父级几何当作视觉/客户验收。

用户明确新增“再调整”指令用于累计Round4的一次批量16图。真实最小客户区和原两尺寸各4状态、额外场景空态通过，合计13/16；额外场景三种结果图失败。结果正文/字号/对齐均通过。图和geometry.json保留于`.impeccable/review/bonus-planning/round4`，其15px数据不证明额外场景通过。没有追加未授权截图。

按[impeccable SKILL.md](C:/Users/10255/.codex/skills/impeccable/SKILL.md)“Additional rounds require the user's approval.”，已问第五轮仅修额外高度场景，用户答复仍待。局部具体补丁在本工作树build/bonus-planning-task0-20261011/round5-container-proposal.patch，未应用。此等待不阻断用户截图实际尺寸的已授权候选交付；额外压力场景的失败不会隐藏或称为完成。

源码阶段之后以其提交SHA构建/核对新完整候选`build/bonus-planning-preview-20261012_02`；当前资源已独立暂存、旧EXE未替换，不作新入口。保留旧候选d91fd…和统一_02不变。下一步：完成实际最小窗口范围的候选包验证/文档检查点/PR远端核定；用户决定是否授权第五轮，若授权，再修/复核额外场景。干净Windows、生产账号、全报告等价和用户模块验收仍未完成，无合并/客户发行/清理。

### 实际最小窗口候选包与文档阶段

源码/候选Runtime `1039d9d7d19c74d80aa37c38b10b947a8f83d0e6` / `checkpoint/20261012-bonus-planning-minimum-source`；源码阶段远端3个Source checks SUCCESS。这些CI不抵消专属默认套件额外场景的1个真实失败。文档阶段 `checkpoint/20261012-bonus-planning-minimum-candidate`；实际最终head和checks在PR/Issue核定，不沿用旧head。

本轮独立候选唯一入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/stoic-baboon/build/bonus-planning-preview-20261012_02/START.cmd`，manifest SHA256 `e0935fce305625e78e08b717d2109f3873fc4ec0689a8e94c38e3b06b5ac5f65`，EXE SHA256 `36904fd0b74ee4754359640a1d69dd6bc9d7c5f23556b0dc6c5c040c7cb965b6`。5522运行文件+3辅助文件再次逐件核对，保留可变日志；实际新EXE健康/安装退出均0，149篇文库/1506项合同、包内PPT环境及四份财务/税务HTML/PPTX生成/结构验证通过，非原报告等价。该候选只承接实际最小客户区和原两尺寸已通过范围；额外39px仍失败/待授权，不能称全压力通过。

原候选目录/Runtime d91fd…及统一已验收_02完整保留，文档追加不改变本轮新Runtime。下一步：用户从新候选复核实际最小画面及输入/结果/四条链接；若授权第五轮，再应用保留补丁修额外场景并严格复核。不合并/客户发行/清理；干净Windows、生产账号、全报告等价与用户验收仍未完成。
