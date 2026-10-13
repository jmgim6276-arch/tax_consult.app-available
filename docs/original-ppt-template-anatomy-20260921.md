# 十套原版 PPTX 模板结构与原代码映射

分析日期：2026-09-21。关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，承接[原版报告恢复计划](original-report-restoration-plan.md)阶段 3。仅做原始文件、OOXML 和源代码静态分析，没有修改模板、生成业务报告或宣称 PowerPoint 视觉验收通过。

## 主要结论

- 五套财务模板均为 **40 页**，五套税务模板均为 **107 页**；全部页面尺寸 **960 × 540 pt（16:9）**。这些是未删页的模板总数，不是每次报告的成品页数。
- 五套模板**不只是换配色**。普通形状、位置、占位符数量、装饰图片与部分文字结构不同。财务模板中的占位符数量依次为商业 41、暗黑 37、红色 36、绿色 1、白色 17；税务分别为 79、100、25、1、0。形状几何差异页清单在后文。
- 十套模板均无原生 `c:chart` 对象，也没有 `p:ph type="chart"`。原图表由代码生成 PNG，再用坐标插入新图片。模板中已有 `p:pic` 不能一概当作图表占位符，它还包含装饰等图像；后文的“无图表占位符”不表示成品报告无图表。
- 每套财务模板有 **10 个实际表格**，每套税务模板有 **17 个实际表格**。表格现有行列数逐页列出；原代码会按数据动态扩行，因此模板行数不等于最终行数。
- 十套 `theme1.xml` 的十二个颜色定义相同，主要/次要 Latin 字体都是 **Arial**。不同主题的外观还来自页面/母版局部格式和图片，不能只替换 `theme1.xml`。字体方案中的 EA/CS 为空时应按 OOXML 继承及具体文本格式处理，不能推断“中文一定用 Arial”。
- 实际被页面引用的母版各 1 个、布局各 2 个。下表的目录仅列被引用者；ZIP 中可能还有未使用布局。母版没有 `p:cSld@name` 时明确记为“未命名”，不把部件文件名冒称为设计名称。

## 数据来源与复现

输入为本机 `syycszj/report/tempt/` 中用户列出的十个文件，以及 `财报分析相关代码.zip` 解压所得 `cwtjdccwppt.cpp`、`cwtjdcswppt.cpp`、`cwtjbaseppt.cpp`。十模板和两生成器的 SHA-256 见后文。模板只在忽略目录解压；Git 只保存本分析文档与只读检查脚本，不保存模板、媒体或客户报告。

```powershell
python scripts/inspect-ppt-templates.py `
  --templates C:/Users/Public/syycszj/report/tempt `
  --source C:/path/to/extracted-original-source `
  --build build/ppt-template-anatomy `
  --markdown docs/original-ppt-template-anatomy-20260921.md
```

脚本校验 ZIP CRC，按 `presentation.xml` 和关系文件解析实际显示页序，遍历 slide→layout→master→theme，读取对象 ID、`p:ph`、`a:xfrm`、`a:tbl`、颜色及字体方案，并输出本地 `inventory.json`。再生成本文“逐模板 OOXML 结构”以下内容，上方人工分析保留。源码分析保留原行号，排除字面 `#if 0` 块；这是静态候选分支清单，不能替代执行全部数据分支。

## 原代码真正采用的绑定方式

`cwtjbaseppt.cpp:32` 的 `ReplaceText(slide, map)` 遍历页面**顶层** shape 的 text frame、段落和 run，匹配 `run.text.strip() == old_text`，替换的是 run 文本。不是 `shape.name`、`cNvPr@id` 或 `p:ph@idx`。数字字符串 `1`、`2`、`1-1` 等是文本标记；同一键可能在一页匹配多个 run。跨 run 拆开的标记、组内文字、表格单元格不由这个函数统一处理。`ReplaceTextAndSetSize` 还根据映射中的字体大小覆盖样式。

`InsertPng`（辅助源码 :123）接收页面变量、PNG 路径变量、X、Y、目标高度。它调用 `shapes.add_picture` 新增图片，没有查找图表占位符名称。坐标转换为 `cm = 12.45 × 参数 / 500`；图片宽度由 PNG 原始宽高比决定。没有运行对应 PNG 生成器时，不能从模板 ZIP 得到最终图表宽度。

`InsertTableFun()`（辅助源码 :944）只是生成 `insert_table_data(prs, slide_index, table_data, template_row_index=1, table_idx=0)` 的函数定义。调用时按页面上顶层 `has_table` 对象的顺序定位，默认第一个表格，默认第二行作为样式模板。它不接收表格占位符名称；真正的数据变量和页索引在各 `Gen*` 的 `insert_table_data` 调用中。动态行沿用模板行/单元格格式；接入时须保留合并、边框、段落、行高和列宽。

## 财务函数与模板页的人工核对

下列索引均为删页前 `prs.slides[index]`；显示页 = 索引 + 1。PNG 函数只产图，右栏才是消费它的页面。具体替换 map、原始键表达式及图片参数在后文逐函数调用表。

| 生成函数（前缀 `CWTJ_DC_CW_ppt::`） | 模板索引 / 显示页 | 行为 |
| --- | --- | --- |
| `GenerateReport` | 全包 | 选择五模板，先填充、后按降序删页，再保存；源码另有 color 文件分支，不属于此次十模板 |
| `GenTitle` | 0 / 第 1 页 | 企业、报告期；长名称分 48/40/32 字号分支 |
| `GenZCFZB_zzcbh_png` → `GenZCFZB_zzcbh` | 1 / 第 2 页 | 总资产变化 PNG 与文本 |
| `GenZCFZB_zzcbh_gjxm_png` → `GenZCFZB_zzcbh_gjxm` | 2–6 / 第 3–7 页，择一 | 资产关键项目按有效项目数选择版式 |
| `GenZCFZB_zfzbh_png` → `GenZCFZB_zfzbh` | 7 / 第 8 页 | 总负债变化 |
| `GenZCFZB_zfzbh_zb_png` → `GenZCFZB_zfzbh_zb` | 8 / 第 9 页 | 流动、速动、资产负债率；无可用指标时删除 |
| `GenZCFZB_zfzbh_gjxm_png` → `GenZCFZB_zfzbh_gjxm` | 9–13 / 第 10–14 页，择一 | 负债关键项目 |
| `GenZCFZB_syzqybh_png` → `GenZCFZB_syzqybh` | 14–17 / 第 15–18 页，择一 | 所有者权益项目和对应表格 |
| `GenLRB_whole_png` → `GenLRB_whole` | 18 / 第 19 页 | 利润表整体分析 |
| `GenLRB_srcb_png` → `GenLRB_srfx` | 19–24 / 第 20–25 页，择一 | 收入构成图、表与分析 |
| `GenLRB_srcb_png` → `GenLRB_cbfx` | 25–30 / 第 26–31 页，择一 | 成本费用构成图、表与分析 |
| `GenLRB_zb` | 31 / 第 32 页 | 利润表指标文字 |
| `GenCWZB_fx_png` → `GenCWZB_fx` | 32 + 33/34 / 第 33 页 + 第 34/35 页 | 指标图；表格原数据 4 列选 33，否则选 34（数据校验允许 4/6 列） |
| `GenSummaryAndEnding` | 35 或 36 / 第 36 或 37 页 | 有优势选 35，否则选 36；另见下方异常删除索引 |
| `CWTJ_DC_SW_ppt::GenLRB(cwbb,"37",…)` | 37 / 第 38 页 | 财务生成器复用税务类的利润表附表函数 |
| `CWTJ_DC_SW_ppt::GenZCFZB(cwbb,"38",…)` | 38 / 第 39 页 | 复用税务类资产负债表附表函数 |
| 无独立财务 `Gen*` 填充调用 | 39 / 第 40 页 | 模板保留页；不能声称由某个图表函数生成 |

### 财务图片放置参数

这些是代码坐标单位，不是 pt；统一乘 0.0249 得到 cm。固定高度并保持 PNG 比例，W = H × 图片宽高比。例：第 2 页 X=2.9382cm、Y=3.0378cm、H=10.0845cm。辅助函数还通过 `GetCutZeroDouble` 保留两位小数，因此实际写入的 cm 为约 2.94/3.04/10.08。

| 图片路径变量 | 索引 | X | Y | 高度参数 |
| --- | --- | --- | --- | --- |
| `zzcbh_png_path` | 1 | 118 | 122 | 405 |
| `zzcbh_gjxm_png_path` | 2–6 选中页 | 有效项目 2 或 3 时 53，否则 21 | 103 | 636 |
| `zfzbh_png_path` | 7 | 118 | 122 | 405 |
| `zfzbh_zb_png_path` | 8 | 498 | **红色 108，其他 115** | 370 |
| `zfzbh_gjxm_png_path` | 9–13 选中页 | 66 | 108 | 295 |
| `syzqybh_png_path` | 14–17 选中页 | 66 | 108 | 295 |
| `lrbwhole_png_path` | 18 | 50 | 130 | 600 |
| `lrb_sr_png_path` | 19–24 选中页 | 数据项 ≤3 时 68，否则 25 | 110 | 620 |
| `lrb_cb_png_path` | 25–30 选中页 | 数据项 ≤3 时 68，否则 25 | 110 | 620 |
| `cwzbfx_png_path` | 32 | 18 | 5 | 745 |

红色主题第 9 页 Y 坐标分支（`cwtjdccwppt.cpp:1239`）直接证明布局存在主题差异，不能把商业版图形原位换色当作五模板恢复。

### 删除规则与疑点

| 分支 | 删除/保留行为（0 起算索引） |
| --- | --- |
| 资产关键项目列表为空 | 删除 2–6 |
| 资产关键项目数 1、2、3、4、其他 | 分别保留 2、3、4、5、6，删除同组其他页；统计条件见源码 :670，不等于任意科目总数 |
| 负债指标不可用 | 删除 8 |
| 负债关键项目为空 | 删除 9–13；否则按数量保留其中一页 |
| 权益项目剔除全零及不选科目后为空 | 删除 14–17；否则按原分支择一 |
| 收入全部为零或成本费用全部为零 | 收入分支删除 19–24；成本分支删除 25–30 |
| 收入/成本数据 1–4 项 | 分别保留 19–22 / 25–28 中相应页 |
| 更多收入/成本项 | 行数据 4 列保留 23/29，否则保留 24/30；删除同组其他页 |
| 指标表为空 | 删除 32、33、34 |
| 指标表不为空 | 保留图页 32；原数据 4 列保留 33、删 34，否则保留 34、删 33 |
| 总结存在优势 | 保留 35、删除 36；没有优势则反过来 |

