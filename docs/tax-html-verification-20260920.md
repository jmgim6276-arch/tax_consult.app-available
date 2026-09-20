# 税务 HTML 接入复核与通用回退

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本轮从 `d560eda7eb8ca39b779f8d2cd4cb46ef79286a94` 建立独立工作区。

## 基线核实

用户描述的税务适配已由 `dcfbd11261312906aab015fb77ad7a0fd33edbcb` 实现，并包含在本轮基线中。`app/historicaltaxsource.*` 保留原生成器，`app/historicaltaxrenderer.*` 接收 `CWBB`、`SWFX_RESULT` 和业务参数；`HistoricalHtmlRenderer` 复用 `HistoricalChartCompiler` 并将依赖定位到本地 assets。`NativeReportRenderer` 负责 UTF-8 文件和资源落盘。原先只有生成失败后终止，没有通用 HTML 回退。

本次从本地原始 zip 解压 `cwtjdcsw.cpp/.h` 至忽略目录 `build/archive`，经现有 `prepare.mjs` 固定 SHA-256 校验后重新对照，未将归档或报告产物加入 Git。

## 原版行为核对

- 章节：税负率、往来款、收入成本费用、所有者权益、资产、应交税费六板块按普通账号的原随机顺序排列；随后利润收益分析和税务健康度总结。随机章节、措辞和颜色保持原行为。
- 图表：从财务模型取本期/比较期或期初/期末数据，沿用柱图、折线、饼图、3D 柱图分支及混合绘制；评分环图、雷达图等原 Chart.js 内联脚本也保留。编译器已支持这些 DSL，本轮无需扩展。
- 表格：税负率指标采用“指标名称、值、说明、计算方法”四列；往来款风险表采用“科目名称、金额(万元)、主要风险点、应对措施”四列；收入成本及费用比较表依 `bSQIsBNLJ` 等条件增减列。原 `GetRightTableHtml` 高亮集合保持：非本年累计的收入成本表第 4 列、费用表按原 `nTemp` 条件指定列；资产表继续用 `GetSWZCTableHtml`，不强制统一列数或颜色。
- 评分：总分直接展示 `SWFX_RESULT.nfs`；80/60 分界控制绿/黄/红展示。维度分展示 `dfs * 10`（满分 10），权重展示 `dqz / 10 * 100%`，沿用原条形宽度、标题、说明和优劣维度。没有重算或修改 `SWTJ_ZB`。
- 主题：使用 `ENUM_Report_Theme` 六选项和 `GetHoleSWHtml`、图表主题、局部深浅配色分支；没有套用财务主题布局。

## 本轮改动

原版税务生成失败时，`NativeReportRenderer` 使用同一 `AnalysisReportDocument` 的通用税务 HTML 与 PNG 图表，并在正文顶部明确标记回退及经 HTML 转义的原因。该报告不属于原版等价验收结果。有效原版输出不增加标记。

无效税务主题仍失败；资源写入、图表创建、HTML 写入失败仍沿用错误返回和本次目录清理，不能作为成功报告交付。财务生成器、税务源码、税务规则和图表编译器均未改动。产品未新增 Python 依赖；独立原版对照复用了已有测试专用 Python/pyecharts 环境。

## 2026-09-20 实测

工具链为 Qt 5.9 / MinGW GCC 5.3 i686。

| 检查 | 本轮结果 |
| --- | --- |
| 原版/候选成对生成器实际编译及执行 | 240 组模板一致，成功生成候选 HTML |
| 独立原版 DSL 配置对照 | 240 组、1,116 个 ECharts 配置零差异；含零收入、负值、年度、元/万元及六主题 |
| 固定夹具回归 | 16 组、78 图零差异 |
| Edge 离线浏览器对照 | `case-0-0-*` 六主题，正文/表格/评分/图表及资源检查零差异；本轮未重新跑全部 240 组浏览器矩阵 |
| 原生报告冒烟编译及执行 | 财务/税务 HTML/PPTX 成功；新增断言拒绝用回退冒充原版测试通过 |
| 回退故障注入测试编译及执行 | 保留 42 分与 120 万元收入、转义错误、丢弃部分原版输出、PNG 存在、仅 HTML 导出、无效主题拒绝、HTML 写入失败清理均通过 |
| 离线资源 | 51 项资源及许可哈希通过 |

复跑命令（先将 Qt/MinGW bin 加入 PATH；构建目录分别运行 qmake 和 mingw32-make）：

```powershell
node tests/tax-report-oracle/prepare.mjs build/archive
# build/tax-paired: qmake tax-paired.pro CONFIG+=release
# build/chart-compiler: qmake ../../tests/historical-chart-compiler.pro CONFIG+=release
# build/native-report-smoke: qmake ../../tests/native-report-smoke.pro CONFIG+=release
# build/tax-html-fallback: qmake ../../tests/tax-html-fallback.pro CONFIG+=release
$env:QT_QPA_PLATFORM = 'offscreen'
./build/tax-paired/release/tax-paired.exe "$PWD/build/tax-paired/cases-240"
# 独立 Python oracle 的 capture.py 步骤见 tests/tax-report-oracle/README.md
npm.cmd ci --prefix tests/tax-report-oracle
node tests/tax-report-oracle/check.mjs build/chart-compiler/release/historical-chart-compiler.exe
node tests/tax-report-oracle/check.mjs build/chart-compiler/release/historical-chart-compiler.exe build/tax-paired/cases-240
$env:TAX_CASE_PREFIX = '^case-0-0-'
$env:TAX_EXPECTED_CASES = '6'
node tests/tax-report-oracle/browser.mjs build/tax-paired/cases-240 build/tax-browser-six-themes
./build/native-report-smoke/release/native-report-smoke.exe
./build/tax-html-fallback/release/tax-html-fallback.exe
powershell -NoProfile -ExecutionPolicy Bypass -File tests/report-assets-regression.ps1
```

生成证据在本工作区忽略目录 `build/tax-paired/cases-240`、`build/tax-browser-six-themes` 和各构建日志中。编译通过，但保留旧源码未使用参数/变量等告警。

## 视觉边界与待查

人工查看正式主题 `case-0-0-2` 的首屏、评分区及对应原版首屏：章节、图形、评分布局相符，评分 93。首屏部分金额数字呈异常字形，原版参考截图同样可见；图表数值标签正常。本轮未证明原因，也未静默改字体、数字或主题。此项应独立调查，不能因正文/图表数据对照一致就宣称全部视觉问题已解决。本轮未做全报告逐页人工验收、Qt 主窗口验收或客户发布。
