# 资产概览长表分页修复与验收

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 PR #50，起点 `0bf4a077866be562e6539243a32f4ed9fc689cb2`。

## 可观察问题与修复

修复前，十五项资产概览在五主题原版/原生共十张表中全部超出页面底部：表底 8,956,040 EMU，页高 6,858,000 EMU。WPS 实际显示底部科目被裁切。原版也有该缺陷，不能用像素相同代替可读性验收。

两条生成路径现按每页最多五项资产分页，续页插在原始第 61 页之后、风险明细之前。保留模板字体、表头、万元口径、五列内容、行顺序和图表；最后一页删除多余行。刷新实际表格外框高度，避免 OOXML 外框与行高总和不一致。没有改变取数、数值、百分比、风险规则或评分。

原生编辑器新增显式的“复制已填页面”和“替换全部数据行”选项，默认保持原有行为；表格/图片/表头可随续页保留。原版复用路径延后插页以保持业务生成器原页码稳定，每个资产续页保存自己的关系来源，避免与风险续页相互覆盖。失败仍不提交半成品文件。

## 实际检查

- Qt 5.9 / MinGW 实际编译并运行：1,280 组正负数、零期初/期末、固定资产别名、零收入及元/万元输入；80 份五主题原生章节生成成功。非法续页表列数失败且保留原输出文件。
- 实际执行原版生成指令：1,280 组、17,520 行表格内容、1,080 个概览续页计划、80 对整页 XML 一致。
- 对照 PR #50 基线：1,280 组全部科目、金额、变动幅度、风险明细、结论及删页保持不变；160 份原版/原生文件的 270 张概览表均在页内，实际保存行数及单元格顺序完整。
- 原失败检查：十五项资产五主题双路径的越界数 **10 → 0**。
- WPS 演示（COM 注册为 Kingsoft，不是 Microsoft PowerPoint）实际导出 380 张页面，190 对原版/原生页面像素一致。直接检查长资产名称、单行末页和完整末页，内容保留且页底未裁切。
- 20 份带合成图片的原生/原版/混合续页文件：图片字节和位置尺寸保留，所有包内关系可解析；风险续页在资产续页之前或之后排队时，风险与建议完整保留。
- 共用风险续页另跑 125 份原生文件及 125 对实际旧生成程序的对照，包含多板块顺序和失败保留旧输出；结果见本轮终端记录。

资产原生图表尚未实现：图片保留检查使用明确的合成色块，不能冒充资产图表验收。本文仅关闭资产概览长表裁切；极端长数字、更多随机风险正文、Microsoft PowerPoint、完整五主题报告及跨格式验收继续待办。原六项主线仍为两项关闭、四项未完成。未切换产品原生导出入口，未合并或发布。

## 复跑

保留 PR #50 产物目录 `build/native-tax-assets`，新产物使用独立目录。旧基线若不存在，需从上述提交在独立工作区生成，不能以修复后输出充当修复前基线。

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-assets.pro
mingw32-make -j4
release/native-ppt-tax-assets.exe <private-template-directory> ../tax-assets-pagination
cd ../..
python tests/native-ppt-tax-assets-oracle.py build/tax-assets-pagination <private-template-directory>
python tests/tax-assets-pagination.py build/native-tax-assets build/tax-assets-pagination
python tests/tax-assets-table-bounds.py build/tax-assets-pagination
python tests/tax-assets-pagination-images.py build/tax-assets-pagination <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-assets-visual.ps1 -ReportDirectory build/tax-assets-pagination -OutputDirectory build/tax-assets-pagination-visual
python tests/native-ppt-tax-assets-pixels.py build/tax-assets-pagination-visual
```

共用续页回归按 `tests/native-ppt-tax-continuations.pro`、`tests/legacy-ppt-tax-continuations.pro` 实际构建，分别运行 `native-ppt-tax-continuations.exe`（普通及 `--multi`）与 `legacy-ppt-tax-continuations.exe` 后，执行对应的 `native-ppt-tax-continuations-check.py` 和 `legacy-ppt-tax-continuations.py`。本轮目录为 `build/tax-assets-risk-regression`、`build/tax-assets-legacy-risk-regression`。

私有模板、文件、截图与检查 JSON 不提交 Git，保存在忽略的 `build/`。没有新增原生运行时 Python 依赖。