`GenerateReport` 在 :197–201 对删除列表降序排序后调用 `DeletePage`，避免删前页改变后续索引；但没有先去重。辅助 `DeletePage` 只从 `p:sldIdLst` 移除相应条目，没有显式清理关系或孤立 slide/media。

**需独立修正规则的原版疑点**：`GenSummaryAndEnding` 在 :4202–4206 的“优势、弱点、建议均为空”分支删除 **24、25**，随后直接返回；正常总结选择的却是 **35、36**。24/25 属于收入/成本区，且可能已在其他分支进入删除列表。重复索引在实际删页时可能删到移动后的其他页。本文只记录源码证据与潜在影响，没有静默纠正；应以该条件的合成输入单独执行核准。

## NativePresentationWriter 接入建议

现有 [NativePresentationWriter](../app/nativepresentationwriter.cpp) 的 `Write(path, html, charts, error)` 从自有语义 HTML 拆章节/表格/图表，创建固定的空白母版与布局；表格按每页 7 条数据拆分（约 :270），`Theme()` 生成自有主题（约 :300），:332–336 写入单母版/单布局。它没有模板读取、文本标记绑定或原版条件删页能力，不能只传入五种主题色就复用这些模板。

1. 增加独立的模板输出入口，保留现有通用写入路径作回退。输入使用同一财务模型/分析快照与报告类型、模板 ID；不要再从已经排好的 HTML 猜测模板页或重复算税。
2. 以 **报告类型 + 模板哈希 + 原始页身份 + 文本标记/表格序号** 建立经验证的绑定清单。业务语义如 `company`、`asset-change-chart` 可由适配层映射到原版数字 run；不能把 `shapeId` 当全包唯一键，不能假定五模板的 ID/布局完全一致。
3. 先完成全部原始页的填充和选页决策，再输出保留页。使用稳定 slide part/slideId 引用，去重选择，最后统一重建顺序和关系；对上述异常分支单独保留基准及修正任务，不能在迁移时顺手改业务行为。
4. OOXML 层需要能读入原 ZIP 并保留 masters、layouts、theme、图片、tableStyles、关系、Content Types 及 run 级格式。现有 `Zip()` 只是写 ZIP，不具备模板读取能力。新建文本/图片/表格元素时生成无冲突 ID/rId；删除页时检查悬挂关系和跨页引用。
5. 先保留原表格为可编辑 `a:tbl`，在正确表格对象上替换/扩行。图片按照各模板/分支的坐标与比例插入；若以后改成原生可编辑图表，需要独立核对序列、坐标轴、单位和版式，不能由“原模板无 chart 对象”推断无需图表恢复。
6. 原字体方案和局部字体都保留，显式检查中文字体缺失。主题验收必须比较实际背景、形状、图片与字体，不只比较十二个 theme 颜色。
7. 先以一套财务商业模板完成同输入的页清单、文本、表格、PNG 位置与评分对照，再逐套验证红色特殊坐标等差异；税务 107 页候选库独立验收。检查长企业名、零项/多项、年度/季度、负值及总结空分支，最后在 PowerPoint 中实际渲染核对。本文结构分析本身不代替该验证。

## 逐模板 OOXML 结构

页码按 `presentation.xml` 的显示顺序（1 起算）；代码页索引从 0 起算。坐标为 pt，1 pt = 12,700 EMU。`shapeId/idx:type` 区分对象 ID 与占位符 idx；缺省 idx=0、type=obj。未声明几何时标记继承，不能补零。分组内坐标属于该组坐标系。

| 文件 | 页数 | 页面 pt | 实际引用母版/布局 | 图表/表格/图片对象 | SHA-256 |
| --- | --- | --- | --- | --- | --- |
| cw_commercial.pptx | 40 | [960.0, 540.0] | 1/2 | 0/10/17 | d09996662fe6aceb4cf7dc35317ae3b93158db84d28cff63662473ed50055930 |
| cw_dark.pptx | 40 | [960.0, 540.0] | 1/2 | 0/10/17 | 221715263ab822a045054b3023a7ef847ca034c1e11c812c472052eac332dafc |
| cw_red.pptx | 40 | [960.0, 540.0] | 1/2 | 0/10/17 | 88d96fbbae8d5fd2ace092a6535ffcc56ce36bd6c03b1d03a222f4419693adaa |
| cw_green.pptx | 40 | [960.0, 540.0] | 1/2 | 0/10/17 | 479e29a5e97f6958da8a458c53536a5d9d9a48da6ab11b9552989562f0bcf42f |
| cw_white.pptx | 40 | [960.0, 540.0] | 1/2 | 0/10/15 | 9dd1188b5a88aa1706d1a5125ba2077c13026c11b0c3329020805e4d31ca30ec |
| sw_commercial.pptx | 107 | [960.0, 540.0] | 1/2 | 0/17/254 | 43e31d64d654d8a781e23119dea6d0495a643294d554b9f984a6193fb88721e2 |
| sw_dark.pptx | 107 | [960.0, 540.0] | 1/2 | 0/17/246 | 9e044a7b3271b74a6d2142c7f29b6e38d80bc35a7d2e76fbe7f59a1172831ba8 |
| sw_red.pptx | 107 | [960.0, 540.0] | 1/2 | 0/17/244 | f05953983b90af45ac430a7d1a7a6b62e8bd2e32f03f2200f07500383358bdde |
| sw_green.pptx | 107 | [960.0, 540.0] | 1/2 | 0/17/244 | 005f116b167c99c3163c122d771bc48ada507f982c8e0602fb8690788d276cb1 |
| sw_white.pptx | 107 | [960.0, 540.0] | 1/2 | 0/17/242 | 76133e3175b8094274560d16e8695163ede3a7e6cf3d7c2b988360532591f386 |

