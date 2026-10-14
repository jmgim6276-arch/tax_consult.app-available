# 当前版本与下次续做

本页是现役入口。新轮直接使用 [开工指南与逐Agent指令](next-round-launch-kit-20261013.md)；历史阶段见 [历史版本](current-version-history.md)，前阶段知识核对见 [收尾凭证](knowledge-closeout-20261013.md)。核对日期：2026-10-14；内部开发交付，客户发行／部署／清理未执行。

## 主线、固定基线与文档阶段

| 用途 | 固定身份及实际状态 |
| --- | --- |
| 已合入主线 | `a2dc605d79697dafbbfc7f84bc75ce638ddb7157` / `checkpoint/20261013-module-integration-closeout-main`；PR103、PR104–113、PR114均MERGED；main两个Source checks SUCCESS |
| 下一轮共同业务源码基线 | 复用 `checkpoint/20261013-module-integration-closeout` → `11d49319e2e39cd6be86ecff55def5d5366aa50e`；已在上述main祖先内，不追随浮动main或各模块旧head |
| 下一轮准备报告文档 | [Draft PR115](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/115)，head `764d69d07298fcded0d714b75b8a4ddd5ad47f15` / `checkpoint/20261013-next-round-preflight-guide`；三个Source checks SUCCESS，未合并；关联 [Issue62](https://github.com/jmgim6276-arch/caishui-suiyue/issues/62) |
| 现役开工准备核验阶段 | [Issue64联系与包偏差记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/64#issuecomment-6159471368)，检查点 `checkpoint/20261014-next-round-readiness`；文档起点／回退 `21c0f69653184a1cbab40a6de843c9b45dc0da9f` / `checkpoint/20261013-next-round-launch-kit-format`，原报告内容快照保持；同范围[Draft PR116](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/116)，分支 `codex/knowledge-closeout-20261013`，PR目标 `codex/next-round-preflight-20261013`，依赖PR115；业务仍从11d固定标签开新分支，PR目标main |

准备报告和本次收尾是尚未合入的文档依赖，均不增加运行依赖。下一轮在11d固定源码上开工时，同时读取PR115或本次标签的手册快照。远端标签须解析到commit；带附注标签的对象SHA不等于提交SHA。远端PR head、标签与实际checks由对应Issue／PR交接核对。

## 唯一现役检查点与运行包

- 当前内部候选入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`。**2026-10-14重新核验声明文件完整性未通过**，整体包验收及依赖需披露下方偏差；当前只保留现场和只读准备，不修复、切换入口或重建包。
- Runtime运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；本次文档阶段为 `unchanged:218e2d329171f54a4b756b75c89b1cad48f9b402`。
- manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。
- 资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`；清单声明5527运行文件、3辅助文件，包含Qt、PDFium、Excel/PDF workers、149篇文库、1506合同、原PPT环境、工资扣除／社保／最低工资JSON和补偿金帮助素材。启动产生的未声明可变日志保留，不计入静态运行依赖。
- 编译配置：Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2`；全局无`-ffloat-store`，原注销报告单文件例外保留。窗口版本仍0.2.0.914，交接以源码／manifest／EXE身份区分完整包与普通UI壳。

2026-10-14协调者独立逐项核对5530个声明文件，5528匹配；`program/library/templates/费用报销明细单（横版，3行）.xls`（36352字节）及`费用报销明细单（竖版，6行）.xls`（46080字节）长度与清单相同、SHA256不符。预期／实际哈希见 [准备核验凭证](ui-redesign/evidence/next-round-readiness-20261014.json)。manifest／EXE仍匹配上述身份，偏差原因未调查，模板正文未读取、原包未写入。2026-10-13全文件匹配保留为历史证据，不作为此次整体包就绪结论。源码固定基线和模块独立准备继续，不据此实施修复。

九个模块的用户验收已记录于 [Issue52最终交接](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6140757069)。新整合包历史本机验证通过，**整合包用户试用验收独立待记**；manifest装包时的`userIntegrationAccepted=false`保留。本机成功不推定干净Windows、生产账号或客户发行就绪。

## 验证与保留限制

以下是对应源码／包的历史实际执行证据，本次仅重核身份、文档和远端状态，没有重编程序、重跑GUI或新增截图。

源码整合回归（Pass/Fail/Skip）：smart-tax-test 77/0/2；salary-measurement-test 51/0/0；salary-raise-test 12/0/1；multi-source-income-test 22/0/1；bonus-planning-test 13/0/1；monthly-employee-test 8/0/0；monthly-payroll-panel-test 6/0/0。匿名财税Controller 3/0/0、阅读10/0/0、状态／结果／票据退出0，九项静态检查通过。原数值oracle、完整HTML保存、单位、过期回复、54场景、年度／批量及真实鼠标补偿金／逐月导航保留。见 [源码证据](ui-redesign/evidence/module-integration-source-20261013.json)。

PR103合main后重新qmake/make完整业务与共享测试退出0，应用源码与Runtime218e相同、EXE哈希相同，共享回归再次77/0/2；见 [主线验证](ui-redesign/evidence/module-integration-main-verification-20261013.json)。包内健康／安装、四类真实财务／税务HTML/PPTX、17页财务PPT与21页税务PPT的ZIP CRC／XML和五模板循环通过；见 [包级凭证](ui-redesign/evidence/module-integration-package-20261013.json)。Source checks、本机构建运行、模块用户验收与整合包用户验收分别记录。

奖金真实最小窗口通过；额外人为压缩39px的历史压力用例仍失败，原用例及失败日志保留。干净Windows、生产账号与全部原报告等价未验；分享和票据另外三页尚无接口。不追加视觉预算，不将筛选后的奖金通过结果称为原完整套件零失败。

## 新 Agent 恢复入口

开工先用 [分支选择和完整启动指令](next-round-launch-kit-20261013.md)，按 [准备报告](next-round-preflight-guide-20261013.md)完成任务0，再读 [模块工作流](module-development-workflow.md)和 [可复制启动说明](module-agent-start-20261013.md)；报告 [8页PDF](../output/pdf/下一轮任务布置与开工准备报告_20261013.pdf)已交付并保留。新目标、负责人、具体授权和进度写入新的任务Issue。Issue52–61已关闭，不能用旧等待评论阻塞已确认范围或承接新业务任务。

PR104–113冻结来源见 [整合收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)；PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，旧9504和包作为历史保留。旧PR98／101仍OPEN/Draft、PR102 OPEN/Ready，目标为旧来源分支；其源码已在main，不再是本批运行依赖，不重复合入。PR101历史三个FAILURE保持原记录。

## 直接协调与本轮队列核对

协调Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`；2026-10-13已通过本机`codex_tui.read_thread`核对会话存在、状态active，宿主cwd仍为原slick-emu目录。本次实际文档工作树 `C:/Users/10255/.codex/worktrees/caishui-knowledge-closeout-20261013`；业务整合验证现场保留在 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。

该threadId不是Paseo Agent ID。模块在Issue登记精确共享范围后，通过`codex_tui.send_message_to_thread`直接通知；GitHub评论不会自动唤醒会话。新轮在父Issue登记平台、服务、ID、工作树、分支及收到回执，按 [准备报告通信约定](next-round-preflight-guide-20261013.md#03-分工共享文件和通信)核对；尚未配置后台轮询。已确认范围内继续工作，实质扩展只协调差异。

2026-10-14已登记本轮收到的既有执行会话并向其发送回执；实时联系名单、真实thread及各保留现场以 [Issue64联系表](https://github.com/jmgim6276-arch/caishui-suiyue/issues/64#issuecomment-6159471368)为准，上述JSON保留本阶段核验快照。仅开工准备；本轮业务父／子Issue、具体目标／参考／验收尚未登记，共享块未认领。回复约定为在线收到消息当轮回执、明确范围当轮处理；无后台值守或离线定时承诺。没有回执时核对状态／路由并直接提醒，超时不构成批准；模块无需等待文档PR才交独立准备结果。

## 回退与下一步

- 仅回退本次准备核验文档：另建worktree使用 `checkpoint/20261013-next-round-launch-kit-format` / `21c0f69653184a1cbab40a6de843c9b45dc0da9f`；旧报告及其标签保留。只回到已合入主线文档可选 `a2dc605d79697dafbbfc7f84bc75ce638ddb7157`。
- 旧业务源码回退：另建worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，现有main历史和工作树保留。
- 运行回退：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**；源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。

2026-10-14旧统一`_02`的5523个声明文件全部长度／SHA256匹配，上述manifest／EXE身份未变。本次未执行运行回退，也未用旧文件覆盖当前候选。

下一步：按“先只做开工准备”交联系回执、已知包偏差与任务待填表；等待具体新目标／参考／验收，包偏差处置另按实际范围决定，当前不修复。PR115及PR116保持Draft待评审；目标与实施授权明确后，再从11d固定业务基线创建任务分支。此前合并授权只覆盖已验收整合批次，新的合并、发布、部署、后台自动化和清理按实际新授权执行。工作树、分支、候选包、原始失败输出及复核现场全部保留；全局／生成记忆未改。
