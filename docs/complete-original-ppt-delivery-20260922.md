# 完整原工具 PPT 内部交付（2026-09-22）

关联需求：[Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线 5ab8e6e（PR #65）；本阶段独立分支 feat/complete-original-ppt-delivery-20260922。

用户明确允许「如果不通过可以退回到沿用原工具 python 的方式实现」。本次完整报告采用现有 LegacyPresentationRenderer、原版 Gen* 流程、Matplotlib PNG 与 python-pptx。HTML 继续使用现有实现。未修改计算规则、评分、原始模板布局或随机措辞/颜色；图表是 PNG，正文和表格可编辑。

## 行为变化

显式配置原工具时，NativeReportRenderer 优先使用该配置，即使旁边存在 resources/ppt 原生候选模板。错误的显式配置返回失败，不偷偷换用另一套引擎。未配置时保留原有候选路径。财务原生章节移植尚未全部完成，不能将本阶段称为纯原生财务报告完成。

## 实际验证

- Qt 5.9 / MinGW 5.3：业务程序、报告 smoke、legacy-ppt-reuse 编译通过。
- 五主题 commercial/dark/red/green/white：各生成完整财务 17 页、税务 23 页，合计十份 200 页；税务合成样例均为 96 分。
- legacy-ppt-package.py：十包原始母版、布局、主题、关系和主要金额检查通过。
- pptx-package-contract.py --package-only：常规十包及密集十包通过。XML 中未删除的孤立 slide parts 不代表可见页数，未据此宣称 HTML/PPT 等价。
- complete-original-ppt-content.py：财务五主题可见页序、全部章节族、十个图表页、主要金额通过；--dense 检查九项资产及十行表格通过。
- complete-original-ppt-route.ps1：旁置原生模板时原配置优先；错误配置退出且无部分 PPT；五主题 HTML/PPTX 完整生成、单独税务 PPT 生成通过。
- special、empty-summary、missing-runtime、missing-template、missing-tax-template、timeout 六项回归通过，无错误情况下的部分 PPT 残留。
- LibreOffice 26.2.6.3（官方签名 MSI，仅本地隔离解包）实际导出全部十份 PDF；Poppler 渲染全部 200 页并逐页视觉检查。另检查五套密集财务第 3 页，九行科目、金额、表格及图表完整。未声称 Microsoft Office 验收。
- 内部目录包含新业务 EXE、Qt（含 Qt5Xml）、Excel/PDF worker、PDFium、原工具 Python 及依赖、十模板和既有资料包；随包 Python import 检查及 --update-health-check 0.2.0.914 退出 0。

## 复核命令

```powershell
python tests/legacy-ppt-package.py build/complete-ppt <original-template-directory>
python tests/pptx-package-contract.py build/complete-ppt --package-only
python tests/complete-original-ppt-content.py build/complete-ppt
python tests/complete-original-ppt-content.py build/complete-dense --dense
# 先将 Qt 运行时加入 PATH，再运行：
./tests/complete-original-ppt-route.ps1 -SmokeExe <native-report-smoke.exe> -PythonPath <python.exe> -TemplateDirectory <templates> -Output <new-output-directory>
```

生成样例：legacy-ppt-reuse.exe <python.exe> <templates> <output/theme-N> N regular（N=6..10）；密集样例将 regular 换为 dense。

本地证据：build/complete-ppt、build/complete-dense、build/complete-route-verified、build/complete-regression、build/office-qa/render、build/office-qa/dense。编译日志为 build/complete-app-build.log、complete-smoke-build.log、complete-dense-build.log；部署日志 complete-delivery-deploy.log。

## 交付和限制

build/complete-report-delivery/ 中 START.cmd 启动程序，index.html 提供十套 PPT/PDF 示例入口。PDF 仅为 LibreOffice 验收预览，不是新增产品 PDF 导出。manifest.json 记录源码提交及每文件 SHA256；私有运行依赖、模板、资料及生成报告均不提交 Git。

功能完整输出和 LibreOffice 打开通过；视觉质量仍存在原版问题：暗黑部分文字低对比度、绿色附表表头低对比度、折线标签靠近/局部重叠、随机浅色矩形树图上白字不清晰。未修改原布局来掩盖这些限制。密集验证只覆盖当前九项样例，不代表任意长文/任意行数。未新增全套税务规则核准、全条件分支穷举、干净 Windows 整机验证或生产签名安装。Issue #13 不因此关闭，内部包不得当作客户发布版。