### cw_commercial.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 3/11:body; 2/13:body; 17/4294967295:body | 无（生成时另插 PNG） | 无 | 3:2; 2:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 34:2-2; 37:2-3; 39:2-6; 47:2-7; 52:2-8; 54:2-1; 56:2-4; 57:2-5 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 66:2-2; 68:2-3; 69:2-6; 70:2-7; 72:2-8; 74:2-4; 75:2-5; 76:2-1; 79:3-2; 81:3-3; 82:3-6; 83:3-7; 85:3-8; 87:3-4; 88:3-5; 89:3-1 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 10:2-2; 11:2-3; 15:2-8; 17:2-4; 19:2-5; 20:2-1; 24:3-2; 25:3-3; 27:3-8; 32:3-4; 33:3-5; 34:3-1; 39:4-2; 41:4-3; 43:4-8; 45:4-4; 47:4-5; 49:4-1 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [484.65, 70.75, 463.85, 88.8] | 无 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 32/4294967295:body | 无（生成时另插 PNG） | 无 | 41:2-1; 44:2-2; 45:2-3; 47:2-4; 31:1-1; 15:1-2; 48:1-3; 21:1-4; 58:3-1; 61:3-2; 62:3-3; 64:3-4 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 15:2-2; 17:2-3; 19:2-6; 20:2-7; 22:2-8; 25:2-1; 27:2-4; 28:2-5 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 106:2-2; 108:2-3; 109:2-6; 110:2-7; 112:2-8; 114:2-1; 116:2-4; 117:2-5; 121:3-2; 123:3-3; 124:3-6; 125:3-7; 127:3-8; 129:3-1; 131:3-4; 132:3-5 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 14:2-2; 15:2-3; 17:2-8; 20:2-4; 21:2-5; 22:2-1; 26:3-2; 27:3-3; 32:3-8; 34:3-4; 36:3-5; 37:3-1; 42:4-2; 43:4-3; 45:4-8; 49:4-4; 50:4-5; 51:4-1 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [13.55, 300.45, 932.9, 79.2] | 无 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 12:2-1; 14:2-2; 15:2-3; 16:2-4; 17:2-5; 19:2-6; 20:2-7; 25:2-8 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8; 11:4-1; 12:4-2; 14:4-3; 15:4-4; 16:4-5; 17:4-6; 19:4-7; 22:4-8 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 47:1; 8:2; 9:3; 10:4 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 17/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 17/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 5:表格 4 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 5:表格 4 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-1; 2:1-2; 5:2-1; 7:2-2; 10:3-1; 18:3-2; 21:4-1; 24:4-2; 27:1; 31:2; 32:3; 33:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×8 @ [13.3, 73.4, 933.2, 96.85] | 3:12,12 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×10 @ [13.3, 73.4, 933.2, 96.85] | 3:11,12,11,12 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 7:1-1; 8:1-2; 10:1-3; 11:1-4; 14:1-5; 15:1-6; 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 40 | slide40.xml | slideLayout1.xml → slideMaster1.xml | 11/11:body; 12/13:body; 7/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### cw_dark.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 无 | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 22:2; 6:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 16:1-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 34:2-2; 37:2-3; 39:2-6; 47:2-7; 52:2-8; 54:2-1; 56:2-4; 57:2-5 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 66:2-2; 68:2-3; 69:2-6; 70:2-7; 72:2-8; 74:2-4; 75:2-5; 76:2-1; 79:3-2; 81:3-3; 82:3-6; 83:3-7; 85:3-8; 87:3-4; 88:3-5; 89:3-1 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 10:2-2; 11:2-3; 15:2-8; 17:2-4; 19:2-5; 20:2-1; 24:3-2; 25:3-3; 27:3-8; 32:3-4; 33:3-5; 34:3-1; 39:4-2; 41:4-3; 43:4-8; 45:4-4; 47:4-5; 49:4-1 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [484.65, 70.75, 463.85, 476.0] | 无 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 32/4294967295:body | 无（生成时另插 PNG） | 无 | 41:2-1; 44:2-2; 45:2-3; 47:2-4; 31:1-1; 15:1-2; 48:1-3; 21:1-4; 58:3-1; 61:3-2; 62:3-3; 64:3-4 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 15:2-2; 17:2-3; 19:2-6; 20:2-7; 22:2-8; 25:2-1; 27:2-4; 28:2-5 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 106:2-2; 108:2-3; 109:2-6; 110:2-7; 112:2-8; 114:2-1; 116:2-4; 117:2-5; 121:3-2; 123:3-3; 124:3-6; 125:3-7; 127:3-8; 129:3-1; 131:3-4; 132:3-5 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 14:2-2; 15:2-3; 17:2-8; 20:2-4; 21:2-5; 22:2-1; 26:3-2; 27:3-3; 32:3-8; 34:3-4; 36:3-5; 37:3-1; 42:4-2; 43:4-3; 45:4-8; 49:4-4; 50:4-5; 51:4-1 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [13.55, 300.45, 932.9, 173.0] | 无 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 12:2-1; 14:2-2; 15:2-3; 16:2-4; 17:2-5; 19:2-6; 20:2-7; 25:2-8 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8; 11:4-1; 12:4-2; 14:4-3; 15:4-4; 16:4-5; 17:4-6; 19:4-7; 22:4-8 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 47:1; 8:2; 9:3; 10:4 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 17/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.0, 508.9, 105.6] | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 17/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.0, 508.9, 105.6] | 无 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-1; 2:1-2; 5:2-1; 7:2-2; 10:3-1; 18:3-2; 21:4-1; 24:4-2; 27:1; 31:2; 32:3; 33:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×8 @ [13.3, 73.4, 933.2, 441.15] | 3:12,12 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×10 @ [13.3, 73.4, 933.2, 441.15] | 3:11,12,11,12 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 7:1-1; 8:1-2; 10:1-3; 11:1-4; 14:1-5; 15:1-6; 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 61/4294967295:body | 无（生成时另插 PNG） | 无 | 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 520.45] | 2:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 40 | slide40.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### cw_red.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 无 | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1; 58:2 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 58:1-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 34:2-2; 37:2-3; 39:2-6; 47:2-7; 52:2-8; 54:2-1; 56:2-4; 57:2-5 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 17/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 66:2-2; 68:2-3; 69:2-6; 70:2-7; 72:2-8; 74:2-4; 75:2-5; 76:2-1; 79:3-2; 81:3-3; 82:3-6; 83:3-7; 85:3-8; 87:3-4; 88:3-5; 89:3-1 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 10:2-2; 11:2-3; 15:2-8; 17:2-4; 19:2-5; 20:2-1; 24:3-2; 25:3-3; 27:3-8; 32:3-4; 33:3-5; 34:3-1; 39:4-2; 41:4-3; 43:4-8; 45:4-4; 47:4-5; 49:4-1 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [485.45, 62.75, 457.25, 88.8] | 无 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 9/4294967295:body | 无（生成时另插 PNG） | 无 | 41:2-1; 44:2-2; 45:2-3; 47:2-4; 31:1-1; 15:1-2; 48:1-3; 21:1-4; 58:3-1; 61:3-2; 62:3-3; 64:3-4 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 16/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 15:2-2; 17:2-3; 19:2-6; 20:2-7; 22:2-8; 25:2-1; 27:2-4; 28:2-5 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 106:2-2; 108:2-3; 109:2-6; 110:2-7; 112:2-8; 114:2-1; 116:2-4; 117:2-5; 121:3-2; 123:3-3; 124:3-6; 125:3-7; 127:3-8; 129:3-1; 131:3-4; 132:3-5 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 14:2-2; 15:2-3; 17:2-8; 20:2-4; 21:2-5; 22:2-1; 26:3-2; 27:3-3; 32:3-8; 34:3-4; 36:3-5; 37:3-1; 42:4-2; 43:4-3; 45:4-8; 49:4-4; 50:4-5; 51:4-1 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [20.05, 293.25, 920.15, 79.2] | 无 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 12:2-1; 14:2-2; 15:2-3; 16:2-4; 17:2-5; 19:2-6; 20:2-7; 25:2-8 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 7/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 35/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8; 11:4-1; 12:4-2; 14:4-3; 15:4-4; 16:4-5; 17:4-6; 19:4-7; 22:4-8 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 35/4294967295:body | 无（生成时另插 PNG） | 无 | 47:1; 8:2; 9:3; 10:4 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 4/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [441.2, 62.75, 501.45, 105.6] | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 62.75, 502.2, 105.6] | 无 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 4/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [441.2, 62.75, 501.45, 105.6] | 无 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 62.75, 502.2, 105.6] | 无 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-1; 2:1-2; 5:2-1; 7:2-2; 10:3-1; 18:3-2; 21:4-1; 24:4-2; 27:1; 31:2; 32:3; 33:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×8 @ [17.55, 65.4, 925.75, 96.85] | 3:12,12 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 37/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×10 @ [17.6, 65.4, 924.9, 96.85] | 3:11,12,11,12 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 7:1-1; 8:1-2; 10:1-3; 11:1-4; 14:1-5; 15:1-6; 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 21/4294967295:body | 无（生成时另插 PNG） | 无 | 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 40 | slide40.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### cw_green.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1; 24:2 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 20:1 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 34:2-2; 37:2-3; 39:2-6; 47:2-7; 52:2-8; 54:2-1; 56:2-4; 57:2-5; 19:1-1 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 66:2-2; 68:2-3; 69:2-6; 70:2-7; 72:2-8; 74:2-4; 75:2-5; 76:2-1; 79:3-2; 81:3-3; 82:3-6; 83:3-7; 85:3-8; 87:3-4; 88:3-5; 89:3-1 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 10:2-2; 11:2-3; 15:2-8; 17:2-4; 19:2-5; 20:2-1; 24:3-2; 25:3-3; 27:3-8; 32:3-4; 33:3-5; 34:3-1; 39:4-2; 41:4-3; 43:4-8; 45:4-4; 47:4-5; 49:4-1 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [484.65, 70.75, 463.85, 88.8] | 无 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 20:1 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 41:2-1; 44:2-2; 45:2-3; 47:2-4; 31:1-1; 15:1-2; 48:1-3; 21:1-4; 58:3-1; 61:3-2; 62:3-3; 64:3-4 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 15:2-2; 17:2-3; 19:2-6; 20:2-7; 22:2-8; 25:2-1; 27:2-4; 28:2-5 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 106:2-2; 108:2-3; 109:2-6; 110:2-7; 112:2-8; 114:2-1; 116:2-4; 117:2-5; 121:3-2; 123:3-3; 124:3-6; 125:3-7; 127:3-8; 129:3-1; 131:3-4; 132:3-5 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 14:2-2; 15:2-3; 17:2-8; 20:2-4; 21:2-5; 22:2-1; 26:3-2; 27:3-3; 32:3-8; 34:3-4; 36:3-5; 37:3-1; 42:4-2; 43:4-3; 45:4-8; 49:4-4; 50:4-5; 51:4-1 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [13.55, 300.45, 932.9, 79.2] | 无 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 12:2-1; 14:2-2; 15:2-3; 16:2-4; 17:2-5; 19:2-6; 20:2-7; 25:2-8 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8; 11:4-1; 12:4-2; 14:4-3; 15:4-4; 16:4-5; 17:4-6; 19:4-7; 22:4-8 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 47:1; 8:2; 9:3; 10:4 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 15:1-1; 2:1-2; 5:2-1; 7:2-2; 10:3-1; 18:3-2; 21:4-1; 24:4-2; 27:1; 31:2; 32:3; 33:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×8 @ [13.275, 72.9, 933.25, 97.35] | 3:12,12 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×10 @ [13.3, 73.4, 933.2, 96.85] | 3:11,12,11,12 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 7:1-1; 8:1-2; 10:1-3; 11:1-4; 14:1-5; 15:1-6; 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 40 | slide40.xml | slideLayout1.xml → slideMaster1.xml | 11/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### cw_white.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 29:2; 31:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 34:2-2; 37:2-3; 39:2-6; 47:2-7; 52:2-8; 54:2-1; 56:2-4; 57:2-5 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 66:2-2; 68:2-3; 69:2-6; 70:2-7; 72:2-8; 74:2-4; 75:2-5; 76:2-1; 79:3-2; 81:3-3; 82:3-6; 83:3-7; 85:3-8; 87:3-4; 88:3-5; 89:3-1 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 10:2-2; 11:2-3; 15:2-8; 17:2-4; 19:2-5; 20:2-1; 24:3-2; 25:3-3; 27:3-8; 32:3-4; 33:3-5; 34:3-1; 39:4-2; 41:4-3; 43:4-8; 45:4-4; 47:4-5; 49:4-1 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [484.65, 70.75, 463.85, 88.8] | 无 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 20:1 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 41:2-1; 44:2-2; 45:2-3; 47:2-4; 31:1-1; 15:1-2; 48:1-3; 21:1-4; 58:3-1; 61:3-2; 62:3-3; 64:3-4 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 15:2-2; 17:2-3; 19:2-6; 20:2-7; 22:2-8; 25:2-1; 27:2-4; 28:2-5 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 5:1-6; 6:1-7; 48:1-8; 11:1-1; 9:1-4; 12:1-5; 106:2-2; 108:2-3; 109:2-6; 110:2-7; 112:2-8; 114:2-1; 116:2-4; 117:2-5; 121:3-2; 123:3-3; 124:3-6; 125:3-7; 127:3-8; 129:3-1; 131:3-4; 132:3-5 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 30:1-2; 31:1-3; 48:1-8; 9:1-4; 12:1-5; 2:1-1; 14:2-2; 15:2-3; 17:2-8; 20:2-4; 21:2-5; 22:2-1; 26:3-2; 27:3-3; 32:3-8; 34:3-4; 36:3-5; 37:3-1; 42:4-2; 43:4-3; 45:4-8; 49:4-4; 50:4-5; 51:4-1 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [13.55, 300.45, 932.9, 79.2] | 无 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 12:2-1; 14:2-2; 15:2-3; 16:2-4; 17:2-5; 19:2-6; 20:2-7; 25:2-8 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 25/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 3:1-4; 4:1-5; 8:1-6; 9:1-7; 48:1-8; 53:2-1; 54:2-2; 55:2-3; 56:2-4; 57:2-5; 59:2-6; 60:2-7; 63:2-8; 68:3-1; 69:3-2; 70:3-3; 71:3-4; 72:3-5; 73:3-6; 74:3-7; 77:3-8; 11:4-1; 12:4-2; 14:4-3; 15:4-4; 16:4-5; 17:4-6; 19:4-7; 22:4-8 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 47:1; 8:2; 9:3; 10:4 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 8:2-1; 9:2-2; 11:2-3; 12:2-4; 14:2-5; 16:2-6 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 36:2-1; 37:2-2; 41:2-3; 42:2-4; 43:2-5; 45:2-6; 51:3-1; 52:3-2; 54:3-3; 55:3-4; 56:3-5; 59:3-6 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3; 5:1-4; 6:1-5; 48:1-6; 9:2-1; 10:2-2; 12:2-3; 13:2-4; 14:2-5; 15:2-6; 21:3-1; 22:3-2; 24:3-3; 25:3-4; 26:3-5; 27:3-6; 66:4-1; 67:4-2; 69:4-3; 70:4-4; 71:4-5; 72:4-6 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [439.6, 70.75, 508.9, 105.6] | 无 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 15:1-1; 2:1-2; 5:2-1; 7:2-2; 10:3-1; 18:3-2; 21:4-1; 24:4-2; 27:1; 31:2; 32:3; 33:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×8 @ [13.3, 73.4, 933.2, 96.85] | 3:12,12 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×10 @ [13.3, 73.4, 933.2, 96.85] | 3:11,12,11,12 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 7:1-1; 8:1-2; 10:1-3; 11:1-4; 14:1-5; 15:1-6; 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:2-1; 28:2-2; 30:2-3; 31:2-4; 33:2-5; 34:2-6; 40:3-1; 41:3-2; 43:3-3; 44:3-4; 46:3-5; 47:3-6 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 40 | slide40.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### sw_commercial.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 3/11:body; 2/13:body | 无（生成时另插 PNG） | 无 | 3:2; 2:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 11:1-2; 14:1-1; 15:1-4; 72:1-3; 49:3-2; 51:3-1; 52:3-4; 53:3-3; 62:4-2; 64:4-1; 65:4-4; 66:4-3 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 47/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-4; 13:1-2; 16:1-1; 21:2-4; 23:2-2; 25:2-1; 29:3-4; 31:3-2; 33:3-1; 37:4-4; 39:4-2; 41:4-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2; 14:2-1; 15:2-2 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 116:3-1; 117:3-2; 118:3-3 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 116:3-1; 117:3-2; 118:3-3 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 156:9-1; 157:9-2; 158:9-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 161:10-1; 162:10-2; 163:10-3; 116:3-1; 117:3-2; 118:3-3 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [521.85, 98.45, 378.35, 101.7] | 28:1; 29:2; 30:3 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [522.6, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 40 | slide40.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 41 | slide41.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 42 | slide42.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 43 | slide43.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 44 | slide44.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 45 | slide45.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 46 | slide46.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.15, 138.95, 378.45, 100.25] | 无 |
| 47 | slide47.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3 |
| 48 | slide48.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3 |
| 49 | slide49.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3; 14:3-1; 15:3-2; 16:3-3 |
| 50 | slide50.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3 |
| 51 | slide51.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 22:5; 25:4; 27:3; 29:2; 32:1; 41:1-3; 42:1-1; 44:5-3; 45:5-1; 47:2-3; 48:2-1; 50:4-3; 51:4-1; 53:3-3; 54:3-1 |
| 52 | slide52.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3; 82:5-1; 83:5-2; 84:5-3; 88:6-1; 89:6-2; 90:6-3 |
| 53 | slide53.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 54 | slide54.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 55 | slide55.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 56 | slide56.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 57 | slide57.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 58 | slide58.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 59 | slide59.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 60 | slide60.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 61 | slide61.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 62 | slide62.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [503.5, 129.2, 415.1, 103.1] | 3:20 |
| 63 | slide63.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 64 | slide64.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 65 | slide65.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 66 | slide66.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 67 | slide67.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 68 | slide68.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 69 | slide69.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 70 | slide70.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 71 | slide71.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 72 | slide72.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 73 | slide73.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 74 | slide74.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 75 | slide75.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 76 | slide76.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3; 3:1-4; 10:2-1; 11:2-2; 12:2-3; 15:2-4; 19:3-1; 20:3-2; 21:3-3; 23:3-4; 27:4-1; 28:4-2; 29:4-3; 31:4-4 |
| 77 | slide77.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3 |
| 78 | slide78.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3 |
| 79 | slide79.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3; 20:3-1; 21:3-2; 24:3-3; 36:1; 37:2; 38:3 |
| 80 | slide80.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 81 | slide81.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 82 | slide82.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 83 | slide83.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 84 | slide84.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 85 | slide85.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 86 | slide86.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 87 | slide87.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 88 | slide88.xml | slideLayout2.xml → slideMaster1.xml | 13/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 89 | slide89.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [515.35, 130.4, 391.8, 100.25] | 无 |
| 90 | slide90.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 91 | slide91.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 92 | slide92.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 93 | slide93.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 94 | slide94.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 95 | slide95.xml | slideLayout2.xml → slideMaster1.xml | 12/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 96 | slide96.xml | slideLayout2.xml → slideMaster1.xml | 28/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 97 | slide97.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 98 | slide98.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 99 | slide99.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 100 | slide100.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 101 | slide101.xml | slideLayout2.xml → slideMaster1.xml | 5/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 102 | slide102.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 103 | slide103.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2 |
| 104 | slide104.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2; 65:7-1; 66:7-2 |
| 105 | slide105.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 106 | slide106.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 107 | slide107.xml | slideLayout1.xml → slideMaster1.xml | 11/11:body; 12/13:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### sw_dark.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 无 | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 22:2; 6:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 11:1-2; 14:1-1; 15:1-4; 72:1-3; 49:3-2; 51:3-1; 52:3-4; 53:3-3; 62:4-2; 64:4-1; 65:4-4; 66:4-3 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 47/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-4; 13:1-2; 16:1-1; 21:2-4; 23:2-2; 25:2-1; 29:3-4; 31:3-2; 33:3-1; 37:4-4; 39:4-2; 41:4-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2; 14:2-1; 15:2-2 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 116:3-1; 117:3-2; 118:3-3 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 116:3-1; 117:3-2; 118:3-3 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 6/4294967295:body | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 156:9-1; 157:9-2; 158:9-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 161:10-1; 162:10-2; 163:10-3; 116:3-1; 117:3-2; 118:3-3 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [521.85, 98.45, 378.35, 101.7] | 28:1; 29:2; 30:3 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [522.6, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 40 | slide40.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 41 | slide41.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 42 | slide42.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 43 | slide43.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 44 | slide44.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 45 | slide45.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 46 | slide46.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.15, 138.95, 378.45, 100.25] | 无 |
| 47 | slide47.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3 |
| 48 | slide48.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3 |
| 49 | slide49.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3; 14:3-1; 15:3-2; 16:3-3 |
| 50 | slide50.xml | slideLayout2.xml → slideMaster1.xml | 40/4294967295:body | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3 |
| 51 | slide51.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 22:5; 25:4; 27:3; 29:2; 32:1; 41:1-3; 42:1-1; 44:5-3; 45:5-1; 47:2-3; 48:2-1; 50:4-3; 51:4-1; 53:3-3; 54:3-1 |
| 52 | slide52.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3; 82:5-1; 83:5-2; 84:5-3; 88:6-1; 89:6-2; 90:6-3 |
| 53 | slide53.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 54 | slide54.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 55 | slide55.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 56 | slide56.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 57 | slide57.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 58 | slide58.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 59 | slide59.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 60 | slide60.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 61 | slide61.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 62 | slide62.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [503.5, 129.2, 415.1, 103.1] | 3:20 |
| 63 | slide63.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 64 | slide64.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 65 | slide65.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 66 | slide66.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 67 | slide67.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 68 | slide68.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 69 | slide69.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 70 | slide70.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 71 | slide71.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 72 | slide72.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 73 | slide73.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 74 | slide74.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 75 | slide75.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 76 | slide76.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3; 3:1-4; 10:2-1; 11:2-2; 12:2-3; 15:2-4; 19:3-1; 20:3-2; 21:3-3; 23:3-4; 27:4-1; 28:4-2; 29:4-3; 31:4-4 |
| 77 | slide77.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3 |
| 78 | slide78.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3 |
| 79 | slide79.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3; 20:3-1; 21:3-2; 24:3-3; 36:1; 37:2; 38:3 |
| 80 | slide80.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 81 | slide81.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 82 | slide82.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 83 | slide83.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 84 | slide84.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 85 | slide85.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 86 | slide86.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 87 | slide87.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 88 | slide88.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 89 | slide89.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [515.35, 130.4, 391.8, 100.25] | 无 |
| 90 | slide90.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 91 | slide91.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 92 | slide92.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 93 | slide93.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 无 |
| 94 | slide94.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 95 | slide95.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 96 | slide96.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 97 | slide97.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 98 | slide98.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1 |
| 99 | slide99.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 100 | slide100.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 101 | slide101.xml | slideLayout2.xml → slideMaster1.xml | 33/4294967295:body | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 102 | slide102.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 103 | slide103.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2 |
| 104 | slide104.xml | slideLayout2.xml → slideMaster1.xml | 2/4294967295:body | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2; 65:7-1; 66:7-2 |
| 105 | slide105.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 520.45] | 2:1 |
| 106 | slide106.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 107 | slide107.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### sw_red.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 无 | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1; 58:2 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 16/4294967295:body | 无（生成时另插 PNG） | 无 | 11:1-2; 14:1-1; 15:1-4; 72:1-3; 49:3-2; 51:3-1; 52:3-4; 53:3-3; 62:4-2; 64:4-1; 65:4-4; 66:4-3 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 8/4294967295:body | 无（生成时另插 PNG） | 无 | 15:1-4; 13:1-2; 16:1-1; 21:2-4; 23:2-2; 25:2-1; 29:3-4; 31:3-2; 33:3-1; 37:4-4; 39:4-2; 41:4-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 3/4294967295:body | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2; 14:2-1; 15:2-2 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 116:3-1; 117:3-2; 118:3-3 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 116:3-1; 117:3-2; 118:3-3 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 156:9-1; 157:9-2; 158:9-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 161:10-1; 162:10-2; 163:10-3; 116:3-1; 117:3-2; 118:3-3 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [521.85, 98.45, 378.35, 101.7] | 28:1; 29:2; 30:3 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [522.6, 97.65, 378.4, 102.5] | 20:1; 21:2; 22:3 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 40 | slide40.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 41 | slide41.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 42 | slide42.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 43 | slide43.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 44 | slide44.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 45 | slide45.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 46 | slide46.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.15, 138.95, 378.45, 100.25] | 无 |
| 47 | slide47.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3 |
| 48 | slide48.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3 |
| 49 | slide49.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3; 14:3-1; 15:3-2; 16:3-3 |
| 50 | slide50.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3 |
| 51 | slide51.xml | slideLayout2.xml → slideMaster1.xml | 9/4294967295:body | 无（生成时另插 PNG） | 无 | 22:5; 25:4; 27:3; 29:2; 32:1; 41:1-3; 42:1-1; 44:5-3; 45:5-1; 47:2-3; 48:2-1; 50:4-3; 51:4-1; 53:3-3; 54:3-1 |
| 52 | slide52.xml | slideLayout2.xml → slideMaster1.xml | 9/4294967295:body | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3; 82:5-1; 83:5-2; 84:5-3; 88:6-1; 89:6-2; 90:6-3 |
| 53 | slide53.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 54 | slide54.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 55 | slide55.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 56 | slide56.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 57 | slide57.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 58 | slide58.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 59 | slide59.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 60 | slide60.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 61 | slide61.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 62 | slide62.xml | slideLayout2.xml → slideMaster1.xml | 53/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [503.5, 129.2, 415.1, 103.1] | 3:20 |
| 63 | slide63.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 64 | slide64.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 65 | slide65.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 66 | slide66.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 67 | slide67.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 68 | slide68.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 69 | slide69.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 70 | slide70.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 71 | slide71.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 72 | slide72.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 73 | slide73.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 74 | slide74.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 75 | slide75.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 76 | slide76.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3; 3:1-4; 10:2-1; 11:2-2; 12:2-3; 15:2-4; 19:3-1; 20:3-2; 21:3-3; 23:3-4; 27:4-1; 28:4-2; 29:4-3; 31:4-4 |
| 77 | slide77.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3 |
| 78 | slide78.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3 |
| 79 | slide79.xml | slideLayout2.xml → slideMaster1.xml | 51/4294967295:body | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3; 20:3-1; 21:3-2; 24:3-3; 36:1; 37:2; 38:3 |
| 80 | slide80.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 81 | slide81.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 82 | slide82.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 83 | slide83.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 84 | slide84.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 85 | slide85.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 86 | slide86.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 87 | slide87.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 88 | slide88.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 89 | slide89.xml | slideLayout2.xml → slideMaster1.xml | 14/4294967295:body | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [515.35, 130.4, 391.8, 100.25] | 无 |
| 90 | slide90.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 91 | slide91.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 92 | slide92.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 93 | slide93.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 94 | slide94.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 95 | slide95.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 96 | slide96.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 97 | slide97.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 98 | slide98.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 99 | slide99.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 100 | slide100.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 101 | slide101.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 102 | slide102.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 103 | slide103.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2 |
| 104 | slide104.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2; 65:7-1; 66:7-2 |
| 105 | slide105.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 106 | slide106.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 107 | slide107.xml | slideLayout1.xml → slideMaster1.xml | 22/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### sw_green.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1; 24:2 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 11:1-2; 14:1-1; 15:1-4; 72:1-3; 49:3-2; 51:3-1; 52:3-4; 53:3-3; 62:4-2; 64:4-1; 65:4-4; 66:4-3 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 15:1-4; 13:1-2; 16:1-1; 21:2-4; 23:2-2; 25:2-1; 29:3-4; 31:3-2; 33:3-1; 37:4-4; 39:4-2; 41:4-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2; 14:2-1; 15:2-2 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 116:3-1; 117:3-2; 118:3-3 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 116:3-1; 117:3-2; 118:3-3 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 156:9-1; 157:9-2; 158:9-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 161:10-1; 162:10-2; 163:10-3; 116:3-1; 117:3-2; 118:3-3 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [521.85, 98.45, 378.35, 101.7] | 28:1; 29:2; 30:3 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [522.6, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 40 | slide40.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 41 | slide41.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 42 | slide42.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 43 | slide43.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 44 | slide44.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 45 | slide45.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 46 | slide46.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.15, 138.95, 378.45, 100.25] | 无 |
| 47 | slide47.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3 |
| 48 | slide48.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3 |
| 49 | slide49.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3; 14:3-1; 15:3-2; 16:3-3 |
| 50 | slide50.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3 |
| 51 | slide51.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 22:5; 25:4; 27:3; 29:2; 32:1; 41:1-3; 42:1-1; 44:5-3; 45:5-1; 47:2-3; 48:2-1; 50:4-3; 51:4-1; 53:3-3; 54:3-1 |
| 52 | slide52.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3; 82:5-1; 83:5-2; 84:5-3; 88:6-1; 89:6-2; 90:6-3 |
| 53 | slide53.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 54 | slide54.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 55 | slide55.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 56 | slide56.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 57 | slide57.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 58 | slide58.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 59 | slide59.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 60 | slide60.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 61 | slide61.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 62 | slide62.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [503.5, 129.2, 415.1, 103.1] | 3:20 |
| 63 | slide63.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 64 | slide64.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 65 | slide65.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 66 | slide66.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 67 | slide67.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 68 | slide68.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 69 | slide69.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 70 | slide70.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 71 | slide71.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 72 | slide72.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 73 | slide73.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 74 | slide74.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 75 | slide75.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 76 | slide76.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3; 3:1-4; 10:2-1; 11:2-2; 12:2-3; 15:2-4; 19:3-1; 20:3-2; 21:3-3; 23:3-4; 27:4-1; 28:4-2; 29:4-3; 31:4-4 |
| 77 | slide77.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3 |
| 78 | slide78.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3 |
| 79 | slide79.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3; 20:3-1; 21:3-2; 24:3-3; 35:1; 47:2; 48:3 |
| 80 | slide80.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 81 | slide81.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 82 | slide82.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 83 | slide83.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 84 | slide84.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 85 | slide85.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 86 | slide86.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 87 | slide87.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 88 | slide88.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 89 | slide89.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [515.35, 130.4, 391.8, 100.25] | 无 |
| 90 | slide90.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 91 | slide91.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 92 | slide92.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 93 | slide93.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 94 | slide94.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 95 | slide95.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 96 | slide96.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 97 | slide97.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 98 | slide98.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 99 | slide99.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 100 | slide100.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 101 | slide101.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 102 | slide102.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 103 | slide103.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2 |
| 104 | slide104.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2; 65:7-1; 66:7-2 |
| 105 | slide105.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 106 | slide106.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 107 | slide107.xml | slideLayout1.xml → slideMaster1.xml | 11/11:body | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

