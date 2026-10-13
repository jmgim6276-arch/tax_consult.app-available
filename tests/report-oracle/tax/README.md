# 税务 HTML 定向原版对照基线

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。复用 `tests/tax-report-oracle/` 的原版源码校验、独立 pyecharts 2.0.8 序列化与离线浏览器比较；不复制第二套图表编译器，不改变产品规则。

## 样例与边界

完整定向矩阵：4 种合成状态 × 4 个种子 × 6 种主题 = 96 组。输入构造在 [paired.cpp](../../tax-report-oracle/paired.cpp) 的 `focused` 分支，可执行且无需客户文件。行业为快消零售、一般纳税人、小微企业、城区；单位元，期间 2026 年上半年。所有样例基于同一基础报表，应交税费期初/期末为 12,000；无城市维护建设税输入。

| sample | 合成状态及主要本期金额 | 必须命中的原规则枚举 | 现有规则总分 |
| --- | --- | --- | --- |
| 0 | 无扣分基线：收入 1,200,000，成本 720,000，销售/管理/财务费用 90,000/110,000/12,000，所得税费用 18,000 | 观测的税负率/成本费用枚举集合为空 | 100 |
| 1 | 高毛利、低费用、高税负：收入不变，成本 120,000，三项费用各 1,000，所得税费用 120,000 | `eswfx_gmll_dfyl_gsfl` | 69 |
| 2 | 低毛利、高费用、低税负：收入不变，成本 1,188,000，销售/管理费用 600,000/300,000，所得税费用 0 | `eswfx_dmll_gfyl_dsfl` | 57 |
| 3 | 本期和比较期收入为 0，保留成本 720,000 | `eswfx_yysris0_yycbg`（不同于 `eswfx_yysris0_yycbgg`） | 83 |

这些是现有规则与渲染行为的合成样例，不是会计核准的完整财报或现行税法正确性证明。无风险在此指规则没有扣分、得分 100；原版会为了展示平衡填充 `vecWeak`，所以不能以该向量为空断言无风险。该原版行为原样保留。

枚举并不是 `SWFX_RESULT` 的直接字段。测试只在临时 `controlled-swtjzb.cpp` 中观察实际 `vecSFLZB_FX` / `vecSRCBFY_FX` 分支，断言真实命中，不修改规则或强制注入结果。元/万元、年度、负值仍由既有 240 组矩阵覆盖，此定向矩阵不取代它。

`fixtures/` 保存 21 组：四场景各四种子取活泼主题，加无扣分场景 seed 0 的另外五主题。每组保留图表 DSL、独立原版序列化配置、完整原版等价模板及分数/枚举元数据；SHA-256 固定字节，`.gitattributes` 禁止换行转换。包含 95 个图表，覆盖 bar/line/pie/bar3D。

## 独立性与随机控制

`prepare.mjs` 校验原始 `cwtjdcsw.cpp/.h` 的固定哈希，在忽略目录生成原版和候选测试副本。整型随机入口和章节 shuffle 使用相同种子，仅测试副本改变随机来源。保留原版静态样式分支的调用顺序，因此复现固定样例需完整按矩阵顺序执行，不能单独跳到中间样例。

候选每例只调用一次真实 `HistoricalTaxRenderer::Build`。测试副本末尾的只读 `OracleCapture` 获取这次调用生成的 DSL/模板，不另外调用源生成器扰动静态状态。原版则独立输出 Python DSL；模板先与原版逐字比较，随后由 **pyecharts 2.0.8** 执行原版 DSL 和 Python f-string 得到参考配置/HTML。捕获脚本拒绝其他 pyecharts 版本。产品仍无 Python 依赖。

## 运行

先将 Qt 5.9 / MinGW 5.3 的 bin 加入 PATH；源码归档在 Git 外解压。命令从仓库根目录执行。

```powershell
npm.cmd ci --prefix tests/tax-report-oracle
node tests/tax-report-oracle/prepare.mjs C:/path/to/extracted-source
Push-Location build/tax-paired
qmake.exe tax-paired.pro CONFIG+=release
mingw32-make.exe -j4
Pop-Location
# 图表编译器按 tests/tax-report-oracle/README.md 构建。
$env:QT_QPA_PLATFORM = 'offscreen'
./build/tax-paired/release/tax-paired.exe "$PWD/build/tax-focused" --focused
./build/oracle-python/Scripts/python.exe tests/tax-report-oracle/capture.py build/tax-focused --focused
node tests/tax-report-oracle/check.mjs build/chart-compiler/release/historical-chart-compiler.exe build/tax-focused focused
$env:TAX_EXPECTED_CASES = '96'
Remove-Item Env:TAX_CASE_PREFIX -ErrorAction SilentlyContinue
node tests/tax-report-oracle/browser.mjs build/tax-focused build/tax-focused-browser
node tests/report-oracle/tax/check.mjs build/chart-compiler/release/historical-chart-compiler.exe build/tax-focused
```

最后一条命令同时检查固定捕获及本次实时生成的模板、DSL、评分和枚举元数据；省略 `build/tax-focused` 则仅运行固定夹具图表回归，不能宣称测过当前源生成器。回归检查从不重写期望值。

有意更新基线时，先完成独立原版对照和变更审阅，再显式运行 `node tests/report-oracle/tax/retain.mjs build/tax-focused`；检查 Git 差异。不要在 CI 或普通验证前自动调用此捕获命令。

## 验收维度

引用 [report-parity.md](../../../docs/report-parity.md)：同一合成数据、业务参数、主题及受控随机选择，核对章节、表格列名、数据序列、图表种类、图例、单位、零负值、主题颜色、版式、详细段落及评分。

- 源码层：完整模板原版逐字对照，断言枚举与有/无扣分状态；真实公共渲染接口生成最终 HTML。
- 图表层：全配置/数据、坐标轴、图例、尺寸、主题、颜色和回调 AST 比较，数值零容差。本税务矩阵没有词云 RGB 排除项。
- 浏览器层：章节数和标题顺序、表头/完整表格 HTML、全文、内联脚本、主题样式及计算后的颜色/字体、Chart.js 配置、ECharts 类型/尺寸、实际评分；禁止外网请求、缺资源和脚本错误。CSS/DOM 和图表尺寸对照不等同于全页像素级版式验收。
- 既有 240 组继续检查零、负值、年度、单位转换及跨主题评分一致性；新定向矩阵也检查同一状态/种子的六主题评分不变。

2026-09-21：Qt 实际编译通过；96 组模板与 438 个 ECharts 配置零差异，96 组离线浏览器对照零差异；21 组固定捕获及本次生成对照通过，篡改分数和图表数据均被拒绝；原有 240 组重新通过公共渲染接口生成并完成独立配置对照。完整浏览器结果记录于本工作区 `build/tax-focused-browser/browser-comparison.json`。原版已知异常字形仍按 [2026-09-20 记录](../../../docs/tax-html-verification-20260920.md) 保留，不能把等价对照当成视觉缺陷全部清零。
