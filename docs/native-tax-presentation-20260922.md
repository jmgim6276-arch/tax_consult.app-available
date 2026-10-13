# 税务整份原生 PPT 候选与组合验收

本文保留 PR #60 的修正前证据。资产风险长表及可见文字越界已在[后续独立修复](tax-assets-detail-pagination-20260922.md)中验收；整报告其他余项仍未关闭。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。依赖 PR #59，起点 `5d25c14ec29fdb7a525427d76d4f6452d2fcfa6d`；其两项 Source checks 已通过。

## 实现

`HistoricalTaxPresentation` 将已经逐章对照的七个分析章节、评分仪表、六/七维雷达、汇总、封面及利润表/资产负债表装入同一模板。封面和附表复用 `HistoricalPresentationSections`，没有重复适配。保留原版页序和最后的结束页；资产分组、宽表和风险续页同时进入同一个模板编辑计划。

`Build` 接收工作簿快照、已有 `SWFX_RESULT` 和业务参数，拷贝工作簿后调用现有章节方法，成功才替换输出计划。总分、分项分数及权重直接来自传入结果，不重新计算评分。`Write` 按明确的五套固定主题选择私有模板，并通过原子写入保存文件；不经过旧 Python 生成器。自动图形选择和随机措辞沿用已有章节实现。

当前仅是独立整份候选，未注册到产品默认导出入口，也未接入跨页彩色混配。混配主题明确报错，不悄悄降级成另一套固定主题。旧可用导出入口仍保持原行为。财务生成器、HTML 和税务规则源码未修改。

## 实际验证

Qt 5.9 / MinGW GCC 5.3 实际编译运行通过。四组合成输入 × 五套模板，共二十份完整候选：覆盖空数据、混合正负值、七项收益、累计期间、两种纳税人类型、企业名隐藏和分表单位差异。评分快照是独立合成输入，用于验证传递和展示，不能作为税规正确性证据。

- 20 份报告共 500 页、40 个续页；实际调用原版 `GenerateReport` 产生整份组装指令，并在受控措辞随机流下执行。500 对页面的可编辑 XML、同 PNG 图片内容与位置、页序全部一致；原生和参考包的内部关系均可解析，没有重复 ZIP 条目。
- 本次组合对照使用候选 PNG 填入原版组装路径，专门验证整份组合；不是二十份 Matplotlib/Qt 独立光栅对照。各图形自身的真实原版数据/光栅检查仍引用此前各章节验收，不能把这两类证据混为一谈。
- 五次直接 `Write` 成功输出，逐份核对正确模板、六页空数据报告的正文与图片位置。无效分数、不支持主题、非有限金额均保留原编辑计划；模板缺失时保留已有目标文件。
- WPS 实际打开并渲染原生/参考二十对整份报告，共 1,000 张页面。已查看长企业名封面、资产分组图、利润明细、评分页及发生裁切的资产风险页。实际渲染软件为 WPS，不是 Microsoft PowerPoint。

## 未通过的显示门槛

**候选保持草稿。** 组合成功没有消除原版已有显示问题：

| 门槛 | 实际结果 |
| --- | --- |
| 全页同图像素 | 首轮 499/500 对完全相同；`case-2-7` 第 2 页在 `(853,252)` 出现一个边框像素差异，检查返回 1 |
| 单元格文字边界 | 6,775 个单元格中 15 条水平方向超界记录，全部位于资产风险明细；纵向单元格记录为零 |
| 整张表页面边界 | 205 张表中 10 张超出页面，检查返回 1；`case-1-*` 第 16 页及 `case-2-*` 第 20 页，超出分别约 2.40 / 6.95 pt |

对像素差异页独立重新打开、渲染三轮，共六张新图片；每轮两路径完全一致，且六张该位置都是 `(19,120,162)`，首轮原生则为 `(16,127,171)`。这支持“首次 WPS 导出出现不稳定像素”的判断，但首轮失败文件和记录保留，不放宽零差异断言，也不把原始批次记为全通过。

实际资产风险页确认底部文字被裁切。单元格文字高度在单元格内，不代表整张表在页面内，因此新增按重绘后实际行高之和测量的独立表框检查。下一独立修复处理资产风险长表分页及文字边界，保留全部文字、金额和原版前后证据。

## 复跑

```text
python tests/prepare-tax-profit-oracle.py build/tax-presentation-test
cd build/tax-presentation-test
qmake ../../tests/native-ppt-tax-presentation.pro
mingw32-make -j4
release/native-ppt-tax-presentation.exe <private-template-directory> ../tax-presentation
cd ../..
python tests/native-ppt-tax-presentation-oracle.py build/tax-presentation
build/tax-presentation-test/release/native-ppt-tax-presentation.exe <private-template-directory> build/tax-presentation --writer-only
python tests/native-ppt-tax-presentation-oracle.py build/tax-presentation --writer-only
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-presentation-visual.ps1 -ReportDirectory build/tax-presentation -OutputDirectory build/tax-presentation-visual
python tests/native-ppt-tax-presentation-pixels.py build/tax-presentation build/tax-presentation-visual
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-table-frames.ps1 -ReportDirectory build/tax-presentation -OutputDirectory build/tax-presentation-table-frames
```

`composition.json` 记录逐份页数、续页和原版参考路径；`table-layout.json`、`table-frames.json` 与 `pixel-differences.json` 保留失败项。局部像素复测在 `build/tax-presentation/pixel-probe`。模板、企业报告样例、PPTX、图片和可执行文件均留在忽略目录，不提交 Git。

后续还需产品导出接入、跨页混配、真正全报告 HTML/PPTX 内容对照、全部显示余项、字体与极端金额及无开发环境运行验收。财务整份原生装配和十套完整模板的总体验收也未完成；原六项缺口仍为两项关闭、四项报告级主线未关闭。