### sw_white.pptx

**母版与布局目录**

| part | 名称 / 类型 | 占位符 shapeId/idx:type | 主题关系 |
| --- | --- | --- | --- |
| ppt/slideMasters/slideMaster1.xml | 未命名 | 2/0:title; 3/1:body; 4/2:dt; 5/3:ftr; 6/4:sldNum | ppt/theme/theme1.xml |
| ppt/slideLayouts/slideLayout1.xml | 封面页 /  | 22/11:body; 6/13:body | 通过母版继承 |
| ppt/slideLayouts/slideLayout2.xml | 正文内容 /  | 无 | 通过母版继承 |

**逐页结构**

| 页 | slide part | 布局 → 母版 | 页面占位符 | chart 对象/位置(x,y,w,h) | 实际表格 行×列 / pt | 候选短数字键 shapeId:文本（需对照代码） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | slide1.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 29:2; 31:1 |
| 2 | slide2.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 11:1-2; 14:1-1; 15:1-4; 72:1-3; 49:3-2; 51:3-1; 52:3-4; 53:3-3; 62:4-2; 64:4-1; 65:4-4; 66:4-3 |
| 3 | slide3.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 15:1-4; 13:1-2; 16:1-1; 21:2-4; 23:2-2; 25:2-1; 29:3-4; 31:3-2; 33:3-1; 37:4-4; 39:4-2; 41:4-1 |
| 4 | slide4.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2 |
| 5 | slide5.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 62:1-1; 59:1-2; 23:3-1; 24:3-2; 31:4-1; 32:4-2; 14:2-1; 15:2-2 |
| 6 | slide6.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 7 | slide7.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 8 | slide8.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 9 | slide9.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 10 | slide10.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 11 | slide11.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 12 | slide12.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 13 | slide13.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 14 | slide14.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 15 | slide15.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3 |
| 16 | slide16.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3 |
| 17 | slide17.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 116:3-1; 117:3-2; 118:3-3 |
| 18 | slide18.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 116:3-1; 117:3-2; 118:3-3 |
| 19 | slide19.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 8:1-1; 14:1-2; 72:1-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 20 | slide20.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 116:3-1; 117:3-2; 118:3-3 |
| 21 | slide21.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 141:6-1; 142:6-2; 143:6-3; 111:2-1; 112:2-2; 113:2-3; 146:7-1; 147:7-2; 148:7-3; 8:1-1; 14:1-2; 72:1-3; 151:8-1; 152:8-2; 153:8-3; 156:9-1; 157:9-2; 158:9-3; 121:4-1; 122:4-2; 123:4-3; 126:5-1; 127:5-2; 128:5-3; 161:10-1; 162:10-2; 163:10-3; 116:3-1; 117:3-2; 118:3-3 |
| 22 | slide22.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 23 | slide23.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [25.25, 70.5, 911.8, 122.5] | 无 |
| 24 | slide24.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 25 | slide25.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 26 | slide26.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 27 | slide27.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 28 | slide28.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 29 | slide29.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 30 | slide30.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 31 | slide31.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 32 | slide32.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 33 | slide33.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×4 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 34 | slide34.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×2 @ [521.85, 98.45, 378.35, 101.7] | 28:1; 29:2; 30:3 |
| 35 | slide35.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [522.6, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 36 | slide36.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.85, 98.45, 378.4, 101.7] | 20:1; 21:2; 22:3 |
| 37 | slide37.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 38 | slide38.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 39 | slide39.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 40 | slide40.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 41 | slide41.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 42 | slide42.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 43 | slide43.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 44 | slide44.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 45 | slide45.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 46 | slide46.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [521.15, 138.95, 378.45, 100.25] | 无 |
| 47 | slide47.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:1-1; 30:1-2; 31:1-3 |
| 48 | slide48.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3 |
| 49 | slide49.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 58:2-1; 30:2-2; 31:2-3; 7:1-1; 8:1-2; 9:1-3; 14:3-1; 15:3-2; 16:3-3 |
| 50 | slide50.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3 |
| 51 | slide51.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 22:5; 25:4; 27:3; 29:2; 32:1; 41:1-3; 42:1-1; 44:5-3; 45:5-1; 47:2-3; 48:2-1; 50:4-3; 51:4-1; 53:3-3; 54:3-1 |
| 52 | slide52.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 27:1-1; 29:1-2; 32:1-3; 61:2-1; 62:2-2; 63:2-3; 67:3-1; 68:3-2; 69:3-3; 73:4-1; 74:4-2; 75:4-3; 82:5-1; 83:5-2; 84:5-3; 88:6-1; 89:6-2; 90:6-3 |
| 53 | slide53.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 54 | slide54.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 55 | slide55.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 56 | slide56.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 57 | slide57.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 58 | slide58.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 59 | slide59.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 60 | slide60.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 61 | slide61.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 62 | slide62.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [503.5, 129.2, 415.1, 103.1] | 3:20 |
| 63 | slide63.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 64 | slide64.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 65 | slide65.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 69.7, 911.8, 118.45] | 无 |
| 66 | slide66.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 67 | slide67.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 68 | slide68.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 69 | slide69.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 70 | slide70.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 71 | slide71.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 72 | slide72.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 73 | slide73.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 74 | slide74.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 75 | slide75.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 76 | slide76.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 8:1-1; 14:1-2; 72:1-3; 3:1-4; 10:2-1; 11:2-2; 12:2-3; 15:2-4; 19:3-1; 20:3-2; 21:3-3; 23:3-4; 27:4-1; 28:4-2; 29:4-3; 31:4-4 |
| 77 | slide77.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3 |
| 78 | slide78.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3 |
| 79 | slide79.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 5:1-1; 6:1-2; 10:1-3; 15:2-1; 16:2-2; 19:2-3; 20:3-1; 21:3-2; 24:3-3; 36:1; 37:2; 38:3 |
| 80 | slide80.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 81 | slide81.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 82 | slide82.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 83 | slide83.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 84 | slide84.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 85 | slide85.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 86 | slide86.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 87 | slide87.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 88 | slide88.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 89 | slide89.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×3 @ [515.35, 130.4, 391.8, 100.25] | 无 |
| 90 | slide90.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 91 | slide91.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 92 | slide92.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 3:表格 2 2×5 @ [24.45, 67.3, 911.8, 118.45] | 无 |
| 93 | slide93.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 94 | slide94.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 95 | slide95.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 96 | slide96.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 97 | slide97.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 98 | slide98.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1 |
| 99 | slide99.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2 |
| 100 | slide100.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3 |
| 101 | slide101.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 59:1; 6:2; 19:3; 30:4 |
| 102 | slide102.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |
| 103 | slide103.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2 |
| 104 | slide104.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 16:1-1; 17:1-2; 25:2-1; 26:2-2; 33:3-1; 34:3-2; 41:4-1; 42:4-2; 49:5-1; 50:5-2; 57:6-1; 58:6-2; 65:7-1; 66:7-2 |
| 105 | slide105.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 14×3 @ [123.15, 66.5, 714.6, 465.18] | 2:1 |
| 106 | slide106.xml | slideLayout2.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 5:表格 4 18×6 @ [13.9, 66.5, 934.6, 465.463] | 2:2 |
| 107 | slide107.xml | slideLayout1.xml → slideMaster1.xml | 无 | 无（生成时另插 PNG） | 无 | 无 |

