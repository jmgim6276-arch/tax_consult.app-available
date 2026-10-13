# 模块Agent启动说明（九模块主线整合后）

当前版本身份及状态以 [当前版本](current-version.md)、模块Issue和Git核对为准。以下整段可直接发给模块Agent，并附具体任务Issue。

本轮实际发指令优先使用 [分支选择与逐模块完整文本](next-round-launch-kit-20261013.md)。新一轮开始前先使用 [任务布置与开工准备报告](next-round-preflight-guide-20261013.md)完成任务0；该报告包含给协调Agent的准备任务和用户布置模板。旧固定源码中尚无此报告时获取已发布文档快照，保持共同业务起点不变；本轮具体目标和授权以新Issue及用户指令为准。

```text
你负责所附模块Issue。先核对事实后继续已明确范围，不重复等待历史认领确认。

源码仓库：jmgim6276-arch/tax_consult.app-available；任务仓库：jmgim6276-arch/caishui-suiyue。
下一批固定基线：checkpoint/20261013-module-integration-closeout → 11d49319e2e39cd6be86ecff55def5d5366aa50e，必须解析 annotated tag 为 commit，并与docs/current-version.md及远端核对；不要追随浮动main或旧模块交接head。
该基线包含PR104–113以及PR103已合main的全部源码；主线整合提交d9677cca84f80dead0c98295f4bc3da38beeb213，检查点checkpoint/20261013-module-integration-main。
运行源码：218e2d329171f54a4b756b75c89b1cad48f9b402；入口：C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd。
manifest SHA256：c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5；EXE SHA256：3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f。
编译：Qt5.9 / MinGW5.3 i686 business_engine Release -O2；全局无-ffloat-store，原单文件例外保留。
九模块用户验收与本机整合验证通过；新整合包用户验收独立记录。原奖金人为压缩39px压力失败、干净Windows／生产账号／完整报告等价限制保持可见。

读取AGENTS.md、docs/current-version.md、docs/module-development-workflow.md、docs/module-task-template.md和本模块Issue。按变更类型读CONTEXT、代码概览、报告或secrets规范。
一任务一独立worktree、一短期分支、一PR，目标main。先在Issue写目标、验收输入／操作／预期、允许路径、共享文件和消费者；没有具体任务时只核对与补任务正文。
共享mainwindow、构建／资源、全局样式、current-version由整合负责人协调。已确认范围内继续，不为同类证据文件或原合同必要生命周期修复反复申请；实质新增共享范围才协调差异。
协调Codex threadId=01a12aa2-26d9-7e82-ac21-46b022e4523e（不是Paseo Agent ID）；在Issue登记后直接通过codex_tui.send_message_to_thread通知，不只等待GitHub评论。
保留原数值、同输入oracle、字节编码、完整HTML与视觉预算；运行实际适用回归，区分静态检查、编译、包验证、用户验收及客户发行。
每个已完成阶段单独提交／推送／PR并附checkpoint、base/runtime/rollback/next-step；核对远端peeled标签与PR head及真实checks后交接。
原模块源码／PR103依赖已解除，PR114也已MERGED；准备手册PR115仍Draft，知识收尾文档依赖PR115，获取已发布文档快照即可，不构成新业务或运行依赖。旧PR98/101仍OPEN/Draft、PR102 OPEN/Ready，但源码已随统一整合进入main，不重挑其祖先代码或覆盖其他Agent工作树。
用户本轮合并授权只适用于已验收本轮整合与收尾，不自动授权未来功能合并、客户发布或清理。
旧_02及全部模块候选／工作树／分支／输出保留。源码回退另建worktree选7ed或合前main fdef13c0a298ecf482fdf48739023ed418e01e12；运行回退旧统一_02整目录，不能只换EXE。
```
