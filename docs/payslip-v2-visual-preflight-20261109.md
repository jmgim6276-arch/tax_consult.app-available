# 工资条第二版界面预检与待核采图计划

当前结论以[七图复核记录](payslip-v2-visual-review-20261110.md)为准：按647e计划实际已采7、工资累计13，视觉P2开放。以下为采图前计划及执行器修复历史，其中“新增图0／尚未采图”指各自当时状态，不是当前计数。

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)和[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。产品源码仍为d48f8ea5b56a6fbeab68f22598da034de82bcc2f；本阶段只增加私有核验入口、执行器、计划和文档，没有修改生产页面、授权、账号入口或候选包。新增图片为0。原7张预算已获协调确认，当前因执行器失败后验修复更新指纹，待重绑新计划SHA后按原7帧执行，不增加或重拍。

## 固定输入与执行边界

独立候选Caishui_20261109_payslip_v2_candidate_01保持0.4.3.1109/5793项，manifest acbc7e3d4a7b2a6699f80ba6272d8b19b7cbd37b704013f59cdd6d724f7f1d0b，EXE4646f09f98a39fb89b07872b5a72251db7a8a97d7907a58f3564f9812d3cf926。实际产品入口仍需要登录，本helper没有运行AccountSessionFlow或实际登录。

[私有C++入口](../tests/payslip-v2-visual-helper.cpp)和[qmake工程](../tests/payslip-v2-visual-helper.pro)复用同一次d48实际产品构建的164个未修改对象，排除产品main.o，包含生产MainWindow、AnalysisWorkspace、Panel及qrc。私有入口设置同一密度策略、Fusion、QSS和字体；仅使用本地不限权的UI授权对象与无网络实现的VisualMail替代真实会话和工资条Service。模拟“连接可用”“失败”“未知”只用于呈现状态，不能作为真实SMTP或接收证明。

helper EXE SHA256为937f785c437510a378a48413a5e4d6493571e57414158d4cfb4c104dfca87a81，QSS SHA256为7431e6b88b3b588f09b15000cb5d9bbc35f4ffe4edcb0f837bf6c64f9b89f6ad。完整对象清单、helper源码/pro/EXE、包身份、内置工资条worker、匿名样例、字体库存和运行环境均由[计划归档](../tests/fixtures/payslip-v2-visual-plan-20261109.json)绑定。新计划SHA256为647e592ac7bd1aa082ee299cef88bf2218c1577ca1ed8fc3cf94b79cb87aa2a8，替代原79de0bcd15728aa14ae07783562cfac966233c450e898def134e4b715542f857；原计划和批准记录保留，帧与预算不变。

Qt5Test.dll是helper独有依赖，来自同Qt5.9工具链，SHA256为8d4cd17720ef3daef222fce391c8556b90004b4cf9521f5abcbff02f34863354，放在外部helper运行目录，没有加入候选包。其余运行文件取固定完整包。私有service本身没有网络实现；JSON的networkCalls=0指该私有边界，不是进程级网络抓包结果。

## 已执行的无图检查

六态为空页、已导入并滚动查看邮件编辑区、实际worker生成的预览、发送确认后返回、私有失败/未知任务及标签页往返、未配置发件邮箱说明。普通1248×828与较小1024×650客户端窗口分别在继承缩放1和1.5下运行，共24态通过，均未调用图片保存。较小窗口是正常调整客户端尺寸，不是修改系统工作区或Windows分辨率。

实际屏幕1920×1080，可用区域1920×1032，logicalDpi96，DPR1。生产策略将两种继承因子都归一到1；因此不能称已完成Windows系统150%实测。QSS生效后，页面/预览实际字体为Microsoft YaHei UI 13px（9.75pt），消息框12px（9pt），不把应用请求10pt当作最终渲染字体。

滚动到实际祖先analysisScrollArea底部后，邮件显示名称、公司、月份、标题、正文、发送/取消和恢复查询控件完整可见；任务表、末行、查询和重试按钮完整可见。标签页离开/返回保留同一模拟任务，私有submit仅一次。该检查不能代替实际Service恢复、DPAPI、取消或真实邮件投递；后者沿用其各自固定阶段的测试边界。

首helper启动出现0xc0000135，是遗漏helper专用Qt5Test.dll；补独立受控依赖后解决，不是完整包缺件。初次可达检查只滚两个外层，漏掉实际承载工资条的analysisScrollArea；正常1248×828下取得两份红例。祖先尺寸探针已证明Panel/Tab/Workspace高度正确传播。改为实际祖先滚动并等待异步布局稳定后，表格990×180及末行完整可见，原产品无须修复。中间仅露出15px的弱信号未作为最终通过；保留其记录。诊断探针从最终helper删除，历史副本留在明确的外部debug证据目录。

外部证据在paseo/artifacts/payslip-modern-assembly-20261109：visual-helper-1109-final、visual-preflight-1109-final、visual-preflight-1109-small、layout-repro各原记录和visual-plan-1109/reachability.json。布局机械扫描结果为空，不能据此声称视觉已经通过。

## 待核的七张预算

| 继承因子 | 场景 | 实际目标像素 |
| --- | --- | --- |
| 1 | 空页 | 1248×828 |
| 1 | 导入后的邮件编辑区 | 1248×828 |
| 1 | 工资条与邮件预览 | 700×570 |
| 1 | 发送确认后选择返回 | 337×228 |
| 1 | 模拟失败/未知明细，标签页往返后 | 1248×828 |
| 1 | 未配置发件邮箱说明 | 409×95 |
| 1.5 | 同一邮件编辑区，验证固定密度 | 1248×828 |

以上有效DPR均为1；最后一张不称系统150%。既有工资条6张保留，新预算提议7张，总数将为13；历史票据36张另记，不重置或重拍。

[执行器](../tests/payslip-v2-visual-capture.py)验证固定plan、对象和输入字节及原6图；preflight不传allow-capture，capture必须单独显式调用。使用同一固定完整包身份做执行前后文件校验。任何helper启动尝试后均在finally留运行后凭证，分别保留原运行错误与post校验错误；输出/凭证禁止覆盖，首差异停止并保留可能已经生成的图，不自动重试。错误plan SHA反例已验证在创建凭证目录或图片前拒绝，非整个执行器的穷尽证明。

待固定本阶段检查点/PR并完成与计划绑定的无图预检后，将source/helper/input/像素/字体/预算交协调核定。尚未采图或取得视觉、用户验收、实际登录、SMTP、干净Windows结论。严格Check清空、Spec未取得和云端CI failure的既有边界继续保留；后台由原owner推进。

## 独立审查P2：失败路径也须留后验

ff029935的独立Standards指出，旧执行器只在七帧全成功后调用post-package，异常/超时/JSON或几何失败时缺运行后凭证。新执行器在helper启动尝试后通过finally留固定身份post-package；runError和postCheckError单独记录，并保留已经生成的图片，不重试。该修复不否定原成功七态的pre/post实证。

同一真实生产对象helper/包/工资表，先实际完成loaded的worker，再故意把计划画宽设为1249（实际1248）。ff旧执行器失败后没有post，修复执行器仍失败且保留原AssertionError，同时post5793P、postCheckError为空、图片0。旧runner/两份测试计划和红绿凭证在外部visual-failure-postcheck；这是几何失败路径的实测，不是全部故障或全部stage的穷尽证明。新runner正例七态使用新计划留postcheck-bound-preflight；helper未重编，原24态证据范围不变。

新计划只更新执行器指纹、续点和后验说明。原7帧、输出路径、像素/字体、生产对象/输入和包身份不变；协调重绑新SHA后再采原7帧。当前新图0，无真实登录、SMTP或生产部署结论。