**theme1.xml 颜色**

| 角色 | 定义 |
| --- | --- |
| dk1 | {"val": "080808"} |
| lt1 | {"val": "FFFFFF"} |
| dk2 | {"val": "000000"} |
| lt2 | {"val": "FFFFFF"} |
| accent1 | {"val": "1F3864"} |
| accent2 | {"val": "FFC000"} |
| accent3 | {"val": "A5A5A5"} |
| accent4 | {"val": "FFC000"} |
| accent5 | {"val": "5B9BD5"} |
| accent6 | {"val": "70AD47"} |
| hlink | {"val": "0563C1"} |
| folHlink | {"val": "954F72"} |

**字体方案（含东亚脚本）**

| 主题 part | 方案 | 字体映射 |
| --- | --- | --- |
| ppt/theme/theme1.xml | majorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme1.xml | minorFont | latin=Arial; ea=微软雅黑; cs=空（按脚本/运行时继承） |
| ppt/theme/theme2.xml | majorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme2.xml | minorFont | latin=Century Gothic; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=メイリオ; Hang=맑은 고딕; Hans=宋体; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | majorFont | latin=等线 Light; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック Light; Hang=맑은 고딕; Hans=等线 Light; Hant=新細明體; Arab=Times New Roman; Hebr=Times New Roman; Thai=Angsana New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=MoolBoran; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Times New Roman; Uigh=Microsoft Uighur; Geor=Sylfaen |
| ppt/theme/theme3.xml | minorFont | latin=等线; ea=空（按脚本/运行时继承）; cs=空（按脚本/运行时继承）; Jpan=游ゴシック; Hang=맑은 고딕; Hans=等线; Hant=新細明體; Arab=Arial; Hebr=Arial; Thai=Cordia New; Ethi=Nyala; Beng=Vrinda; Gujr=Shruti; Khmr=DaunPenh; Knda=Tunga; Guru=Raavi; Cans=Euphemia; Cher=Plantagenet Cherokee; Yiii=Microsoft Yi Baiti; Tibt=Microsoft Himalaya; Thaa=MV Boli; Deva=Mangal; Telu=Gautami; Taml=Latha; Syrc=Estrangelo Edessa; Orya=Kalinga; Mlym=Kartika; Laoo=DokChampa; Sinh=Iskoola Pota; Mong=Mongolian Baiti; Viet=Arial; Uigh=Microsoft Uighur; Geor=Sylfaen |

