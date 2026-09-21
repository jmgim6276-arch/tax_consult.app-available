# 原生 PPT 封面与核心附表

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖原生模板编辑基础 PR #20（`bd7db6119ea735247ef9cd24c19a89a368a735c5`）。本阶段将财务/税务共用的封面、利润表附表、资产负债表附表转为原生操作，尚不代表完整业务报告或产品入口接入。

## 实现

`HistoricalPresentationSections` 从原版 `GenTitle`、`GenLRB`、`GenZCFZB` 适配。封面保持年度/季度/报送日期回退、企业名称遮罩及 14/18 字长度的字号分支。两张附表各读自身单位及期间列名，累计 92 个单元格操作，保留原科目别名和零值触发的回退表达式。没有新增分析或评分，也未静默修正原版将零值作为回退条件的行为；缺项与真实零的规则审查不能由本次渲染对照代替。

模板编辑器增加单元格替换：只改首段首个 run，保留原字体、字号、粗体、对齐及直接 RGB 色；继承/主题颜色采用原辅助函数指定的备用色，暗黑 `BDD7EE`，其余 `0070C0`。新建 run 保持继承样式。单元格越界或非法备用色明确失败，已有输出不被覆盖。封面两个历史汇报人标签是可选替换，主题不含该标签时不报错；企业和报告标题仍须存在。

生产章节模块只依赖现有财务模型和原生模板操作。旧 Python 生成器仅链接到对照测试程序，不作为本模块生成依赖。两份既有 HTML 和业务规则文件未修改。

## 实际验收

- Qt 5.9 / MinGW GCC 5.3 编译、运行通过。
- 10 组输入 × 财务/税务 × 5 模板，共 100 对文件、300 对页面。原版侧实际调用保留的 C++ `GenTitle/GenLRB/GenZCFZB` 生成脚本，再由既有独立 python-pptx 环境实际写出 PPTX；候选侧原生生成。参考侧沿用已单独修正的 ASCII 金额格式，不称为与旧异常字形逐字相同。
- 输入覆盖全零、正负金额、不同单元格数值、元/万元分表单位、比较期/累计列名、企业名称 14/15/18/19 字边界、空名称、遮罩、四季度分支、年度与报送日期回退、日期缺失。模型中的别名和零值回退用不同数值激活，未宣称覆盖全部解析输入。
- 独立 ZIP/XML 检查所有可见文字 run、单元格、字体、字号、颜色、段落样式、表格网格、单元格样式、行高、形状位置与原页面 ID 顺序，100 对均一致。
- 原生专用特殊文本用例确认引号、`&`、尖括号、花括号及反斜杠保持字面内容，未送入 Python。原版侧不执行不安全自由文本测试。
- PowerPoint 渲染每套模板的样例 1 和 4（14 字和 19 字企业名称），原版/候选共 120 张截图；60 对 1280×720 页面像素完全一致。人工查看红色财务 19 字封面、暗黑财务利润表、白色税务资产负债表，金额、单位、负号及高亮完整。
- 既有十模板原字节往返、图片、表格扩展、稳定删页与失败保留输出测试继续通过；新增单元格行列越界、非法颜色失败检查通过。

## 复跑

Qt/MinGW bin 在 PATH 中，在 `build/sections-test` 下运行：

```text
qmake ../../tests/native-ppt-sections.pro
mingw32-make -j4
release/native-ppt-sections.exe <原模板目录> <输出目录>
```

回到仓库根目录，使用已存在、独立的原版对照 Python 环境（须有 python-pptx），不是向产品添加 Python：

```text
<原版对照python.exe> -I -X utf8 <输出目录>/oracle.py
python tests/native-ppt-sections-check.py <输出目录>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-sections-render.ps1 -Output <输出目录> -Visual <截图目录>
python tests/native-ppt-sections-pixels.py <截图目录>
```

像素检查仅 QA 环境需要 Pillow，PowerPoint 渲染仅 Windows QA 环境需要 Office。原模板、生成脚本、报告和截图留在本地 `build/sections-output`、`build/sections-visual`，不提交私有素材。

## 未完成的完整报告门槛

财务正文各 Gen 分支、原图表数据与外观、总结及权益说明仍须接到同一原生操作清单；税务评分及风险章节需独立适配。之后才能接产品导出、同输入跨格式内容对照和十套完整报告逐页验收。三个章节的结构及视觉一致不证明其余页面、规则或整个报告完成，也不关闭 Issue #13。
