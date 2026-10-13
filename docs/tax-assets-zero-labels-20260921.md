# 资产图表同科目零值标签分离

本页保留 PR #54 的修复及失败基线。后续[分组图表修复](tax-assets-grouped-charts-20260922.md)已处理跨科目拥挤并扩展点/线避让；本页 180 图及基线复跑命令属于该历史提交，当前分组零值检查为 300 图。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #53 的 `757e52a81e6a15171f3cbab728c83cf74931c4d8`，本阶段叠加在 `fix/tax-assets-wide-amounts-20260921` 上。仅处理同一资产科目的两期金额都舍入为零时标签覆盖，不修改计算、风险评分、图形轮换、颜色选择或原始金额。

## 修复与边界

原版 Matplotlib 与原生 Qt 图表都把两条两行标签挤在零点附近。保留全部金额、期间前缀和负零文字，在排版前以物理磅数将两期标签分别移至零点上方 8/36 磅。柱体和折线点仍为原来的零值；只要任一期舍入后非零，继续原来的标签逻辑。原生布局同时为移动后的文字留出空间，输出失败仍不覆盖调用方旧结果。

这是明确记录的显示修正，不把有缺陷的原图当成可读性标准。未处理相邻科目之间的标签重叠、长科目横轴名称、单科目折线横向偏移、说明表长文及整份报告装配。五主题、原版路径与候选路径各自核验；产品默认导出入口不切换。

## 已运行的定向检查

- Qt 5.9 / MinGW GCC 5.3 实际编译并执行 `tax-assets-zero-labels`。
- 180 组：1/2/5/6/10/15 科目 × 全部微额/混合微额与常规值/全常规值 × 柱/线 × 五主题。微额输入为期初 -10 元、期末 +10 元，保留原分支的舍入数值及标签，包括折线负零文字。
- 修复前独立门槛实际失败：原生同科目零值标签相交 305 对，原版 305 对，共 610 对；修复后两条路径全部为零。该门槛检查实际绘制文字边界，不只检查偏移参数。
- 180 组金额和标签文字与基线一致；60 组全常规值控制样例的原版/原生标签边界与基线一致。
- 240 组资产图文章节实际生成通过，单科目自动轮换、无资产删除、无效数据及原输出保留检查通过。240 张 PNG 重新渲染字节一致并记录实际标签边界。

- 240 组实际 Matplotlib 模型与原生模型对照、480 对完整章节文件通过；数据序列、标签、刻度、图片放置、全部可编辑内容逐项检查。十张恒定折线光栅检查通过，绘图区坐标差异均不超过 2 px，不声称两种渲染器像素相同。
- WPS 实际导出 120 张修复前后概览（5/15 科目、柱/线、五主题、原版/原生/同图对照）；40 对同一 PNG 页面像素一致。可见样例确认五科目两期零标签已分离，十五科目跨科目拥挤仍存在。COM 注册信息明确为 WPS，不代表 Microsoft PowerPoint 兼容性验收。

- 与 PR #53 的 240 组基线逐项比较：图表业务数据与全部可编辑章节 XML 不变，180 组无零值配对的布局不变。
- 独立整体可读性检查仍返回 1：95 组存在 3,835 条边界相交记录（原版金额 1,290、原版科目名 1,520、原生金额 1,025），基线为 105 组/4,815 条。原生科目名尚未加入自动边界统计，实际页面已确认拥挤；不能把缺少该统计解释为零问题。

本项同科目零值修复验收通过，完整资产图表可读性仍未通过；四项报告级主线状态不变。下一阶段按资产分组绘图，并保持图与明细页对应、完整名称和逐项金额可见。

## 复跑

使用同一编译器、字体与私有模板目录。测试 Python 仅运行原版对照，不新增候选运行依赖。

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/tax-assets-zero-labels.pro
mingw32-make -j4
release/tax-assets-zero-labels.exe ../tax-assets-zero-after
cd ../..
python tests/tax-assets-zero-labels.py build/tax-assets-zero-after build/tax-assets-zero-before
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets-chart.pro
mingw32-make -j4
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-zero-charts
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-zero-charts --bounds-only
cd ../..
python tests/native-ppt-tax-assets-chart-oracle.py build/tax-assets-zero-charts <private-template-directory>
python tests/tax-assets-zero-content.py build/tax-assets-wide-charts build/tax-assets-zero-charts
python tests/tax-assets-chart-readability.py build/tax-assets-zero-charts
powershell -NoProfile -ExecutionPolicy Bypass -File tests/tax-assets-zero-visual.ps1 -BeforeDirectory build/tax-assets-wide-charts -AfterDirectory build/tax-assets-zero-charts -OutputDirectory build/tax-assets-zero-visual
python tests/tax-assets-zero-pixels.py build/tax-assets-zero-visual
```

`tax-assets-zero-before` 由本阶段新增定向测试在上述基线代码上运行得到；其 C++ 和 Python 零标签门槛应失败并保留边界记录。对照前完整章节来自 PR #53 的 `tax-assets-wide-charts`。全部模板、生成文件、截图和 JSON 留在忽略的 `build/` 内。整体 `tax-assets-chart-readability.py` 仍预计失败，不能降低阈值跳过未处理的跨科目问题。
