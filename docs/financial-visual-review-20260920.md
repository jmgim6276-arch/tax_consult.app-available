# #23–#25 财务明细与依据：追加两轮原生 Qt 复核

关联 [#23 资产负债明细](https://github.com/jmgim6276-arch/caishui-suiyue/issues/23)、[#24 收入利润明细](https://github.com/jmgim6276-arch/caishui-suiyue/issues/24)、[#25 依据关联](https://github.com/jmgim6276-arch/caishui-suiyue/issues/25)。以 [PR #11](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/11) 的 `4656b83cf68fa55e8d970e992d40208a66315907` 为基线，分支 `verify/financial-details-visual-20260920`；依赖 PR #9 → #10 → #11 的实现，不合并或改写上游。

用户明确批准“追加两轮，统一复核 #23#25”。本轮按连续的 #23–#25 范围执行，历史两轮加追加两轮共使用 4/4；没有增加第三轮追加截图。第一轮独立 finish review 为 `fix`。第二轮复核仍为 **`fix`**：查找、横向溢出和利润标题修正通过，最小窗口的资产明细首屏密度仅部分改善。源码以 Draft 交付，不能宣布整体视觉通过。

## 检查环境与证据范围

- Windows 原生 `windows` Qt 平台插件，Qt 5.9 / MinGW 5.3；主程序的 Fusion 风格、Microsoft YaHei UI、QSS 与 HighDpiScaling/HighDpiPixmaps。
- 当前 Windows 屏幕 2560×1440、可用桌面 2560×1392、逻辑 DPI 96、DPR 1。1120×720 和 1360×860 为窗口客户区逻辑尺寸。
- 补充 `QT_SCALE_FACTOR=1.25/1.5`，检查相同逻辑窗口；这不是改变 Windows 显示设置，不等于完成其他真实 Windows DPI 或无开发环境验证。
- `financial-visual-test` 使用实际 `MainWindow`、五模块导航、`AnalysisWorkspace`、`AnalysisResultWidget`、`ReadingView`。真实 Calamine/PDFium + Adapter 的合成样例结果序列化后送入结果页，未重算/改写金额、单位或结论。仅替换验证用分析 ID、固定时间、附加“合成数据”标识，压力场景使用长合成企业名。
- 捕获的是本程序客户区原生 Qt 像素 `QWidget::grab()`；未调用分析控制器、账号服务、更新器或外部导出程序。它是原生 UI 验证工具，不是已运行完整账号产品的证明。查找、复制、快捷键、嵌套依据跳转、返回和会话行为另由功能测试证明。
- 本地输入、JSON、PNG、日志和程序产物保留在忽略目录，不提交客户资料、商业许可或旧运行目录。版本库保存复现工具、测试、两轮 manifest/源文件/程序/截图 SHA-256 索引和复核结论。截图不是新增产品栅格资产。
- 此次为既有白灰蓝 Qt 界面的局部延伸，无新主题、comp 或概念选择。没有适用的 web/iOS/Android detector；复核依据原生界面约定。

## 两轮截图矩阵

每轮只批量捕获以下 13 项，第二轮覆盖相同正式路径，第一轮副本预先归档。独立 reviewer 两轮均读取全部 13 张；父代理复读已有截图不增加轮次。

| 场景 | 逻辑尺寸 | 缩放配置 | 合成输入 / 定位 |
|---|---|---|---|
| 首页关键指标 | 1120×720、1360×860 | 原生、1.25、1.5，共 6 张 | A.xlsx |
| 长资产表 | 1120×720 | 原生 | balance-long.xlsx / balance，含 100 个长项目 |
| 混合单位利润表 | 1360×860 | 原生 | B-mixed.xlsx / income |
| 净利率依据 | 1120×720 | 原生 | A.xlsx / basis-net-margin |
| 长企业名、查找后放大 | 1120×720 | 原生、1.5，共 2 张 | 查找“合成待核对长项目 099”，200% 字号 |
| 缺失费用 | 1360×860 | 原生 | missing.xlsx / fin.is.dcwfy |
| 累计比较列 | 1360×860 | 原生 | income-cumulative.xlsx / income |

正式路径 `.impeccable/review/financial-20260920/`；历史副本及哈希为 `build/financial-visual/round1/`、`round2/`。同目录上一级保留构建和功能日志。版本库保留独立 reviewer 的[第一轮发现](financial-visual-round1-20260920.md)、[最终逐项判定](financial-visual-round2-20260920.md)和[两轮证据索引](financial-visual-evidence-20260920.json)。

## 发现、修复与最终范围

| 第一轮问题 | 本次改动 / 第二轮证据 | 结论 |
|---|---|---|
| 查找显示“已找到”，200% 缩放后正文不含高亮命中项 | 等待富文本表格重排，按匹配起点重新定位；查找行改变视口后再定位一次。显式章节跳转、返回及文档替换使旧定位回调失效。两张压力截图显示完整高亮 | resolved |
| 导出区占高，长企业名加查找出现外层滚动，最小资产首屏无完整金额行 | 次级打开/目录/取消操作与导出标题同行，生成按钮与类型/格式同行，主题及状态仍保留。全部 13 项外层滚动为 0，普通最小正文 258→302 像素；但资产首屏仍只到“流动资产：” | **partial，保持未通过** |
| 放大后来源长文横向溢出 | 采用优先词边界、必要时字符换行；保留原文与表格两金额列。全部 13 项正文横向滚动最大值为 0，150% 配置压力图无横向条 | resolved |
| 利润章节紧邻重复标题 | 单个利润明细节省略重复小标题，锚点保留在期间/单位行；多节仍保留各自标题。普通及累计两图保留列名和累计口径提醒 | resolved |
| 文档仍称未授权追加检查、仅两章节、没有文件夹动作 | 更新 DESIGN、sidecar 与 surface 记录，保留旧检查为历史，区分账户页等其他表面的未决项；最终 reviewer 已核对 | resolved |

压力场景第二轮原生正文高 214、匹配垂直范围 24–191；Qt 1.5 配置正文高 223、范围 24–187，完整位于视口内。最小窗口首条资产金额行仍不可见，不能以滚动条消失替代首屏验收。

## 实际功能验证

- 修正前原生 `reading-view-test` 12 PASS / 1 FAIL：长企业名加查找产生 14 像素外层滚动。此前离屏 13 PASS 是历史证据，未覆盖该真实 Windows 问题。
- 修正后最终代码重新编译，原生、Qt 1.25、Qt 1.5 各 **13 PASS / 0 FAIL**（含初始化/清理）。覆盖正文/金额保留、查找与复制、键盘快捷键、缩放边界、同文档保位/新文档清空、长表/长文、各依据链接及嵌套返回。新增“查找末行→100%→200%”后完整匹配仍在视口内，以及尚待执行的查找定位不能覆盖显式章节跳转的断言。
- 实际 MainWindow 无截图几何检查和第二轮捕获内断言：13 个场景窗口尺寸一致、外层滚动与正文横向滚动均为 0，两项 200% 查找命中项完整可见。此检查**尚未断言首条金额行的视口位置**，其不足由视觉复核发现，不计为通过。
- `analysis-result-flow-test` 原生运行退出 0：两阶段分析、四种格式/类型选择请求、不可变快照、再次打开 URL、失败/取消/陈旧回调/下一企业保护。测试用打开回调不代表已验证外部程序启动。
- 本轮重新采集真实 Adapter 的 34 个 Excel/PDF 基础输入、4 个资产明细变体、3 个利润变体。`verify-financial-values.py`、`verify-balance-details.py`、`verify-income-details.py`、`verify-financial-basis.py` 全部通过：24 个利润字段、22 个标准资产行加 100 长项目，真实零/缺项/负值/独立单位/累计语义保留，192 条实际依据的标题、标识、金额、单位与目标一致。
- 头文件 include、UI 壳结构静态检查、`git diff --check` 通过；证据 JSON 的最终源文件哈希、两轮 13 图尺寸/DPR 及第二轮几何与当前文件一致，design sidecar JSON 可解析。
- 本次未修改解析或财税规则，没有重跑正式报告三格式生成/打开验收；之前的报告特征对照仍见各阶段记录。静态检查不代替上述编译、运行或视觉证据。

## 复现

使用已有 Qt/MinGW、Calamine/PDFium worker，以及开发测试依赖 openpyxl/reportlab。`$workerDirectory` 指向同时含两个解析 worker 和 pdfium.dll 的已核验目录；不增加 App 依赖。每条命令须检查退出码，切勿把 PowerShell 对 qInfo 的 stderr 包装误报为进程失败。

```powershell
python tests/prepare-financial-values.py build/financial-values/fixtures
python tests/prepare-balance-details.py build/financial-values/fixtures/A.xlsx build/balance-details/fixtures
python tests/prepare-income-details.py build/financial-values/fixtures build/income-details/fixtures
# 在 build/financial-values/compile 编译 tests/financial-values-test.pro，随后从仓库根目录：
build/financial-values/compile/release/financial-values-test.exe build/financial-values/fixtures $workerDirectory build/financial-visual/sources/base.json
build/financial-values/compile/release/financial-values-test.exe build/balance-details/fixtures $workerDirectory build/financial-visual/sources/balance.json
build/financial-values/compile/release/financial-values-test.exe build/income-details/fixtures $workerDirectory build/financial-visual/sources/income.json
python tests/verify-financial-values.py build/financial-visual/sources/base.json build/financial-values/fixtures
python tests/verify-balance-details.py build/financial-visual/sources/base.json build/financial-visual/sources/balance.json
python tests/verify-income-details.py build/financial-visual/sources/base.json build/financial-visual/sources/income.json
python tests/verify-financial-basis.py build/financial-visual/sources/base.json

# 在 build/financial-visual/compile 编译（不执行截图）：
qmake ../../../tests/financial-visual-test.pro
mingw32-make -j4
# 返回仓库根目录，PATH 包含 Qt/MinGW：
$env:QT_QPA_PLATFORM='windows'
build/financial-visual/compile/release/financial-visual-test.exe --probe
build/financial-visual/compile/release/financial-visual-test.exe build/financial-visual/sources .impeccable/review/financial-20260920 native --check-only
```

`--check-only` 不生成截图或覆盖 manifest；去掉它会生成该缩放配置下的截图，属于新增视觉轮次，当前额度已用尽。1.25/1.5 分别设置对应 `QT_SCALE_FACTOR` 并传同名第三参数；原生配置须先移除该环境变量。阅读功能测试编译 `tests/reading-view-test.pro`，运行时可用 `-o <日志>,txt`；流程工具编译 `tests/analysis-result-flow-test.pro`，通过标准输出重定向保存日志（不支持 QTest 的 `-o` 参数）。

## 未决项与下一步

下一轮应先增加不截图的“资产章节首个项目名及期初/期末金额完整位于视口内”断言，压紧资产章节的标题、期间/单位与比较口径排布；保留比较警示和正文可读字号，不靠隐藏说明或继续缩小正文完成。通过后一次性重拍同矩阵，并只复核本次剩余密度问题及修改可能影响的定位。

[impeccable 的 Verification budget](C:/Users/10255/.codex/skills/impeccable/SKILL.md#verification-budget) 明确要求 “Additional rounds require the user's approval”。追加两轮已用完；进一步视觉修正/捕获需新授权。本次停止该视觉迭代方法，继续完成测试、证据与 Draft PR 交付。没有合并、生产部署、客户分发、新安装包或无开发环境验证；原规则“待核准”及独立规则修正候选不因视觉检查变为已核准。
