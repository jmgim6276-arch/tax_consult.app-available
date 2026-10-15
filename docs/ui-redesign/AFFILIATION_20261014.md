# 建筑业挂靠算税 / Issue85

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/85 。父任务 Issue66。
需求为用户本会话提供的 `建筑行业挂靠算税.txt`，SHA256 `1cf994ed7a78d6ad6a2422573d08ada92c0245913bbeb6eec6cc89a57707592f`。
R1 原版双栏24项布局；R2 蓝白主题、原字体、固定万元且去掉问号和全部分类（用户2026-10-15明确修订）；R3 完整数值同屏；R4 原文帮助及新增播放；R5 自测、新完整候选、Draft PR，用户验收独立待记。

## 基线、授权与联系

### 2026-10-15 用户修订（优先覆盖此前“固定元”）

用户补充：“单位便是出错，单位应该从元换成万。”截图为 `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-15 142611.png`（当前蓝白界面）和 `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-15 142619.png`（原版单位样式，截图仅作单位依据）。SHA256分别为 `e4323d839a5b5f483d285ec1c514ec69d733480856907e2a083be93f31afdf26`、`0e2540b76288d708a7cde2715d7d991c6f7b7f854f38aab2d97df0676ea8768c`。现本页仅一个固定单位“万”；例：用户输入100、输出91.74按万元读。底层通过既有 `SmartTaxRequest::TenThousandYuan` 转换到原引擎，`inputsInYuan`、公式及完整精度不改；费率仍以百分比点输入/展示。所有结果、比例以外金额、保存/复制报告与参数回显用万元。草稿按万文本原样跨页恢复；通用工作区其他场景的元/万元单位和草稿隔离不变。

该用户明确修订覆盖2026-10-14固定元要求和先前固定元协调回执，无需再次审批。范围仍限affiliation私有面板、所属共享工作区的单位固定及本场景结果渲染、专用/共享关联断言、Issue85/current-version。公式、默认值、费率、其他场景不变。