## 五主题结构差异（分别与 commercial 比较）

形状几何签名只比较有序形状类型、坐标、占位符类型/idx、表格维度与 chart 标记；文本签名比较实际文字的哈希。均排除颜色，不把“XML 不同”直接当成布局不同。

| 文件 | 页数 | 形状/位置/表格结构有差异的页 | 文字/形状顺序有差异的页 |
| --- | --- | --- | --- |
| cw_dark.pptx | 40 | 1,3,4,6,7,9,10,11,12,13,14,15,16,17,18,20,23,24,26,30,34,35,38,40 | 1,3,4,6,9,10,11,12,13,15,16,17,18,40 |
| cw_red.pptx | 40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 |
| cw_green.pptx | 40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 |
| cw_white.pptx | 40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,34,35,36,37,40 |
| sw_dark.pptx | 107 | 1,2,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,22,23,24,25,26,27,28,29,30,31,32,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,107 | 1,2,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,24,25,26,27,28,29,30,31,32,37,38,39,40,41,42,43,44,45,47,48,49,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,77,78,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,104,107 |
| sw_red.pptx | 107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,103,104,107 |
| sw_green.pptx | 107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,107 |
| sw_white.pptx | 107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,107 | 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,107 |

## cwtjdccwppt.cpp 函数与页码

原始文件 SHA-256：`9174dd98e7f669931ed09b0ff38171305c1471d29d0c8494699b762d8cd1c2d8`。下表为静态调用清单，条件分支的页集合不表示每次全部保留。无直接页索引的 `_png` 函数只产图，须结合后面的 InsertPng 参数映射；变量页码明确保留表达式。

| 函数 / 源码行 | 直接页索引 → 显示页 | 候选删除索引 | 生成图片文件 |
| --- | --- | --- | --- |
| GenerateReport :35 | 无直接索引/动态传入 | 无 | — |
| GenTitle :226 | 0→1 | 无 | — |
| GenZCFZB_zzcbh_png :289 | 无直接索引/动态传入 | 无 | zzcbh.png |
| GenZCFZB_zzcbh :362 | 1→2 | 无 | zzcbh.png |
| GenZCFZB_zzcbh_gjxm_png :546 | 无直接索引/动态传入 | 无 | zcgjxm.png |
| GenZCFZB_zzcbh_gjxm :657 | 2→3,3→4,4→5,5→6,6→7 | 2,3,4,5,6 | zcgjxm.png |
| GenZCFZB_zfzbh_png :866 | 无直接索引/动态传入 | 无 | zfzbh.png |
| GenZCFZB_zfzbh :946 | 7→8 | 无 | zfzbh.png |
| GenZCFZB_zfzbh_zb_png :1138 | 无直接索引/动态传入 | 无 | fzradar.png |
| GenZCFZB_zfzbh_zb :1226 | 8→9 | 8 | fzradar.png |
| GenZCFZB_zfzbh_gjxm_png :1316 | 无直接索引/动态传入 | 无 | fzgjxm.png |
| GenZCFZB_zfzbh_gjxm :1399 | 9→10,10→11,11→12,12→13,13→14 | 9,10,11,12,13 | fzgjxm.png |
| GenZCFZB_syzqybh_png :1596 | 无直接索引/动态传入 | 无 | syzbh.png |
| GenZCFZB_syzqybh :1753 | 14→15,15→16,16→17,17→18 | 14,15,16,17 | syzbh.png |
| GenLRB_whole_png :2075 | 无直接索引/动态传入 | 无 | lrbwhole.png |
| GenLRB_whole :2149 | 18→19 | 无 | lrbwhole.png |
| GenLRB_srcb_png :2469 | 无直接索引/动态传入 | 无 | lrb_cb.png,lrb_sr.png |
| GenLRB_srfx :2741 | 19→20,20→21,21→22,22→23,23→24,24→25 | 19,20,21,22,23,24 | lrb_sr.png |
| GenLRB_cbfx :2971 | 25→26,26→27,27→28,28→29,29→30,30→31 | 25,26,27,28,29,30 | lrb_cb.png |
| GenLRB_zb :3148 | 31→32 | 无 | — |
| GenCWZB_fx_png :3382 | 无直接索引/动态传入 | 无 | cwzbfx.png |
| GenCWZB_fx :4071 | 32→33 | 32,33,34 | cwzbfx.png |
| GenSummaryAndEnding :4166 | 35→36,36→37 | 24,25,35,36 | — |

### 文本、图片及表格调用

#### GenerateReport（原文件 :35）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertTableFun | 91 | `` |
| DeletePage | 201 | `i` |

