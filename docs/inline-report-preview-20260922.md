# 工作区内报告预览

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10) 和 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。用户要求生成报告后保留参数与文件上下文，不再强制跳到结果页。本次仅接入桌面阅读流程，不修改计算规则、报告正文或导出模板。

## 当前行为

- 财务体检仍由 `Review` 缓存原分析结果，再自动请求一份财务 HTML；票据分析仍生成 HTML/PPTX 整包，读取返回目录中的 `发票分析报告.html`。复用控制器的 `AnalysisReady`、`ExportReady`、`ReportReady` 与请求 ID，未把文档组合器改为带 UI 信号的对象。
- `InlinePreviewWidget` 初始隐藏，成功读取 HTML 后在状态条和生成按钮下方展开。头部保留“报告预览”“全屏查看”“收起／展开”；正文内部滚动，高度限制 300–500px。折叠采用主体 `maximumHeight` 的 200ms InOutCubic 动画，标题栏约 52px；10px 上下内边距与可读按钮优先于约 40px 的估计值。
- 预览使用已有 Qt Widgets 的 `QTextBrowser`。仅在内存中移除脚本、浏览器 CSS 和内联样式；canvas 与原模板 chart-container 显示图表占位。相对图片以报告文件为基准加载，原 HTML 字节不变。“在浏览器中打开”使用真实本地文件 URL 显示完整图表。
- 财务“全屏查看”进入现有财务／税务简报与单份导出页；票据使用同一结果组件的文档阅读模式。保留现有查找、字号与滚动阅读，不声称新增打印或分页。往返保持工作区滚动位置、预览折叠状态及简报阅读位置。完整页显式导出仍自动打开默认程序；新 HTML 更新预览，PPTX 不覆盖 HTML 预览。
- 同一文件修改一个业务参数保留其他选择，并重新校验、清除旧分析与预览；更换完成过分析的文件清空所有企业参数，即使此前先改过某个参数。过期回调不能重开旧文件或显示旧企业预览。自动 HTML 失败留在工作区，可用已缓存分析重试。

## 实际验证

- Qt 5.9 / MinGW 5.3 `release business_engine` 构建通过，沿用既有 `-ffloat-store`。
- `analysis-result-flow-test`：自动预览请求、显式全页／浏览器、四类选择导出、Unicode 文件 URL、重复点击、过期结果、失败重试、改参保留与换企业清空通过。
- `analysis-workspace-state-test`：主题选择、不可变快照、过期校验、换企业隔离通过。
- `inline-preview-test`：HTML 表格与金额、相对图片、脚本移除、图表占位、原文件字节保留、连续折叠切换、缺失／空文件、票据目录加载及全页返回通过。
- `reading-view-test`：既有阅读行为和两种窗口尺寸的结果页几何通过；UI 壳静态回归通过，静态回归不代替运行测试。
- 忽略目录 `build/inline-preview-verification` 保存编译、测试、合成财报／发票实际生成记录与 Qt 渲染截图。视口为 1360×860、1120×720；offscreen 加载 Windows 中文字体，截图不是多显示器硬件 DPI 验收。

复跑四个 Qt 工程：对上述 `tests/<名称>.pro` 分别用 qmake `CONFIG+=release`、mingw32-make 构建，再运行对应可执行文件；无桌面环境可设置 `QT_QPA_PLATFORM=offscreen`。完整业务与随包验证方式沿用 [Windows 构建说明](build-windows.md) 和 `tests/verify-smart-tax-internal.py`。

## 范围与续做

完整包、实际应用源码 SHA、清单 SHA256、PR 依赖、检查点及回退入口统一见 [当前版本](current-version.md)。文库与合同依赖整包资料，不用独立构建目录替代交付。历史票据报告时间戳受本机 native-digit 影响的显示问题仍见 [报告缺口记录](report-gap-closure-20260921.md)，本次不改导出正文。Qt WebEngine、全格式等价、干净 Windows、正式账号和客户发布不属于本次验证。

视觉收尾：第 1 轮发现新票据全文模式表格间距及可访问名称两项问题；仅在该模式补齐单元格留白、修正阅读控件名称后，第 2/2 轮复核为 `ship`（覆盖这两项修复），未发现修复回归。最终截图沿用 `round1` 路径，首次证据保留 `round1-before-fixes`，不把旧报告／账号界面扩张为本轮验收。

完整包收尾：应用源码 `1022097f2f9bb6700ef6100edae0678e850b7b35` 已按原图标包另建完整业务包，5518 文件哈希、Windows 启动、149/1506 资料及四份财务／税务 HTML/PPTX 验证通过。仅 EXE 改变，其余 5517 个依赖哈希一致；新清单 SHA256 `e51866fbbcb438416df7a851f781e1cf9f7b42bf3cb8f347ecad9d5e4d68fd01`，入口与回退见当前版本页。
