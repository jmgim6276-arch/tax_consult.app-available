# 知识收尾凭证（2026-10-21）

关联[Issue94](https://github.com/jmgim6276-arch/caishui-suiyue/issues/94)及[整合Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。本轮按用户调用neat-freak完成本项目知识收尾，走完整核验路径；不是全workspace内容审计或客户发布。当前源码、包身份、恢复与协调投递地址统一在[当前版本](current-version.md)，本文记录差异处置和保留现场。

## 各事实面结论

| 事实面 | 状态 | 本轮证据与实际边界 |
| --- | --- | --- |
| 代码 | `verified-current` | 远端main/主线tag同为ba1eb06；PR142–146均MERGED，四固定来源保留祖先；main与Runtime33b6de3的app树相同。本轮不改应用、引擎、测试、税务参数或构建配置，只修文档及导航文档生成模板 |
| 运行态 | `verified-current` | 02包启动前后5564项长度/SHA256一致，manifest/EXE未变；仅系统PATH健康exit0；实际START验证响应、完整标题及本包qwindows，app3256/wrapper32532均正常退出、无强杀、0截图。生产部署不适用本内部包，生产/干净Windows/用户验收仍`pending` |
| 文档 | `changed-and-verified` | 修正过期课程导航、票据格式/单侧输入/Python依赖和“待合main”说法；将原版本入口完整归入已有历史文件，当前入口只留一份答案；检查受影响本地链接、锚点、UTF-8及生成模板 |
| 规则 | `verified-current` | 唯一现役根AGENTS.md，无上级/全局override或下级AGENTS/CLAUDE；无软链。根规则不新增历史叙事。工作流的课程模块和旧批次入口就地改正；恢复/协调锚点保留可达 |
| 记忆 | `out-of-scope` | Codex生成记忆按`generated-read-only`处理；未读取/写入全局记忆、未新建项目总记忆或修改skill。可复用的隔离Python禁写缓存机制并入既有运行说明 |
| 工作区 | `pending` | 8个本项目注册worktree已核对Git状态、祖先关系和被忽略目录元数据；起点均无未提交文件，但旧协调分支存在未合main提交、多个build目录仍含证据。只做清场预览，未清理 |

本轮文档检查点`checkpoint/20261021-knowledge-closeout`，起点/文档回退为`ba1eb06f586c8e43546ca87f3655d2017514dc4c`。交付状态是已提交文档PR；PR最终head/tag/checks由Issue94记录。本轮不从2026-10-18业务整合授权推导新的合并、部署或清场授权。

## 差异与处置

| 权威事实 | 过期表面 | 处置及核验 |
| --- | --- | --- |
| main及PR146已合入，02是唯一统一试用包 | current-version中仍有多个“现役”、旧机器入口及待合main记录 | 当前页收敛，阶段原文完整追加到已有current-version-history.md；旧历史主体不改写，自动核对原文保留 |
| MainWindow/ReportCenterPage已有六入口，视频课程已移除 | 根README、应用README、导航映射、U5/决策历史 | 修正现役摘要；历史台账加明示覆盖说明；导航导出脚本同步，避免重新生成课程空态导航 |
| active adapter调用RenderOriginal，允许进项和/或销项+行业；生成通用包后替换原HTML，PPTX保留通用输出；周转独立XLSX | README/构建说明仍概括为双文件与原生HTML/PPTX，代码概览未区分原HTML和通用PPTX | 分别说明原HTML、同目录通用PPTX及周转XLSX；核对adapter、RenderOriginal内部Render调用和panel，未扩大原版PPTX等价结论 |
| 原PPT和商品周转都调用隔离Python | 文档概括“发票不需要Python”，未说明周转例外 | 补明确依赖；既有PPT说明记录显式-B禁写缓存边界，运行前后验包，未修改清单来掩盖漂移 |
| 本机协调会话为01a14461-d238-7520-8213-166ec1adb15f | current-version仍指向旧10255机器及旧会话 | 只读read_thread确认本轮active并写回投递地址；工具不可用时由Issue与用户转交，不承诺后台唤醒 |

已合入主线的业务验证沿用2026-10-18证据：构建、主线44P、模块定向、四财税报告与原生截图。2026-10-21只重做身份/资源/启动核验和本轮文档检查；未重新编译Qt、跑完整业务oracle、生成报告或捕图，也不把新启动成功称为用户验收。

## 盘点、规则与校验

起点机械枚举3055个非构建文件、243个Markdown，记录根目录、规则体量、软链及Git/worktree元数据；新增本凭证后Markdown为244。枚举不等于逐篇全文审计历史。本轮内容审查覆盖README、PRODUCT/DESIGN、现役版本/历史、规则/流程和命中的导航/票据/Python/整合文档；未改的历史证据明确保留原适用时间。

规则链采用本机实际文件：根AGENTS.md为人工维护约束，docs/agents/issue-tracker.md承接检查点/PR规范，docs/module-development-workflow.md承接协作流程；未发现需要补建规则文件或同源链接的问题。旧worktree中的规则属于各自源码快照，未强行覆盖。

本轮原始盘点、校验器和运行脚本保留在`C:/Users/22865/Documents/CaishuiDev/evidence/20261021`。可提交的小型凭证在[evidence/knowledge-closeout-20261021](evidence/knowledge-closeout-20261021/)；不包含实际财税报表、商业授权或账户凭据。本轮受影响Markdown本地链接及锚点全部通过，Python AST/导航模板一致、历史原文保留、执行源码与构建边界不变；`git diff --check`退出0。实际计数及结果见`validation.json`，远端最终状态由Issue94承接。

GitHub连接器部分读取发生传输错误且一次等待未返回，终止只读等待后使用已配置的Git/只读API核对main、PR142–146及原CI annotation；未将网络失败当业务失败。PR146最终head的regression-checks为FAILURE，注释明确付款/额度导致作业未启动。本轮文档head的CI须另查，不能沿用该结论。

## 清场预览

以下路径均相对`C:/Users/22865/Documents/CaishuiDev`。候选表示可供用户决定，**不表示已完成唯一证据审计或可以安全删除**。

| 对象 | 当前事实 | 推荐处置 |
| --- | --- | --- |
| `packages/Caishui_20261018_integrated_report_center_01` | 周转后缓存漂移，保留有清单的失败候选，已由02替代 | 删除候选；先确认失败证据满足复核需要，再等用户在本报告后明确确认 |
| `packages/Caishui_20261017_existing_fix_01`、`Caishui_20261017_invoice_stage1_01`、`Caishui_20261017_invoice_stage1_02` | 无完整manifest/START，历史失败/诊断目录；本轮只核元数据，未逐件审计 | 删除候选；不作运行入口，不自动删或把“无清单”当可删证明 |
| `worktrees/business-entity-20261017`、`equity-income-page-20261017`、`equity-report-auto-open-20261017`、`invoice-processing-20261017`及其分支 | 固定源码已进main，Git状态干净，但都有被忽略的build/报告或测试证据 | 条件清场候选；逐件确认独有证据与可重建性后，再单独确认，不能仅凭已合并删除 |
| `source`及`integration-report-center-20261018`中的build、脚本缓存与被忽略静态日志 | 有历史构建/运行材料；本轮未审其中全部内容 | 仅登记残留，不默认可删，不做容量扫描或自动清理 |

必须保留：现役02完整包、existing_fix_02回退包、原始资料/匿名基准、当前收尾worktree以及未合入的`coordination-20261017`分支。后者有`75355f7`和`c34eed1`两份协调文档提交（基线、路由、会话地址），仍需保留为历史依据；本轮只提取有效协调地址，没有整段合并旧基线材料。其他独立项目、桌面原始材料、工具链和下载目录不纳入内容审计或删除候选。

复核现场仍保留，等待用户确认后清场。[neat-freak规则](C:/Users/22865/.codex/skills/neat-freak/SKILL.md)明确要求“只有用户看完汇报后明确确认可以清场，才执行删除”；最初授权不能替代该次确认。本轮未删除文件/分支/worktree、重命名、停服或覆写旧运行包。

## 遗留与下一步

- `pending`：本次文档PR评审/合入；02整包用户试用；R10缺口、生产账号、干净Windows及全报告等价；清场候选的唯一证据审计与用户确认。
- `out-of-scope`：客户发布、生产部署、全workspace/其他项目审计、平台生成记忆维护及工具链清理。
- warning：旧CI计费未启动、历史股权测试失败及归档EOF警告原样保留；本轮不以修改日志或降低断言消除这些记录。
- 下一会话先核对[当前版本](current-version.md)中主线/Runtime/02身份，再让用户试用六报告入口并按模块提交具体问题。需要清场时先逐项核唯一证据，得到本报告后的明确确认再操作。
