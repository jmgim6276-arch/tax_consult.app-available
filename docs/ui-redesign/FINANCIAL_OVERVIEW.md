# 财税体检主工作区八指标总览

> 历史 `_23` 记录：以下流程、视觉结论及轮次属于旧总览。2026-10-10 用户确认的自动导入填值、四色动效、单入口结果跳转和可视化主题选择已在独立本机候选实现，见 [新改版记录](FINANCIAL_REVIEW_20261010.md)。旧 `_23` 目录与正式源码检查点不被替换。

2026-10-09；关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)。原录屏 `frame_240.jpg` 在主工作区按文件入口、企业／期间、两行四列指标、四列参数及报告按钮排版。`_22` 的真实八指标只位于分析简报页，主工作区仍是上传步骤。此次把同一 `AnalysisSummary.dashboardValues` 原值放到主工作区对应位置，并以四组单选项呈现现有行业、纳税人类型、企业规模和地区选项。选项继续写回原 `QComboBox` 和 `AnalysisParameters`；没有增加录屏中存在而当前业务模型缺失的地区值。

金额仅在已有指标和单位存在时显示；缺失的指标为“—”，导入前八格也是“—”。旧请求不得覆盖新结果；换企业文件或改参数后清除主总览和报告入口。报告主题、分析、按需导出及浏览器打开继续使用现有 Qt 控制器和计算／报告接口。主工作区不再展开长篇 HTML 预览，分析简报由“查看分析简报”进入，并在简报中打开生成的完整 HTML。

最终布局还将常态成功横条收起，只在等待、警告或失败时显示；三个百分比卡绘制 B 蓝白色环图，报告按钮居中。[原生 Qt 空态](screenshots/u4-financial-centered-empty-1248.png)与[匿名结果态](screenshots/u4-financial-centered-result-1248.png)来自同源码 Qt 测试程序，尺寸 1248×828；结果值是匿名工作簿对应的测试摘要，**截图本身没有直接调用解析器**。独立的 `secondary-data-smoke` 实际解析匿名财务、进销项工作簿，核对八个指标、真实票据行及缺字段拒绝，见 `logs/u4-340-financial-realdata-smoke.log`。

最终验证见 `logs/u4-327-financial-state-after-layout.log`、`logs/u4-331-financial-geometry-final.log`、`logs/u4-336-financial-button-geometry.log`、`logs/u4-338-financial-overview-business-final.log`、`logs/u4-339-financial-realdata-build.log`、`logs/u4-340-financial-realdata-smoke.log` 和 `logs/u4-341-financial-centered-approved-visual.log`。请求生命周期、换企业清空、独立导出、八卡映射及 1248×828 主窗下横纵滚动最大值为零均通过。测试开发中曾在更窄的 1040×788 工作区测出 8 像素纵向滚动，见 `logs/u4-328-financial-flow-after-layout.log`；将卡片高度收紧后，以主窗对应的 1058×788 内容区及原生主窗复测通过。

独立完整内部候选 `_23` 使用源码 `6a0be4d78917e42f1c91d621eeb80e2c357f039e`，以 `_22` 完整目录为经哈希核验的资源基线；入口为 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_23\START.cmd`，manifest SHA256 `b5dc960717f4fc123421e1026f5fac2e19caeb2fc0f58d61498ebc45d28dfe89`。`logs/u4-342-financial-package-stage.log` 记录 5519 个文件装配；`logs/u4-343-financial-package-verify.log` 与 `evidence/u4-financial-overview-package-result.json` 记录逐件哈希、Windows Qt 启动、149 篇文库、1506 份合同及四份匿名财务／税务 HTML/PPTX 报告实物验证。包级验证不等于干净 Windows、生产账号或原版报告严格等价。

仍待对齐：原录屏在文件导入后自动填充总览；当前既有业务流程需要用户点击“出具财税分析报告”触发分析，保留了原请求门槛。原报告页为另一个页面／浏览器文档，与 `frame_250.jpg` 的原工具界面未逐项同输入验收。录屏金额卡的底部波纹装饰未做，仅保留指标位置、名称和实际数值。截图轮次已按 `impeccable` 技能分别获准并使用完毕。
