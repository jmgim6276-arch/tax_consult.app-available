# 当前版本与下次续做

## Issue69 个人卖房问号移除（2026-10-16）

本轮由 Codex/codex_tui 01a1359e-6868-71e0-9cdc-26c129e5e21d 接管，协调回执及范围见 [阶段记录](ui-redesign/PROPERTY_SALE_20261016.md)。基点/源码回退2940988b5d6841673177c0a325c09076bcf04c20；检查点 checkpoint/20261016-property-sale-nohelp。只移除个人卖房字段问号，自动测算日期沿用；契税及核定土地增值税率影响结果，补充条件保留。Qt5.9/MinGW5.3 Release专项与business_engine编译退出0，I69-NOCAP-20261016-B01专项7/0/0（300原全文双单位、600双窗口全文保存、日期/控件/错误权限），0截图。旧20261015_01清单1226040字节全部NUL，不作为身份已核候选，原目录保留。Runtime pending:checkpoint/20261016-property-sale-nohelp；统一现役入口不变。下一步另建完整候选并核包，用户验收待记；运行回退20261010_02整目录，截图额度2/2与历史失败/未验保留。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## Issue69个人卖房模块交付（2026-10-14）

2026-10-15用户补充见 [Issue69补充记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/69#issuecomment-6186330450)：测算日期仍影响税额，故每次进入页面自动取当天并保留在原请求中，补充条件弹窗移除日期手填项；契税和核定税率继续保留。B04无截图专项3/0/0、exit0及Qt5.9/MinGW5.3 Release business_engine/test/capture编译通过，准确失败历史见Issue69 B02/B03；原已交付源码/候选作为历史证据保留。截图视觉额度第2/2轮已用，完整正文捕获在渐显期、住宅弹窗契税状态未拍，详见新round-2记录。更新源码下串行GUI回归 `I69-COMPLETE-NOCAP-20261015-B01` 于15:42:39—15:43:17通过：1248×828与1360×860各300项完整正文、视口尺寸和UTF-8保存断言，QtTest 4/0/0、exit0，零截图、PID37044释放；原始日志/metadata及SHA见模块证据目录。截图未补拍，故完整正文视觉复核仍受2/2额度限制。本轮应用与测试完成、待独立提交：预定checkpoint `checkpoint/20261015-property-sale-date-auto`，当前PR120头为 `52a7f661bf13555016bd7cf4675488b707f8cb06`，运行候选 `pending:checkpoint/20261015-property-sale-date-auto`；运行回退仍为20261010_02整目录。提交后从固定11d基线构建新候选，不能沿用旧manifest/EXE身份；下一步先做完整包验证，再按Issue69绑定PR head交用户验收。

- 任务：[Issue69](https://github.com/jmgim6276-arch/caishui-suiyue/issues/69)，父Issue66；实际工作树 `C:/Users/10255/.codex/worktrees/caishui-next-69-property-sale`，分支 `codex/next-69-property-sale`，[Draft PR120](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/120)目标main。本次交付文档检查点 `checkpoint/20261014-property-sale-delivery`；运行源码 `ed515cef4000f50a7e849051305f38b258a119f6` / `checkpoint/20261014-property-sale-source`，固定业务起点 `11d49319e2e39cd6be86ecff55def5d5366aa50e`。文档提交不改变运行源码，最终PR head/peeled标签及checks在Issue69核对。
- 本阶段仅个人卖房的原生单选/复选、非住宅主表契税、补充条件恢复、同页完整原正文及本页过期权限保护；公共引擎、税率、数值与其他场景不改。共享块和协调回执见[模块记录](ui-redesign/PROPERTY_SALE_20261014.md)。当前协调者Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`，执行回邮 `01a1359f-eb04-7932-be6f-09ed1457d80f`；下方旧协调联系仅属于上一轮。
- 实际验证：Qt5.9/MinGW5.3完整business_engine Release -O2编译退出0，全局无-ffloat-store；150原样本双单位源码全文300组通过；原生专项7/0/0，含两窗口600个全文/尺寸/完整UTF-8保存及两次普通覆盖；改后原数值/正文/合同8函数加init/cleanup为10/0/0；9项静态检查退出0。三个受影响共享GUI函数分别通过；首轮4/1/0因减动画环境与原动画断言冲突，移除变量后原recording槽3/0/0，不改断言。新增截图1/2，一次10图已逐张核对通过，无第二轮；全部失败/警告与图证保留。
- 原首轮专项5/2/0及独立Qt同路径快速覆盖在0起下标277拒绝访问保留，未宣称修复公共SaveResult；独立路径600次与普通覆盖通过分开记。具体占用来源未确定。两旧报销模板差异、39px奖金历史压力失败、干净Windows/生产账号/全报告等价与整合包用户待验继续可见。
- Runtime `verified:ed515cef4000f50a7e849051305f38b258a119f6`：独立完整候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_个人卖房_20261014_01/START.cmd`，manifest SHA256 `ef529be82ba028ce5e993c608f8b3aa5280bbcd1071630ee5d959faf3270a3c6`，EXE SHA256 `536a26348a9cf8d30bfa68dc1ea6d439ac84b453c9b062ef0a5f427f0e1dca03`，资料基线c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38。5527运行+3辅助文件长度/hash核对通过；包内health/install退出0，149文章/1506合同和匿名实际分析、四份财务/税务HTML/PPTX及17/21页PPT结构/五样式循环通过；新PID45804的真实路径/主窗口/响应/正常关闭exit0通过。凭证见[package.json](ui-redesign/evidence/property-sale-20261014/package.json)。统一现役入口及218e运行身份仍按下节；本候选未取代统一包，用户未验收、未合并/发布/部署/清理。
- 回退：源码另建工作树取11d，保留现场；运行使用 `财税工资_统一整合_20261010_02` 整目录。下一步用户试用本候选，在原执行会话记录日期/范围并绑定运行ed515cef、manifest和PR120精确head；协调者再核对适用验收/依赖/checks安排整合，新69→67→69组合尚未验。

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
