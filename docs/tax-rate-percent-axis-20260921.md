# 税负率暗黑图表百分比轴修正

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #33 的 `707a3c6b39b79ef13074e99639d05a24a6ab1680`。修复前疑点已记于[税负率文字候选](native-ppt-tax-rate-text-20260921.md)，本阶段作为明确的原版显示错误修正，不记为与错误标题一致。

## 现象与修改

原 `CWTJ_DC_SW_ppt::GenSFLPng` 输出的数据为比率乘 100，柱顶标注使用 `%`，非暗黑主题纵轴也写“百分比（%）”；暗黑分支却把同一纵轴标题覆盖成“金额（万元）”。实际 60 张图表中，12 张暗黑图表均复现这个错误。

仅将该分支的标题改回“百分比（%）”，白色文字、坐标轴、背景、随机配色、参考均值、比率与评分全部沿用。其他金额图表的轴标题不改。不是税率、参考范围、评分算法或税务规则变更，也没有增加产品运行依赖。

## 已执行的验收

- Qt 5.9 / MinGW 构建 `tests/legacy-ppt-tax-rate-charts.pro`，调用实际原版生成函数产生 60 个绘图程序：6 种数值状态 × 3/4 指标 × 5 主题。覆盖零指标、负毛利/所得税、接近零、100% 毛利及高费用；部分状态使用累计列。
- 修复前执行真实 Matplotlib 程序，检查实际坐标轴对象而非搜索源码。12 张暗黑图的单位断言失败；其余主题通过。证据保存在 `build/tax-rate-axis-before` 的 `actual.json` 与原始 PNG。
- 修复后重新编译、生成并执行 60 个程序，全部轴标题正确，暗黑轴标题仍为白色。三/四项类别、两组柱值、全部百分比标注、行业均值标注、图题及图幅通过。与修复前记录比较，除 `ylabel` 外所有已捕获数据和文字字段相等；没有声称随机颜色或像素逐一相等。
- 修复前后均由完整旧运行环境生成一份暗黑财务/税务报告，生成成功，合成税务评分均为 96。
- WPS 演示从两份完整税务报告导出实际第 2 页，1920×1080；人工查看可见修复前“金额（万元）”、修复后“百分比（%）”，百分比和坐标文字清晰，图表未裁切。截图与 COM 提供者记录在 `build/tax-axis-visual`，Microsoft PowerPoint 兼容性仍未验证。

## 复跑

在 `build/tax-rate-axis-test` 执行 qmake `../../tests/legacy-ppt-tax-rate-charts.pro` 及 mingw32-make。回仓库根目录：

```text
build/tax-rate-axis-test/release/legacy-ppt-tax-rate-charts.exe build/tax-rate-axis-after
<existing-oracle-python> -I -X utf8 tests/legacy-ppt-tax-rate-charts.py build/tax-rate-axis-after
```

可选第三参数 `build/tax-rate-axis-before` 会对照之前保存的真实绘图对象。复现修复前失败须使用基线版本的生成器；不可让当前生成器制造假冒原版错误证据。

按旧入口测试命令以主题 `7` 生成修复前后完整报告后，运行：

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tests/legacy-ppt-tax-rate-axis-visual.ps1 -BeforeDirectory build/tax-axis-dark-before -AfterDirectory build/tax-axis-dark-after -OutputDirectory build/tax-axis-visual
```

私有模板、运行环境、报告和截图不提交。原生税负率图表、完整财务/税务原生入口、HTML/PPTX 全内容及十套完整报告视觉验收仍未完成；原六项主线仍有四项未关闭。
