# 资产分组图表与可读性修复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #54 的 `5035dc64278c9be3f817c53f9d867687fe1f6eb2`，本阶段基于 `fix/tax-assets-zero-labels-20260921` 独立提交。PR #54 两项远端 Source checks 已成功。

## 可观察问题与修复

基线把最多十五项资产画在一张图中，再在每张五行明细页重复该图；长科目名和金额标签挤在一起，图与该页明细也不对应。此前独立检查仍有 3,835 条文字框相交记录。

- 原版 `GenZCPng/GenZC` 和原生 `HistoricalTaxAssetsChart` 同步按原资产顺序分组，每张图最多五项。分析、评分和风险正文仍基于完整报表执行，不按图表分组重新计算。
- 窄表沿用左右面板，每页图表只显示同页五项；宽表沿用 PR #53 的全宽布局，按“第 1 组图—第 1 组明细—第 2 组图—第 2 组明细”排列。
- 图形轮换和配色每份报告选择一次，各组保持一致。每组按本组数据确定纵轴和标注偏移，刻度、单位及逐项金额保留；不同页的柱高不代表同一量程。
- 科目名称按最多八字换行，不删字、不用缩写。金额仍为原来的两行期间/数值标签，字号不缩小；按实际文字边界限定所属科目列，并避让同科目另一标签、折线圆点和连接线。单科目折线标签回到数据点附近。
- 共用 PPT 编辑器为续页增加显式图片替换操作。默认仍保留原复制行为；资产续页替换为该组 PNG，原风险页不受影响。原生编辑器遇到无效续页图片或尺寸时不覆盖旧输出，原版分组助手收到缺失/损坏图片时回滚原页。

这是记录在案的原版显示修正，未修改 `SWTJ_ZB`、金额计算或评分。原生候选仍仅依赖 Qt；Python 继续用于既有原版路径与对照测试，不成为原生候选依赖。

## 验证与实际发现

- Qt 5.9 / MinGW GCC 5.3 实际编译运行。240 组完整章节生成 400 张分组图：1/2/5/6/10/15 科目、常规/正负/恒定/舍入零值、元/万元、柱/线及五套主题。
- 400 张 PNG 再绘制字节相同；原生金额框、完整科目名框、圆点和线段避让均有实际坐标检查。没有省略原生科目名检查。
- 180 组微额/混合/常规输入扩展为 300 张分组图，原版与原生同科目零值标签相交为零。原版程序实际执行并逐项核对金额和标签。
- 二十对“窄/宽资产页 × 风险续页先/后创建 × 五主题”完整文件：可编辑 XML、图片字节、位置、包关系、风险数量顺序及图表/明细对应检查通过。40 个原生无效图片/尺寸用例保留既有输出，60 个原版缺失/损坏分组图片用例保留原页。
- 原有风险续页重新编译并运行：125 对实际原版/原生文件及包关系回归通过；编译后的原版 helper 与仓库文件哈希相同。
- 提交前发现首次 PNG 仅位于续页时，续页的内容类型写入会覆盖图片类型登记。改为保存续页类型后插入图片；无 PNG 的合成模板现可生成两个颜色不同的图片续页，图片类型、关系读取、位置均通过；类型冲突时保留旧输出。修复前最小用例确实因缺少 PNG 类型失败。此后重新编译并复跑二十对混合续页文件。
- 首次分组后的恒定线检查暴露旧检查把同列不相连的文字像素计入圆点尺寸。现检查与折线相连的像素段，同时独立检查文字与圆点的几何间距，没有放宽圆点尺寸阈值。
- WPS 中间页面又发现负数折线连接线穿过“期末”文字。最终实现增加了线段避让；中间失败产物保留，没有以当时文字框检查通过冒充可读性通过。

- 最终实际原版对照：400 张 Matplotlib 图的数值、标签、图形、配色、刻度与原生一致；480 对完整章节文件、十张恒定折线光栅检查通过。绘图区最大坐标差异约 0.75 px，不声称实际 Qt/Matplotlib PNG 像素相同。
- 与 PR #54 的同一 240 组输入逐项比较：400 组图的数据拼回后金额、标签及科目顺序不变，全部可编辑表格和风险正文不变。新增宽表图页只重复原图页布局，不丢原明细。
- 最终独立 `tax-assets-chart-readability.py` 返回 0：原版与原生的金额/科目名框相交记录均为零；原生新增的科目名检查也为零。两条路径的圆点和连接线避让检查通过。
- WPS 导出 315 张五主题概览，105 对同 PNG 页面像素一致。实际查看窄表长名称、宽表负数折线、十五项零值、单科目和全宽明细页面，确认分组和遮挡修复。COM 注册信息明确为 WPS；这不是 Microsoft PowerPoint 兼容性验收。
- 整组自动图形轮换、组内统一颜色、最后一组无效数据不污染前一次输出、空分析、无效图片和写入失败检查通过。

## 复跑与证据

固定字体、Qt 和原版 Python 依赖与前阶段一致。私有模板和全部生成文件位于忽略的 `build/`，不提交 Git。`tax-assets-grouped-charts-verified` 是含连接线避让的最终产物；`*-final`、`*-accepted` 等中间目录不作为最终通过证据。

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets-chart.pro
mingw32-make -j4
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-grouped-charts-verified
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-grouped-charts-verified --bounds-only
release/native-ppt-tax-assets-chart.exe <private-template-directory> ../tax-assets-grouped-charts-verified --guards-only
cd ../..
python tests/native-ppt-tax-assets-chart-oracle.py build/tax-assets-grouped-charts-verified <private-template-directory>
python tests/tax-assets-chart-readability.py build/tax-assets-grouped-charts-verified
python tests/tax-assets-group-content.py build/tax-assets-zero-charts build/tax-assets-grouped-charts-verified
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-chart-visual.ps1 -ReportDirectory build/tax-assets-grouped-charts-verified -OutputDirectory build/tax-assets-grouped-visual
python tests/native-ppt-tax-assets-chart-pixels.py build/tax-assets-grouped-visual
```

分别通过 `tax-assets-zero-labels.pro`、`tax-assets-group-mixed.pro` 编译生成 `build/tax-assets-grouped-zero-verified`（参数为输出目录）和 `build/tax-assets-grouped-mixed-verified`（参数为模板、输出目录），再运行同名 Python 对照脚本。原版风险续页复跑参数与前阶段一致，本轮目录为 `tax-assets-grouped-risk` / `tax-assets-grouped-legacy-risk`。

旧零标签修复记录中的 180 张图和旧命令属于 PR #54 基线；当前零标签测试按分组后的 300 张图验收，不把数量变化当成新增业务场景。

首次图片位于续页的最小用例：用 `tests/native-ppt-continuation-images.pro` 编译到 `build/continuation-images-test`，执行 `python tests/native-ppt-continuation-images.py build/continuation-images-test/release/native-ppt-continuation-images.exe build/continuation-images-after`。最终图片类型修复后的混合验收目录为 `build/tax-assets-grouped-mixed-types`。

## 仍未完成

本轮通过的是分组完整性及文字/点/线遮挡检查，不扩张为所有视觉问题通过。资产说明表长段落/极端金额、极端金额图的科学计数法、Qt/Matplotlib 字体与裁剪差异、原版浅色随机文字在白底上的对比度仍不属于本次通过结论。税务利润调整章节、完整财税原生 PPT 装配和产品入口、完整 HTML/PPTX 内容对照、十套完整报告逐页验收仍待完成。四项报告级主线不关闭，不合并或客户发布。