#### GenTitle（原文件 :226）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 265 | `"slide0", "replace_map0"` |
| ReplaceTextAndSetSize | 271 | `"slide0", "replace_map0"` |
| ReplaceTextAndSetSize | 277 | `"slide0", "replace_map0"` |
| ReplaceText | 282 | `"slide0", "replace_map0_1"` |
| ReplaceText | 284 | `"slide0", "replace_map0_2"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map0 = {\"1\": \"" + strGS + "\", \"2\": \"" + strBGQ + "\"}");
vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 40},\n"
vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 32},\n"
vecAllLine.push_back("    replace_map0_1 = {\"汇报人：岁月云\": \"汇报人：***\"}");
vecAllLine.push_back("    replace_map0_2 = {\"岁月云\": \"***\"}");
```

#### GenZCFZB_zzcbh（原文件 :362）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 368 | `"slide1", "zzcbh_png_path", 118.0f, 122.0f, 405.0f` |
| ReplaceText | 542 | `"slide1", "replace_map1"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map1 = {\"1\": \"" + strLine + "\"}");
```

#### GenZCFZB_zzcbh_gjxm（原文件 :657）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 733 | `strSlideName, "zzcbh_gjxm_png_path", ((nZCXMCount==2\|\|nZCXMCount==3)?53.0f:21.0f), 103.0f, 636.0f` |
| ReplaceText | 776 | `strSlideName, "replace_map_zzcbh_gjxm"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strLine = "    replace_map_zzcbh_gjxm = {\"" + strIndex + "-1\": \"" + item.strName + "\", \"" + strIndex + "-2\": \"" + cwbb.zcfzb.strQCName + "\", \""
```

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", zzcbh_gjxm_table_data)");
```

#### GenZCFZB_zfzbh（原文件 :946）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 952 | `"slide7", "zfzbh_png_path", 118.0f, 122.0f, 405.0f` |
| ReplaceText | 1134 | `"slide7", "replace_map7"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map7 = {\"1\": \"" + strLine + "\"}");
```

#### GenZCFZB_zfzbh_zb（原文件 :1226）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 1239 | `"slide8", "zfzbh_zb_png_path", 498.0f, (etheme==etheme_ppt_red)?108.0f:115.0f, 370.0f` |
| ReplaceText | 1270 | `"slide8", "replace_zfzbh_sdbl"` |
| ReplaceText | 1273 | `"slide8", "replace_zfzbh_ldbl"` |
| ReplaceText | 1276 | `"slide8", "replace_zfzbh_zcfzl"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_zfzbh_sdbl = {\"1-1\": \"" + CWTJ_Base::GetStrDouble(dsdbl) + "\", \"1-2\": \"" + cwtjzb.GetSDBL_HLZ(ehy) + "\", \"1-3\": \""
vecAllLine.push_back("    replace_zfzbh_ldbl = {\"2-1\": \"" + CWTJ_Base::GetStrDouble(dldbl) + "\", \"2-2\": \"" + cwtjzb.GetLDBL_HLZ(ehy) + "\", \"2-3\": \""
vecAllLine.push_back("    replace_zfzbh_zcfzl = {\"3-1\": \"" + CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm) + "\", \"3-2\": \"" + cwtjzb.GetZCFZL_HLZ(ehy) + "\", \"3-3\": \""
```

#### GenZCFZB_zfzbh_gjxm（原文件 :1399）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 1465 | `strSlideName, "zfzbh_gjxm_png_path", 66.0f, 108.0f, 295.0f` |
| ReplaceText | 1506 | `strSlideName, "replace_map_zfzbh_gjxm"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strLine = "    replace_map_zfzbh_gjxm = {\"" + strIndex + "-1\": \"" + item.strName + "\", \"" + strIndex + "-2\": \"" + cwbb.zcfzb.strQCName + "\", \""
```

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", zfzbh_gjxm_table_data)");
```

#### GenZCFZB_syzqybh（原文件 :1753）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 2063 | `strSlideName, "syzqybh_png_path", 66.0f, 108.0f, 295.0f` |
| ReplaceText | 2069 | `strSlideName, strTemp` |

#### GenLRB_whole（原文件 :2149）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 2156 | `"slide18", "lrbwhole_png_path", 50.0f, 130.0f, 600.0f` |
| ReplaceText | 2461 | `"slide18", "replace_map_lrb_yysr"` |
| ReplaceText | 2462 | `"slide18", "replace_map_lrb_yycb"` |
| ReplaceText | 2463 | `"slide18", "replace_map_lrb_yylr"` |
| ReplaceText | 2464 | `"slide18", "replace_map_lrb_lrzejlr"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strYYSR = "    replace_map_lrb_yysr = {\"1\": \"";
strYYCB = "    replace_map_lrb_yycb = {\"2\": \"";
strYYLR = "    replace_map_lrb_yylr = {\"3\": \"";
strLRZEJLR = "    replace_map_lrb_lrzejlr = {\"4\": \"";
```

#### GenLRB_srfx（原文件 :2741）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 2856 | `strSlideName, "lrb_sr_png_path", (vecTContent.size()<=3)?68.0f:25.0f, 110.0f, 620.0f` |
| ReplaceText | 2875 | `strSlideName, "replace_map_lrb_sr_"+strIndex` |

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", lrb_sr_table_data)");
```

#### GenLRB_cbfx（原文件 :2971）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 3079 | `strSlideName, "lrb_cb_png_path", (vecTContent.size()<=3)?68.0f:25.0f, 110.0f, 620.0f` |
| ReplaceText | 3098 | `strSlideName, "replace_map_lrb_cb_"+strIndex` |

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", lrb_cb_table_data)");
```

#### GenLRB_zb（原文件 :3148）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 3190 | `"slide31", "replace_map_jlr"` |
| ReplaceText | 3201 | `"slide31", "replace_map_mll"` |
| ReplaceText | 3212 | `"slide31", "replace_map_lrl"` |
| ReplaceText | 3223 | `"slide31", "replace_map_jll"` |
| ReplaceText | 3265 | `"slide31", "replace_map_jlr"` |
| ReplaceText | 3283 | `"slide31", "replace_map_mll"` |
| ReplaceText | 3301 | `"slide31", "replace_map_lrl"` |
| ReplaceText | 3319 | `"slide31", "replace_map_jll"` |
| ReplaceText | 3378 | `"slide31", "replace_map_lrb_zbfx"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strJLR = "    replace_map_jlr = {";
strMLL = "    replace_map_mll = {";
strLRL = "    replace_map_lrl = {";
strJLL = "    replace_map_jll = {";
QString strLine = "    replace_map_lrb_zbfx = {\"1\": \"";
```

#### GenCWZB_fx（原文件 :4071）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 4086 | `"slide32", "cwzbfx_png_path", 18.0f, 5.0f, 745.0f` |

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", cwzb_fx_table_data)");
```

#### GenSummaryAndEnding（原文件 :4166）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 4233 | `strSlideName, "replace_map_adv"` |
| ReplaceText | 4242 | `strSlideName, "replace_map_adv_add"` |
| ReplaceText | 4252 | `strSlideName, "replace_map_weak"` |
| ReplaceText | 4261 | `strSlideName, "replace_map_weak_add"` |
| ReplaceText | 4271 | `strSlideName, "replace_map_yd"` |
| ReplaceText | 4280 | `strSlideName, "replace_map_yd_add"` |
| ReplaceText | 4288 | `strSlideName, "replace_map_end"` |
| ReplaceText | 4293 | `strSlideName, "replace_map_end"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map_adv = {\"1-" + strIndexTitle + "\": \"" + s_cwztresult.strListAdv.at(i) + "\", \"1-" + strIndexMS + "\": \""
vecAllLine.push_back("    replace_map_adv_add = {\"1-" + strIndexTitle + "\": \"\", \"1-" + strIndexMS + "\": \"\"}");
vecAllLine.push_back("    replace_map_weak = {\"2-" + strIndexTitle + "\": \"" + s_cwztresult.strListWeak.at(i) + "\", \"2-" + strIndexMS + "\": \""
vecAllLine.push_back("    replace_map_weak_add = {\"2-" + strIndexTitle + "\": \"\", \"2-" + strIndexMS + "\": \"\"}");
vecAllLine.push_back("    replace_map_yd = {\"3-" + strIndexTitle + "\": \"" + s_cwztresult.strListYD.at(i) + "\", \"3-" + strIndexMS + "\": \""
vecAllLine.push_back("    replace_map_yd_add = {\"3-" + strIndexTitle + "\": \"\", \"3-" + strIndexMS + "\": \"\"}");
vecAllLine.push_back("    replace_map_end = {\"end\": \"\"}");
vecAllLine.push_back("    replace_map_end = {\"end\": \"" + strEnding + "。\"}");
```

## cwtjdcswppt.cpp 函数与页码

原始文件 SHA-256：`05db4d4b4ae6d784b75b0236fed4694741bb03b8a9cc915daeada8bb468eefb8`。下表为静态调用清单，条件分支的页集合不表示每次全部保留。无直接页索引的 `_png` 函数只产图，须结合后面的 InsertPng 参数映射；变量页码明确保留表达式。

| 函数 / 源码行 | 直接页索引 → 显示页 | 候选删除索引 | 生成图片文件 |
| --- | --- | --- | --- |
| GenerateReport :34 | 无直接索引/动态传入 | 无 | — |
| GenTitle :229 | 0→1 | 无 | — |
| GenSFLPng :292 | 无直接索引/动态传入 | 无 | sfl.png |
| GenSFL :444 | 1→2,2→3,3→4,4→5 | 1,2,3,4,5,6,7,8,9,10,11,12,13 | sfl.png |
| GenWLPng :602 | 无直接索引/动态传入 | 无 | wl.png |
| GenWL :916 | 14→15,15→16,16→17,17→18,18→19,19→20,20→21 | 14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31 | wl.png |
| GenSRCBFYPng :1147 | 无直接索引/动态传入 | 无 | srcbfy1.png,srcbfy2.png |
| GenSRCBFY :1578 | 32→33,33→34,34→35,35→36 | 32,33,34,35,36,37,38,39,40,41,42,43,44 | srcbfy1.png,srcbfy2.png |
| GenSYZPng :1787 | 无直接索引/动态传入 | 无 | syz.png |
| GenSYZ :2045 | 45→46,46→47,47→48,48→49,49→50,50→51,51→52 | 45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60 | syz.png |
| GenZCPng :2385 | 无直接索引/动态传入 | 无 | zc.png |
| GenZC :2616 | 61→62 | 61,62,63,64,65,66,67,68,69,70,71,72,73,74 | zc.png |
| GenZC_FX :2935 | 无直接索引/动态传入 | 无 | — |
| GenYJSFPng :2974 | 无直接索引/动态传入 | 无 | yjsf.png |
| GenYJSF :3152 | 75→76,76→77,77→78,78→79 | 75,76,77,78,79,80,81,82,83,84,85,86,87 | yjsf.png |
| GenLRCSPng :3381 | 无直接索引/动态传入 | 无 | lrcs.png |
| GenLRCS :3574 | 88→89 | 88,89,90,91,92,93,94,95,96,97,98,99,100 | lrcs.png |
| GenEnding_FSPng :3863 | 无直接索引/动态传入 | 无 | fs.png |
| GenEnding_RadarPng :3967 | 无直接索引/动态传入 | 无 | radar.png |
| GenEnding1 :4026 | 101→102 | 无 | fs.png |
| GenEnding2 :4088 | 102→103,103→104 | 102,103 | radar.png |
| GenLRB :4151 | 无直接索引/动态传入 | 无 | — |
| GenZCFZB :4234 | 无直接索引/动态传入 | 无 | — |

### 文本、图片及表格调用

#### GenerateReport（原文件 :34）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertTableFun | 91 | `` |
| DeletePage | 204 | `i` |

#### GenTitle（原文件 :229）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 268 | `"slide0", "replace_map0"` |
| ReplaceTextAndSetSize | 274 | `"slide0", "replace_map0"` |
| ReplaceTextAndSetSize | 280 | `"slide0", "replace_map0"` |
| ReplaceText | 285 | `"slide0", "replace_map0_1"` |
| ReplaceText | 287 | `"slide0", "replace_map0_2"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map0 = {\"1\": \"" + strGS + "\", \"2\": \"" + strBGQ + "\"}");
vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 40},\n"
vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 32},\n"
vecAllLine.push_back("    replace_map0_1 = {\"汇报人：岁月云\": \"汇报人：***\"}");
vecAllLine.push_back("    replace_map0_2 = {\"岁月云\": \"***\"}");
```

#### GenSFL（原文件 :444）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 488 | `strSlideName, "sfl_png_path", 80.0f, 315.0f, 409.0f` |
| ReplaceText | 505 | `strSlideName, "replace_map_sflzb_mll"` |
| ReplaceText | 534 | `strSlideName, "replace_map_sflzb_zzssfl"` |
| ReplaceText | 545 | `strSlideName, "replace_map_sflzb_sdssfl"` |
| ReplaceText | 555 | `strSlideName, "replace_map_sflzb_fyl"` |
| ReplaceText | 575 | `strSlideName, "replace_map_sflms_mll"` |
| ReplaceText | 582 | `strSlideName, "replace_map_sflms_zzssfl"` |
| ReplaceText | 588 | `strSlideName, "replace_map_sflms_sdssfl"` |
| ReplaceText | 593 | `strSlideName, "replace_map_sflms_fyl"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map_sflzb_mll = {\"1-1\": \"" + strFY + "\", \"1-2\": \"" + strMS1 + "，" + strMS2 + "\", \"1-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_mll = {\"1-1\": \"" + strFY + "\", \"1-2\": \"" + strMS1 + "\", \"1-3\": \"" + strMS2 + "\", \"1-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_zzssfl = {\"2-1\": \"" + strFY + "\", \"2-2\": \"" + strMS1 + "，" + strMS2 + "\", \"2-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_sdssfl = {\"3-1\": \"" + strFY + "\", \"3-2\": \"" + strMS1 + "，" + strMS2 + "\", \"3-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_sdssfl = {\"3-1\": \"" + strFY + "\", \"3-2\": \"" + strMS1 + "\", \"3-3\": \"" + strMS2 + "\", \"3-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_fyl = {\"4-1\": \"" + strFY + "\", \"4-2\": \"" + strMS1 + "，" + strMS2 + "\", \"4-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflzb_fyl = {\"4-1\": \"" + strFY + "\", \"4-2\": \"" + strMS1 + "\", \"4-3\": \"" + strMS2 + "\", \"4-4\": \"" + strZB + "\"}");
vecAllLine.push_back("    replace_map_sflms_mll = {\"1-1\": \"" + strZB + "\", \"1-2\": \"" + strMS1 + "\"}");
vecAllLine.push_back("    replace_map_sflms_zzssfl = {\"2-1\": \"" + strZB + "\", \"2-2\": \"" + strMS1 + "\"}");
vecAllLine.push_back("    replace_map_sflms_sdssfl = {\"3-1\": \"" + strZB + "\", \"3-2\": \"" + strMS1 + "\"}");
vecAllLine.push_back("    replace_map_sflms_fyl = {\"4-1\": \"" + strZB + "\", \"4-2\": \"" + strMS1 + "\"}");
```

#### GenWL（原文件 :916）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 957 | `strSlideName, "wl_png_path", 265.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f` |
| InsertPng | 969 | `strSlideName, "wl_png_path", 265.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f` |
| InsertPng | 981 | `strSlideName, "wl_png_path", 167.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f` |
| InsertPng | 993 | `strSlideName, "wl_png_path", 65.0f, (etheme==etheme_ppt_red)?300.0f:315.f, 410.0f` |
| InsertPng | 1005 | `strSlideName, "wl_png_path", 172.0f, (etheme==etheme_ppt_red)?320.0f:330.f, 410.0f` |
| InsertPng | 1017 | `strSlideName, "wl_png_path", 65.0f, 315.0f, 410.0f` |
| InsertPng | 1029 | `strSlideName, "wl_png_path", 698.0f, (etheme==etheme_ppt_red)?88.0f:95.f, 630.0f` |
| ReplaceText | 1061 | `strSlideName, "replace_map_wl_zb"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strLine = "    replace_map_wl_zb = {";
```

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, 21, wl_table1_data)");
vecAllLine.push_back("    insert_table_data(prs, 22, wl_table2_data)");
```

#### GenSRCBFY（原文件 :1578）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 1629 | `strSlideName, "srcbfy1_png_path", 60.0f, 128.0f, 400.0f` |
| ReplaceText | 1696 | `strSlideName, "replace_map_srcbfy1"` |
| InsertPng | 1714 | `strSlideName, "srcbfy2_png_path", 60.0f, 128.0f, 400.0f` |
| ReplaceText | 1778 | `strSlideName, "replace_map_srcbfy2"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strLine = "    replace_map_srcbfy1 = {\"1\": \"" + swtjzb.GetSRCB_Title(vecSRCBFYZB.at(0)) + "\", \"2\": \""
strLine = "    replace_map_srcbfy2 = {\"1\": \"" + swtjzb.GetSRCB_Title(vecSRCBFYZB.at(1)) + "\", \"2\": \""
```

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", srcbfy_table1_data)");
vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", srcbfy_table2_data)");
```

#### GenSYZ（原文件 :2045）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 2081 | `strSlideName, "syz_png_path", 47.0f, 178.0f, 520.0f` |
| ReplaceText | 2376 | `strSlideName, "replace_map_syzfx"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
strLine = "    replace_map_syzfx = {";
```

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, 45, syz_table_zb_data)");
```

