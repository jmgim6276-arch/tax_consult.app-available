# 资产风险明细分页与文字边界验收

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基于 PR #60 的 `93a1388eb26fa015c9c63eff9961507a110b0a71`，其两项 Source checks 已通过。本阶段修复整份候选发现的十张资产风险长表裁切，并逐项核清十五条文字宽度疑点。

## 修复

原版 `GenZC` 和原生 `HistoricalTaxAssetsChapter` 复用 `AssetDetailPagination` 的显示分页约定。根据五套固定税务模板第 62–64 页的列宽和页面空间估计每行完整文字的高度，保留底部空间，再按顺序分组。估算使用保守字号、行高和额外一行余量；它不是业务公式，也不能代替实际 WPS 尺寸验收。

前三组使用原页 62–64，更多分组复制原页 64 并接在其后。每页重新带上原表头、保留原字号和列宽，完整保留金额、段落及科目顺序。明细数据单元格关闭标点悬挂；没有删字、缩小字号、改写建议或重新计算金额/评分。原版的外部 Python 路径与原生路径同步修正，但原生生成不调用 Python。

分页计划完全成功后才替换输出；空/错列输入、超过十五项或单项本身超过一页容量时明确失败。新增保护测试确认旧分页计划不变。单项极端长文需要额外设计，不能用这组固定规则素材的验收认证任意长文本。

## 实际结果

| 检查 | 结果 |
| --- | --- |
| Qt 5.9 / MinGW GCC 5.3 | 实际编译、生成和分页失败保护通过 |
| 资产业务前后对照 | 1,280 组，8,760 行完整风险明细不变；金额、单位、概览、风险结论及顺序不变 |
| 实际原版章节对照 | 1,280 组生成指令、17,520 行概览/明细、1,504 个续页操作、80 对完整章节 XML 通过 |
| 整报告内容保护 | 20 份中 145 行资产明细的内容及文字样式不变，其他可编辑页面不变 |
| 实际整份组装对照 | 20 份、515 对页面的可编辑 XML、同 PNG 图片位置及包内关系一致，比修正前增加 15 页 |
| WPS 整份渲染 | 1,030 张页面；220 张表全部在页面内，6,850 个单元格的可见文字边界通过 |
| WPS 十五科目等补充样例 | 80 份资产章节、330 张实际表格页面、6,950 个单元格，原始文字范围和整张表边界均零失败 |

已实际查看十五科目/零收入的暗色明细、负数和长科目名的白色明细，以及修复后的原裁切页。文字完整，表头与页内表格边界可见。WPS 是已记录的 `PowerPoint.Application` 实际提供者，不能把这些结果表述为 Microsoft PowerPoint 验收。

## 十五条宽度疑点的判定

保留原始 `TextRange.BoundWidth` 测量，不提高 0.5 pt 容差、不删除正文空格：

- 修正前十五条原始记录中，逐行重新测量确认十条是可见文字越界；关闭标点悬挂后归零。
- 另外五条均来自同一段文字在五主题下的换行末尾空格。原范围宽 482.35 pt，内容区宽 480.55 pt；仅排除行尾空白后的可见文字总范围宽约 479.10 pt，在内容区内。正文中的“持股满 12 个月”等空格仍完整保留。
- `refine-table-ink-bounds.ps1` 对失败单元格重新打开、重绘，核对正文完全相同，再用每行非尾空白部分的实际 COM 字符范围测量；保存逐行原宽度、可见宽度和尾空白数量。原始五条记录继续存在，另存细化记录，不覆盖或伪造原始检查。
- `tax-assets-detail-bounds.py` 先验证细化记录完整保留原始字段，再检查可见文字与完整表框。单元格高度和 0.5 pt 容差保持原标准。

整报告同图像素检查仍返回 1：514/515 对完全相同，`case-2-7` 第 2 页税负概览在 `(853,252)` 的原有单像素差异仍存在，范围与 PR #60 一致，资产页面没有像素差异。此前独立重开三轮未复现的记录继续保留；本阶段不将该问题当作资产分页失败，也不宣称整份像素门槛已全通过。

## 复跑

先按[整份候选记录](native-tax-presentation-20260922.md)构建 `tests/native-ppt-tax-presentation.pro`，将新输出根目录设为 `build/tax-assets-detail-full`。再执行整份原版组装脚本和更新后的视觉脚本；后者同批记录单元格与表框边界。旧目录 `build/tax-presentation` 保留为 PR #60 的修正前证据。

```text
python tests/native-ppt-tax-presentation-oracle.py build/tax-assets-detail-full
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-presentation-visual.ps1 -ReportDirectory build/tax-assets-detail-full -OutputDirectory build/tax-assets-detail-full-visual
powershell -NoProfile -ExecutionPolicy Bypass -File tests/refine-table-ink-bounds.ps1 -ReportDirectory build/tax-assets-detail-full -VisualDirectory build/tax-assets-detail-full-visual
python tests/tax-assets-detail-bounds.py build/tax-assets-detail-full-visual
python tests/tax-assets-detail-content.py build/tax-presentation build/tax-assets-detail-full
python tests/native-ppt-tax-presentation-pixels.py build/tax-assets-detail-full build/tax-assets-detail-full-visual
```

在准备过受控 `oracle-swtjzb.cpp` 的构建目录切换到 `tests/native-ppt-tax-assets.pro`，实际编译后执行：

```text
native-ppt-tax-assets.exe <private-template-directory> <build/tax-assets-detail-text>
native-ppt-tax-assets.exe --pagination-guards
python tests/native-ppt-tax-assets-oracle.py build/tax-assets-detail-text <private-template-directory>
python tests/tax-assets-detail-content.py build/tax-assets-pagination build/tax-assets-detail-text --models
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-detail-visual.ps1 -ReportDirectory build/tax-assets-detail-text -OutputDirectory build/tax-assets-detail-text-visual
python tests/tax-assets-detail-bounds.py build/tax-assets-detail-text-visual 80
```

模型对照旧目录 `build/tax-assets-pagination` 是此前保留的 1,280 组基线；不能用新代码重建旧目录后再宣称前后不变。所有私有模板、PPTX、图片、COM 测量和生成日志均留在忽略的 `build/`，不入 Git。正文来源仍是原规则，验收的是保留与显示，不新增税务规则正确性结论。

本阶段关闭已复现的资产明细裁切及可见文字越界。产品入口、混配、财务整份原生装配、HTML/PPTX 内容对照和十套完整模板总体验收继续推进；原六项缺口仍为两项关闭、四项报告级主线未完成。
