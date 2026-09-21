# 旧税务 PPT 入口风险续页修复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #31 的 `2fe2dcbe51137059033440968ef70cbbb9c51030`。此前已证明旧 `FXCL` 对超过四条风险只保留前四条；本阶段把已验收的分组行为同步到显式启用的旧运行环境入口。

## 行为及边界

每四条风险一页，最后不足四条使用原有对应模板，建议在每页完整保留。风险等级、评分、正文和顺序不重新计算。一至四条及无风险沿用原路径。原模板“中风险”与枚举“低风险”的术语疑点保持待核准。

生成过程中仍按原模板索引填写所有章节、倒序删除多余页；续页先排队，最后保存时才插在各自保留页后，避免改变后续章节索引。原模板 XML 用于恢复被删除的候选版式，保留空白文字、样式与布局。包内关系仅支持此次模板需要的布局、图片、标签及超链接，其他关系明确失败；单份最多 1000 张续页。失败时移除本次临时文件，保留此前输出。

`riskcontinuations.py` 通过 Qt 资源嵌入旧生成脚本，使用原先已启用的 Python/python-pptx/lxml 环境，没有向默认原生路径引入 Python 依赖。原生续页仍由 Qt 实现。没有修改财务生成器、模板、规则或评分。

## 实际检查

- Qt 5.9 / MinGW 编译通过，从实际资源和 `FXCL` 提取 25 组可执行程序。
- 五套税务模板共 125 份旧入口文件，与原生续页结果比较完整可见页 XML、页面顺序、风险各出现一次、建议每页保留及包关系有效性，全部通过。涵盖 5/8/9/17 条、两种风险等级、三种板块位置及同份报告两个板块续页。
- 执行风险填充后原 107 页索引不变；保存阶段模拟删除续页锚点，正确失败，旧文件字节及临时目录检查通过。
- WPS 演示渲染 150 张候选/参考截图，75 对像素一致；人工查看白色模板第 17 条末页，条目、建议完整。渲染软件身份记录在 `visual-renderer.json`，不是 Microsoft PowerPoint 兼容性证明。
- 通过 `tests/legacy-ppt-reuse.pro` 完整旧运行环境入口生成 commercial 财务及税务报告，正常返回，税务评分 96。此合成冒烟验证资源装配与完整脚本执行；溢出行为由上述 125 份专门测试覆盖，不把普通冒烟误称为全规则覆盖。

原有 133 组风险计划、245 对单页 XML/布局/母版/主题回归，以及 125 份原生续页回归全部通过。一次比较提前于样例生成结束启动，仅读到 91 组而失败；等待生成完成后顺序重跑，133 组及 245 对均通过。完整原生财务/税务报告接入、HTML/PPTX 全内容对照、十套完整报告逐页视觉验收四项仍未完成，Issue #13 保持开放。

## 复跑和证据位置

先按[原生续页记录](native-ppt-tax-risk-continuations-20260921.md)生成 `build/tax-continuations` 的 25 组基线及逐页参考。在 `build/legacy-tax-continuations-test` 对 `../../tests/legacy-ppt-tax-continuations.pro` 执行 qmake、mingw32-make，回到仓库根目录运行：

```text
build/legacy-tax-continuations-test/release/legacy-ppt-tax-continuations.exe build/tax-continuations build/legacy-tax-continuations
<existing-oracle-python> tests/legacy-ppt-tax-continuations.py build/legacy-tax-continuations <templates> build/tax-continuations
```

将基线中的 `*-reference-*.pptx` 复制到 `build/legacy-tax-continuations`，然后运行：

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-continuations-visual.ps1 -ReportDirectory build/legacy-tax-continuations -OutputDirectory build/legacy-tax-continuations-visual
<existing-oracle-python> tests/native-ppt-tax-continuations-pixels.py build/legacy-tax-continuations-visual
```

共用截图脚本文件名的 `native` 在此次运行表示待核对的旧入口候选，输入目录明确区分。单页回归输入/日志在 `build/tax-risk-legacy-recheck` 和 `build/tax-risk-legacy-recheck-oracle.log`，完整入口冒烟在 `build/legacy-reuse-continuation-smoke`。私有模板、运行环境、报告及截图均不提交。

PR #31 所记 24 组原版截断是修复前证据；当前原生比较脚本不再要求旧函数继续截断，整段旧行为改由本次测试验收。复跑须先完成样例生成，再执行依赖它的比较脚本。