#### GenZC（原文件 :2616）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 2650 | `strSlideName, "zc_png_path", 47.0f, 178.0f, 520.0f` |

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, 61, zc_table_zb_data)");
vecAllLine.push_back("    insert_table_data(prs, 62, zc_table1_data)");
vecAllLine.push_back("    insert_table_data(prs, 63, zc_table2_data)");
vecAllLine.push_back("    insert_table_data(prs, 64, zc_table3_data)");
```

#### GenYJSF（原文件 :3152）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 3202 | `strSlideName, "yjsf_png_path", 78.0f, 310.0f, 410.0f` |
| ReplaceText | 3242 | `strSlideName, "replace_map_yjsfzb_yjsf"` |
| ReplaceText | 3299 | `strSlideName, "replace_map_yjsf_" + strIndex` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map_yjsfzb_yjsf = {\"1-1\": \"期末应交税费\", \"1-2\": \"￥" + strValue + "\", \"1-3\": \"" + strBD + "\", \"1-4\": \"" + strBJ + "\"}");
```

#### GenLRCS（原文件 :3574）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 3608 | `strSlideName, "lrcs_png_path", 47.0f, 178.0f, 520.0f` |

表格数据调用：

```cpp
vecAllLine.push_back("    insert_table_data(prs, 88, lrcs_table_zb_data)");
vecAllLine.push_back("    insert_table_data(prs, 89, lrcs_table1_data)");
vecAllLine.push_back("    insert_table_data(prs, 90, lrcs_table2_data)");
vecAllLine.push_back("    insert_table_data(prs, 91, lrcs_table3_data)");
```

#### GenEnding1（原文件 :4026）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 4035 | `strSlideName, "fs_png_path", 95.0f, -16.0f, 260.0f` |
| ReplaceText | 4040 | `strSlideName, "replace_map_ending_fs"` |
| ReplaceText | 4062 | `strSlideName, "replace_map_ending_weak"` |
| ReplaceText | 4083 | `strSlideName, "replace_map_ending_adv"` |

文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：

```cpp
vecAllLine.push_back("    replace_map_ending_fs = {\"score\": \"" + strFS + "\", \"status\": \"" + swfxresult.strFSTitle + "\", \"comment\": \"" + swfxresult.strFSMS + "\"}");
QString strLine = "    replace_map_ending_weak = {";
strLine = "    replace_map_ending_adv = {";
```

#### GenEnding2（原文件 :4088）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| InsertPng | 4112 | `strSlideName, "radar_png_path", 45.0f, 210.0f, 480.0f` |
| InsertPng | 4114 | `strSlideName, "radar_png_path", 45.0f, 220.0f, 430.0f` |

#### GenLRB（原文件 :4151）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 4155 | `"slide" + strSlide + "", "replace_map" + strSlide + ""` |

#### GenZCFZB（原文件 :4234）

| 调用 | 原文件行 | 参数（原表达式） |
| --- | --- | --- |
| ReplaceText | 4238 | `"slide" + strSlide + "", "replace_map" + strSlide + ""` |
