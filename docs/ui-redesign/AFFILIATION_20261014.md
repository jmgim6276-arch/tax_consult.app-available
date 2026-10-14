# 建筑业挂靠算税 / Issue85

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/85 。父任务 Issue66。
需求为用户本会话提供的 `建筑行业挂靠算税.txt`，SHA256 `1cf994ed7a78d6ad6a2422573d08ada92c0245913bbeb6eec6cc89a57707592f`。
R1 原版双栏24项布局；R2 蓝白主题、原字体、固定元且去掉问号和全部分类；R3 完整数值同屏；R4 原文帮助及新增播放；R5 自测、新完整候选、Draft PR，用户验收独立待记。

## 基线、授权与联系

- 固定业务基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e` / `checkpoint/20261013-module-integration-closeout`，PR 目标 main。
- 文档快照 `checkpoint/20261013-next-round-launch-kit` / `acb29b26a1fcd561842793abad6f16bb71a9064e`；读取不改变业务起点。PR115/116 为文档依赖，准备核验时均 Open/Draft。
- 用户需求文件明确授权实施、验证、独立候选、提交推送及 PR；未授权自行合并、发布、清理或启动 Agent。
- 执行者：Codex / codex_tui / `01a1381e-54d4-7ca2-8110-743e1707a359`。
- 协调者：Codex / codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`；[共享范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/85#issuecomment-6169500305) 已读取并确认。
- 实际工作树 `C:/Users/10255/.codex/worktrees/caishui-next-85-affiliation`，分支 `codex/next-85-affiliation`。原 rude-crab 工作树保留。

## 范围与合同

私有文件 `app/affiliationpanel.h`、`tests/affiliation-test.cpp/.pro`、本模块说明/证据/打包脚本。共享范围仅 smarttaxworkspace 的 affiliation 创建、进入/退出/失效、布局早返、结果/保存接线；共享测试仅该场景适配；current-version 仅追加模块阶段。

没有改动引擎、公式、阈值、默认值、mainwindow、全局样式、资源或构建清单。原引擎接收六个字段：gross/other 金额元，outputRate/feeRate/burden/incomeBurden 百分比。保留默认所得税税负率1%，图二1.5%仅作为测试输入。原输出17项，零金额省略三个不适用比率；第23项按原说明等于第18项。展示保留两位小数，底层原值不舍入。原报告 HTML 继续由 RenderResult 生成，复制和保存使用完整内容。

异步请求捕获不可变输入和页面修订号；改参数、切页、退出或权限变化令结果失效，过期回复不能覆盖当前页面。原泛型场景及元/万元状态继续由工作区管理。共享消费者为场景导航、复制、SaveResult、页面草稿和授权对象。

帮助取自 `:/smart-tax/source-help.json` 的 qgkdlg 原文前3项。逐段高亮播放为本次新制效果，不宣称恢复原动画资源。提供暂停和减少动态效果。

## 可观察验收

1. 软件进入建筑业挂靠算税，在1248×828与1360×860窗口完整显示24项，不出现单位选择、问号、全部分类、滚动或裁切。
2. gross=1000000，outputRate=9，feeRate=3，burden=3，incomeBurden=1.5，other=0；结果逐项等于原引擎、可复制及完整保存。
3. 空、负数、非有限数、超过上限显示错误并禁用旧结果；零金额比率显示“不适用”。重置取消保留，确认恢复原默认值。
4. 帮助原文可读、播放/暂停/关闭正常；减少动态效果关闭新增动画。
5. affiliation→annual-planning→affiliation、affiliation→invoice-uplift→affiliation及主模块离开返回：输入恢复、结果失效、单位隔离、过期回复不串页、共享滚动策略恢复。与新Issue74候选组合由协调者后续安排。

## 实际验证（源码阶段）

- 专用及共享 QtTest 编译成功；完整 business_engine 编译进行中。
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
