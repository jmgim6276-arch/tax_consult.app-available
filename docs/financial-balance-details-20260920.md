# 资产、负债和权益明细（Issue #23）

需求：[caishui-suiyue #23](https://github.com/jmgim6276-arch/caishui-suiyue/issues/23)。基于 #22 / [PR #8](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/8) 的 `faf27b3`，独立分支 `feature/financial-balance-details-20260920`。

结果页增加资产、负债、所有者权益明细章节，复用当前白灰蓝阅读区。每个原表项目包含期初/期末金额、真实列名、各自来源、原名、单位、差额与变动率。22 个 #21 清单项目保留稳定 ID；源表缺失时写明原因，其他识别到的项目全部列出，不以固定行名单截断明细。

## 实现边界

- `AnalysisDetailComposer` 在 Adapter 构造成功分析快照时准备显示数据。结果控件只排版，不解析金额、不运行风险规则、不修改报告生成器。
- 差额和变动率采用已有 `AnalysisReportComposer::MakeRow` 的数值口径：`期末 − 期初`、`(期末 − 期初) / |期初| × 100%`。期初零不计算变动率；任一金额或单位未确认时不计算差额/变动率。没有引入“明显增长”等额外阈值判断。
- 所有标准 ID 与 #21 内容清单一致。显式处理资产总计、负债总计、股东权益等已知名称别称；原项目和源位置保留。无法规范关联的项目按原分组完整列出，不猜成标准科目。重复规范项保留独立锚点。
- 100 行合成测试暴露旧 `IsChineseStr` 会丢弃包含数字的项目名。修改前先保存 [额外样例特征基线](../tests/balance-details-baseline.json)。来源采集随后改为遍历已确定的项目列；原数值模型和风险输入不变。因此可以复核这些原表项目，但不能声称它们已被旧分析规则完整采用。
- 沿用 ReadingView 的定位、文字查找、复制和缩放。同一分析 ID/正文返回时不重建文档，新结果重置定位。正式报告保存与导出仍引用原快照。

## 已执行检查

- Qt/MinGW 编译通过。真实 Calamine/PDFium 路径的 34 个 #22 样例重跑，旧金额、单位、评分与风险项和特征基线相同。
- 明细逐项核对原 22 个项目的双列金额、单位、来源与变动率；独立零值、缺项、100 行长项目样例通过。长表实际获得 122 行，100 行原名、负数及零基数理由均逐项断言；缺失货币资金不伪造 C5/D5 地址。
- Qt 阅读测试在默认、`QT_SCALE_FACTOR=1.25`、`1.5` 各 11 PASS，包含 100 行新明细查找/复制、200% 缩放原文不变、返回位置和新结果清空；既有 1120×720 / 1360×860 几何检查继续通过。比例环境变量不等于实际 Windows DPI 视觉验收。
- 结果流程测试已把明细装入模拟快照，再验证失败/取消保留、陈旧回调、重复导出、成功替换与退出清理；通过。静态检查按 PR 的实际 CI 状态记录。

证据位于忽略目录 `build/balance-details/`，阅读测试默认日志为 `build/reading-view-test/test-23.txt`。复现先运行 `tests/prepare-balance-details.py <合成 A.xlsx> <输出目录>`，编译 `tests/financial-values-test.pro`，分别对 #22 样例目录及新目录输出 JSON，再运行 `tests/verify-financial-values.py` 和 `tests/verify-balance-details.py`。UI 检查编译运行 `tests/reading-view-test.pro` 与 `tests/analysis-result-flow-test.pro`。

## 待验收

首次提交时视觉额度 2/2，未新增截图，该 PR 保持 Draft。后经用户批准完成 #23–#25 的追加两轮原生 Qt 复核，记录见[统一复核](financial-visual-review-20260920.md)。最终仍为 `fix`：长文换行、查找定位及外层滚动已改善，最小窗口资产首屏仍无完整金额行，不能宣布视觉通过。#24 与 #25 已由独立 PR 接入；独立安装包、无开发环境验证、合并和客户发布不在本次交付中。
