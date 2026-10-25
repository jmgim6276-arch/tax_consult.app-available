# 模块 Agent 启动说明（2026-10-17 本机续开发批次）

协调父任务：[Issue88](https://github.com/jmgim6276-arch/caishui-suiyue/issues/88)。本批只完善现有功能。将下方整段连同模块目标或模块 Issue 发给执行 Agent；没有模块目标时只完成开工核对。固定身份的机器记录见 [基线凭证](module-baseline-20261017.json)，工具和构建命令见 [本机开发说明](local-development-20261017.md)。

## 可直接转发的启动正文

```text
你负责本消息附带的模块任务。目标是确认现有功能可运行并修复已确认问题，不新增产品能力。先完成任务0，再按模块Issue中的明确目标实施。

1. 固定基线
源码仓库：https://github.com/jmgim6276-arch/tax_consult.app-available
需求仓库：https://github.com/jmgim6276-arch/caishui-suiyue
协调父任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/88
本批复用标签：checkpoint/20261017-local-development-handoff
固定源码SHA：e3d688191af15bfe8bcf53f588d16a1a5405b8f5
统一模块PR目标：integration/20261017-existing-functionality
协调负责人：用户本次指定的协调Agent，会话“评估项目并制定接手计划”，threadId=01a14461-d238-7520-8213-166ec1adb15f。具体模块负责人及允许路径写入模块Issue。
不要把main、批次分支最新head或后续文档提交自动当作开工SHA；本批所有新任务从上述固定SHA建立独立worktree。

2. 任务0：先核对现场和任务
读取AGENTS.md、docs/current-version.md、docs/module-development-workflow.md、docs/module-task-template.md、docs/agents/issue-tracker.md及模块Issue。
本批启动说明在协调文档PR中；读取其链接即可，不需要合并文档PR或改变源码起点。基线内旧批次的联系方式和“下一步”仅供历史核对，本批参数以本说明和父Issue88为准。
核对git status、remote、本地及远端标签的peeled提交SHA、worktree起点和运行清单。附注标签对象SHA不能代替提交SHA。
在模块Issue填明：可观察问题→期望结果、模块负责人、固定基线、允许路径、共享文件申请、依赖、PR目标、用户操作验收及实际测试计划。目标或验收缺失时先补任务，不能自行扩展功能。目标和私有范围已明确的工作，完成核对后在授权范围内继续。

3. 运行包和环境
本机开发目录：C:/Users/22865/Documents/CaishuiDev
开发终端：Start-CaishuiDev.cmd；主源码目录source为保留现场，模块使用各自worktree。
唯一统一运行入口：C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd
运行源码：4796a156c58f162790ae065f26479a31c76e8ef5
manifest SHA256：5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3
EXE SHA256：2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6
固定基线和运行源码的app树相同：6489fcd16b610af422fffae9e528729638f4ca43；二者之间仅有交接文档提交。
Qt5.9.0/MinGW5.3 i686、business_engine Release -O2，无全局-ffloat-store；保留已有逐文件编译规则。开发Python3.11.9、PowerShell7.4.21、Rust/Cargo1.88；PPT保留原Python3.8.10 x86和模板。完整包还包括原worker、PDFium、library和Qt依赖，普通build/deploy目录不等于完整交付。
编译时在自己的模块worktree执行scripts/build-ui-shell.ps1；引用本机说明时，将其中Set-Location的source目录替换为实际模块worktree，避免编译保留现场的源码。已有模块续做先核对其提交与固定基线的关系，保留本地改动，不重置或覆盖。
在其他机器上先取得并核验整个运行包及工具链；本机路径不存在就如实报告环境缺口，源码阅读和任务准备可继续，不能据此声称运行通过。

4. 依赖和协调
PR140仍Draft/Open、未合main，其PPT缓存修复已经包含在固定基线中；记录依赖，不重复cherry-pick，也不等待其合main才能在本批分支开发。
PR121养老金后台不纳入本批，不接入、不启动。原20模块来源已在基线内；旧Open PR并不等于缺少源码，禁止批量导入旧PR。
一任务一分支一worktree一PR。模块私有实现/测试按Issue范围修改。共享mainwindow、构建/资源清单、全局样式、公共接口及docs/current-version.md由协调Agent认领整合；先登记精确文件/代码块及消费者，协调后再改。模块阶段文档保留统一包身份，不改写整批验收结论。
将共享申请和完成交接写入模块Issue，再调用codex_tui.send_message_to_thread投递到threadId=01a14461-d238-7520-8213-166ec1adb15f。prompt包含模块名、Issue链接、精确共享范围或PR/提交、需要协调的事项，最多1000个UTF-8字节；详细内容留在Issue。省略model，沿用接收会话模型。仅发GitHub评论不会自动唤醒协调Agent。地址已由当前CODEX_THREAD_ID和list_threads中的同名会话交叉核对，不使用旧设备slick-emu的ID。发送方若没有该工具，明确报告接口缺失并由用户转交，不改投其他会话。

5. 实现、验证与提交
只完善Issue内现有功能；保持原中文编码、计算公式、报告正文和现有界面约定。确需改变公式或政策口径，先记录官方来源、适用日期、范围、单位和边界样例，并按公共影响协调。
围绕实际改动运行现有定向测试。共享接口/配置变更覆盖所有受影响模块；报告改动按docs/report-parity.md区分报告类型、格式及同输入对照证据。原有失败、跳过、截图预算和历史证据保持可见，不能削弱断言或重置预算来取得通过。
每个完成阶段按docs/agents/issue-tracker.md提交并建立独立checkpoint标签，记录Base/Runtime/Rollback/Next-Step；推送并创建指向integration/20261017-existing-functionality的草稿PR，链接模块Issue、父Issue88和未合入依赖PR140。
交付核对远端PR head与阶段标签peeled SHA等于交付提交；报告实际CI状态、本次运行证据、未验范围及下一步。未构建的代码或文档提交不改变实际Runtime SHA；新候选使用独立目录并重新绑定manifest，保持统一包和旧包原样。
当前核对的基线CI为FAILURE，annotation为GitHub账户付款/限额导致job未启动；具体检查数量随推送事件变化，每个PR均须查看实际结果。本机验证与远端CI分开记录，不能称CI通过。

6. 回退与边界
回退本模块源码：在固定基线e3d688191af15bfe8bcf53f588d16a1a5405b8f5另建工作树，保留原现场。
回退本模块运行候选：使用上方existing_fix_02整个目录；如需退回PPT修复之前，源码用2dfc08fda9b6a750fe7060828d6166358ebc8ce2，运行用原桌面Caishui_20261016_02完整迁移包。不能只覆盖EXE。
本批暂不合并任何PR或主线，不部署、不客户发布、不清理分支/worktree/包，不覆盖其他Agent目录。统一完整包的用户验收、干净Windows、原生界面人工操作和全部报告等价仍待验。

首次回复请给出：模块/Issue、核对的固定SHA、实际worktree/分支、运行包身份、PR目标、允许路径/共享申请、依赖及缺口。任务结束给出：PR、完整SHA、阶段标签、实际验证、Runtime状态、回退和一个具体下一步。
```

投递示例（将示例内容换为实际模块信息；工具名在MCP环境中也可能显示为`mcp__codex_tui__send_message_to_thread`）：

```json
{
  "threadId": "01a14461-d238-7520-8213-166ec1adb15f",
  "prompt": "【模块名】Issue：<完整链接>。申请共享修改：<文件及代码块>。请核对范围；目标PR分支为integration/20261017-existing-functionality。"
}
```

## 创建模块工作树的参考命令

在已能访问私有仓库的 Git 终端执行；将 `module-slug` 替换为本次任务名，目标目录必须是新目录。

```powershell
$repo = 'C:/Users/22865/Documents/CaishuiDev/source'
$base = 'e3d688191af15bfe8bcf53f588d16a1a5405b8f5'
git -C $repo fetch origin tag checkpoint/20261017-local-development-handoff
git -C $repo rev-parse 'checkpoint/20261017-local-development-handoff^{commit}'
git -C $repo ls-remote origin 'refs/tags/checkpoint/20261017-local-development-handoff^{}'
# 上面两个提交SHA均须等于$base，再创建新目录。
git -C $repo worktree add -b codex/module-slug-20261017 'C:/Users/22865/Documents/CaishuiDev/worktrees/module-slug-20261017' $base
```

## 本轮核对结论及限制

- 复用已有源码基线标签；启动说明初始检查点为 `checkpoint/20261017-module-agent-start`，联系方式补充检查点为 `checkpoint/20261017-coordinator-contact`，均仅供恢复协调文档，不是新的模块起点。
- 主线仍为 `2dfc08fda9b6a750fe7060828d6166358ebc8ce2`。批次分支从固定基线建立并已推送，尚无模块合入；本次也不创建已完成整合的结论。
- 本轮重新执行完整候选校验：5561声明文件长度/hash全部通过，manifest及EXE与固定记录一致。此前同一运行包已完成业务编译、offscreen健康/四报告及导出前后校验；本次只复核身份与已有证据，没有重跑业务编译、报告生成或人工GUI。
- 原跨模块44P/0F/0S、九项静态和Excel worker3P/0F属于上一阶段实跑证据；不能当作后续模块改动已经验证。个体户清除、居间社保初始状态、买车3px、奖金39px及旧测试失配按各模块Issue处理。
- 本次没有启动或分派模块业务实现，没有修改产品代码、规则文件或平台记忆；所有已有工作树、失败组包、证据和旧包保留。
