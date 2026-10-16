# 个体户页面内编辑（Issue65 补充）

用户在执行会话明确要求“把这两个窗口里的内容直接放在个体户页面内编辑”，2026-10-16 指示继续。覆盖原 R4 的弹窗交互：月社保/公积金、专项扣除在同一工作区内编辑，原控件、计算、规则版本校验及确认/取消语义保留。原四类测算和元制保持；旧候选不是此要求的验收结果。

## 接管与基线

- Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/65；Draft PR：https://github.com/jmgim6276-arch/tax_consult.app-available/pull/117，目标 main。
- tree：C:/Users/10255/.codex/worktrees/caishui-next-65-individual-tax；branch：codex/next-65-individual-tax。
- 本阶段起点 a2cee350b1964831e165367ffd3f7b6471fec69e，业务共同基线 11d49319e2e39cd6be86ecff55def5d5366aa50e。接管时 tracked 干净，两既存未跟踪 sample-contracts.json/scenario-registry.json 保留。
- 原 owner 01a1359c-ac50-7242-92f8-c51dea3aaa57 已 notLoaded、最后 turn completed。协调 thread 01a13595-be84-7423-8a84-0296b2ee751e 于 2026-10-16 回执指定本阶段唯一写入者 01a1359f-4ab3-7db3-81b1-0f2e559aa594，允许 individualtaxpanel.h、模块私有 adapter/test/阶段文档；公共两窗、规则和全局样式不改。
- 原 3aa775d/a2cee35 两笔未推送文档历史保留；接管核验远端 PR head b2045989640c883910f63203a17ee4bd72642397。Issue65 写入的自动审批拒绝边界保持，不通过其他工具绕写。

## 实现及验收

编辑入口在当前工作区切换到完整编辑内容；两原 Dialog 对象作为 Qt::Widget 页面子控件复用，不调用 exec，不创建独立编辑窗口。确认回填后返回测算；取消不改已确认值；重开恢复，离开模块丢弃未确认编辑，权限失效不提交。在编辑期间使查账结果和在途请求失效，其他三种计算输入保持。

验收：1248×828 和 1360×860 窗口不扩张、编辑内容不裁切，不依赖滚动；真实控件可编辑；社保/公积金和专项月扣除金额与原规则相符；确认、取消、重开、离开/返回、撤权、过期规则及在途结果隔离分别验证。原资格复核消息保留。

阶段进行中，编译/功能/运行/用户验收分别待记。视觉预算沿用 2/2，未新增截图；历史 GUI 源码/EXE 漂移及缺 OS exit 的限制不覆盖。旧 Runtime 23e4b64357adc8c60bb33844c4e24d5d3e016bcf，旧候选 20261015_01 保留；新候选 pending。本阶段源码回退另建 a2cee350 worktree；运行仍可使用旧完整目录，统一整合包和 20261010_02 回退包保持。

## 本轮实际记录

- 私有 QtTest 和完整 business_engine Release 均串行 make -j1 编译成功；原工具链 Qt5.9/MinGW5.3 i686、-O2，公共规则/两窗/引擎/全局样式 diff 为零。
- I65-INLINE-NOCAP-20261016-B01：2026-10-16 11:10:39.735 至 11:10:58.335 +08，PID16076，Qt 9 passed / 1 failed / 0 skipped，OS及runner exit1，0截图。源/EXE冻结前后一致；CIM未发现该PID及子进程。失败为社保确认后未回填：实际407.91元，按原规则预期867.79元。原1176组双单位oracle、两尺寸内嵌完整几何、原导航/保存/权限等其余七槽通过。
- 首轮失败证据保留于 individual-inline-20261016-evidence/run-01.log/json、freeze-01.json。原金额断言不变。最小修复把两编辑器的回填与清理合并到同一 finished(int) 回调，Accepted且当前有效时先回填、随后清理，避免独立信号清理顺序影响回填；公共Dialog不改。重编成功，freeze-02记录新版本，单确认链复验待协调编号。
- 辅助过程失败：测试构建前一次源文件CRLF转换触发diff空白检查，已恢复与Git原文件相同LF；一次生成第二轮runner的PowerShell/Python引号语法失败，改显式脚本后静态语法检查通过。这两次均未运行产品或GUI测试。
- I65-INLINE-NOCAP-20261016-B02：2026-10-16 11:18:51.048 至 11:18:53.697 +08，PID27900，单槽 inlineConfirmCancelReopenAndExpiry 加初始化/清理为 3 passed / 0 failed / 0 skipped，OS及runner exit0，0截图，冻结前后一致；CIM无该PID及子进程。日志SHA256 d82f588661b074bf96f23373bfaf27f660fa8e6802bd4663d101eff6a2f83d91。验证社保9%编辑回填、确认/取消/重开、专项月值及选择恢复、规则过期禁止使用。B01其余七槽绑定首轮源/EXE；B02仅修复确认回调顺序，不宣称全套在新EXE重复通过。
- 修复后完整 business_engine Release 串行重编 exit0，EXE SHA256 603da8ef53bb01029121791fe61d908ced4a3a1c77eb31ca219cb27fd5802c0f。源码检查点 checkpoint/20261016-individual-inline-editors；新候选打包及包级运行待完成，用户未验收。
