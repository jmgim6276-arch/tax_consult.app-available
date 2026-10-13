# 模块 Agent 启动说明（2026-10-11 批次）

> 本文保留已完成批次的启动快照。用户于2026-10-13已验收九模块并授权合并；下文旧Draft、未合并和暂不合并安排属于当时状态。新任务先核对 [当前版本](current-version.md)，不再据此等待已解除的确认。

关联 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。将下方整段发给模块 Agent，并在同一消息附上该模块 Issue 或目标；没有具体任务时，启动只完成核对和任务正文准备。详细版本身份与回退由 [当前版本](current-version.md)维护；核对结果见 [基线凭证](ui-redesign/evidence/module-baseline-20261011.json)。

```text
你负责收到的模块任务。目的是让本批模块从同一套已验收统一版本开始，产出可独立评审、验证和续做的 PR。遵守 AGENTS.md 和用户后续指示；结果正确和现场保留优先于速度。换会话先读当前版本及本模块 Issue，核对分支、未提交改动和证据后继续。

一、共同基线与已确定的安排
源码仓库：jmgim6276-arch/tax_consult.app-available。
需求仓库：jmgim6276-arch/caishui-suiyue；整合父任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/52。
固定基线复用 checkpoint/20261011-knowledge-closeout，完整 SHA 必须是 7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9。
本批任务起点不追随 main、PR103 最新 head 或新文档交接提交。
运行源码是 a69e2da8b21be0b051d036f2d3283ab1a45d2dbc，入口是 C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd。
manifest SHA256：cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5。
EXE SHA256：9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4。
默认模块 PR 目标：codex/integrated-financial-payroll-20261010；其 PR103 目标 main，当前 OPEN/Draft、未合并。基线和共享文件协调入口是 slick-emu 统一基线交接会话，各模块 Agent 不自行兼任；具体模块负责人以模块 Issue 为准。

二、修改边界
一任务一独立 worktree、一短期分支、一 PR，只修改模块 Issue 明确的路径。模块目标、验收或允许路径缺失时，先用 docs/module-task-template.md 补任务，不自行开始业务实现。
共享 mainwindow、构建和资源清单、全局样式、公共接口及 docs/current-version.md 由整合负责人协调；先在 Issue 认领，未经协调不直接改。各模块阶段记录自己的提交和续做状态，保留统一完整包入口。
当前暂不合并任何 PR、不发布客户版本、不清理分支/工作树/旧包，不覆盖其他 Agent 目录或已验收包；提交、推送和创建 PR 按仓库现有授权执行。

三、任务 0：核对后再实现
读取 AGENTS.md、docs/current-version.md、docs/module-development-workflow.md、docs/module-task-template.md 和本模块 Issue；根据变更类型补读领域、报告或代码概览。本批具体基线/路由以这份启动说明及 Issue #52 为准；固定源码中的旧恢复提示只用于核对，不为取得新交接文档而改变代码起点。
2026-10-12 协调补充：登记精确共享申请后，直接用当前 Codex 的 codex_tui.send_message_to_thread 通知整合会话，threadId=01a12aa2-26d9-7e82-ac21-46b022e4523e，prompt 提供 Issue/范围链接；最新联系方式以交接文档的 docs/current-version.md 和 Issue #52 为准。此ID是Codex会话，不在本机Paseo Agent列表登记，不再按slick-emu目录名寻找Paseo ID。仅发GitHub评论不会自动唤醒整合会话。
从源码远端取得固定标签，核对本地及远端标签的提交 SHA、独立工作树起点、PR103 依赖和运行 manifest/EXE 哈希。标签是固定起点，不能把附注标签对象 SHA 当作提交 SHA。
PR101/PR102/PR98 尚未合并，但所需财税/批量/年度源码已经在基线里，不重复 cherry-pick。PR101 历史 checks 为 FAILURE；统一 PR103 核定时三个 Source checks SUCCESS，不把历史失败隐藏，也不把静态检查当运行测试。
基线不一致时记录差异，只暂停受影响步骤，保留原现场；在 Issue 填入目标、负责人、范围、依赖、共享认领、PR 目标及用户验收操作。
整合会话收到申请或阶段交接时批量检查本批待认领项，确认链接写回模块 Issue/父 #52 并直接通知模块。已有确认范围内继续工作，不重复停在“等待确认”；业务目标/验收/路径缺失须逐项写清，仅实质扩展范围才重新协调。这个约定不表示后台自动轮询。
最新用户答复/认领确认更新旧待答状态，及时同步Issue正文/标题，不按旧文档的待澄清句子停工。本任务范围内同类私有图/日志/来源凭证直接归档，必要场景修正记录后继续；不为逐文件名重复申请，原匿名化/测试判定/视觉预算保持。

四、实现与验证
按确认后的模块 Issue 实现并跑定向验证；公共接口或编译配置变化要覆盖全部受影响消费者。解析/风险代码重构先补现有行为测试；税务规则变更按根规则记录法规和单位/边界算例。
统一编译保持 Qt 5.9 / MinGW 5.3 i686、business_engine Release -O2，无全局 -ffloat-store；保留现有单文件编译规则。改变配置需另按公共基础任务协调。
历史完整包测试和用户验收可引用，但与本轮实际测试分开。干净 Windows、生产账号、全报告等价仍未验；不添加视觉验收声明，不削弱测试判定来消除失败。

五、提交与续做
按 docs/agents/issue-tracker.md 保存独立提交、阶段标签及 base/runtime/rollback/next-step，推送并创建/更新任务 PR，声明 PR103 的未合入依赖及固定基线。使用仓库 PR 模板，核对远端 PR head、checkpoint 标签与交付提交一致，报告实际 checks。
模块阶段的 docs/current-version.md 按规范协调更新，标明模块阶段且保留本批固定基线和统一完整包入口；单个模块不改写统一交付结论。文档或未构建源码变化不改变实际 Runtime SHA。
回退本模块源码使用上述固定基线另建工作树；回退本模块候选运行包使用已验收 _02 整目录。整合前分模块回退路径见 docs/current-version.md，不能只覆盖 EXE。

六、完成条件
模块 Issue 的可观察验收目标完成；有实际验证证据、PR URL、完整提交 SHA、阶段标签、远端检查结果和下一步，失败/跳过/未验范围明确。
任务始终源于本批固定 SHA；无越界共享改动、合并、客户发行、清理或旧包覆盖。未收到模块目标时，交付核对结果及可执行任务正文即可，不声称功能已经完成。
```