- 固定业务基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e` / `checkpoint/20261013-module-integration-closeout`，PR 目标 main。
- 文档快照 `checkpoint/20261013-next-round-launch-kit` / `acb29b26a1fcd561842793abad6f16bb71a9064e`；读取不改变业务起点。PR115/116 为文档依赖，准备核验时均 Open/Draft。
- 用户需求文件明确授权实施、验证、独立候选、提交推送及 PR；未授权自行合并、发布、清理或启动 Agent。
- 执行者：Codex / codex_tui / `01a1381e-54d4-7ca2-8110-743e1707a359`。
- 协调者：Codex / codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`；[共享范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/85#issuecomment-6169500305) 已读取并确认。
- 实际工作树 `C:/Users/10255/.codex/worktrees/caishui-next-85-affiliation`，分支 `codex/next-85-affiliation`。原 rude-crab 工作树保留。

## 范围与合同

私有文件 `app/affiliationpanel.h`、`tests/affiliation-test.cpp/.pro`、本模块说明/证据/打包脚本。共享范围仅 smarttaxworkspace 的 affiliation 创建、进入/退出/失效、布局早返、结果/保存接线；共享测试仅该场景适配；current-version 仅追加模块阶段。

没有改动引擎、公式、阈值、默认值、mainwindow、全局样式、资源或构建清单。挂靠页面将gross/other按万元交给原引擎万元单位入口；输入转换为元仅发生在引擎。outputRate/feeRate/burden/incomeBurden继续使用百分比点。保留默认所得税税负率1%，图二1.5%仅作为测试输入。原输出17项，零金额省略三个不适用比率；第23项按原说明等于第18项。展示保留两位小数，底层原值不舍入。原报告 HTML 继续由RenderResult生成，针对affiliation的所有金额与参数回显改按万元；复制和保存使用完整内容。

异步请求捕获不可变输入和页面修订号；改参数、切页、退出或权限变化令结果失效，过期回复不能覆盖当前页面。原泛型场景及元/万元状态继续由工作区管理。共享消费者为场景导航、复制、SaveResult、页面草稿和授权对象。

帮助取自 `:/smart-tax/source-help.json` 的 qgkdlg 原文前3项。逐段高亮播放为本次新制效果，不宣称恢复原动画资源。提供暂停和减少动态效果。

## 可观察验收

1. 软件进入建筑业挂靠算税，在1248×828与1360×860窗口完整显示24项，不出现单位选择、问号、全部分类、滚动或裁切。
2. 输入gross=100（万元）、outputRate=9，feeRate=3，burden=3，incomeBurden=1.5，other=0（万元）；结果逐项等于对原引擎请求gross=1000000元、other=0元的输出除10000，利率不缩放，`inputsInYuan`仍为1000000及0。金额边界/最小分钱/上限按万输入往返不丢精度；可复制及完整保存，并在报告标题明确万元。
3. 空、负数、非有限数、超过上限显示错误并禁用旧结果；零金额比率显示“不适用”。重置取消保留，确认恢复原默认值。
4. 帮助原文可读、播放/暂停/关闭正常；减少动态效果关闭新增动画。
5. affiliation→annual-planning→affiliation、affiliation→invoice-uplift→affiliation及主模块离开返回：输入恢复、结果失效、单位隔离、过期回复不串页、共享滚动策略恢复。与新Issue74候选组合由协调者后续安排。

## 实际验证（源码阶段）

- 专用及共享 QtTest、完整business_engine第一阶段cf482编译成功；2026-10-15万元修订当前待重编和测试。
- `affiliation-test.exe originalOracle inputBoundaries`：4 Pass / 0 Fail / 0 Skip（含初始化与清理）；54组原版 oracle，金额单位等价及字段边界实际通过。
- 九项源码静态检查全部通过；`git diff --check` 通过。impeccable layout detector 返回空列表，仅静态扫描，不证明 Qt 几何或视觉通过。
- GUI、截图、候选运行及用户验收均尚未执行。新表面截图预算0/2；原其他模块预算不重置。GUI须取得协调者唯一批次时段后串行执行。
- 构建日志、核心测试及静态日志位于本工作树 `build/affiliation-evidence` 和 `build/affiliation-test`，未提交二进制。

## 运行、回退和保留限制

### 验证准备阶段更新

- 应用冻结 `cf482a3b883a55c9be3d9f21167d86d714fe8cf0`，Draft PR131，远端branch/peeled source tag与该SHA一致。
- 完整business_engine Release编译退出0；EXE `c169695dc816a3d33366c119bfc43d934d2a2160c0a411f0ea6127f097d88b56`。
- 共享纯引擎14个slot加初始化/清理共16/0/0；离屏帮助、切页与权限三个slot共5/0/0。
- 重置离屏测试两次0xc0000005；gdb定位Qt5Widgets QMessageBox附近。独立最小QApplication+QMessageBox（不含应用、样式、线程或结果动画）同样0xc0000005，故不能将此离屏失败归为已证实的业务实现缺陷。原生重置验证仍必做，未跳过或放宽断言。测试应答改为点击真实Yes/No按钮，原判定保留。证据：`build/affiliation-test/private-offscreen-state-01.txt`、`private-offscreen-state-02.txt`、`gdb-reset-01.txt`、`private-offscreen-other-01.txt`、`build/affiliation-evidence/reset-probe/`。
- 原生GUI初次排队撤回以调查上述异常；重冻后重新排队。至此无native show、无截图，预算0/2。
- PR远端三个Source checks均FAILURE；实际注解为账户付款失败或需提高spending limit，job steps为空。9项本机静态通过不能替代远端checks。未修改CI。
- 私有打包脚本拒绝覆盖已有目录；核验固定base manifest，逐文件核验并只继承两项已知明确哈希漂移，未知漂移直接失败。新manifest披露原期望/实际值，旧包未改。
- 独立完整候选：`C:/Users/10255/Documents/财税分析工具验收/建筑业挂靠算税_20261014_01/START.cmd`；源码cf482，manifest `1cc0de453edfddbbeecc439d947507b3e51a8ee7b305af67d619be9904137f17`；5531声明文件，含原完整依赖及新增说明。健康命令实际退出0；安装验证JSON status passed、149篇文库/1506合同、四类HTML/PPTX已生成。首次PowerShell直接调用GUI子系统EXE未等待，未取得exit code；据JSON记报告结果，不伪造进程退出码，后续用显式等待取得退出证据。
- 下一步：原生无图5私有+2共享slot，后续集中截图，再核验候选全部声明文件与四类报告容器；用户验收待记。

统一现役包仍为 `财税工资_全模块整合_20261013_01/START.cmd`，运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。
实际核验5530项，5528匹配，两份费用报销模板（横版3行、竖版6行）哈希不符；不得修改原包掩盖。新候选须明确继承差异。
运行回退使用 `财税工资_统一整合_20261010_02` 整目录；源码回退另建工作树固定11d，保留原现场。
保留奖金额外压缩39px历史失败、干净Windows/生产账号/全部原报告等价未验、统一包用户整体验收待记。
下一步：冻结源码后申请无截图GUI批次，验证通过后申请一轮集中截图及完整候选验证；独立 Draft PR 不等于用户验收或合并。

### 2026-10-15 万元修订冻结与工资滚动基线对照

检查点 `checkpoint/20261015-affiliation-wan-source`，起点/源码回退 `ae09e0fc7088efde426bd776ca012832c5def0cc`；Runtime pending。万元输入/展示/HTML保存和复制已实现，原计算值不变。本轮六个专用slot加init/cleanup实跑8 Pass/0 Fail/0 Skip（Qt5.9 offscreen + C:/Windows/Fonts）；重置原生弹窗尚待。

共享 `uiLifecycleAndCapture` 保持原零滚动断言，仍2 Pass/1 Fail，工资横向maximum=12。明确纠正：场景列表首先是salary，失败时affiliationPanel尚未创建，不是“挂靠页之后失败”。在固定基线11d49319e2e39cd6be86ecff55def5d5366aa50e原始源码/测试、同Qt/Fusion/字体/offscreen条件下独立构建并运行，同样2 Pass/1 Fail、maximum=12。确认该失败在挂靠修改前已有，不能把它标记通过或据此修改其他模块。等待100ms后仍溢出，排除单纯延迟刷新；缺字体环境不能代替验证。诊断临时日志和等待均已撤回，原断言保留。

证据：`docs/ui-redesign/evidence/affiliation-wan-regression-20261015/`，原始详细输出仍保留build目录。完整业务万元版已编译；新候选尚待制作/包级验证，旧元版_20261014_01保留。原生GUI及截图须排串行批次，当前未获新冻结版本开始回执，视觉0/2，用户验收未发生。下一步：原生共享生命周期及重置验证，随后完成新候选包验证；不得以本阶段冻结宣称共享回归通过。统一现役包身份不变。

### 万元候选包级验证（2026-10-15）

交接记录检查点 `checkpoint/20261015-affiliation-wan-package`，基点/文档回退 `cd1fbbece22c130705cc6932e401a724c90895fb`。Runtime仍为待原生GUI验证的该源码，不把文档提交冒充运行源码。

- 独立候选入口：`C:/Users/10255/Documents/财税分析工具验收/建筑业挂靠算税_20261015_01/START.cmd`；旧元版完整保留。
- 源码 `cd1fbbece22c130705cc6932e401a724c90895fb` / `checkpoint/20261015-affiliation-wan-source`；manifest SHA256 `adfa2e98fd1755ee3f647d151d614fc95833c21a3221013a0138e4fce1507e20`；EXE SHA256 `135c9298fc57462861cc98c1b634aac67c13eb55fc5bd5e896be6a8980d0d6ab`。资源基线仍c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38，Qt5.9/MinGW5.3 Release business_engine -O2，无全局-ffloat-store。
- 5531个声明文件长度/哈希全部匹配；明确继承两份费用报销模板漂移，未修改旧包。健康检查及安装验证均显式等待退出0，149篇文库/1506合同；匿名样本生成财务/税务HTML和PPTX，HTML UTF8结构、PPTX ZIP CRC/全部XML与关系文件均通过，实际17/21页。这是容器和运行验证，不是逐页视觉或全部报告等价证明。
- 包级证据 `docs/ui-redesign/evidence/affiliation-wan-regression-20261015/package-verification.json`；包内说明已修正为固定万元，并披露原生待验及共享离屏工资失败。
- 原生5私有+2共享slot已向协调会话申请新批次，尚未执行；截图0/2，用户未验收。共享离屏12px失败及11d原基线对照保持FAIL；不因候选生成而解除此门槛。统一现役包仍218e2d版本。
- 下一步：获新冻结版本唯一开始回执后运行原生生命周期和重置；按结果定位实际Windows布局，再安排集中视觉验证。源码回退ae09e0f，运行回退旧统一_20261010_02整目录。

### 2026-10-15 原生私有阶段补验

批次 `I85-PRIVATE-NOCAP-20261015-B01` 获协调者明确开始后仅执行一次。冻结应用cd1fbbe、私有EXE f15db4572b81ff5d7be3f9a520cfd610b1d7aaca2d304d6a5f84588ea0b3ea32；Windows平台、官方Qt插件、skip capture。

fullPageAndSave、editsErrorsResetAndStale、helpOriginalAndAnimation、crossScenarioAndModule、authorizationAndReducedMotion：7 Pass/0 Fail/0 Skip（含init/cleanup），真实exit0；UTC 11:29:37.949541至11:30:00.527666，PID37848已退出并核对不存在。PNG前后均空，无新增/修改/删除，无超时。包含原生重置确认/取消通过，不改写原offscreen QMessageBox失败。证据native-private.txt/json见本模块回归证据目录。

共享原生2槽尚待独立开始ID，未自动继续；集中视觉及用户验收仍待，截图0/2，原12px基线失败保留。

### 2026-10-15 原生共享回归通过（保留离屏失败）

交接检查点 `checkpoint/20261015-affiliation-native-shared`，基点/文档回退 `d06e519860b9a33152cc1d009f2bc69b27e9f4bb`。应用与候选仍cd1fbbe，未改EXE或原滚动断言。

获独立开始ID `I85-SHARED-NOCAP-20261015-B01` 后执行uiLifecycleAndCapture和sessionDraftsAcrossTemplates一次，4 Pass/0 Fail/0 Skip（含init/cleanup），exit0，无超时/错误。UTC11:49:03.131551至11:49:33.181708，PID40596退出并核对不存在，PNG前后为空。证据native-shared.txt/json位于本模块回归证据目录。此前私有5槽7P/0F亦保留。

当前Windows原生环境DPI96、fontHeight19、可用区域2560x1392；工资滚动原断言及全部场景循环通过。原offscreen DPI100、fontHeight18、800x600环境的12px失败在11d原基线同样出现且发生于首次salary、挂靠尚未创建；它与原生通过分开记录，不称离屏修复，不据此修改工资布局。

万元专用功能8P/0F、原生私有7P/0F、原生共享4P/0F与候选包级验证已完成。仍待集中视觉、候选主窗实际启动及用户试用；截图0/2，没有自动继续截图。Runtime保持待验候选，统一现役入口仍218e2d。下一步核对远端head/标签并协调集中视觉和候选主窗批次；不能从无图通过推定视觉或用户验收。
