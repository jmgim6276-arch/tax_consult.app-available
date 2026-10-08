# 当前版本与下次续做

## U7 居间费年度输入标签修正源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `db87ae2ef647507f60852b424345a4f56b3baf6c` / `checkpoint/20261008-u7-comparison-u8-approved-visual` 继续，本源码预定检查点 `checkpoint/20261008-u7-intermediary-annual-input-source`。原 `qjjfdlg.cpp` 的老板工资提示明确为“一整年发放的工资和年终奖总金额”，原 `qjjfthread.cpp` 将该金额除以 12 计算月工资；两文件 SHA256 分别为 `2bc8cf9d15e0cd9143f7546f4a7f5e777bcbde5d69ad3904b5aef6ace942d6d6` 和 `22edb4803d7505bcc503f521d3bcfc4ca484ade3cd1e1d20d31ef9dcada269c0`。先前 Qt 把这一**全年金额**标成“老板月工资”，会诱导用户输入错误数量级。源码现改为录屏原名“年老板工资”，引擎字段说明写明全年工资与年终奖、0 自动优化；居间费成本字段也显示年度口径，恢复“所在地区”“个税税率”等原帧名称。计算请求数值、公式、税率、授权判断和报告输出逻辑均未改。

[Qt 构建](ui-redesign/logs/u7-184-intermediary-annual-label-qt-build.log)和[业务编译](ui-redesign/logs/u7-186-intermediary-annual-label-business-build.log)退出 0；[非截图 Qt 测试](ui-redesign/logs/u7-185-intermediary-annual-label-tests.log) 5 Pass、0 Fail，核对六个显示标题均完整、全年说明可访问、四形式/居间费整页与表单零滚动、四/六卡实算、54 场景契约及计算样例。**当前完整可测试包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`，内含旧应用源码 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe`，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，U6 `_2` 基线 SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；新源码运行状态 `pending:checkpoint/20261008-u7-intermediary-annual-input-source`，尚未独立打包或获准新截图。源码回退 `checkpoint/20261008-u7-comparison-u8-approved-visual`，运行回退 `_8` 或 U6 `_2` 整目录。下一步独立打包验证此源码，再继续核对四形式标题/字段的原名及报告按钮；新自动视觉核验须按 impeccable 技能获新许可。PR 保持 Draft，不合并、部署或客户分发。

## U7 `_8` 获准原生视觉核验

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `dbce572457782b3eec61e3080be6e34bb74e6bde` / `checkpoint/20261008-u7-comparison-scroll-state-package` 续做，本文档及测试抓图名称预定检查点 `checkpoint/20261008-u7-comparison-u8-approved-visual`。用户批准的一轮 `_8` 原生 Qt 四形式、居间费空态和实算图已完成，[四张图及对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)直接贴在聊天，[构建](ui-redesign/logs/u7-183-approved-u8-build.log)退出 0、[截图/功能日志](ui-redesign/logs/u7-183-approved-u8-visual.log) 3 Pass、0 Fail。**图片来自与 `_8` 包相同应用源码的 Qt 测试程序，不是直接从包内 EXE 抓取。**1248×828/96 DPI 下四形式输入区滚动条消失，居间费六卡首次均为“尚未测算”；两页实际结果在深蓝框内可读，整页/表单/卡片纵向滚动值为 0。蓝框几何与原帧接近，但部分字段标题较原录屏缩短，实算后完整报告入口与最后一条底部资料相挤；不能称为逐页完全一致。本次获准的自动视觉轮次已用完。

**可测试入口仍为** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`；包内应用源码 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe`，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，业务 EXE SHA256 `f5a710e96713b6113bd5d709c0322d0534903ea7ca063696811543c3a8d18b59`，U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。运行不变 `unchanged:8dbb4c413a162024c9e0ab5ee7f598d550137cfe`；源码回退 `checkpoint/20261008-u7-comparison-scroll-state-package`，运行回退 `_7` 或 U6 `_2` 整目录。下一步按原录屏和旧源码核对字段标题、单位与报告入口，先做非截图功能验证；若需要额外自动视觉核验，按 impeccable 技能再获用户许可。PR 保持 Draft，未合并、部署或客户发布。严格报告等价、125%/150% DPI、生产账号、断网及干净 Windows 仍未验，P2/P4/P5 缺原媒体或契约按用户要求暂跳过。

## U7 细滚动与空态修正独立完整内部候选 `_8`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `8dbb4c413a162024c9e0ab5ee7f598d550137cfe` / `checkpoint/20261008-u7-comparison-scroll-state-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-comparison-scroll-state-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_8\START.cmd`。包内 `sourceCommit` 为上述 SHA，manifest SHA256 `12e180b9e290420702b8d8add3ef3fbbf7c64c29b3df45383b075f7363bbf56f`，业务 EXE SHA256 `f5a710e96713b6113bd5d709c0322d0534903ea7ca063696811543c3a8d18b59`。U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置；5518 文件包含 149 篇文库、1506 份合同及 Excel/PDF/PPT 运行资源。[业务构建](ui-redesign/logs/u7-179-comparison-business-build.log)、[打包](ui-redesign/logs/u7-181-scroll-state-package-stage.log)、[包级验证](ui-redesign/logs/u7-182-scroll-state-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-scroll-state-package-result.json)：全清单哈希、原生 Windows Qt 启动和同一匿名合成财报财务/税务 HTML 与 PPTX 四实物通过。仅为内部测试候选，不向客户分发。

