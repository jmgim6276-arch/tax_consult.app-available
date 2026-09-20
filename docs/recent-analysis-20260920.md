# 财务最近成功分析与会话隔离

关联 [Issue #16](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)，复用 #11、#13、#15。基于 `1079458`（P0 清单 PR #4），该 PR 又基于 `d560eda`（阅读层 PR #3）。这是 P1 的首个独立功能批次，不是 P0–P8 全部完成。

## 行为

- 财务首页上方显示本次运行的最近成功企业、报告期间、分析时间和业务参数，下方保留新分析表单。初次运行显示无成功分析；进入模块不会创建假数据。
- 展示营业收入、营业成本、销售/管理/研发/财务费用、税金及附加、净利润和净利率。金额来自同一分析快照的利润表本期字段，显示利润表自身的元/万元单位；不使用资产负债表单位缩放它。口径和来源在结果页可查找/复制。净利率仅为同口径净利润/收入的百分比，不增加阈值判断。
- 旧模型部分字段以 0 同时代表缺项或真实零值。本批采取保守显示：这些值显示“该项可能为零或缺失，请核对源表后确认”；不声称已修复解析器的来源/缺失标记。单位未知、非有限值和不可计算比率也不给伪造零值。
- 修改新文件/参数、校验失败、分析失败、取消及过期回调均不替换最近成功结果。新的有效成功结果才替换概览。同一结果返回后保留阅读位置；查看旧结果时切换主题仍可导出旧快照。
- 补“打开所在文件夹”，沿用生成、自动调用默认程序、再次打开、失败重试。生成失败后明确标注可以打开的是上次成功文件；文件移动/删除与外部打开失败分别提示。
- 取消使当前请求 ID 失效并恢复操作；已经开始的后台计算/导出可能继续收尾，回调不再更新页面或自动打开文件。本批没有增加强制终止解析/渲染进程的功能。
- 退出账号立即清空文件分析表单、阅读内容、最近结果和导出路径，后台清理排入同一工作线程；无需等待网络退出响应。账号变化也清空。已导出文件不删除。关闭程序后只保留原有外观/字号偏好，不持久化分析内容。

## 快照与线程

`AnalysisSummary` 带只读快照的生命周期句柄；UI 仅保存句柄与显示数据，不读取领域数据或计算税务规则。适配器用弱引用按 analysisId 查找结果，新的验证/Review 不清除仍由界面持有的旧快照；被丢弃的回调释放句柄，不留下可再次导出的孤立快照。会话清理清空适配器索引及验证数据。请求序号不会在清理时归零，避免旧回调与新会话碰撞。

调用 Review 的非 UI 客户端需要持有返回的 `AnalysisReviewResult` / `AnalysisSummary`，直到导出完成。仅留下 analysisId 而释放结果，不再保留计算数据。相关集成测试已更新。

## 已执行的验证

- Qt 5.9.0 / MinGW 5.3 完整 `business_engine + account_client + account_local_rehearsal` 编译，版本 `0.3.3.920`，退出 0；这是本机开发编译，不是签名安装包或干净 Windows 验收。
- `analysis-workspace-state-test`：原参数/主题快照、陈旧验证、下一企业参数清理通过。
- `analysis-result-flow-test`：最近结果保留/替换、重复点击、错误重试、取消分析/导出、过期回调、中文路径、文件夹打开、账号清理保留导出文件通过。测试将工作区放入与 MainWindow 相同的 QScrollArea，避免直接顶层窗口被首页最小高度撑大所引起的伪阅读位置变化。
- `analysis-review-integration`：合成工作簿通过真实 Calamine；财务/税务 HTML 导出、失败的新验证/Review 后继续导出旧结果、新候选结果不挤掉旧结果、丢弃候选后失效、会话清理后失效通过。导出内容的完整三格式对照不属于本项结论。
- `verify-analysis-overview.py`：元、万元、负利润、零值、缺费用项目共四组合成工作簿通过；源文件只读，变体及 JSON 位于忽略目录 `build/overview-fixtures/`。
- 隔离 Django/Waitress/SQLite + Qt/WinHTTP/DPAPI 账号回归 40 PASS，退出 0；包括网络响应前立即清空表单。证据 `build/desktop-account-verification/33002bdd8147/receipt.json`；未访问生产数据库/客户财务文件，无截图，账号字段白名单和财务数据不外发检查通过。本轮该账号测试未启用四格式报告子项；财务导出由上述独立集成测试验证。
- 静态头文件、适配器、输入管线、UI 壳检查与 `git diff --check` 通过。静态检查不等于编译或业务规则核准。

复现概览变体：先用 qmake/mingw32-make 构建 `tests/analysis-review-integration.pro`；将 Qt bin 和 MinGW bin 加入 PATH。开发环境需 openpyxl，产品不依赖它。

```powershell
python tests/verify-analysis-overview.py --fixture <既有合成财报.xlsx> --parser <excel-parser.exe> --test-exe <analysis-review-integration.exe> --output build/overview-fixtures
```

原生阅读/几何检查用 `tests/run-reading-view-test.ps1 -QtRoot <Qt kit> -MingwRoot <MinGW kit> -Scale <1|1.25|1.5>`，覆盖 1120×720、1360×860、超长合成企业名、9 项指标、200% 字号/查找及全部导出按钮，另检查首页新分析按钮可滚动到达。最终 1、1.25、1.5 各 10 PASS / 0 FAIL（含初始化/清理），证据为 `build/reading-view-test/test-1.log`、`test-1.25.log`、`test-1.5.log`。缩放配置不是 Windows DPI 的视觉验收。

## 未决

视觉检查历史 2/2 额度已用，本批没有新增截图或视觉通过结论；待追加最多两轮原生截图复核授权及用户试读。遵守 Impeccable："Additional rounds require the user's approval." 功能/几何验证不扩张为视觉验收。

P1 完整的财务明细/依据和上下文帮助仍待补齐；发票首页与三格式、统一新主题、Chromium PDF、52 场景逐项行为核对、专题三格式/注销回填、逐模板合同填写及最终内部包均未在此批实现。P0 的完整素材用途核对仍 pending。后续按 [总清单](legacy-parity-20260920.md) 继续独立 PR，不把此次通过改写为整份计划完成。
