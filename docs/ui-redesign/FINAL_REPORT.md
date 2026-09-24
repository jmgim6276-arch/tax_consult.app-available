# U0–U6 Qt 重设计内部验收报告

日期：2026-09-24；关联 [U6 Issue #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47)。执行包的 [55 项 A01–F08 验收矩阵](U6_ACCEPTANCE.md)：**44 Pass、0 Fail、8 Blocked、2 NotApplicable、1 NotRun**。本阶段状态为**部分完成，待用户验收与缺口补齐**；U7 未启动。`Pass` 是表中所列输入与环境的实测，不代表所有场景与旧录屏逐页同形，也不代表旧税法内容经现行政策审定。

## 工程与实际运行身份

- 真正的应用源码根：`C:\Users\10255\.paseo\worktrees\1j4cssp1\melodic-tiger`；Qt 5.9 Widgets / MinGW 5.3 i686，仍用原 `SmartTaxEngine`、财税分析链和授权接口，没有网页替代项目。
- U6 交给用户的内部候选：`C:\Users\10255\Documents\财税分析工具验收\U6_蓝白界面_内部候选_2\START.cmd`。应用代码来自 U5 `074b117969d80b6091c74a8ed62ac4d90838ba6f`；U6 在其上只新增验收测试、候选整理脚本与文档。编译沿用基线 `-ffloat-store`。候选 manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`，EXE SHA256 `a6a7ca455bf9441c5f6599fb46d4ef9fbc2f94ffd8b539b2d3ee268fff7fe1a6`。开发候选及中文路径测试副本分别通过包级验证；最终入口从已验清单逐文件哈希复制、无运行日志，为保持该状态未再次启动。旧 `_2` 完整包没有修改，身份与回退见 [运行说明](RUNBOOK.md)。候选是内部核验包，不是客户发布包。
- 受保护差异审查：从 U0 起点到 U6 的 `SmartTaxEngine`、历史税务/财务规则、税率、授权逻辑和报告生成正文文件没有未经批准的修改。U3/U4/U5 的改动在 Qt 展示、资源可达性及测试；本阶段另加构建/验收材料。源代码、运行包、文档、仓库规则、宿主记忆与工作区残留已按 `neat-freak` 核对：AGENTS.md 未改、无已授权记忆改写；忽略的中间构建/失败证据保留，没有清理旧包或用户文件。

## 本轮实测

| 检查 | 结果 | 证据 |
| --- | --- | --- |
| 原口径全业务编译 | Qt 5.9 / MinGW 5.3 i686，`release business_engine -ffloat-store`，退出 0；原业务源码存在未使用变量等历史 warning | `logs/u6-floatstore-build.log` |
| 内部候选清单 | 基线 5518 程序/资源文件与新 EXE 分别校验；最终入口无 `syylog`，候选 manifest/EXE 哈希如上 | `logs/u6-finalize-package.log`、`logs/u6-final-handoff.log`、`evidence/u6-internal-report-summary.json` |
| 包级 Windows 验证 | 清除开发环境变量/PATH 后，开发候选和中文路径测试副本各自加载 Windows Qt 插件、校验 149 文库/1506 合同及 Excel/PDF/PPT 资源，并实际生成四类匿名报告，均退出 0。首轮文件大小：财务 HTML 81,142 B、税务 HTML 102,695 B、财务 PPTX 2,130,942 B、税务 PPTX 3,598,429 B；两次报告的原版随机选择使字节大小不同 | `logs/u6-bundled-windows.log`、`logs/u6-documents-bundled-windows.log`、`evidence/u6-internal-report-summary.json` |
| 算税与原版基准 | QtTest 28 Pass、0 Fail、0 Skip；54 场景请求/结果、来源说明、历史 worker 414/表格 924/工资 88 组、报告 269 组等回归通过。剪贴板在本次桌面会话不可用，复制断言显式跳过 | `logs/u6-smart-tax-test.log` |
| 财税/票据 | 工作区请求生命周期测试退出 0；合成双财报经 Calamine 输出四份 HTML/PPTX；合成进销项 XLSX 输出真实 HTML/PPTX，缺字段/冲突/损坏/不存在输入与不可写目录拒绝 | `logs/u6-analysis-state.log`、`logs/u6-financial-smoke.log`、`logs/u6-invoice-integration.log` |
| 资料、账号与 U5 界面 | 资料 QtTest 16 Pass；UI 壳、业务源码和本地演练账号版编译退出 0，原文两处可读/可查，三处动画缺源明确显示 | `logs/u5-library-test.log`、`logs/u5-verified-*.log`、`U5_LEDGER.md` |
| 原生截图与尺寸 | Windows 当前屏幕 2560×1440，Qt 96 DPI/ratio 1；三个目标窗口实际/截图均为 1248×828、1366×768、1920×1080；未见首页控件重叠或裁切，1920 留白明显 | `screenshots/u6-native-*.png`、`logs/u6-smart-tax-test.log` |

四份报告只证明真实输出、资源和包结构；财务 HTML、税务 HTML、财务 PPTX、税务 PPTX 的原版同输入/跨格式和固定模板逐页范围分别以 `docs/report-parity.md` 为准，不能由包级生成成功推出等价。

## 已交付功能与仍未完成

- U0 核对真实 Qt 基线；U1 映射七项导航与 24 卡；U2 两个可计算样板及用户选定 B 蓝白色和独立结果空态；U3 54 场景与会话草稿自动回归；U4 财税四阶段/真实进销项分析及三个缺接口页签；U5 149 文库、1506 合同、真实资源/权限提示及五个可追溯说明入口。以上各阶段 Draft PR 与本阶段依赖在 `docs/current-version.md`。
- 阻塞项（矩阵 **D11、E01、E04、E06、E09、E10、F04、F05**）：当前桌面剪贴板和取消/外部程序链路未完成手动验收；财务 PDF 正例、全报告严格等价、正文全文索引、生产账号、三处只有动画的说明正文、全场景长内容及完整键盘焦点巡检未完成。课程素材/播放器和票据另三项接口当前缺失，页面只说明真实状态。`F03` 的 125%/150% 原生 DPI 环境未运行。
- U3 原录屏逐页外观仍未验收：居间费的六独立结果区与当前单份历史 HTML 不能无依据拆分，独立股权窗口及多数非样板页尚有差异。U6 宽屏截图是可达性证据，不覆盖原版 1248×828 逐页视觉结论。U7 的拖拽、GIF、动画和深色适配等待 U0–U6 可用版本获用户确认后再单独决定。

## 修改与移交

U6 新改动仅为 `tests/smart-tax-test.cpp` 原生尺寸/DPI 截图槽、`scripts/finalize-ui-redesign-candidate.py` 清单整理校验、`docs/ui-redesign/` 的验收矩阵/运行说明/日志/截图及版本文档。U5 代码文件和原始来源见 [U5 台账](U5_LEDGER.md)。源码回退到 `checkpoint/20260924-ui-redesign-u5-resource-help`；运行包回退到未改动的 `_2` 完整目录，核对原 manifest 后从其 `START.cmd` 启动，不混用单一 EXE。下一步由用户核对聊天内真实 Qt 截图及上述 Blocked 范围；若要达到原样视觉/全业务验收，先补来源和接口并逐项复测，再决定是否合并或启动 U7。当前无合并、生产部署或客户分发。