`_8` 修正 `_7` 获准截图暴露的四形式 1 像素输入滚动和跨场景“参数已变更”假空态。[修正前四张图与对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴聊天；它们**只属于 `_7` 同源码 Qt 测试程序，不能证明 `_8` 的视觉**。`_8` 源码非截图 Qt 回归 8 Pass、0 Fail，1248×828/96 DPI 下四形式和居间费整页、表单、卡片滚动值均 0，首次进入“尚未测算”、实算后改参数提示失效、54 场景契约与计算示例通过；修正后**尚无获准新原生截图**。严格原版报告同输入等价、125%/150% DPI、生产账号、断网及干净 Windows 未验，录屏全部页面也未完成逐项视觉验收；P2/P4/P5 缺原媒体或真实契约按用户要求暂跳过。源码回退 `checkpoint/20261008-u7-comparison-scroll-state-source`，运行回退 `_7` 或 U6 `_2` **整目录**。下一步如获新的 impeccable 视觉轮次许可，抓 `_8` 四形式、居间费空态和实算图直接贴聊天，再继续有证据的逐页差异；PR 保持 Draft，不合并、部署或客户发布。

## U7 `_7` 获准截图后的细滚动与跨场景空态修正源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `9ccc081f94b471ad69fedf3cca45832fed914f16` / `checkpoint/20261008-u7-comparison-package` 继续，本源码预定检查点 `checkpoint/20261008-u7-comparison-scroll-state-source`。用户批准的一轮 `_7` 原生 Qt 截图已完成：[四形式与居间费各自空态、实算图](ui-redesign/U7_LAYOUT_EVIDENCE.md)直接贴在聊天，日志 3 Pass、0 Fail。图片来自**与 `_7` 包同应用源码的 Qt 测试程序，不是包内 EXE**。对照原帧发现四形式输入区 1 像素溢出导致可见竖向滚动条；从四形式实算切到居间费时，首次进入的六个空结果框误显示“参数已变更”。因此 `_7` 的逐页无滚动和空态视觉验收未通过。

源码仅把四形式共同条件的网格行距由 2 减至 1 像素，并在切换场景时清除上一场景结果标记；未改计算、税率、授权或字段含义。非截图 Qt 定向测试增加整页/表单/卡片零滚动、首次“尚未测算”、实算后改参数仍提示重新计算、真实四/六卡计算及 54 场景契约断言。[构建与功能记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)通过。**本修正尚未获准自动截图，不能把 `_7` 修正前四图当作修正后图。** 当前完整包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_7\START.cmd`，其包内源码仍是 `c67bb4042f59ba1f77fe6f08af1fdb662cebf8bb`、manifest SHA256 `54f9a565e87933ed65e8e7d8b1582f6aea91cc2b587b02e58fe2208837501f8f`；基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。新源码运行状态 `pending:checkpoint/20261008-u7-comparison-scroll-state-source`，源码回退 `checkpoint/20261008-u7-comparison-package`，运行回退 `_7` 或 U6 `_2` 整目录。下一步独立打包并核验此源码；如需修正后原生图，须按 impeccable 技能另获视觉轮次许可。PR 保持 Draft，不合并或客户分发。

## U7 四形式与居间费结果卡独立完整内部候选 `_7`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `c67bb4042f59ba1f77fe6f08af1fdb662cebf8bb` / `checkpoint/20261008-u7-comparison-geometry-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-comparison-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_7\START.cmd`。包内 `sourceCommit` 为上述 SHA，manifest SHA256 `54f9a565e87933ed65e8e7d8b1582f6aea91cc2b587b02e58fe2208837501f8f`，业务 EXE SHA256 `52c9486a8db0e0e0c1927729ec67da966baca4473694cc756edb287c35b89b8a`。U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置。从已验基线逐件核哈希后复制 5518 个程序和资源文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-172-comparison-business-build.log)、[打包](ui-redesign/logs/u7-173-comparison-package-stage.log)、[包级验证](ui-redesign/logs/u7-174-comparison-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-comparison-package-result.json)：5518 哈希、Windows Qt 启动和同一匿名合成财报的财务/税务 HTML 与 PPTX 四实物通过。旧 `_6` 未覆盖本次结果卡收紧；本包仅供内部测试，不向客户分发。

`_7` 包内四形式、居间费结果卡采用录屏附近的输入高度、左右边距和居间费列宽；源码原生 Qt **非截图**回归 8 Pass、0 Fail，四形式首蓝框 y=321、居间费右蓝框 x=703，与原帧近似一致。**`_7` 修正后尚无获准截图**；[`_4` 修正前/后旧画面](ui-redesign/U7_LAYOUT_EVIDENCE.md)不能作为 `_7` 视觉验收。P2 无媒体、P4 无课程、P5 无真实问卷契约暂跳过，仍须逐页核对按钮/文字、完整报告位置和资料目标；严格原版报告等价、125%/150% DPI、生产账号、断网、干净 Windows 未验。源码回退 `checkpoint/20261008-u7-comparison-geometry-source`，运行回退使用 `_6` 或 U6 `_2` 整目录。下一步在获得新的 impeccable 视觉轮次许可后抓取 `_7` 四形式/居间费原生画面并直接贴聊天；继续按 [缺口](ui-redesign/GAPS.md) 处理有可靠来源的逐页差异。PR 保持 Draft，不合并、部署或客户发布。

## U7 多形式与居间费结果框录屏几何源码候选

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `159c9cd005b01ad4b3fe0d16c55dfb90fc48ab05` / `checkpoint/20261008-u7-people-footer-package` 继续，本次源码预定检查点 `checkpoint/20261008-u7-comparison-geometry-source`。对照原录屏 `full-028.png`、`full-140.png`，发现四形式及居间费结果卡内的 26 像素输入被全局 QSS `min-height:34px` 撑成 36 像素，导致蓝色结果框偏低。现仅对结果卡限定 26 像素输入，收紧卡片内边距；居间费两列改成与录屏接近的不等宽。[Qt 5.9 编译](ui-redesign/logs/u7-170-comparison-compact-qt-build.log)退出 0，[非截图 Qt 定向回归](ui-redesign/logs/u7-171-comparison-compact-qt-tests.log) 8 Pass、0 Fail：1248×828/96 DPI 下四形式首框蓝线上沿 y=321（原帧约 321），居间费右列 x=703（原帧约 703），六卡与四卡内部无滚动；资料入口、多人同步、54 场景引擎契约和计算示例通过。未改计算、税率、授权、字段语义或报告正文。**这是非截图几何和功能证据，修正后视觉尚未获准新自动抓图**。

最新**已验证完整包仍是** `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_6\START.cmd`，包内源码 `0aeb36639dd8a636309668639014e33a4bd9934b`，manifest SHA256 `ff5bd5d73151d8397dc594a4280c01c1f43361bf2fa1de69c0e39151ced11dcf`，业务 EXE SHA256 `a54ddc5ea7e32c9ecbbae6d8772b33fbfbe22585621480eb7c39c5b40eaefe08`，资源基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget；5518 文件及 149 篇文库、1506 份合同、workers/PPT 的包级证据见下一节。`_6` **不含本次几何修正**，运行状态 `pending:checkpoint/20261008-u7-comparison-geometry-source`。源码回退 `checkpoint/20261008-u7-people-footer-package`，运行回退用 `_6` 或 U6 `_2` 整目录。下一步从本源码检查点独立编译和验证完整内部包，再核验获准的原生 Qt 画面；P2 缺动画媒体、P4 缺课程、P5 缺真实问卷契约按用户要求暂跳过，见 [缺口](ui-redesign/GAPS.md)。严格原版报告等价、125%/150% DPI、生产账号及干净 Windows 未验；PR 保持 Draft，不客户分发。

## U7 右下角资料入口独立完整内部候选 `_6`

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `0aeb36639dd8a636309668639014e33a4bd9934b` / `checkpoint/20261008-u7-people-footer-source` 独立打包；本文档预定检查点 `checkpoint/20261008-u7-people-footer-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_6\START.cmd`，包内 `sourceCommit` 为上述 SHA，manifest SHA256 `ff5bd5d73151d8397dc594a4280c01c1f43361bf2fa1de69c0e39151ced11dcf`，业务 EXE SHA256 `a54ddc5ea7e32c9ecbbae6d8772b33fbfbe22585621480eb7c39c5b40eaefe08`。U6 `_2` 基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`；Qt 5.9/MinGW `business_engine` Release、`-ffloat-store`、raster QWidget 配置。先逐件验证基线，再复制 5518 个程序/资源文件，包含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和 PPT 环境。[业务编译](ui-redesign/logs/u7-167-people-footer-business-build.log)、[打包](ui-redesign/logs/u7-168-people-footer-package-stage.log)、[包级验证](ui-redesign/logs/u7-169-people-footer-package-verify.log)退出 0，[结果 JSON](ui-redesign/evidence/u7-people-footer-package-result.json)记录哈希、原生 Windows Qt 启动及同一匿名合成财报四实物通过。旧 `_5` 和 U6 `_2` 未覆盖；这是内部测试候选，不是客户分发版。

`_6` 包内包含多人页同步一人、加入第二人实算，以及右下角“发工资的8个证据链”入口。后者链接到包内 `article-1-9`，本次 Qt 功能/几何回归 6 Pass、0 Fail，1248×828 下入口 x=1041/y=750、原帧约 x=1052/y=753。[`_5` 的获准原生图](ui-redesign/U7_LAYOUT_EVIDENCE.md)来自**修正前相同应用源码的 Qt 测试程序**，已直接贴聊天，不得用于宣称 `_6` 右下角修正的视觉通过。`_6` 尚无新原生截图；此前获准的一轮 `_5` 自动视觉核验已用完。剩余多形式/居间费结果位置、报告入口、8 条资料正文、税负缺同语义选填字段及逐页细节见 [缺口](ui-redesign/GAPS.md)；严格原版四报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 未验。源码回退 `checkpoint/20261008-u7-people-footer-source`，运行回退用 `_5` 或 U6 `_2` **整目录**。下一步在用户许可后对 `_6` 右下角做一次原生视觉核验，继续逐页消除明确的录屏差异；PR 保持 Draft，不合并、部署或客户分发。

## U7 `_5` 多人页获准视觉证据与右下角资料入口源码修正

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `68b25fdac1bb4ee4e94e6c80c883e0f49eed9b7e` / `checkpoint/20261008-u7-people-package-visual-evidence` 继续，本文和右下角入口源码预定检查点 `checkpoint/20261008-u7-people-footer-source`。用户允许的一轮 `_5` 原生 Qt 批量抓图已完成：[日志](ui-redesign/logs/u7-165-people-approved-visual.log) 5 Pass、0 Fail、0 Skip，含 54 场景实算与可见滚动检查；[多人未测算和两人实算图](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴聊天，实际 1248×828 / 96 DPI、该页零可见滚动。图来自与 `_5` 包相同应用源码的 Qt 测试程序，**不是直接从包内 EXE 截图**。原录屏的一人同步、五行表、双按钮高度基本对齐；录屏右下角“发工资的8个证据链”在 `_5` 图中缺失，左栏资料不能代替。记录的其他差异见 [缺口](ui-redesign/GAPS.md)。

本检查点源码已在多人页右下角加入录屏原名入口，链接到包内 `article-1-9`，并恢复录屏表格提示措辞；不改公式、税率、授权或字段语义。[Qt 编译](ui-redesign/logs/u7-166-people-footer-qt-build.log)退出 0；[定向回归](ui-redesign/logs/u7-166-people-footer-functional.log) 6 Pass、0 Fail，覆盖入口可见、目标资源、1248×828 下坐标 x=1041/y=750（原帧约 x=1052/y=753）、同步交互、54 场景契约与计算示例。**这是非截图几何与功能证据，右下角修正尚未视觉验收，也尚未进入完整运行包**。最新可测试完整包仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_5\START.cmd`，包内源码 `af31298acae49cb69f0b2022be5320ed28db17c1`，manifest SHA256 `08edb86a3bc4d20a54b33090980ce2bab41500bd7131d0bcc6585b88a681b63c`，资源基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release `-ffloat-store`，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`；包级证据见下一节。源码回退 `checkpoint/20261008-u7-people-package-visual-evidence`，运行回退使用 U6 `_2` 整目录。下一步从此源码检查点独立打包、验核右下角入口，再核对剩余录屏差异；额外自动视觉核验须依据 impeccable 技能另获用户许可。严格原版报告等价、125%/150% DPI、生产账号及干净 Windows 尚未验；PR 保持 Draft，内部开发版本不向客户分发。

## U7 多人同步独立完整内部候选 `_5` 与 `_4` 获准视觉复核

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `af31298acae49cb69f0b2022be5320ed28db17c1` / `checkpoint/20261008-u7-people-sync-source` 出发，独立包与视觉证据文档预定检查点 `checkpoint/20261008-u7-people-package-visual-evidence`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_5\START.cmd`。包内源码仍是 `af31298acae49cb69f0b2022be5320ed28db17c1`，manifest SHA256 `08edb86a3bc4d20a54b33090980ce2bab41500bd7131d0bcc6585b88a681b63c`，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`。U6 `_2` 资源基线 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，Qt 5.9/MinGW `business_engine` Release 用 `-ffloat-store`；从已验基线逐件核哈希后复制 5518 个程序/资源文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium 和原 PPT 环境。[打包](ui-redesign/logs/u7-163-people-package-stage.log)、[包级验证](ui-redesign/logs/u7-164-people-package-verify.log)及[结果 JSON](ui-redesign/evidence/u7-people-package-result.json)：Windows Qt 启动自检、5518 哈希和同一匿名合成财报的财务/税务 HTML 与 PPTX 四实物均通过。**这是内部测试候选，不是客户分发版**。旧 `_4`、`_3`、U6 `_2` 没有覆盖。

用户批准的 `_4` 修正后视觉轮次已在独立固定源码 `583c924508e214ec09b5de9f163d6577f26e78f8` / `checkpoint/20261008-u7-footer-visual-fix` 的 Qt 测试程序上一次批量完成；它与 `_4` 包源码相同，但**不是直接从包内 EXE 截图，更不含 `_5` 多人同步**。[构建记录](ui-redesign/logs/u7-162-postfix-visual-build.log)、[原生日志](ui-redesign/logs/u7-162-postfix-approved-visual.log)为 6 Pass、0 Fail、0 Skip：1248×828 / 96 DPI 下 54 场景原引擎实算与可见滚动检查、多形式/居间费/股权空态和实算、实际窗口尺寸。六张[修正后画面与录屏对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)已直接贴在聊天：资料标题已横向分布，居间费长句完整换行，股权细滚动消失。仍有多形式蓝框约低 14 像素、居间费约低 5 像素及测算后完整报告入口位置差异；8 条资料缺唯一原正文。不能以 `_4` 图片宣称 `_5` 新同步控件视觉已验。

`_5` 的一人同步、两人实算、单位切换、草稿及五人上限已在前一源码检查点通过非截图功能回归；本节包级运行不等于新多人页视觉验收。严格原版报告同输入等价、125%/150% DPI、生产账号、断网和干净 Windows 均未测试。源码回退用 `checkpoint/20261008-u7-people-sync-source`，运行回退用 U6 `_2` 整目录。下一步按用户确认的录屏继续核对剩余场景及资源；如需 `_5` 新自动截图，按 impeccable 技能另获明确许可。PR 保持 Draft，不合并、部署或客户发布。

## U7 多人同步交互源码候选（功能已验，运行包与视觉待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `dd17cda03a252c7668753133e1237fe8c4e07ecd` / `checkpoint/20261008-u7-people-source-audit` 出发，预定源码检查点 `checkpoint/20261008-u7-people-sync-source`。Qt 多人页按原归档交互增加同步勾选：初始勾选且表格首行来自上方单人三项扣除；编辑上方数值会更新首行，取消勾选移除首行，重新勾选插入首行，清空人员在勾选时保留首行，至多 5 人，切换单位与场景会保持同步状态。**一人仍不能测算**，添加第二人后继续由未改动的原计算引擎实算。请求字段、税率、公式、授权与保存的完整报告均未改。

Qt 5.9/MinGW 测试程序编译退出 0，[定向功能回归](ui-redesign/logs/u7-158-people-sync-qt-tests.log) 5 Pass、0 Fail，含同步状态、一次一人拒绝、两人实算、单位转换、草稿恢复、满五人保护、54 场景引擎合同和算例。[UI 壳静态检查](ui-redesign/logs/u7-159-people-sync-ui-shell-static.log)通过，[`business_engine` Release `-ffloat-store` 编译](ui-redesign/logs/u7-161-people-sync-business-build.log)退出 0，EXE SHA256 `fb40ba3486ac5c204757f4f6c5a8e321fcbc7eafcdd4d9110a8f13a73ab934e2`。另试通用 `build-readiness.ps1` 时因当前环境 PATH 未包含 Qt/编译器、生成的 `caishui-version.h` 和 `account-endpoint.h` 不在源码根目录而失败，[原输出](ui-redesign/logs/u7-160-people-sync-build-readiness-failed.log)保留；它不能算通过，也不能推翻上述实际编译。此次未执行任何新的自动截图或完整包校验。

最新**已验可运行完整包仍是 U7 `_4`**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`，包内源码 `583c924508e214ec09b5de9f163d6577f26e78f8`，manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`；5518 文件含 149 篇文库、1506 份合同、workers/PPT 等，见下节包级证据。它**不含本次多人同步**；当前源码运行状态为 `pending:checkpoint/20261008-u7-people-sync-source`。源码回退用 `checkpoint/20261008-u7-people-source-audit`，运行回退用 U6 `_2` 整目录。下一步先按新源码独立打包并校验 U7 `_5`；用户明确批准新的 impeccable 自动视觉轮次后，再抓原生 Qt 修正后画面并贴在聊天中。PR 保持 Draft，不作客户分发。

## U7 多人页原版交互核实（文档检查点，运行包不变）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `790d77e2f83d8d9cc97b4197abb9b019eebcf8bc` / `checkpoint/20261008-u7-footer-postfix-package` 出发，本次只更正原版多人交互的证据解释；预定检查点 `checkpoint/20261008-u7-people-source-audit`。最新可测试包仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`，包内源码 `583c924508e214ec09b5de9f163d6577f26e78f8`，manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`；5518 文件、149 篇文库、1506 份合同、workers/PPT 和 `business_engine -ffloat-store` 构建及包级证据沿用下一节。未重新构建或抓取 `_4` 修正后画面。

原录屏 `full-024.png` 的“当前人数：1 人”同时有**选中的同步勾选**，第一行的社保、公积金、专项扣除来自上方单人输入。原归档 `qgzchdrdlg.cpp` SHA256 `859fe49bd0aa53fe81301fed6fe62b8f5a397f95157541969903a80d5e9bb74e` 的 `on_checkBox_sync_clicked` 在勾选时把单人输入插为第一行、人数加一，取消时删第一行、人数减一；三个单人字段的 `textChanged` 会继续同步。`on_pushButton_calc_clicked` 则明确拒绝人数 ≤1。故录屏的一人**未测算态**与至少两人才可测算完全兼容；此前“无法显示一人而保持引擎实算”的判断过强，已在 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md) 和 [缺口](ui-redesign/GAPS.md) 更正。录屏人数可能取自 INI 保存值，不能据该帧推断原程序所有新安装默认人数。Qt 当前仍以两条实际记录起步且无同步控件，功能差异尚未修正。

文档核验仅使用已存原帧、原归档源码、当前 Qt 源码和现有引擎的至少两人校验；它不是新的自动视觉轮次或运行验收。运行回退继续用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-postfix-package`。下一步在用户明确批准 `_4` 新视觉轮次后批量核对修正后画面，再按上述真实交互完成多人同步与一人未测算态，单独构建和回归；PR 保持 Draft，不作客户分发。

## U7 资料字条修正独立完整内部候选 `_4`（包级已验，修正后视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `583c924508e214ec09b5de9f163d6577f26e78f8` / `checkpoint/20261008-u7-footer-visual-fix` 出发，本次只登记独立包与核验实物，文档检查点预定 `checkpoint/20261008-u7-footer-postfix-package`。**最新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_4\START.cmd`。manifest SHA256 `a73533b33693e1dbf1c405326c9385a1e4baf05a19c808b780e30a5566e6e9e4`，EXE SHA256 `d7015d7c5cbc9e89825b9481eb736f486d607bf3d0833658494f4420af499471`。从 U6 已验基线按哈希复制 5518 文件，含 149 篇文库、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 环境；Qt 5.9/MinGW `business_engine` Release 使用 `-ffloat-store`。[打包记录](ui-redesign/logs/u7-155-footer-postfix-package-stage.log)。

本机隔离开发 PATH 的 Windows Qt 子进程通过 5518 文件清单哈希、平台启动自检、同一匿名合成财报的财务/税务 HTML 和 PPTX 四实物生成；[包级日志](ui-redesign/logs/u7-156-footer-postfix-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-footer-postfix-package-result.json)。这是**内部测试候选**。上节六张截图是 `_3` **修正前**画面，`_4` 尚无自动截图；本轮获准视觉轮次已用完，不能把非截图回归称为修正后视觉通过。仍未做原版四报告严格同输入等价、125%/150% DPI、生产账号和干净 Windows。上一节“没有新完整包”是打包前状态，以本节 `_4` 为最新包。旧 `_3`、`_2` 和用户已确认显示 149 篇文库的 U6 `_2` 均未覆盖。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-visual-fix`。下一步若用户允许新的 impeccable 自动视觉轮次，再抓 `_4` 三页修正后画面；其后处理多人默认人数、居间费其它原版差异与税负业务契约缺口。PR 保持 Draft，不作客户分发。

## U7 `_3` 获准截图发现与资料字条修正（源码待独立打包及修正后视觉）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0a27582ff7670fc95c43a36fca020cc1356b56cd` / `checkpoint/20261008-u7-footer-package-candidate` 继续，本源码检查点预定标签 `checkpoint/20261008-u7-footer-visual-fix`。用户批准一轮 `_3` 原生 Qt 批量截图，测试程序覆盖多形式、居间费、股权空态与实算，另查窗口尺寸；[完整日志](ui-redesign/logs/u7-150-footer-approved-visual.log)为 4 Pass、2 Fail、0 Skip。画面见 [U7 对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)：底部标题已出现，但多形式/居间费字号小且集中左侧，居间费两处长行显示省略号；股权新增字条导致 3 像素表单滚动，并触发条件字段与按钮区域断言。截图来自与 `_3` 包**相同源码**的 Qt 测试程序，并非包内 EXE；失败不能宣称视觉通过。

据本轮画面把资料链接横向分配并放大字号，股权底部高度收紧，居间费卡片前四条真实叙述允许换行、缩短行距，不改变引擎计算或完整报告。修正后[Qt 非截图回归](ui-redesign/logs/u7-152-footer-postfix-qt-tests.log) 10 Pass、0 Fail、0 Skip：三页资料顺序/目标、算后标题宽度与位置、股权目标类型切换和实算后所有可见滚动区最大值 0、居间费六卡样本无自动省略号及内部滚动，另含 54 场景合同与计算样例。[静态检查](ui-redesign/logs/u7-153-footer-postfix-static.log)通过；独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `d7015d7c5cbc9e89825b9481eb736f486d607bf3d0833658494f4420af499471`，[构建摘要](ui-redesign/logs/u7-154-footer-postfix-business-build.log)。**修正后没有新的自动截图，也没有新完整包**；本轮批准的截图额度已用完。当前完整 U7 `_3` 内部包仍是上一节旧源码 `201eb8ca00095721b03896c2379ccf8938b64a19`，manifest SHA256 `2bd90f2ab5ed0d75563a1892d9094a41e0384ee650897ed18b79dc6d09b602a5`，不含上述修正。本源码运行状态 `pending:checkpoint/20261008-u7-footer-visual-fix`。下一步先独立制作并核验 `_4`，修正后若需截图须按 impeccable 技能另获许可；多人和税负的业务契约缺口仍在。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-package-candidate`，PR 保持 Draft。

## U7 底部资料入口独立完整内部候选 `_3`（包级已验，修正后视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码 `201eb8ca00095721b03896c2379ccf8938b64a19` / `checkpoint/20261008-u7-footer-articles` 出发，本次只登记独立包与核验实物，文档检查点预定 `checkpoint/20261008-u7-footer-package-candidate`。**新可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_3\START.cmd`。manifest SHA256 `2bd90f2ab5ed0d75563a1892d9094a41e0384ee650897ed18b79dc6d09b602a5`，EXE SHA256 `c1c916133f96ecae620c92a988141ee4ff7bb4f99e84d57b20d91549f9eae3d1`。从 U6 已验包按清单复制，含 5518 文件、149 篇文库、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 运行环境；Qt 5.9/MinGW `business_engine` Release 使用 `-ffloat-store`。[打包记录](ui-redesign/logs/u7-148-footer-package-stage.log)。

本机隔离开发 PATH 的 Windows Qt 子进程通过清单哈希、平台启动自检、同一匿名合成财报的财务/税务 HTML 和 PPTX 四份实物生成；[包级日志](ui-redesign/logs/u7-149-footer-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-footer-package-result.json)。这是**内部测试候选**，尚未从包内 EXE 抓新画面，也未完成原版四报告严格同输入等价、125%/150% DPI、生产账号或干净 Windows 验收。上一节中“新源码未组成新完整包”描述的是打包前的源码检查点；现在以本节 `_3` 为最新包。U7 `_2` 和用户已确认文库 149 篇的 U6 `_2` 均未覆盖。运行回退用 U6 `_2` 整目录，源码回退用 `checkpoint/20261008-u7-footer-articles`。下一步在**取得新的 impeccable 自动视觉轮次许可后**，从 `_3` 对照录屏核验底部字条，再处理多人、长结果、税负缺口；PR 保持 Draft，不合并或客户分发。

## U7 三页底部录屏资料字条（源码及构建已验，独立包待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `12b5205ebee3dd9383e0fb31bad245b635dcb072` / `checkpoint/20261008-u7-sidebar-visual-evidence` 继续，本源码检查点预定标签 `checkpoint/20261008-u7-footer-articles`。对照原录屏补回多形式 4 条、居间费 5 条、股权 3 条底部资料标题，保留测算后的完整报告入口。多形式两条、居间费合同一条、股权一条接到已有真实资料及授权路径；其余标题因原资料正文未确认而显示禁用说明。没有改变公式、税率、授权判断、请求字段或报告正文。

Qt 5.9/MinGW 非截图回归 10 Pass、0 Fail、0 Skip，覆盖三页字条的顺序、可见性、标题宽度、真实 PDF/合同路由、股权表单与整页零滚动，连同 54 场景合同及计算样例；[日志](ui-redesign/logs/u7-145-footer-qt-tests.log)。[UI 壳与业务 Adapter 静态检查](ui-redesign/logs/u7-146-footer-static.log)通过。独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `c1c916133f96ecae620c92a988141ee4ff7bb4f99e84d57b20d91549f9eae3d1`；[构建摘要](ui-redesign/logs/u7-147-footer-business-build.log)。**新源码未自动抓图，未组成和核验新完整包**；刚获准的一轮截图已用于上一检查点 U7 `_2`。运行回退仍使用 U6 `_2` 整目录。当前可运行的完整 U7 内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包内旧源码 `ec7779edd7da0ef1f361e355dec3669668e91730`、manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，**不含本次底部字条**。本源码检查点运行状态为 `pending:checkpoint/20261008-u7-footer-articles`。下一步先以 U6 已验资源做独立 U7 `_3` 包并核验；如需再自动截图，须按 impeccable 技能另获许可。多人默认人数/同步选项、居间费长结果省略、税负原选填字段和逐页文字坐标仍未完成，PR 保持 Draft，不作客户分发。

## U7 左栏修正后获准的原生 Qt 截图（整体逐页复刻仍待继续）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `c1c88053fb7fa76bd5a61d201ad733d2869f6e13` / `checkpoint/20261008-u7-sidebar-package-candidate` 继续，本证据检查点预定标签 `checkpoint/20261008-u7-sidebar-visual-evidence`，应用源码和独立包不变。用户批准一次修正后 Qt 批量截图，运行 `uiLifecycleAndCapture`、`recordingViewportAndResultReveal`、`recordingTaxBurdenDual`、`recordingEquityDrag`、`nativeWindowSizesAndDpi`，7 Pass、0 Fail、0 Skip；54 场景实算，所测可见滚动最大值为 0；Windows Qt 实际 1248×828 / 96 DPI。[日志](ui-redesign/logs/u7-143-sidebar-approved-visual.log)。年薪、多人、多形式和股权四页的左栏标题与次序已在原生 Qt 画面中出现，且均在单页范围内；[四页截图与录屏对照](ui-redesign/U7_LAYOUT_EVIDENCE.md)。截图由与 U7 `_2` **相同源码**的 Qt 测试程序抓取，尚未从包内 EXE 单独抓取。

逐页对照仍发现：多人页录屏默认 1 人并有同步勾选，当前为 2 人且无该勾选；多形式页原版四结果框和底部资料字条与当前高度及“打开完整报告”位置不同；股权页原版结果框下方有三项资料，当前仍是空白。年薪页左栏与结果下方六标题均已出现，三项底部资料因缺来源禁用。**U7 整体视觉和功能尚未验收**；本次批准的自动视觉轮次已用完。新的可测试入口仍为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包内源码 `ec7779edd7da0ef1f361e355dec3669668e91730`，manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`；资源、构建和包级核验见下一节。源码回退用 `checkpoint/20261008-u7-sidebar-package-candidate`，运行回退用 U6 `_2` 整目录。下一步处理有录屏和资料依据的底部入口、长结果与多人交互；若要再次自动截图，须先取得新许可。PR 保持 Draft，不合并或客户分发。

## U7 左栏资料入口独立内部包（本机包级通过，视觉待核）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从源码检查点 `ec7779edd7da0ef1f361e355dec3669668e91730` / `checkpoint/20261008-u7-context-article-rail` 出发，本次仅登记独立包及核验实物，预定文档检查点为 `checkpoint/20261008-u7-sidebar-package-candidate`；应用源码未再改。**新的可测试入口**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_2\START.cmd`，包含年薪、多人、多形式和股权页的场景左栏资料入口。包内源码 `ec7779edd7da0ef1f361e355dec3669668e91730`，manifest SHA256 `69831c2d972b57ebf55462591cc6983bd2a1236494cecb4191393a23c66a7f53`，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`，Qt 5.9/MinGW `business_engine` Release `-ffloat-store`，5518 个清单文件含 149 篇文章、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 环境。从 U6 已验包逐件核对哈希复制资源，并在隔离开发变量的 Windows Qt 子进程中完成平台启动自检及同一合成财报的财务/税务 HTML、PPTX 四实物生成，退出 0；见[打包](ui-redesign/logs/u7-141-sidebar-package-stage.log)、[包级校验](ui-redesign/logs/u7-142-sidebar-package-verify.log)、[结果 JSON](ui-redesign/evidence/u7-sidebar-package-result.json)。

这是**内部测试候选**。左栏新画面还没有修正后的自动 Qt 截图；此前允许的视觉轮次已用完，因此不能宣称四页与录屏逐像素一致。多形式“核定个体户如何计算个税”仍因候选正文不唯一而禁用；其他底部资料目标、多人默认人数、居间费长结果、税负选填字段仍有差异。原版四报告严格同输入等价、125%／150% DPI、生产账号和干净 Windows 尚未验收。旧 U7 `_1` 和用户已确认显示 149 篇文库的 U6 `_2` 均不覆盖；运行回退用 U6 `_2` **整个目录**，源码回退用 `checkpoint/20261008-u7-context-article-rail`。下一步在获准的自动视觉轮次中核对 `_2` 的左栏画面，再继续逐页处理原版入口、结果内容和布局；PR 保持 Draft，不合并、生产部署或客户分发。

## U7 录屏左栏文章入口（源码已验，独立包待重建）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `47e364aa5355c8648ecad81aa57f9abb2c24aaa3` / `checkpoint/20261008-u7-postfix-visual-evidence` 继续；本源码检查点预定标签 `checkpoint/20261008-u7-context-article-rail`。原录屏年薪、多人、多形式和股权页的左栏资料标题随场景改变，当前 Qt 原先只保留了导航，文章区空白。现按录屏四页的标题与顺序恢复场景左栏，接到现有文库 PDF 与授权检查；进入首页或其他模块即隐藏。年薪 8 条、多人 6 条、股权 2 条都有可核实 PDF；多形式 6 条中 5 条有对应正文，“核定个体户如何计算个税”对应多种不同核定方式，无法确认唯一目标，故可见但禁用。未更改税率、公式、授权判断和报告正文。

Qt 5.9 / MinGW 的非截图测试 9 Pass、0 Fail、0 Skip，覆盖链接顺序/ID、实际打开 PDF、长标题不截断、切页隐藏、54 场景合同和计算样例；左栏容器在 1248×828 窗口内为 y=484–794。[Qt 日志](ui-redesign/logs/u7-139-sidebar-qt-tests.log)、[静态回归](ui-redesign/logs/u7-138-sidebar-static.log)。独立 `business_engine` Release `-ffloat-store` 编译退出 0，EXE SHA256 `b593fdf6d6a31d32bcb3965a9c743cfa4764f160c310478329bca55af8c62031`，[构建摘要](ui-redesign/logs/u7-140-sidebar-business-build.log)。**本源码修正尚未自动截图，也未组成新的完整运行包**；此前用户允许的一轮修正后截图已用完，不把非截图位置断言当作视觉验收。

当前仍可测试的完整 U7 内部包为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码仍为 `cd2d8299609931186ab6ab75834232e1fc7e3d65`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`；包含 5518 清单文件、149 篇文章、1506 份合同和 workers/PPT 运行环境。**它不含本次左栏修改。**本源码检查点的运行状态为 `pending:checkpoint/20261008-u7-context-article-rail`；下一步用独立目录制作并验核含本次修改的内部包，再按录屏核对左栏真实 Qt 画面。源码回退用 `checkpoint/20261008-u7-postfix-visual-evidence`，运行回退用 U6 `_2` 整目录。多形式底部资料、居间费长结果、多人默认人数及税负字段仍有明确差异；完整四报告原版等价、125%／150% DPI、生产账号和干净 Windows 未验，PR 保持 Draft。

## U7 年薪修正后原生截图检查点（逐页复刻仍未完成）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `d44e6eb7beeef5bb4d8280c20ee1b151b0c6e8ed` / `checkpoint/20261008-u7-annual-package-candidate` 继续；本文档与证据的预定检查点为 `checkpoint/20261008-u7-postfix-visual-evidence`，不修改应用源码。用户允许修正后再做一轮原生 Qt 截图：一次批量运行覆盖 54 场景实算和年薪等重点页，7 Pass、0 Fail、0 Skip，实际窗口 1248×828 / 96 DPI，所测整页及可见区域滚动最大值为 0。[年薪未测算图](ui-redesign/screenshots/u7-137-annual-postfix-empty-1248.png)、[年薪实算图](ui-redesign/screenshots/u7-137-annual-postfix-result-1248.png)、[本轮日志](ui-redesign/logs/u7-137-postfix-visual-round.log)均来自 `cd2d8299609931186ab6ab75834232e1fc7e3d65` 源码的测试程序，不是包内 EXE 截图。年薪底部六个原名资料入口在原录屏对应结果框下方出现，蓝色实算结果可读；与原视频仍有左侧资料列表缺失及资料目标缺口。多人页默认 2 名真实人员而原视频默认 1 名；居间费长输出会被省略；税负页原版选填字段及底部两篇资料缺少可靠业务映射或资源。其余页不能凭 54 场景零滚动声称逐项复刻完成。详见 [U7 对照](ui-redesign/U7_LAYOUT_EVIDENCE.md) 和 [缺口](ui-redesign/GAPS.md)。本轮允许的自动视觉核验已使用；下一步按原视频和现有引擎契约逐页处理这些已确认差异，并在需要新的自动视觉轮次时另行取得用户许可。

**运行候选未变**：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码 `cd2d8299609931186ab6ab75834232e1fc7e3d65`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`，Qt 5.9 / MinGW Release `business_engine` 的 EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`；5518 清单文件含 149 篇文章、1506 份合同和 workers/PPT 运行环境，包级本机校验记录见下一节。源码回退用 `checkpoint/20261008-u7-annual-package-candidate`，运行回退使用 U6 `_2` **整个目录**。尚未做原版四报告严格同输入等价、125%／150% DPI、生产账号、干净 Windows 测试；PR 保持 Draft，不合并或客户分发。

## U7 年薪录屏资料字条与独立内部测试包（视觉待验）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `4dc88958d3249ee69c0d33b71db63c11333769f1` / `checkpoint/20261008-u7-library-deploy-guard` 继续，本提交预定标签 `checkpoint/20261008-u7-annual-recording-links`。经用户允许的一轮批量 Qt 截图覆盖 54 个实算场景与重点空态，1248×828、96 DPI 下五项测试合计 7 Pass，所测页面滚动断言为 0。与录屏 `full-008.png` 对照，年薪页结果下方六个资料标题缺失；现按原顺序恢复，签订劳动合同进入包内合同类别，两篇同名个税文章打开真实 PDF，另三项因资料包无对应正文而保持可见但不可打开。Qt 资料入口/坐标、54 场景合同、计算样例、展示契约和股权稀疏席位测试 7 Pass；静态回归通过。原始截图是修正前，修正后尚未获新自动视觉轮次，不能宣称年薪最终视觉验收；见 [U7 本轮证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权判断和字段语义未改。

独立 U7 内部测试包为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_1\START.cmd`，包内源码 `cd2d8299609931186ab6ab75834232e1fc7e3d65` / `checkpoint/20261008-u7-annual-recording-links`，manifest SHA256 `a878b9920bedb1d6b015ccb541bc1c26aef5599edfaf6cca9c459045b06a1749`，EXE SHA256 `606ebd436dd48cf871dbb370e242b245a0be84b827a48a4f606401af675d93d0`。从 U6 已验资源逐件验哈希复制 5518 文件，包含 149 篇文章、1506 份合同、Excel/PDF workers、PDFium、Qt 和原 PPT 运行环境。包级 Windows Qt 自检与同一合成财报的财务／税务 HTML、PPTX 四实物生成均退出 0；见[打包记录](ui-redesign/logs/u7-135-package-stage.log)、[包级校验](ui-redesign/logs/u7-136-package-verify.log)。这是**内部可运行测试候选**，修正后未再抓原生截图，也未做原版报告严格等价、125%／150% DPI、生产账号或干净 Windows 验收；U7 尚未完成视觉验收。包级自检在程序目录生成一个不在 manifest 的日志文件，不影响 5518 个清单文件的哈希；自动审批拒绝清理该日志，文件保留。

本段包级登记为单独的文档检查点，预定标签 `checkpoint/20261008-u7-annual-package-candidate`，起点源码提交 `cd2d8299609931186ab6ab75834232e1fc7e3d65`；程序仍由该源码构建，运行回退用 U6 `_2` 整目录。下一步先取得修正后原生画面的视觉核验许可，再处理剩余录屏差异。

旧 U7 进程曾占用原开发部署目录的 `qgif.dll`，因此未覆盖该目录，也未关闭用户打开的 U7/U6 窗口。**此前已验并由用户确认文库 149 篇的 U6 包仍是** `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。本次源码回退到 `checkpoint/20261008-u7-library-deploy-guard`，运行回退用 U6 整目录。下一步在获准的后续视觉轮次核对 U7 年薪修正后画面，再逐页处理录屏资料目标、专属控件和差异；PR 保持 Draft，不合并或客户分发。

## U7 业务部署文库防漏校验（源码候选，待逐页确认）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `af0d4b4519fba0a9fd0095fa67464e3f06747d25` / `checkpoint/20261008-u7-equity-sparse-slots` 继续，本提交预定标签 `checkpoint/20261008-u7-library-deploy-guard`。此前 U7 测试构建不带 `library` 却能生成可启动的业务部署目录，用户进入文库后看到空态。现在 `scripts/build-ui-shell.ps1 -EnableBusinessEngine -Deploy` 要求 `-LibraryPath` 或 `SYY_LIBRARY_PATH` 指向含 `index.json` 的资料目录；缺省时在编译和替换部署目录前失败。只编译源码、普通 UI 壳部署不受此限制。实测缺省拦截、两种资料路径通过该预检及 UI 壳静态回归，见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

已验完整运行包仍为 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，本轮复核 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`、149 篇文章和 1506 份合同不变；用户已确认 U6 窗口显示 149 篇。U7 内部测试候选仍是上一检查点的 `caishui-ui-shell-u7-next.exe`，SHA256 `2ebf6197ccde6efa91ee98ee90ad5e360130b73a8e87f3c2eeb22f8d9959e3ad`，本轮未重建或替换它。源码回退用 `checkpoint/20261008-u7-equity-sparse-slots`，运行回退用 U6 整目录。原 `qgqsjdlg.cpp` 可核验三个说明按钮回调，但未在给定源码、桌面执行包和 U6 包中找到对应股权动画媒体与所引 `qgqsmxdlg`/`qdhdlg` 文件；按用户要求跳过缺资源的动画实现。下一步继续逐页核对录屏原文字、按钮和资料目标，补全后才可打新的 U7 验收包；本检查点不代表新的完整包或客户发布。

## U7 股权任意席位与文库测试入口修复（源码候选，待逐页确认）

2026-10-08，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `52e354cee8058dfcd278e107fa1774b18e478144` / `checkpoint/20260924-qt-equity-ci-guard` 继续，本提交预定标签 `checkpoint/20261008-u7-equity-sparse-slots`。股权页现可把四类股东卡片放入十个席位中的任意空位、在空位间移动；已占位置拒绝移动碰撞。隐藏股东表按席位顺序生成请求和预览；切换场景后恢复占用位置。请求另传可见席位号给既有报告入口，稀疏席位的报告编号与画布一致；未带席位号的旧请求仍按原顺序编号。没有改税率、公式、授权或历史报告分析函数。Qt 交互、54 场景合同、269 组历史报告和 3564 组原函数对照的证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

用户反馈“U6 文库为空”后检查到当时正在运行的是 `build/business-engine/deploy/release/caishui-ui-shell.exe`（U7 测试构建），该目录因上次部署未传 `-LibraryPath` 而无 `library`；Qt 文库测试复现为 0 条。已从下述 U6 完整包复制资料到 U7 测试构建，149 篇文章、1506 份合同及 2962 个源文件/图片哈希核对通过；旧进程须重启才能重新加载目录。U6 完整包的 `program/library/index.json` 和 1655 个条目一直存在、清单与 EXE 哈希未变。用户已在实际 U6 窗口确认“显示 149 篇，已恢复”。U7 测试构建即使补齐资料，仍不等于完整验收包。

已验完整运行包仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。运行回退用 U6 整目录，源码回退用 `checkpoint/20260924-qt-equity-ci-guard`。桌面 `codex-spec.html` 与 `phase1-report.html` 是 2026-09-23 的旧阶段设想：其中 P6 结果渐显及 P3 基础拖放在当前 U7 源码已有实现；原 `qgqsjdlg.cpp` 现已找到，其单个“开始评估”入口调用现有历史股权报告函数，所谓“五种分析模式”不是五个可选择按钮。P2 缺动画/正文、P4 缺课程资源、P5 缺问卷契约，不能按文档旧状态宣称全部可实施。下一步继续核对股权嵌套图及三个动画按钮的原始资源，并逐页检查其余文字、按钮、文章目标；未获完整包与逐页确认前 PR 保持 Draft，不合并、生产部署或客户分发。

## U7 股权页 CI 静态词误报修正（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `6d804db4c4895633c9e3631c0eea1206b960725e` / `checkpoint/20260924-qt-equity-drag-board` 继续，本提交预定标签 `checkpoint/20260924-qt-equity-ci-guard`。股权页新增的悬停提示包含“切换企业”连续字样，被 `tests/ui-shell-regression.ps1` 判作企业管理工作台概念；实际控件仅切换本次股权评估的企业形式。悬停提示改为同义且更明确的“双击在有限公司与合伙企业之间切换”，界面、字段、计算和报告行为均不变。静态回归与上一个检查点的完整 Qt 回归/构建证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；本提交未重新打包。源码回退用 `checkpoint/20260924-qt-equity-drag-board`，运行回退用 U6 整目录。下一步仍需核对原文章目标与其他场景逐页位置、功能；Draft PR 不合并、部署或客户分发。

## U7 股权架构原版拖放席位（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `39adb0b7312d351ccd980557a4d880c3e3652a3c` / `checkpoint/20260924-qt-tax-burden-dual-panel` 继续，本提交预定标签 `checkpoint/20260924-qt-equity-drag-board`。对照原录屏 1:24 空态与 1:28 已放股东画面，恢复四张原程序内嵌的股东身份图、十个白线输入席位及连接线、居中双击切换的企业形式卡片、相同位置的“开始评估”“重置”按钮及下方蓝线结果；Qt 拖放、双击比例编辑、右键或拖出方框删除、真实引擎评估和独立 HTML 报告已接通。结果文字渐显，1248×828 首屏零可见滚动；31 项算税/Qt 回归、UI 壳和 `business_engine` Release 构建通过。截图、日志和逐项差异见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义及保存的 HTML 未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。本检查点仅为源码及 Qt 测试程序截图，并非新完整运行包。源码回退用 `checkpoint/20260924-qt-tax-burden-dual-panel`，运行回退用 U6 整目录。股权页仍缺任意空位拖放和可核实的底部说明文章目标；其他场景尚未全部逐页对齐。下一步核对原文章资源与余下各场景文字、按钮位置，在完整包和逐页确认前 PR 保持 Draft，不合并、部署或客户分发。

## U7 税负率双场景同屏（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `33ff2d314e4c8b46f3f2d4685fb428d8902ddaf6` / `checkpoint/20260924-qt-property-sale-recording-geometry` 继续，本提交预定标签 `checkpoint/20260924-qt-tax-burden-dual-panel`。原录屏的两种税负倒算已同屏显示：白线框可编辑、蓝线框只读；各自调用现有 `vat-sales` / `vat-credit` 引擎、独立测算和清空、结果渐显，完整报告各自另开。结果框 x=321；正向入口第一框上沿 y=423、第二框 y=693，与录屏主要坐标吻合。54 场景零可见滚动，30 项算税/Qt 回归和 UI 壳、`business_engine` release 构建通过；证据见 [U7 记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。引擎公式、税率、授权、字段语义、原 HTML 保存未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。此检查点是源码及测试程序 Qt 图，并非新完整包。源码回退用 `checkpoint/20260924-qt-property-sale-recording-geometry`，运行回退用 U6 整目录。录屏第一场景另有“可选进项不含税金额”字段，现有引擎合同只有进项税额；为遵守不改公式/字段语义，本轮未造新计算字段。下一步继续逐页核对股权设计拖拽、说明链接和标题文字位置；PR 保持 Draft，不合并、部署或客户分发。

## U7 个人卖房录屏坐标（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `8b980ec457b6ed08751ed85b6433a545d6e55860` / `checkpoint/20260924-qt-people-visible-five-rows` 继续，本提交预定标签 `checkpoint/20260924-qt-property-sale-recording-geometry`。按原视频修正个人卖房页的标题/字段区、测算与清空按钮、蓝线结果框：按钮左上 `(521,378)` 和 `(758,378)`、结果上沿 `430`，与录屏对应测量一致；结果左右边框也回到约 x=212/1199。保留原 Qt 可编辑字段和补充条件，实算蓝框使用原引擎输出，完整报告另开。54 场景零可见滚动及 29 项算税/Qt 回归、UI 壳和 `business_engine` release 构建见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义及保存 HTML 未改。

已验完整运行包仍是 U6 `_2`：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`、包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；此检查点是源码和测试程序 Qt 图，不是新完整包。源码回退用 `checkpoint/20260924-qt-people-visible-five-rows`，运行回退用 U6 整目录。下一步按完整录屏继续处理税负双场景、股权拖拽和各页原说明链接、文字与交互；PR 保持 Draft，不合并/部署/客户分发。

## U7 多人收入五行与汇总（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0e58557eff5bf0cb7abf25ec0e61a9bf74cad61c` / `checkpoint/20260924-qt-multi-source-single-panel` 继续，本提交预定标签 `checkpoint/20260924-qt-people-visible-five-rows`。按录屏在多人收入表中显示 1–5 行和底部汇总：前两行仍是现有实际参与计算的人，后续空行仅作可双击新增的输入位置，不进入请求；原引擎计算的每人输出与合计逐步显示在浅蓝只读列。Qt 表格与录屏均在约 y=485–715 区间，首屏无滚动。29 项算税/Qt 回归与 UI 壳、`business_engine` release 构建通过；原生空态/实算图和日志见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。引擎公式、税率、授权、字段语义和保存 HTML 未改。

已验完整运行包仍是 U6 `_2`，入口 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；本轮只是源码构建，不是新完整包。源码回退到 `checkpoint/20260924-qt-multi-source-single-panel`，运行回退用 U6 整目录。下一步核对个人卖房按钮/结果位置与其余录屏专属场景文字、链接和交互；PR 保持 Draft，不合并/部署/客户分发。

## U7 多地收入单页输入与结果（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 与 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `0b41d050aee049fb380f8b01b37de2a1e3bdf10f` / `checkpoint/20260924-qt-recording-input-output-parity` 继续；本提交预定标签 `checkpoint/20260924-qt-multi-source-single-panel`。按原录屏把“多地领收入”的白框输入、测算/清空按钮、蓝框结果连续放在同一面板：按钮横坐标为 `(467,830)`，录屏约 `(467,831)`；结果上沿 `484`，录屏约 `476`。自定义最低工资分支显示附加字段时，自动压缩结果框以维持 1248×828 无滚动；计算结果来自原引擎并渐显，完整报告从独立本地 HTML 打开。修复连续场景切换时移动布局导致的崩溃。29 项算税/Qt 回归通过，54 场景的可见滚动最大值为 0；Qt UI 壳与 `business_engine` release 构建通过。实图、日志及仍存在的录屏差异见 [U7 本轮证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。公式、税率、授权、字段语义、保存的 HTML 未改。

**完整运行包仍为 U6 `_2`，本轮没有重新打包**：入口 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，实际 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内源码 `074b117969d80b6091c74a8ed62ac4d90838ba6f`。源码回退用 `checkpoint/20260924-qt-recording-input-output-parity`，运行回退用 U6 整目录。下一步先按录屏补齐多人页空态五行与汇总、个人卖房按钮位置，再核对剩余专属结构和链接；PR 保持 Draft，未获逐页验收前不合并/部署/客户分发。

## U7 录屏输入、结果与页签排版（源码候选，待逐页确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 和 [Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94)。从 `7dc3586e130ed4da4059f68868bd79db401d2110` / `checkpoint/20260924-qt-income-forms-quadrants` 继续；本提交预定标签 `checkpoint/20260924-qt-recording-input-output-parity`。按用户指定录屏保留工资页 11 个原名页签并去掉可见的多余尾项；原引擎额外三场景可经页签右键访问，打开后仍维持 11 个页签。年薪、多人、多地、多形式、居间费和个人卖房等可见页把共同输入、模式输入、按钮与独立结果框放回录屏对应区域。多人页恢复同表 10 列输入/真实结果，标题和按钮位置贴近录屏。白边输入保持可编辑，蓝边结果只展示原引擎真实输出，计算后约 0.8 秒逐步显现；完整 HTML 报告经默认浏览器另开，字节未改。记录表分页及精简结果使 54 场景在 1248×828 下的整页、表单、可见表格和结果区横纵滚动最大值为 0。Qt 原生空态、计算态、补充条件截图、构建和回归证据见 [U7 本次记录](ui-redesign/U7_LAYOUT_EVIDENCE.md)。

**运行包仍未更新**：已验完整内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`，149 篇文库、1506 项合同及原 workers/PPT 环境未变。本检查点是源码和 Qt 测试画面，不是新的完整交付包；报告四格式等价、生产账号和 125%/150% DPI 未重验。源码回退到 `checkpoint/20260924-qt-income-forms-quadrants`；运行回退使用 U6 整目录。下一步按录屏继续补齐多人表空态固定行/汇总行、多地及个人卖房按钮与结果坐标，再逐页核对其余专属场景；用户逐页确认前 PR 保持 Draft，不合并、部署或客户分发。

## U7 续做：收入形式四象限（源码候选，待逐页视觉确认）

2026-09-24，仍关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。从 U7 首个源码检查点 `fd66abc50bc790f57947442b8a66d3a575139717` / `checkpoint/20260924-qt-recording-layout-results` 继续；本提交预定标签 `checkpoint/20260924-qt-income-forms-quadrants`。恢复 `income-forms` 录屏的上方共同条件与四象限结构，各区域显示原引擎对应的真实计算说明，字段和导出 HTML 未改。Qt 空态/实算截图、54 场景零整页/表单滚动、算税回归及最终源码构建见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。仍是源码候选，U6 完整运行包、manifest 和 149/1506 资料基线均未变；详细包身份见下一节。源码回退到 U7 首个标签，完整运行回退仍使用 U6 整目录。下一步请用户核对原生截图，再按录屏继续处理税负双场景、原股权拖拽及其他逐页视觉差异；Draft PR 不合并/部署/客户分发。

## U7 录屏尺寸、首屏布局与结果动效（源码候选，待用户确认）

2026-09-24，关联 [Issue #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。分支 `feat/qt-recording-layout-results-20260924` 从 U6 `0c2fb3e2b49fa63ae1ef416bc5fa9b3441b6586d` / `checkpoint/20260924-ui-redesign-u6-internal-acceptance` 出发；本次预定标签 `checkpoint/20260924-qt-recording-layout-results`。Windows Qt 主窗口初始及最小尺寸 1248×828，54 个真实算税场景的原引擎计算、Qt 保存、整页和表单零滚动断言均通过；年薪、居间费六卡、逐月工资和股权席位等页面的真实 Qt 截图、蓝底文字与约 0.8 秒展示动效见 [U7 证据](ui-redesign/U7_LAYOUT_EVIDENCE.md)。UI 壳和 `business_engine` release 编译退出 0；算税/Qt 29 Pass、0 Fail、0 Skip。引擎公式、税率、授权、字段语义和保存的业务 HTML 未改。

**运行包未更新**：当前可验的完整内部候选仍是 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，实际 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，包内 `sourceCommit=074b117969d80b6091c74a8ed62ac4d90838ba6f`；本次改动仅存在于新源码构建和 Qt 测试画面，不能把 U6 包当成本次新画面。资料基线仍是该包的 149 篇文库、1506 项合同及原 workers/PPT 环境。源码回退至上述 U6 标签；运行回退使用 U6 **整个目录**。下一步先让用户在聊天中检查 U7 原生截图，再按录屏逐页标出剩余专属编组、插图和交互差异；PR 保持 Draft，不合并、部署或客户分发。125%／150% DPI、四报告严格同输入等价与 U6 的未完成项继续待验。

核对日期：2026-09-24。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。按[检查点流程](agents/issue-tracker.md#commit-checkpoints-and-next-session-hints)核对远端与实物；全部版本限内部开发。

## U6 内部候选包与逐项验收检查点（部分完成，待用户确认）

关联 [Issue #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47)，依赖 [U5 Draft PR #92](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/92)。起点 `074b117969d80b6091c74a8ed62ac4d90838ba6f` / `checkpoint/20260924-ui-redesign-u5-resource-help`；预定标签 `checkpoint/20260924-ui-redesign-u6-internal-acceptance`。应用源码仍是 U5 SHA，本提交只加入内部候选整理脚本、Qt 尺寸/DPI 回归、实际截图和验收文档，不修改公式、税率、授权或报告正文。用 Qt 5.9.0 / MinGW 5.3 i686 `release business_engine -ffloat-store` 重建 EXE，并与已验 `_2` 完整包的 5517 个其他 manifest 文件组合为独立内部候选；Windows 包级脚本在开发候选和中文路径测试副本各自核验 5518 哈希、Qt 平台、149 文库/1506 合同和匿名财务/税务 HTML/PPTX 四份实物，退出 0。最终给用户的无运行日志副本在 `C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`，manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，EXE SHA256 `a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6`；它从已验同 manifest 的测试副本逐文件哈希复制，未在最终路径再启动以保持无日志。运行/复现见 [RUNBOOK](ui-redesign/RUNBOOK.md)。

U6 Qt 算税/界面 28 Pass、0 Fail、0 Skip，分析请求状态、匿名双表、票据实物回归退出 0；当前 Windows 屏幕 2560×1440 / Qt 96 DPI（100%），真实 Qt 主窗口 1248×828、1366×768、1920×1080 截图已核对。执行包 A01–F08 共 55 项：44 Pass、0 Fail、8 Blocked、2 NotApplicable、1 NotRun，详见 [FINAL_REPORT](ui-redesign/FINAL_REPORT.md) 与 [验收矩阵](ui-redesign/U6_ACCEPTANCE.md)。财务 PDF 正例、报告严格同输入/跨格式等价、生产账号、正文全文索引、三份原版动画及说明、全部长内容/键盘巡检和 125%/150% 系统缩放等仍待补齐；U3 逐页录屏与 U4 三票据接口缺口仍开放。此候选仅限内部，不是干净 Windows/客户发布版本。旧 `_2` 完整包原样保留：入口 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2\START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。U6 源码回退到 `checkpoint/20260924-ui-redesign-u5-resource-help`，运行回退使用旧 `_2` **整个目录**及其 START.cmd。下一步请用户核对真实 Qt 截图和 8 阻塞项，补来源/接口与环境并重验 U0–U6；在可用版本验收前不启动 U7、不合并/部署/客户分发。

## U5 资料与原版说明检查点（源码候选，缺资源明确）

关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)，依赖 [U4 Draft PR #91](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/91)。起点 `9fd99b27f3deb912afa25f445f1735be90e4780c` / `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`，预定标签 `checkpoint/20260924-ui-redesign-u5-resource-help`。文库和合同沿用既有 `LibraryCatalog`，界面明确“标题与分类”搜索、系统默认程序预览、真实文件副本与无权限/缺文件状态；没有正文全文索引不宣称全文搜索。课程缺素材与播放器均明示；普通壳“我的”明示缺账号服务，专用账号版继续使用原 `AccountWidget` 与授权，不产生假账号信息。五个原版说明入口按实际源码接入：两处有 16/11 条原文，三处只有缺失动画引用，窗口给出缺资源状态；十个其他弹窗只登记。原文/哈希、入口和未实现能力见 [U5 台账](ui-redesign/U5_LEDGER.md)。计算、税率、授权逻辑、字段语义和报告正文未改。

Qt 5.9 release UI 壳、业务源码及账号本地演练版编译退出 0；已验 `_2` 资料目录下资料测试 16 Pass、0 Fail、0 Skip，算税/Qt 27 Pass、0 Fail、0 Skip，原版说明搜索/关闭与 54 场景保持回归。实际命令、日志及原生 Qt 截图见 [实测记录](ui-redesign/TEST_RESULTS.md)。本分支仍不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，包内源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，149 篇文库、1506 项合同、Excel/PDF workers/PDFium 与原 PPT 环境不变。源码回退到 `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`；完整包回退按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步另建 U6 Issue，按执行包 ACCEPTANCE 逐项记录真实 Pass/Fail/Blocked/NotApplicable/NotRun；U3 逐页视觉、U4 缺接口和 U5 缺资源仍保持 Draft，U7 等 U0–U6 可用验收后再定。

## U4 财税体检与票据能力检查点（源码候选，缺接口明确）

关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)，依赖 [U3 Draft PR #90](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/90)。起点 `2611918a47bb21cfce348f8e49e74e072ca12c3b` / `checkpoint/20260924-ui-redesign-u3-layout-drafts`，预定标签 `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`。财税体检按导入—核对—分析—报告显示四阶段，现有参数、异步请求及报告选择不变；票据处理在 B 蓝白 Qt 页面保留四个录屏页签，只有真实进销项 Excel 分析可操作，其余三个页签说明当前缺失的 PDF/OFD 批量处理、电票开具和工资条接口。进销项文件表只显示所选文件真值；无实际 HTML 输出时保持错误状态和可重试操作。解析器、业务规则、税率、评分、授权与报告正文未改。具体能力见 [U4 台账](ui-redesign/U4_LEDGER.md)。

Qt 5.9 release UI 壳及业务源码构建退出 0；匿名双财务报表经 Calamine 生成财务/税务 HTML/PPTX 四份实物，跨期间输入被拒绝；匿名进销项 XLSX 经现有 worker 生成 HTML/PPTX，缺表头、冲突、损坏/缺文件及不可写输出被拒绝；Qt 状态回归通过，主窗口/算税回归 26 Pass、0 Fail、0 Skip 并捕获财税与票据全窗口图。命令、日志、截图和未验项见 [U4 实测记录](ui-redesign/TEST_RESULTS.md)。本分支不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，含 149 篇文库、1506 项合同、Excel/PDF workers 和原 PPT 环境。源码回退到 `checkpoint/20260924-ui-redesign-u3-layout-drafts`；完整包回退按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步在单独 Issue 进入 U5，核对文库/合同/课程/账号与说明来源；U3 逐页视觉和 U4 缺接口仍在 Draft，不随阶段推进自动标记完成。

## U3 场景展示与会话草稿检查点（源码候选，逐页视觉待验）

关联 [Issue #44](https://github.com/jmgim6276-arch/caishui-suiyue/issues/44)，依赖 [U2 Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `3feeef2ef2232536e14375dcb5b446f5bb2be749` / `checkpoint/20260924-ui-redesign-u2-result-state` 出发，预定标签 `checkpoint/20260924-ui-redesign-u3-layout-drafts`。用户 2026-09-24 明确授权开始 U3 及后续阶段；本检查点在真实 Qt 工作区为 54 场景统一 B 蓝白显示、紧凑行式参数、输入下方的独立结果框及空／错／失效提示，并让字段、金额单位、记录表及股东表在场景切换后按真值恢复。`equity-structure` 的股东表与只读预览共用一份状态；引擎公式、税率、授权和保存的业务 HTML 未改。原始录屏是视觉参照，但通用页尚未逐页验收，居间费六结果框与独立股权对话框仍有差异；逐场景状态见 [U3 台账](ui-redesign/U3_LEDGER.md) 与 [缺口](ui-redesign/GAPS.md)。

Qt 5.9 release UI 壳和业务版源码构建实际退出 0；设置已验 `_2` 包 library 与 Excel worker 的完整算税测试 26 Pass、0 Fail、0 Skip，剪贴板断言因本机桌面会话不可用而显式跳过。命令、日志和真实 Qt 截图见 [U3 实测记录](ui-redesign/TEST_RESULTS.md)。本分支仍不是已验完整业务包；当前完整包继续是 `C:\Users\10255\Documents\财税分析工具验收\启动画面与窗口图标_20260923_完整业务版_2`，入口 `START.cmd`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，资源含 149 篇文库、1506 项合同、Excel/PDF workers 与原 PPT 环境。源码回退到 `checkpoint/20260924-ui-redesign-u2-result-state`；完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步先核对 U3 的独立股权对话框与录屏差异，再为 U4 建立 Issue 并继续财税体检与票据工作区；U3 逐页视觉未完成须保持 Draft。

## U2 结果空状态检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `e2a81221dda3565638333898d97d6a6671d74700` / `checkpoint/20260924-ui-redesign-u2-brand-blue` 继续；预定标签 `checkpoint/20260924-ui-redesign-u2-result-state`。按用户最新反馈，两处 U2 样板未测算、清空、参数失效和错误时显示白底浅蓝边框提示，实际成功结果才显示带边框的 `#103D6B` 深蓝计算明细；年薪页的空状态与成功态结果位置保持一致。`SmartTaxEngine`、公式、税率、授权、字段语义及导出 HTML 未变。Qt 5.9 release UI 壳和业务源码构建退出 0；完整算税回归 23 Pass、0 Fail、2 Skip，真实 Qt 截图与日志见 [U2 实测记录](ui-redesign/TEST_RESULTS.md)。两个 Skip 为未配置资料目录与 Excel worker 的专项测试；当前 Windows 桌面会话剪贴板不可用，复制断言显式跳过，历史通过记录仍在。此源码候选不是已验完整业务包；该包仍是 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。源码回退到 `checkpoint/20260924-ui-redesign-u2-brand-blue`，完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户在聊天中核对两页空状态与实际计算截图；确认前保持 Draft，不进入 U3。

## U2「稳重品牌蓝」配色检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 `4e117720caaa0175d8b5670289c4e5d6ded9e789` / `checkpoint/20260924-ui-redesign-u2-original-recording` 继续；用户在 2026-09-24 从三套色板中选择 B「稳重品牌蓝」，并明确原有元素、状态和功能只换颜色、不移除。预定标签 `checkpoint/20260924-ui-redesign-u2-brand-blue`。录屏继续约束首页 24 卡顺序和两个样板的结构／字段；顶栏 `#164B82`、工作区 `#EDF4FB`、选中态 `#DDEBFA`、主按钮 `#1768B3`、结果区 `#103D6B`。卡片原图案保留，Qt 绘制裁掉旧深灰边缘，悬停和键盘焦点改蓝；原结果计算过程只在 Qt 预览换色，`SmartTaxEngine` 及保存的 HTML 原文不变。真实 Qt 截图、构建和回归见 [U2 实测记录](ui-redesign/TEST_RESULTS.md)。Qt 5.9 release UI 壳及业务源码部署构建退出 0，算税回归 23 Pass、0 Fail、2 Skip；本机剪贴板仍不可用，显式跳过本轮复制断言，历史 `replica-full-smart-tax-test.log` 已通过该断言。本候选不是已验完整业务包；该包仍为 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`，manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。源码回退到 `checkpoint/20260924-ui-redesign-u2-original-recording`，完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接在聊天中核对首页和两样板空白／计算截图；确认前 PR 保持 Draft，不进入 U3。

## U2 原始录屏唯一视觉基准检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。本次从 `b06eb292d6335d3961ae18e788302f01ef23130e` / `checkpoint/20260923-ui-redesign-u2-visual-replica` 继续；用户在 2026-09-24 确认 4 分 41 秒原录屏为唯一视觉基准。预定标签 `checkpoint/20260924-ui-redesign-u2-original-recording`。Qt 首页采用原程序卡片图，两个样板补正工作区边界与年薪内框／页签；引擎公式、税率、授权和字段语义未改。Qt 5.9 release UI 壳部署构建及业务源码增量编译通过，算税回归 23 Pass、0 Fail、2 Skip；本机剪贴板当前不可用，本轮显式跳过复制断言，前一检查点已通过该断言。原画面与当前 Qt 截图、构建／回归日志见 [U2 记录](ui-redesign/TEST_RESULTS.md)；剩余可见差异见 [缺口](ui-redesign/GAPS.md)。当前已验完整业务包仍是下文 `_2`：源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`、manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，本候选不是该运行包；回退源码到 `checkpoint/20260923-ui-redesign-u2-visual-replica`，完整包仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接核对聊天内首页及两张样板的空白／计算截图，确认或指出 U2 可见差异；确认前保持 Draft，不进入 U3。

## U2 录屏视觉纠偏检查点（待用户验收）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 U2 `1204560e900e756799f50217b5fcb975f29e2fc8` / `checkpoint/20260923-ui-redesign-u2` 出发，按用户最新要求使用原始录屏而非执行包浅色稿作为可见界面参照。本次检查点标签 `checkpoint/20260923-ui-redesign-u2-visual-replica`：Qt 首页为 24 张原序卡片，两个样板显示录屏中的初始字段状态与结果布局；`SmartTaxEngine`、税率、授权及字段含义未改。Qt 5.9 release UI 壳和业务版源码实际编译部署成功；完整算税回归 23 Pass、0 Fail、2 Skip，两个 Skip 为无显式资料/Excel worker 环境的专项测试。真 Qt `MainWindow::grab()` 截图、计算哈希对照和日志见 [U2 纠偏验收](ui-redesign/TEST_RESULTS.md)；本轮没有重新验证四种财税报告、生产账号或完整包。当前已验完整业务运行包仍是下文 `_2`，源码 `a9c58625d78dbdd47d92f61505bf9f3fe60418d3`、manifest SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`，本候选不是该运行包。源码回退到 `checkpoint/20260923-ui-redesign-u2`；完整包回退仍按 `checkpoint/20260923-startup-splash-icon-delivery`。下一步请用户直接在聊天中核对三张主画面及两张计算画面，确认 U2 后再定 U3，不自动迁移其他场景。

## UI 重设计 U2 源码检查点（待提交标签，等待视觉确认）

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。从 U1 `226e040ae9029cfd1c0cce78b99cb3fa44a986b3` / `checkpoint/20260923-ui-redesign-u1` 出发，只完成 `invoice-uplift`、`annual-planning` 两个 Qt 样板。预定标签 `checkpoint/20260923-ui-redesign-u2`；release UI 壳、业务版源码和账号版本地演练配置均实际编译成功，Qt 算税回归 23 Pass、0 Fail、2 Skip。完整 HTML 输出与原引擎哈希对照，真实 Qt 截图在 `docs/ui-redesign/screenshots/`，验收记录在 `docs/ui-redesign/TEST_RESULTS.md`。当前完整业务运行包仍是下文 `_2` / `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3`；本分支业务构建尚未做整包四报告和账号运行验收。U2 源码回退到 U1 标签；整体回退到 `checkpoint/20260923-startup-splash-icon-delivery`。下一步等待用户确认样板视觉方向，不自动进入 U3。

## UI 重设计 U1 检查点

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42) 与 [Draft PR #89](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/89)。本次 U1 从 `ed2d73a4b13bd7c6367058f96fe3125d9341e0a5` / `checkpoint/20260923-ui-redesign-u0` 出发，提交 `226e040ae9029cfd1c0cce78b99cb3fa44a986b3` / `checkpoint/20260923-ui-redesign-u1`，新增 Qt 主框架的七项导航语义和 24 场景分组首页。UI 壳实际 release 部署构建与算税回归已通过；完整业务包继续使用下文 `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3`。回退 U1 使用 U0 标签，整体回退使用 `checkpoint/20260923-startup-splash-icon-delivery`。

## UI 重设计 U0 源码检查点

关联 [Issue #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42)。本轮开发工作树分支 `feat/qt-ui-redesign-u0-u2-20260923` 以 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff` / `checkpoint/20260923-startup-splash-icon-delivery` 为起点。U0 提交 `ed2d73a4b13bd7c6367058f96fe3125d9341e0a5`，检查点 `checkpoint/20260923-ui-redesign-u0`：只记录真实 Qt 基线、测试导航定位修正、54 场景清单与原版截图，不改变应用运行源码。运行包继续是下文 `verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3` 对应的完整业务版 `_2`，清单 SHA256 仍为 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f`。整体回退参考 `checkpoint/20260923-startup-splash-icon-delivery`；当前普通 UI 壳构建不是该完整运行包。

## 固定身份

| 对象 | 身份与用途 |
| --- | --- |
| 本次交付记录检查点 | checkpoint/20260923-startup-splash-icon-delivery；分支 feat/startup-splash-icon-20260923；本提交只登记运行包 |
| 已验证应用源码 | a9c58625d78dbdd47d92f61505bf9f3fe60418d3；checkpoint/20260923-startup-dialog-lazy |
| 本次运行状态 | verified:a9c58625d78dbdd47d92f61505bf9f3fe60418d3；完整依赖、原生启动与四种报告已验 |
| 功能起点／整体回退 | 4f1fd048f98b0572f716d6d897e14590ffdb9afe；checkpoint/20260923-equity-dialog-delivery |
| PR 依赖／目标分支 | feat/equity-transfer-dialog-20260923；依赖 [PR #86](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/86) 及前序 PR |
| 完整包／资源基线 | 用户文档目录 财税分析工具验收/股权转让对话框_20260923_完整业务版；基线应用 f55ce769cd5160af3536435b01016ce524d15ca2 |
| 基线 manifest.json SHA256 | 7ed487409cdf20bd0e656779afd734aeff48f6e969293fa34700e57aae1e5987；5518 个程序文件 |
| 当前完整运行包 | 用户文档目录 财税分析工具验收/启动画面与窗口图标_20260923_完整业务版_2；入口 START.cmd；包内标记 STARTUP-20260923-02 |
| 当前 manifest.json SHA256 | 90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f；sourceCommit 为上述应用源码，5518 文件 |
| 当前 EXE SHA256 | 1db920b2fc9bfeba6124a420e70f5b521911184741be7d5c2a007b3c962c78bc |
| 编译配置 | Qt 5.9.0、MinGW GCC 5.3.0 i686、release business_engine、-ffloat-store、raster-widgets |

源码 PR 远端为 jmgim6276-arch/tax_consult.app-available（本机 available），Issue 留在 caishui-suiyue。[PR #87](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/87) 为 OPEN / 非 DRAFT；交付时核对远端 head、checks 和固定标签。基线 PR #86 仍 OPEN / DRAFT，股权表单背景额外复核待用户答复；本阶段启动画面通过不改变该结论。

**辨认要点**：窗口仍为 v0.2.0.914，不能仅凭版本号、EXE 名称或时间戳选包，须核对实际路径、源码 SHA、清单。当前入口目录带 **完整业务版_2**。此前文库缺失来自误开 UI 壳；本包保留 **149 篇文库、1506 项合同资料、54 个算税场景**。library、Excel/PDF workers、PPT 模板及环境一起交付。

## 本次改变与验证

- 蓝色 QSplashScreen、现有字体生成的 32／64px 蓝圆柱状图图标；最短显示 1.5 秒，工作区准备好后关闭。无新品牌资产，账号连接不变。见[本阶段记录](startup-splash-icon-20260923.md)。
- 资料模块消除重复列表和重复根目录解析，首次打开时填充列表；计税对话框首次点击创建后复用。完整资料、路径与权限检查、股权／分红别名及月薪入口保持。
- 业务程序实际编译成功；可选账号入口编译成功（不代表生产账号验收）；资料 QtTest 15 PASS、2962 资料／图片哈希；股权及五类按需创建 7 PASS；劳务 4、个体户 3、开票 3、工资综合 5 PASS（PASS 含初始化／清理，旧套件选功能槽）；UI 静态与修改文档链接检查通过。
- 直接启动当前完整包 EXE，以 Windows 原生窗口事件观测：主窗口在 1530ms 出现、启动画面在 **1826ms 完全隐藏**；大／小原生图标均存在且窗口可出现在任务栏。无界面健康检查观测到 0 个可见窗口。证据：包内 acceptance/startup/packaged-window-events.json。
- 两轮视觉预算内，最终有效证据覆盖 480×300／960×600、原生标题栏和大小 HICON；独立视觉结论 **ship**。后续仅优化初始化，无新视觉改动。硬件 DPI、Explorer 文件资源图标及旧固定快捷方式未验。慢硬件／并发负载可能延长启动时长，保留各次失败观测。
- 当前完整包通过 5518 文件哈希、Windows 自检、149／1506 资料及四份财务／税务 HTML／PPTX；开发工具从验收进程 PATH 移除。5517 个依赖和资源与股权基线哈希一致，只有主程序改变。证据：包内 acceptance/bundled-windows/result.json。
- 首轮候选（目录不带 _2）对应 f37eefb8c542cdf59de09ceaa396362be95fe692、manifest 904f23b666628bb4ebeb2fcf9a1a9f8ee760992f4c3c0b35ef9c962c72cffa12，实包启动 2244ms；已被当前包替代，保留供回溯。
- 基线股权外观仍为 `fix`，见[股权迁移记录](equity-income-dialog-20260923.md)。历史票据时间戳字形和 PPT 页数问题见[报告缺口](report-gap-closure-20260921.md)。干净 Windows、断网、生产账号、会计核准样本和客户发布未验。

## 下一次与回退

1. 核对本次交付标签、PR #87 head／checks、PR #86 依赖和当前完整包清单；从带 _2 目录的 START.cmd 打开。旧窗口不会自动切换程序。
2. 本阶段可试用蓝色启动画面、窗口图标及五类计算器；财税文库和合同下载首次进入时装入完整列表。股权表单额外视觉轮次仍待用户答复，不擅自扩张复核预算。
3. 每次提交仍需 Checkpoint、Base-Commit、Runtime、Rollback、Next-Step 及固定标签。合并、生产部署和客户分发未授权。

回退交付记录：checkpoint/20260923-startup-dialog-lazy（应用源码不变）。回退整个启动功能：另建 worktree 指向 checkpoint/20260923-equity-dialog-delivery，运行整套“股权转让对话框”基线包；只替换 EXE 不构成完整回退。

代码、运行包和本次局部文档 changed-and-verified；规则 verified-current，沿用现有逐提交流程；宿主记忆 not-applicable，未改写。生产／客户发布 out-of-scope。旧包、worktree、失败证据和构建文件均保留，未清场。
