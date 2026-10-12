# 多人领收入模块：同屏展示与年薪弹窗复用

任务：[Issue #59](https://github.com/jmgim6276-arch/caishui-suiyue/issues/59)，父任务 [#52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。负责人 massive-beaver；共享范围由 [slick-emu 明确确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/59#issuecomment-6121198950)。

## 固定起点与边界

- 本任务始终起于 `checkpoint/20261011-knowledge-closeout` 的提交 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，不是附注标签对象 SHA，也不跟随 main 或 PR103 最新 head。
- 工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/massive-beaver`，分支 `massive-beaver`，PR 目标 `codex/integrated-financial-payroll-20261010`；依赖 [PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103) OPEN/Draft、未合入 main。
- PR101/102/98 所需源码已在固定起点中，不重复 cherry-pick。任务0保留 PR101 三个历史 FAILURE，与 PR103 核定时三个 Source checks SUCCESS 分开记录。
- 仅修改 SmartTaxWorkspace 的多人场景、私有状态恢复与两个弹窗的多人条件分发，新增多人 Qt 测试。本模块不改公式、税率、原版引擎、公共 RenderResult/SaveResult、年薪分支、全局样式、mainwindow、构建与资源清单。
- `docs/current-version.md` 只在本分支末尾追加模块阶段；共同正文和已验收统一包入口保持原样。未来共享文本冲突交给整合负责人按场景并列处理，不覆盖整文件或其他工作树。

## 实际行为

页面保留蓝白配色，按年收入/月数、单人扣除/结果、多人五个位置/汇总、操作/资料入口顺序同屏排列。月数可选1–12；金额输入和表内扣除金额右对齐，显示元/万元。展示空位置不构成真实记录，人数和请求仍取原记录模型。

结果框直接取原引擎的四段正文及全部括号说明，仅在本页预览移除“原版计算过程与说明”标题并调整颜色、字号、边距。多人六列输出及其税费汇总从原引擎 HTML 表读取；前三列扣除汇总为实际填写金额之和，不另算税。公共保存正文保留完整 `detailHtml`。

用户明确回答“是，沿用原版每月固定金额（推荐）”：复用年薪社保/专项弹窗，社保及公积金回填最低基数的个人月缴费，专项只回填每月专项附加扣除。不纳入社保随工资联动、其他扣除、年度扣除。多人使用私有配置快照，取消不回填，确认检查场景/请求版本/授权和配置有效性，同步第一人并使旧结果失效。取消重置保留已选配置；离开多人恢复共用宿主样式、滚动策略、文档属性和尺寸限制。

## 本轮实际验证

- Qt 5.9 / MinGW 5.3 i686 `business_engine` Release 实际编译通过：`-O2`、无全局 `-ffloat-store`，既有单文件规则保持。测试程序也实际编译通过。
- 完整 Qt：**66 Pass / 0 Fail / 1 Skip**。Skip 仅未启用按需批量截图，不将其计作通过。包括54场景生命周期、88例工资原版 oracle、年薪/批量及共享弹窗回归。最后追加的公共保存全文断言由后续第二轮定向运行执行；完整运行的业务/UI源代码与其相同。
- 定向覆盖1248×828、1360×860，2/5人，年收入30万元/500万元：正文逐字对照现有原引擎 oracle，完整保存 HTML、父控件可见矩形、文档高度、五格加汇总、输入右对齐、提示宽度、全部横纵滚动范围为0与滚轮不移动。取消/确认弹窗、元万元、切页过期回填、草稿恢复、取消重置及原有同步/增删/清空测试均执行。
- 九项本地 PowerShell 静态检查通过；不等同 Windows 运行测试或远端 checks。具体日志和计数见 [源码证据](evidence/people-planning-source.json)。
- 最多两轮本页截图。第一轮8图发现扣除汇总空、提示截字、正文贴边和表内数字未右对齐；第二轮修正并复核正常/高收入、两个窗口尺寸和两个弹窗。截图来自同源码 Qt 测试程序，不是候选 EXE 的录屏或用户验收。
- 第二轮10图由独立只读 finish reviewer 复核通过：四项差异已解决，含最长展示汇总 `5136184.16` 无省略/裁切。结论仅限这批实际尺寸/输入/弹窗，自动视觉预算2/2已用完，不代替用户验收。
- 机械检测报告保留 DESIGN.md 色阶/字体漂移提示；所报内容来自固定起点的既有颜色/字号/公共导出。检测器不能证明 Qt 几何；未借本任务修改共享 DESIGN.md 或抹去报告。原生尺寸和截图证据分别保存。

初次失败日志保留：有效工资输入与年薪默认值的测试夹具修正；共用布局 AlignTop 导致滚动的实际缺陷已用多人限定布局修复；五人输出沿用原延迟，测试等待最后一格完成，不放宽结果断言。错误运行环境导致旧共享用例失败时改正 PATH、UTF-8 路径与动画环境，重跑通过。qmake 的 Qt 私有 API 警告和已有 PNG 色彩配置警告仍在原始日志中。

## 内部候选与下一步

源码阶段标签 `checkpoint/20261012-people-ui-source`，候选组装待验时 Runtime 为 pending。独立候选将在已验收 `_02` 的完整资源基线上另建目录，保留 Qt/PDFium/workers/PPT/文库/合同/两份工资外置数据。不能只交付 EXE。装包后身份、实际候选健康/四类导出/START 启动证据由模块后续阶段追加，文档提交不改变真实 Runtime SHA。

统一已验收 Runtime 仍 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。任务0核对是历史证据，不替代候选本轮验证。

源码回退：在固定起点另建工作树保留现场。运行回退：选择 `_02` 整目录，不能只覆盖 EXE。下一步按本轮源码组装、验证独立候选并提交 Draft PR，等待用户操作验收。干净 Windows、生产账号、其他缩放/屏幕尺寸、全部原版报告等价和客户发行未验；没有合并、发布、清理或覆盖旧包。

## 候选交接记录（承接上述源码阶段）

实际 Runtime `1f6d9ef6a265c05633b970dc740795bbee0af727` / `checkpoint/20261012-people-ui-source`；交接文档检查点 `checkpoint/20261012-people-ui-package-handoff` 不改变程序。已提交 [PR110](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/110)，OPEN/Draft、目标整合分支，PR103 未合入依赖保留。源码阶段三个实际 Source checks SUCCESS；最终文档 head 和 checks 在 Issue59/PR 最后核对，不把此结果套给新提交。

独立完整入口：`C:/Users/10255/Documents/财税分析工具验收/多人领收入_同屏完整版_20261012_01/START.cmd`。manifest `73bcfbd903c1d83233750c0abf6554aa99486a30148c784d162e4ec446b313b9`，EXE `389444c7aab825f261957dbd6d45134c6dd0d38ae0dfbd005dbde79bdc5261ed`；5521运行文件/3辅助文件。保留 _02 的5521运行文件资源体系，仅新目录 EXE 更新并新增模块说明。候选和 `_02` 全部清单文件在验证/启动后再次逐件核对长度与SHA256通过。

[包级证据](evidence/people-planning-package.json)与[四类输出证据](evidence/people-planning-exports.json)：实际候选 EXE 健康 exit0，剔除开发工具PATH并加载随包Windows Qt平台插件；匿名示例的财务/税务 HTML/PPTX 四类输出 exit0，149文库/1506合同及随包PPT环境可用。START.cmd 实际打开可响应的候选主窗口，记录绝对路径/版本/进程。首次安全检查遇包级验证进程尚在运行，未另启动；后续启动曾先观察到 splash，已等待并核对同一进程真实主窗口后正常关闭，只处理本次创建的候选进程。没有再捕获程序图像。

用户验收操作：双击独立 START.cmd → 智能算税 → 工资个税规划 → 多人领收入；输入年收入300000、12月，社保2011.28、公积金2112.48、专项5833.67，启用同步并添加第二人400/52/887，点击测算。单人结果显示工资22000、奖金36000、个税7011.08、税负率2.34%、到手243503.80、单位支出385688.16及全部括号说明；多人按同输入原引擎输出。继续添加到五人并确认全页完整；滚轮不移动。打开社保/专项弹窗先取消，金额不变；确认后仅回填约定月值并使结果失效；切换年薪后原草稿保留。清空结果保留输入，清空人员遵守原同步规则。需要选用其他屏幕/缩放或更长数值时先记录实际环境，不推断本批验证覆盖它们。

当前状态：模块开发与上述本机验证完成，用户操作验收和共享整合待进行；Issue 保持 OPEN。完整统一包入口仍是 `_02`。下一步先核对当前版本/Issue59/PR110和候选清单，再按上述操作验收；失败记录具体输入、窗口尺寸、实际/预期，不自行继续第三轮自动视觉迭代。

## 用户追加字段精简（2026-10-12）

用户补充两张局部截图并确认“是，去掉输入旁所有‘？’”：移除年收入/月数/公积金的输入帮助按钮；保留社保和专项的弹窗编辑入口，单位按文字实际宽度占位、行内4px间距，使图标跟随所属金额框。金额继续右对齐，月数下拉的只读文本也右对齐，仍为1–12选项；单人/多人标题的操作菜单/表格帮助保留。原社保与专项编辑图标存在双重DPR缩放裁切，此页使用私有20逻辑像素绘制，原年薪helper未动。

[本阶段源码证据](evidence/people-planning-fields-source.json)与 prefixed 日志记录真实编译、13项People定向及共享场景/原版工资回归。新增断言检查三个输入问号不存在、金额/月数右对齐、两个编辑入口归属和实际间距、单位宽度、原文/保存HTML/无滚动及旧弹窗行为。上一完整Qt66/0/1、两轮截图和候选_01属于历史证据，不套用于此阶段。

本阶段无新截图。用户现图用于确定问题和方向，控件几何与功能测试用于程序验证，新包的最终外观待用户验收；2/2自动截图预算保留。源码阶段标签 `checkpoint/20261012-people-fields-source`，PR110继续更新，共同祖先固定7ed不变。当前模块Runtime仍是旧_01的1f6d9ef，新字段精简候选独立组装后再登记；旧_01与统一_02保留，无其他工作树覆盖、清理、合并或发行。

字段精简阶段交接：实际Runtime `fcf9a260d1ae4189111e99a0ce28dfbf6433561c` / `checkpoint/20261012-people-fields-source`，文档交接标签 `checkpoint/20261012-people-fields-handoff` 不改变程序。新完整入口 `C:/Users/10255/Documents/财税分析工具验收/多人领收入_字段精简_20261012_02/START.cmd`，manifest `81959c985bc38499af2489c95cced521eda2843297f38eefd7d174e6537d46ea`，EXE `bc5f2ab9c85e4d5bc26ad6e3635659a79971a3f75f73426ec6579c3d0748d3c4`。

[新包证据](evidence/people-planning-fields-package.json)、[新四类导出记录](evidence/people-planning-fields-exports.json)：实际Windows平台健康/四匿名财务税务HTML/PPTX导出exit0，START打开可响应主窗口，随包Qt/PPT/worker和149文库/1506合同可用，操作后新候选5524/旧候选5524/统一包5523文件全部长度与SHA256通过。源码head的三个Source checks已SUCCESS；最终文档head结果以PR/Issue末次查询为准。用户用新入口核对图标距离与右对齐，输入问号仅删除已确认三处，标题操作菜单仍可用；两个弹窗原固定月回填口径和原文/无滚动目标继续保留。无本轮新截图，最终视觉待用户确认，Issue保持OPEN。

## 用户更正：问号按钮及其内容全部移除

2026-10-12用户指出单人/多人标题处仍有两个问号，明确这些按钮及其中内容也都不要。本指示取代此前保留标题操作菜单/表格帮助的解释，历史记录仍保留。People页不再装配 `smartTaxRecordResultMenu` 或 `smartTaxRecordHelp`，不生成对应菜单/填写帮助回调，不通过表头双击进入同一帮助，也不另放入口；其他场景的菜单、公共复制/保存实现保持。

在已有People完整结果测试中检查两个对象不存在、无可见单独问号按钮，并继续验证社保/专项图标、原文/保存HTML/无滚动和真实记录行为；不改原peopleSyncSourceBehavior断言或其他场景测试。本阶段实际结果见 [源码证据](evidence/people-planning-no-help-source.json)，旧13/18和完整66/0/1均属各自历史提交。源码阶段标签 `checkpoint/20261012-people-no-help-source`，共同祖先7ed固定，PR110继续更新。旧候选包不覆盖，新完整目录独立组装；无本轮新自动截图或视觉验收声明，等待用户从新入口核对。

无问号交接：Runtime `26118f9e476939b64408c2f8646d259340e3ba4e` / `checkpoint/20261012-people-no-help-source`，文档标签 `checkpoint/20261012-people-no-help-handoff`；新完整入口 `C:/Users/10255/Documents/财税分析工具验收/多人领收入_无问号_20261012_03/START.cmd`。manifest `e300a15fa47dfcbb0eb67b46e859d748a121fa6b945632628fdcad74922dc2df`、EXE `42c179b5b67aa033efd68f2bea758e07681a645574ad6837fa895896deb802ca`。

[包级证据](evidence/people-planning-no-help-package.json)/[四类匿名导出](evidence/people-planning-no-help-exports.json)：Qt18/0/0，实际business_engine构建、Windows健康/四导出/START主窗口均通过，运行后新候选5524、上版字段精简5524及统一5523文件逐件长度与哈希一致。前两版候选继续保留，不替代统一入口。新版没有新截图或视觉通过结论，等待用户按最新更正验收。

本阶段原生git HTTPS连接失败，使用[GitHub官方Git对象接口](https://docs.github.com/en/rest/git/commits)提交相同blob/tree/commit及注释标签，逐级验证与本地SHA相同后才快进branch，无force或历史改写。具体 [发布证据](evidence/people-planning-no-help-publication-source.json)与PR/Issue末次实际head/checks分开记录，源head结果不套给文档交接head。
