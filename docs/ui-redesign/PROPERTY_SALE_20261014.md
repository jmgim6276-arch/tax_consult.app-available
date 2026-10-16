# 个人卖房算税：本轮任务与验收记录

任务：[Issue69](https://github.com/jmgim6276-arch/caishui-suiyue/issues/69)；父任务：[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。最终用户验收在执行会话记录，协调者按真实授权负责整合。本文件不表示用户已经验收。

## 固定基线与联系

| 项目 | 已核事实 |
| --- | --- |
| 业务起点 | `checkpoint/20261013-module-integration-closeout` → `11d49319e2e39cd6be86ecff55def5d5366aa50e` |
| 文档快照 | `checkpoint/20261013-next-round-launch-kit` → `acb29b26a1fcd561842793abad6f16bb71a9064e`；不改变业务起点 |
| 执行工作树 | `C:/Users/10255/.codex/worktrees/caishui-next-69-property-sale` |
| 实际分支 / PR目标 | `codex/next-69-property-sale` / `main` |
| 执行回邮 | Codex / 本机codex_tui / `01a1359f-eb04-7932-be6f-09ed1457d80f` |
| 协调回邮 | Codex / 本机codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e` |
| 范围回执 | [已收到具体共享块确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/69#issuecomment-6163335049) |
| 原现场 | finicky-eel / `ec74943edd7211c751d3be25b3997e9e71ba60b8`，保留；开工时干净 |
| 优先级 | 用户未指定，不代填等级 |

原阶段只允许准备；用户随后提供任务文件，明确“请完成”、交新运行入口、提交/推送/PR，授权仅本任务实施。没有授权额外Agent、执行者合并、客户发布、部署或清理。

## 有效参考与可观察验收

需求文件 `C:/Users/10255/Desktop/模块增改说明/个人卖房算税.txt`，SHA256 `6c92d1e61d9befbe86be53eb031374fb018c045ad790b4bdc2e61e4cb5dd0f5d`。

| 参考 | SHA256 | 有效范围 |
| --- | --- | --- |
| 图1 `屏幕截图 2026-10-14 151503.png` | `7a337828ffe18459dca3563a27e4fc58c487ec15a46d1236e101412ff7f5c45a` | 当前统一包现状 |
| 图2 `屏幕截图 2026-10-14 151509.png` | `9f936ba81859503df57a04165008e381def31eb80680dedca96d650ea5ac42e1` | 用户补正的非住宅参考 |
| 图3 `屏幕截图 2026-10-14 151527.png` | `53195065452a419337019848d2e062a90b8157392bff3c0a6e8257ae069555e3` | 住宅参考 |

以上图最初在 `C:/Users/10255/Pictures/Screenshots/`；2026-10-14续做时实际已移动至该目录下的 `个人卖房算税/` 子目录，三图SHA256逐一核对仍与表中一致，已重新读取图2/3。原图2的114739路径无效，已由用户回复补正；不使用其他模块的同名图。只参考布局、控件、交互与文案；现有配色、字体、引擎和原数值保留，图中示例金额与深色背景不作为规则依据。

来源漂移单列：同名 `个人卖房算税.txt` 在2026-10-14 15:57:18被修改为退休年龄/养老金内容，当前3221字节、SHA256 `c9b93720a9e4483612dab2938e0debc475bc641ddaa7a1589637870d6bfa7bdf`。本任务继续使用Issue69正文及协调范围回执共同核实的原 `6c92d1e...` 需求和用户后续R6，不将文件后来的其他模块内容自动纳入本任务，也不改回用户文件。已通知协调者。

| 需求 | 操作 | 预期 |
| --- | --- | --- |
| R1/R2 | 打开本页，切住宅/非住宅，勾选/取消唯一住房 | 原生互斥单选、复选框正确映射原参数；字段清晰可达 |
| R3 | 输入匿名样本并计算 | 同页完整显示原引擎各税种、合计、税负、到手以及公司购房后说明；无截短摘要，不必打开报告 |
| R4 | 在1248×828、1360×860操作 | 主表与正文不滚动、不裁切；用文档真实尺寸与截图分别验证 |
| R5 | 确定/取消/关闭/重开补充条件；切页/返回；修改/清空/错误/在途回填 | 输入和单位正确恢复，结果失效与隔离，旧回填不覆盖新状态；错误仍有原文反馈 |
| R6 | 非住宅/住宅切换 | 原deedTax在非住宅主表显示，住宅仍可从补充条件访问；原值、单位和计算含义不变 |
| 保存 | 每组保存，再覆盖已有报告 | UTF-8字节等于完整ResultHtml，原正文与参数仍在保存内容中 |
| 用户补充（2026-10-15） | 进入或重新进入个人卖房页 | 补充条件不再要求手填测算日期；每次进入自动取当天日期并继续传入原请求。契税与核定税率会影响结果，仍保留。 |

用户新增授权最多2轮集中截图；旧U7多批图证与额度保留，不以新工作树重新计零。每轮同一版本集中覆盖所有指定尺寸/状态；GUI由协调者串行排期。专项无图测试与专门capture可执行文件分开，避免误触共享套件中无保护的grab。

## 认领与消费者

私有实现 `app/propertysalepanel.h` 只处理原控件桥接、表单和补充条件排布、本页正文排版。共享 `smarttaxworkspace.cpp` 只接入property-sale、恢复借用状态、隐藏本页完整报告按钮、显示原detailHtml并在本页回填时复核权限；不改公共请求/结果结构、通用摘要函数、数值、税率或mainwindow。

金额仍由SmartTaxRequest的元/万元语义处理；日期仍为原数值日期；住宅类型、唯一住房、证明方式及地区仍使用原选项值。所有实际输入仍归原m_inputs、CaptureDraft、ChangeUnit和原校验消费。完整保存继续使用原SaveResult；跨场景消费者是工作区共享结果浏览器/草稿/异步revision与授权状态。退出时恢复借用的滚动策略、换行模式和文档边距。

### 2026-10-15 用户补充：测算日期自动获取

用户指出可自动取得、且无须用户维护的补充条件可移除。核对 `asOfDate` 后确认它会影响持有年限与税额分支，不能从业务请求或引擎输入删除；但当前日期可由系统取得。因此从补充条件弹窗移除手动日期项，个人卖房页每次进入/返回时在草稿恢复后将其更新为 `QDate::currentDate()`，仍通过原字段随请求参与原计算。隐藏日期cell纳入当前页面布局生命周期，切页时随旧表单一同销毁，避免遗留重复控件。`deedTax` 和 `assessedRate` 均影响结果，保持原有可达位置。税务引擎、日期口径、数值oracle、其他补充条件及其他场景不变。

无截图GUI专项 `controlsExtrasAndNavigation` 在B02为2P/1F/0S、真实exit1；B03修正测试重找当前日期控件后仍为2P/1F/0S、真实exit1。两次失败日志/metadata均以唯一B02/B03文件保留。原因核对为日期cell从补充弹窗移出后只隐藏而未纳入会随场景删除的布局，导致旧隐藏控件残留。修复生命周期并新增唯一控件、当天日期与两年边界下真实计算全文对照后，B04为3P/0F/0S、exit0、PID54020释放；不覆盖B02/B03失败。

视觉额度第2/2轮于B04后执行，capture专项3P/0F/0S、exit0、10图、PID51748正常释放，身份/逐图SHA/分辨率见 `evidence/property-sale-20261015/round-2/visual-review.json`，B02/B03/B04与capture完整stdout/metadata副本见 `evidence/property-sale-20261015/runs/`。两尺寸空态、住宅/非住宅主表契税显隐及错误提示已复核。截图时序的结果正文还在渐显动画中，只显示首行，不能作为全文无裁切的视觉通过；补充条件截图在非住宅状态，只显示核定率，没有拍到住宅契税弹窗。B04功能断言验证住宅契税/核定率对话框可达且几何在650×165边界内。视觉额度已用尽，不追加截图。更新源码下串行无截图回归 `I69-COMPLETE-NOCAP-20261015-B01`：冻结测试EXE SHA256 `28C35819400044E78C832DB337AF248DBD0C36E324A7C4E5523398183D5142C8`，PID37044，2026-10-15T15:42:39.5417538+08:00至15:43:17.6318247+08:00，QtTest 4/0/0、exit0、Released=true。1248×828与1360×860分别300项；完整原段落、视口尺寸/滚动及UTF-8保存内容断言均通过，共600组。metadata SHA256 `A39862C85C263E1373196DB4E7C845CC64A24FF27BF118907C87C8BC572DA22B`、stdout `4BDE7DD1344145730DA3F3E39C1A0E211CF0E7BCF4892C5676A09B640609C3C6`、空stderr `E3B0C44298FC1C149AFBF4C8996FB92427AE41E4649B934CA495991B7852B855`；原始副本见 `evidence/property-sale-20261015/runs/issue69-date-completeResults*`。此无图回归证明完整正文GUI和保存断言通过，不扩写成完整正文截图视觉检查。用户验收与候选包重建仍待完成。

第一组ABA仅为固定11d中的“个人卖房→居间费→个人卖房”，另验工资/首页返回；不得将其写成新居间费PR与本模块的组合验收。新组合由协调者在具体heads和适用授权齐全后安排。

## 验证事实与未完成项

本轮基线Qt5.9/MinGW5.3 Release编译退出0；原函数、原对话数值、完整正文、优化器/表格/工资、54场景合同及边界的8个函数，加init/cleanup为10 Pass / 0 Fail / 0 Skip。原fixture中的150组property-sale在元/万元共300个完整正文SHA256对照通过。精确命令和日志见[首次验证记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/69#issuecomment-6163550569)。历史通过不冒充本轮。

首次专项GUI为5 Pass / 2 Fail / 0 Skip、exit2、35154ms；两个尺寸的完整正文/保存循环在SaveResult“拒绝访问”停止，不能记作600项通过。控件、条件契税、补充条件确认/取消/重开、基线ABA、单位及失效/错误/过期权限通过。原失败日志保留于证据目录。

保存失败隔离：相同Qt5.9 QSaveFile+QFile快速覆盖/完整读取循环，不创建GUI或工作区，也在0起下标277（实际第278次，原计划600次）失败；独立路径600/600写入与读取通过。每次循环的读取QFile都在下一轮前析构。实际占用来源未确定，不断言是算法缺陷或某个外部进程。公共SaveResult未改。专项按每匿名样本独立保存并另验普通覆盖；快速同路径压力失败单列保留，未被新通过结论消除。复现源为 `tests/property-sale-save-stress.cpp/.pro`，无参数测同路径，`unique`参数只改变目标路径。

专项复验为7 Pass / 0 Fail / 0 Skip、exit0、48862ms：两个窗口各300个正文/保存/真实文档尺寸对照共600个全部通过，普通旧报告覆盖两次通过。原控件/契税条件、补充条件状态、基线ABA、单位、错误/失效/清空/过期权限检查通过。改后原8个数值/正文/合同函数再次10/0/0、18407ms，9项本地静态检查退出0；均不替代视觉或用户验收。完整原文、样本与容差未改。

共享原生回归：`recordingViewportAndResultReveal sessionDraftsAcrossTemplates uiLifecycleAndCapture` 首轮4/1/0、exit1、26508ms。前一函数的年薪动画中间态断言与本进程 `SYY_REDUCE_MOTION=1` 冲突；本页新坐标/正文、另外两个函数已通过。核对StartReveal源代码后只移除该环境变量并复跑原recording函数，3/0/0、exit0、8816ms；不改源码或原断言，首轮失败和libpng iCCP警告保留。三个受影响函数因此分别通过，未冒称整套共享测试全部通过。

视觉新增第1/2轮：协调者收到前序释放后发开始回执，专门capture EXE `882b16694f0e805be066fb7a2e8cb0f31c9156cb9768ce459c47cc02fe6dfcf0` 一次生成两窗口共10图，3/0/0、exit0、3273ms；无图回归和此批次分开。全部图已在原执行会话逐张核对：空结果、住宅/非住宅完整原文、非住宅主表契税、补充条件、错误提示均清晰可见，无剪裁、重叠或滚动；保留原蓝白字体及色彩。最小窗口非住宅最后一段土地使用税说明仍完整。无需要第二轮修正的发现，不追加截图。证据在 `evidence/property-sale-20261014/round-1/`；旧U7消耗不重置。用户未授权额外Agent，检查在原会话完成。设计上下文工具此前提示已有sidecar与DESIGN文档漂移，本任务未修改全局设计档案；静态detector的空结果不替代原生图证。

源码功能阶段 `ed515cef4000f50a7e849051305f38b258a119f6` / `checkpoint/20261014-property-sale-source` 已提交推送，[Draft PR120](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/120)目标main。推送期间HTTPS连接重置、旧SSH凭据拒绝及首次PR API TLS超时均实际发生；改用单次DNS路由后推送成功，再查重创建PR，没有改全局凭据/主机配置或关闭证书验证。

交付文档检查点为 `checkpoint/20261014-property-sale-delivery`，应用源码保持ed515cef不变。提交后在Issue69核对最终PR head/peeled标签/checks；用户实际验收仍待原会话反馈，日期/范围/候选manifest/运行源码/PR head必须一起记录，未推定用户已接受。新跨模块组合及合并由协调者安排。

## 本模块完整候选

入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_个人卖房_20261014_01/START.cmd`；运行源码 `ed515cef4000f50a7e849051305f38b258a119f6`，manifest SHA256 `ef529be82ba028ce5e993c608f8b3aa5280bbcd1071630ee5d959faf3270a3c6`，EXE SHA256 `536a26348a9cf8d30bfa68dc1ea6d439ac84b453c9b062ef0a5f427f0e1dca03`。清单从原c5来源重新声明实际资源，`sourcePackageDifferences`保留两模板旧expected/actual，不抹去旧包差异。最初组装时清单c1ae443c...处于pending；以上最终清单只补入已实测验证状态，应用与资源未变，用户验收字段始终false。

包内 `--update-health-check 0.2.0.914`（PID47596）与 `--verify-install 匿名示例.xlsx build/property-package-install-01.json`（PID52336）真实退出0；首次健康调用的PowerShell对象未返回ExitCode，未据此宣称成功，第二次使用Wait/PassThru得到明确0。149文章、1506合同、包内PPT运行环境、匿名实际分析通过，四份财务/税务HTML/PPTX实际输出；17/21页PPT的CRC、全部XML/关系、五模板逐页循环通过。全部5527运行+3辅助文件长度/hash核对一致。此处为包内功能验证，不扩大为全部历史报告同输入等价。

协调者许可后新PID45804从上述候选实际路径启动，主窗口创建、WM_NULL响应、WM_CLOSE正常退出exit0通过，无截图；只操作本次PID，原已打开程序未动。后续GUI已明确释放。结构化凭证见[package.json](evidence/property-sale-20261014/package.json)，图证及预算见[visual-review.json](evidence/property-sale-20261014/visual-review.json)。

## 现役包与回退

统一现役包仍为 `财税工资_全模块整合_20261013_01/START.cmd`；源码 `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。目录位于 `C:/Users/10255/Documents/财税分析工具验收/`。本模块候选未取代统一现役结论。

Qt5.9/MinGW5.3 i686 business_engine Release -O2，全局无-ffloat-store，原单文件例外保留。两份报销模板实际hash与旧manifest不符，不修改旧文件/旧清单掩盖；新包须记录实际资源与来源差异。奖金额外压缩39px历史失败、整合包用户整体待验、干净Windows/生产账号/全报告等价未验继续可见。

源码回退另建worktree取固定11d，保留原工作树；运行回退使用 `财税工资_统一整合_20261010_02` 整目录，不能只换EXE。验收应绑定具体候选、源码SHA和PR head；局部自测和用户验收分开记。
