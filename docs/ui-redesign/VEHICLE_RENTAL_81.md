# Issue81 租车租金算税

任务：[Issue81](https://github.com/jmgim6276-arch/caishui-suiyue/issues/81)，父任务 [Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。

## 目标与授权

用户提供 `Desktop/模块增改说明/租车租金算税.txt`，授权完成页面、自测、新完整内部候选及任务PR；未授权执行者合并、发布、清理或委派。参考截图 `2026-10-14 202419.png` 仅确定布局、控件及交互，现有蓝白配色、字体、公式、数值和原文保留。该图结果栏为空，完整结果以现有历史 VehicleRental 正文为依据，不编造新正文。

业务基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；独立分支 `codex/next-81-vehicle-rental`，PR目标 `main`。文档快照 `acb29b26a1fcd561842793abad6f16bb71a9064e` 不改变业务起点。PR115/116是文档依赖。

协调者 Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`；执行者 `01a135a9-62df-7ff0-8adb-9b8dc1bc7d6a`。精确共享范围回执见 [协调回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/81#issuecomment-6168456844)。允许 rental 专属 workspace 生命周期、结果分派、私有构建条目和本模块版本记录；不改变公共税务接口。实际未修改 MainWindow。

## 可观察结果与验收

- 固定元，移除页面顶部分类返回、单位选择和问号帮助控件。
- 租金/周期同排，地区、协议和员工复选框紧凑排列；保留原组合分支。
- 未签协议且为内部员工时打开工资扣除弹窗；只有有效确认才写回，取消、关闭不改变原值，权限失效不写回。
- 完整历史结果直接显示，原报告完整保存；未改变原公式、数值或原文 fixture。
- 1248×828、1360×860下验证完整正文和控件可见、无滚动及裁切；不通过缩小到不可读字号或删除原文达标。
- 租车→基线房租万元→租车、租车→工资→租车，验证输入/单位恢复、结果隔离、过期回复和共享滚动恢复。
- 两个缺少确切原文来源的底部资料入口保持禁用并解释缺失，不能冒充可用。

## 验证记录（进行中）

Qt5.9/MinGW5.3 i686 Release `-O2`，不新增全局 `-ffloat-store`。

共享测试程序编译通过；纯计算选定槽 `sourceOracle dialogOracle restoredDialogOracle scenarioContracts retirementDateRegression calculationExamples boundaryAndValidation` 实际 9Pass/0Fail/0Skip（含初始化/清理）。原函数3564、对话数值8745、完整原文1307样本通过；租车分别包含153个数值及48个原文样本。54场景合同涵盖单位和无效输入；不将历史结果写成本轮通过。

最新源码（B03）非界面回归增加presentationContracts，实际10Pass/0Fail/0Skip；结构静态检查通过。完整business_engine和私有/共享测试均编译exit0。

GUI-81-N0-20261014-B01实际exit1、3Pass/1Fail/0Skip、0图：completeResultAndAba通过24组合完整正文/保存、两窗口几何（最长196px、最小结果视口392px）、房租万元/工资ABA、旧回复和负数错误；modalTransaction的工资按钮可见性断言失败。B02仅补等待面板显示的前置检查，未启动即撤回，不宣称修复。B03保留原按钮断言，增加返回首页拒收旧回复、弹窗销毁保护、独立原文对比、外层滚动与清空结果验证；待新串行GUI许可。

当前0/2视觉轮次，无新截图。机械layout检测返回空列表，但工具不证明Qt几何或运行通过。源码阶段检查点 `checkpoint/20261014-vehicle-rental-ui-source` 仅表示构建/数值已验证，Runtime pending，界面和完整包阶段尚未完成，Draft PR不表示验收。

## 包与回退

### 首轮视觉后修正（第二源码阶段）

后续无show的Qt5.9窗口flags探针确认默认QDialog含WindowContextHelpButtonHint；第一轮dialog.grab仅含客户区，不能作为标题栏无问号证据。第三阶段`checkpoint/20261014-vehicle-rental-dialog-icons`明确清除此hint、保留关闭按钮并加原生断言；第二轮弹窗图改为限定该对话框frameGeometry的屏幕裁取，仍总6图/视觉2轮上限。编译通过，最终GUI待执行；B04已撤回未运行，旧01/02和证据保留。

B03实际私有4/0/0、共享4/0/0，专用capture3/0/0、6张、视觉1/2；全部PNG已逐图查看。字段、原文和错误区无裁切/滚动。合同入口却因绑定`doc-4476b5a8d3377984`（scenarios为空）而禁用，不能归类为缺少来源。实际索引明确关联`vehicle-rental`的原版模板为`doc-22fa5d5d8e1b6bb6`、`templates/租车协议.docx`，第二阶段改正此ID并增加点击目标检查，同时将结果标题改为“结果”。原缺原文的两项仍禁用。未改变计算、原文、金额含义或公共接口。

第二源码检查点`checkpoint/20261014-vehicle-rental-contract-entry`，完整business_engine和私有测试编译exit0，原生/最终视觉待排。旧ef51569/01包与第一轮图片保留；后续候选02另建。

PR130三个远端检查实际FAILURE，三条GitHub annotation均为账号付款或spending limit导致任务未启动；不是本地测试结果的替代。01的无GUI健康/安装/导出结构均通过，Hidden探针初始MainWindowHandle=0超时，随后按PID枚举找到真实Qt窗口，WM_NULL/WM_CLOSE成功并退出；退出码null未捕获，不写0。最终候选将用保留Process.Handle的探针补证。

统一现役包保持 `财税工资_全模块整合_20261013_01/START.cmd`，运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402`，不因模块源码改动改写身份。新候选由 `scripts/package-vehicle-rental.py` 在新目录生成，保留完整依赖，独立哈希清单及用户未验收状态。旧包两份报销XLS漂移保留；只允许在新候选从已验证回退包恢复原清单哈希，详细来源写入新清单。

运行回退使用 `财税工资_统一整合_20261010_02` 整目录；源码回退另建11d工作树，保留当前现场。历史奖金额外压缩39px失败、统一包用户整体验收待记、干净Windows/生产账号/全部原报告等价未验仍有效。用户本任务验收尚未发生。

## R2 按钮文字裁切（2026-10-15）

2026-10-16定向补证已通过：用户另准1轮1张，仅执行captureWageDialog，正常可见启动并等待exposed/active、控件可见和重绘完成；3/0/0、真实exit0，8.54秒、PID9832已退出、恰1PNG。逐图确认四项工资扣除输入及确定/取消完整，原生标题无问号，客户区不再空白。本轮只改测试/证据，不改应用；此前主按钮五图及私有6/0/0、共享4/0/0结论保持，原R2白图保留。新增1/1已用完，用户未验收。证据见[evidence/vehicle-rental-81-wage-r3-20261016](evidence/vehicle-rental-81-wage-r3-20261016/wage-dialog.png)。候选启动/安装验证另待，不能用测试EXE截图替代候选包完整运行验证。

续验结果：私有四槽6Pass/0Fail/0Skip、共享两槽4Pass/0Fail/0Skip，均真实exit0、进程释放、无新增截图。最终第2/2轮恰6PNG，capture程序3Pass/0Fail，但人工逐图结论独立：五张主页面按钮文字完整，正文/错误可见；工资弹窗03图客户区空白，视觉未通过。不得据截图程序PASS推定完整视觉验收，不自动重拍。证据、进程起止/退出码、图哈希见[续验记录](evidence/vehicle-rental-81-resume-20261015/summary.json)。候选5531声明文件全部匹配；原生候选启动与完整安装验证仍待，旧tax-pptx/running记录保留。下一步只在用户允许额外一轮弹窗补证后检查绘制就绪并定向捕图，其他已确认需求和原源码保持。

R2（2026-10-15用户补充）按钮文字上下裁切已定位：固定32px按钮继承上下10px padding，实际文字区10px小于19px字体。仅BuildVehicleRentalPanel局部padding改为0，正常/悬停/按下/禁用文字区30px、聚焦28px；同测试由2/1/0转3/0/0，切房租页样式恢复通过。完整business_engine与私有测试编译exit0；没有改字号、全局样式、公式或原文。检查点`checkpoint/20261015-vehicle-rental-button-padding`，base86c546，Runtime pending本检查点；旧03/02/01包与旧失败保留，下一候选另建20261015_01。B05未启动撤回；原生GUI及最终6图待新串行ID，视觉仍1/2，用户验收未发生。详见[按钮回归证据](ui-redesign/evidence/vehicle-rental-81-button-20261015.json)。
