# 原版 PPT 五主题选择接入（2026-09-22）

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线 PR #61 / `9e75dd87ae8ab9bea5c09c630e9d6f17a1044f82`。本次可观察结果：NativePresentationWriter 能按财务/税务和五个 PPT 枚举选取原文件，在输出 `resources/` 保留对应模板，再执行既有原生文字、表格、图片和删页计划。

## 实现及产品边界

- `NativePresentationWriter::Write(path, templateDirectory, tax, theme, plan, error)` 复用 NativePresentationTemplate，不改模板母版、布局、主题或字体。HTML 通用 Write 重载保留给既有调用者。完整章节计划由各业务组合器负责，模板选择不生成缺失章节。
- 仅接受 commercial/dark/red/green/white，对应 `cw_*.pptx` / `sw_*.pptx`。HTML 枚举及 color 均明确失败；缺模板、错误编辑计划不覆盖已有报告。已有资源文件内容冲突时明确失败，不静默替换。
- UI 改为一个独立 PPT 下拉框，五选项，无需旧 Python 配置才显示。`ReportAppearance.pptTheme` 随不可变请求保存，偏好键 `reports/pptTheme`；无效值回到商业。旧的财务/税务独立字段保留为 API 兼容输入，新字段非空时优先。
- 最新用户要求优先于早期混色验收：当前 UI 不再展示混色，未创建 color 替代模板；旧显式 Legacy API 不在本次删除范围。旧偏好键不覆写，新共享偏好默认商业。
- 单独导出税务 PPT 且应用旁 `resources/ppt` 存在时，产品通过 HistoricalTaxPresentation → NativePresentationWriter 运行，无 Python。图表和规则沿用上一阶段，无本轮评分修改。
- **财务完整原生章节尚未齐。** 财务完整报告及旧的同时导出两类报告调用继续走已有配置的 LegacyPresentationRenderer。无旧配置时，显式选择主题会报错，不回退成与选择不符的通用版式。没有外观参数的旧通用 API 行为保留。
- 十份商业模板作为外置应用资源交付，脚本只复制白名单文件并核对 SHA256，不提交旧安装目录或私有模板到 Git。运行 `scripts/package-ppt-resources.ps1 -TemplateDirectory <原版模板目录> -ApplicationDirectory <应用目录>`；实际生成时只向该报告目录复制所选模板。

## 实际检查

| 检查 | 结果 |
| --- | --- |
| Qt 5.9 / MinGW 5.3 business_engine 完整业务版 | qmake + make 编译链接成功；不等于安装包/干净 Windows 验收 |
| Workspace 状态回归 | 五选项、HTML/PPT 分离、保存/恢复、无效 color 恢复商业、生成锁定、不可变快照、过期回调均通过 |
| Native writer 十模板实际编辑 | 十套全部通过；测试文字替换、可编辑表格、图像、删页及失败不覆盖 |
| 独立 ZIP/XML 核对 | 十套通过，原部件字节、文本/表格内容、图片关系/坐标、稳定删页 |
| 原模板复制 | 十份 SHA256 一致；报告旁所选模板原始字节一致 |
| 税务实际产品入口 | 五套各一份 23 页，只有请求的税务 PPT；无 Python 配置运行成功 |
| 税务主题内容检查 | 五套母版/布局/theme 部件与各自原件逐字节相同；两张附表段落和金额跨主题相同 |
| 旧无主题通用报告 smoke | 财务/税务 HTML/PPTX 全包生成通过 |
| WPS COM 实际打开 | 十模板 source/edited 封面、图表、附表共 60 张渲染；另五份产品税务报告各导出封面、税率、两附表、结束页，共 25 张 |
| 人工图像抽查 | cw_dark 封面、sw_white 编辑表、产品 dark 税率/green 附表/red 封面；文字、金额及图表可见 |
| 静态检查 | public header syntax 和 git diff whitespace 通过 |

本次跨主题比较按段落合并文本 run：dark 模板附表标题原本拆为两个带样式 run，而 commercial 为一个，未改写模板文字。原版 green 附表列头对比度偏低仍保留；没有以改变原模板外观解决。

## 复跑

```powershell
# Qt/MinGW 已在 PATH；使用仓库根目录
qmake tests/native-ppt-template.pro
# 建议在独立 build 子目录执行 qmake，再执行 mingw32-make
native-ppt-template.exe <模板目录> <输出目录>
python tests/native-ppt-template-check.py <模板目录> <输出目录>
powershell -ExecutionPolicy Bypass -File tests/run-analysis-workspace-state-test.ps1 -QtRoot <Qt kit> -MingwRoot <MinGW>
# tests/native-report-smoke.pro 编译后，先向 exe 所在目录打包资源
native-report-smoke.exe <输出根目录>/commercial commercial commercial tax pptx
# dark/red/green/white 同样运行，再核对
python tests/native-ppt-selected-tax-check.py <输出根目录> <模板目录>
```

私有证据：`build/template-selection/`、`build/template-report-output/`、`build/template-report-visual/`、`build/template-business-app/`。实际 COM 提供者是 WPS，不声称 Microsoft PowerPoint 验收。本轮未重跑全部章节的独立原绘图对照，也未解决既有整报告一像素差异；财务完整原生接入、全部模板逐页人工阅读、跨格式内容和客户发布门槛继续开放。此阶段以 Draft PR 交付，不关闭 Issue #13。
补充静态结果：Python reference、report output path、business Adapter 三项通过。UI shell 静态脚本在本机 Windows PowerShell 5 默认 ANSI 下解析失败；使用私有 UTF-8 BOM 副本并显式设置 Get-Content UTF8（模拟 CI pwsh 默认读取方式）后通过，未修改正式脚本断言。Workspace 实际 Qt 运行测试仍单独通过。
