# 利润收益表格的标点悬挂修复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线是 PR #56 的 `a8516073a5911a22de83c5b3f27a9eb2bc64e94f`，其两项远端 Source checks 已通过。本修复独立提交，不把利润收益图表或整份报告验收计为完成。

## 复现与原因

PR #56 的 WPS 页面测量中，3,970 个单元格有 280 条水平边界记录，文字比可用宽度最多宽约 7.50 pt。执行 `python tests/tax-profit-bounds-check.py build/tax-profit-text-visual` 确实返回失败，输出 `cells=3970, overflow_findings=280`。

读取实际表格段落及页面坐标后，发现模板未关闭中文标点悬挂。最小验证仅设置 `a:pPr hangingPunct="0"`，不改文字、字号和列宽，同一七科目页面的水平超界归零；额外修改中西文断行属性没有带来必要收益，最终未采用。WPS 的表格单元格 `Shape.Left` 不提供可靠位置，本轮门槛使用实际排版后的文字宽高与单元格内边距尺寸，不用空坐标推断重叠。

## 修复范围

- 共用原生表格编辑操作新增默认关闭的 `containPunctuation` 选项，仅在明确选中时为填入的数据行段落关闭标点悬挂。
- 原版 `insert_table_data` 同步增加默认关闭的 `contain_punctuation` 参数。
- 利润收益概览和三张明细表显式启用；其他调用者保持原行为。没有修改模板文件、税务规则、数值或风险评分。

## 实际验证

- Qt 5.9 / MinGW GCC 5.3 编译运行。2,048 例原版指令与候选对照、14,322 行表格内容、58 个风险续页、80 对五主题章节及包关系通过。
- 与 PR #56 同输入比较，全部业务模型一致；80 个候选 PPT 包仅有 3,010 个表格段落新增换行属性，文字、金额、字体、字号、行高、列宽及其他内容不变。比较忽略 XML 属性序列化顺序和每次输出目录的差异。
- WPS 重新实际导出 300 张页面，150 对原版/候选像素一致。3,970 个单元格水平及纵向超界均为零，和基线逐单元格核对正文、内边距可用宽高保持一致。实际查看了包含公允价值变动收益、两类减值损失的明细页，原标点越界处已重新换行，正文完整。
- 十套财税模板的原生编辑器回归通过：原包内容、可编辑文本/表格、图片关系/位置、稳定删页及失败保留检查均通过。
- 二十组原版通用表格助手对照通过：十套模板分别填入两行及追加十七行，未启用新选项时与旧助手的完整幻灯片 XML 相同。

## 复跑

沿用 [利润收益文字层](native-ppt-tax-profit-adjustments-20260922.md) 的构建步骤，将输出目录改为 `build/tax-profit-bounds`。受控规则测试副本仍由 `prepare-tax-profit-oracle.py` 生成。

```text
python tests/native-ppt-tax-profit-adjustments-oracle.py build/tax-profit-bounds <private-template-directory>
python tests/tax-profit-bounds-content.py build/tax-profit-text-controlled build/tax-profit-bounds
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-profit-adjustments-visual.ps1 -ReportDirectory build/tax-profit-bounds -OutputDirectory build/tax-profit-bounds-visual
python tests/tax-profit-bounds-check.py build/tax-profit-bounds-visual build/tax-profit-text-visual
python tests/native-ppt-tax-profit-adjustments-pixels.py build/tax-profit-bounds build/tax-profit-bounds-visual
python tests/tax-profit-helper-default.py build/tax-profit-text-controlled build/tax-profit-bounds <private-template-directory>
```

通用编辑器用 `tests/native-ppt-template.pro` 构建到 `build/profit-bounds-template-test`，输出到 `build/profit-bounds-template-output`，再运行 `tests/native-ppt-template-check.py <private-template-directory> build/profit-bounds-template-output`。全部私有模板、探针和生成文件留在忽略目录。

## 尚未完成

这里只关闭已复现的表格标点边界问题。利润收益图表仍为空；极端金额、更多风险长文、Microsoft PowerPoint 实机兼容性和完整报告仍待验收。四项报告级主线（财务/税务原生 PPT 完整接入、HTML/PPTX 内容对照、十套完整报告逐页视觉验收）继续未完成。
