# 原生税务风险续页候选

后续状态：旧复用入口已另行补齐续页，见[修复与验收](legacy-tax-risk-continuations-20260921.md)。下文旧入口未改及截断记录描述本阶段提交时的状态。

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，基线为 PR #30 的 `526fb54851e6636028c311b30e7b1fdfd46e6358`。本阶段补齐原生风险结论超过四条的分页，解除上一候选对超容量输入的拒绝。完整税务报告产品入口尚未切换；旧 Python 复用路径的整段截断行为本轮未改，不能称为现役所有入口已修复。

## 行为与实现

低/高风险超过四条时，每四条按顺序分组；每组使用原版对应等级、一至四条的模板，最后不足四条按实际条目数选版式。每条风险只出现一次，原建议完整保留在每页，风险等级、顺序、措辞、标点和评分不重算。无风险及原有一至四条路径保持不变。

`PresentationTemplatePlan::Continuation` 指定原模板来源页、保留的原页面锚点和本页文字替换。复制基于编辑前的模板字节，避免同一模板复制多次时携带前页已经替换的文字。续页按计划顺序插在锚点后；多个板块各用自己的锚点，不改变其他原页面索引。

模板编辑器为每份复制创建新的幻灯片部件、唯一关系 Id 和幻灯片 Id，登记内容类型；布局、图片、标签和超链接继续引用原资源。原模板中已从可见页列表删除的候选版式仍可作为复制来源。缺失来源、被删除的锚点、缺少必要占位符均失败，已有输出文件不覆盖。

当前复制能力限定于 `ppt/slides` 目录，以及布局、图片、标签、超链接关系；具有备注页、内嵌图表等其他关系的来源明确拒绝，不能把本次五套税务模板以外的任意 PPT 复制列为已支持。单次最多 1000 张续页，超限返回失败。本轮实际验收使用五套税务模板，未修改私有模板文件。

## 对照与实际验证

- 先执行原版 `FXCL` 的整段输入，在 24 组五条以上风险样例中确认第五条未进入原版替换映射，形成原版截断证据。没有把截断结果当作候选的正确答案。
- 原生生成 120 份单板块文件：五主题 × 税负率/资产/利润收益 × 两种风险枚举 × 5/8/9/17 条。再生成五主题的双板块文件，共 125 份。每份保留原封面及结尾页，验证插入位置、前后页面身份与原始字节未变。
- 逐页参考来自原版 `FXCL` 对相应完整分组的实际指令执行，使用原模板和 python-pptx 的真实 XML 部件序列化。所有候选页的全文、空白文字、字号、样式、节点顺序和属性与分组参考一致。核对每条输入风险恰好一次、建议每页完整、关系目标存在、关系/页面 Id 唯一和续页内容类型完整。
- Qt 5.9 / MinGW 编译、运行通过；四类失败验证均保留旧输出。原有 133 组风险计划生成和 245 对单页文件结构回归通过。
- WPS 演示渲染五主题的九条、五条、十七条及双板块样例，共 150 张候选/参考截图；75 对页面像素一致。实际软件注册来源见 `visual-renderer.json`。Microsoft PowerPoint 兼容性继续未验收。
- 人工查看十七条风险的最后一页及双板块交界前后两页，确认末条可见、章节标题按板块切换、正文及建议无裁切。这是限定合成样例的视觉检查，不是完整报告验收。

参考比较使用 `slide.part.blob` 的实际包序列化，不使用会自动美化缩进的 `slide.element.xml`。没有忽略正文空白来绕过差分。

最终文件与逐页参考在 `build/tax-continuations`，检查日志为 `build/tax-continuations-check.log`，视觉证据为 `build/tax-continuations-visual`。原有回归仍在 `build/tax-risk`。生成文件、私有模板、运行环境不提交。

## 复跑

在 `build/tax-continuations-test` qmake `../../tests/native-ppt-tax-continuations.pro` 并编译，回仓库根按顺序运行：

```text
build/tax-continuations-test/release/native-ppt-tax-continuations.exe <templates> build/tax-continuations
build/tax-continuations-test/release/native-ppt-tax-continuations.exe <templates> build/tax-continuations --multi
<existing-oracle-python> -I -X utf8 tests/native-ppt-tax-continuations-check.py build/tax-continuations <templates>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-continuations-visual.ps1 -ReportDirectory build/tax-continuations -OutputDirectory build/tax-continuations-visual
python tests/native-ppt-tax-continuations-pixels.py build/tax-continuations-visual
```

重新编译并运行上一阶段 `tests/native-ppt-tax-risk.pro`，再运行 `tests/native-ppt-tax-risk-package.py build/tax-risk`，验证既有单页路径。Python/python-pptx/WPS/Pillow 仅用于参考与验收，原生分页和模板复制没有新增这些运行依赖。

仍未决：旧复用路径同步修复、七个完整业务板块及产品入口接入、模板“中风险”与枚举“低风险”命名核准、完整 HTML/PPTX 内容对照、十套完整报告逐页及 Microsoft PowerPoint 验收。
