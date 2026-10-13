# 财税文库与合同下载录屏布局核对

关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)。以原始录屏 `frame_260.jpg`（文库左目录、右原文）和 `frame_270.jpg`（合同左分类、右五列两行缩略图与页码）为结构基准，配色沿用用户选择的 B 蓝白色。源码只改 Qt 界面和资料呈现，不改任何业务数值、授权判断、报告或原文件内容。

| 页面 | 已接真实数据与操作 | 与录屏尚有差异 |
| --- | --- | --- |
| 财税文库 | 左侧分类树加入真实文章条目；右侧用包内 PDFium 渲染现有 149 篇 PDF 原文和页码，可翻页，仍可用系统程序打开或另存原文件。缺 PDFium 时如实提示并保留系统打开。 | 录屏的目录搜索与正文全文搜索是两个入口；当前只有标题／分类检索，没有全文索引。录屏中的打印、画笔、字号、放大镜和独立窗口工具栏未接入，不绘制无效按钮。文章画面选用包内第一篇，和录屏当时选中的文章不同。 |
| 合同下载 | 左分类树、右每页 10 个真实文件卡（5 列 × 2 行）、底部分页；已有预览图直接显示，缺图明确标“无预览”。系统程序打开、工作副本、受支持模板填写沿用原逻辑。 | 资料排序和录屏当前选中的“股权”类不同；当前实包共有 1506 项，其中 1307 项带预览路径。卡片下方保留真实文件操作栏，故不是逐像素原样。 |

PDFium 只在存在时通过动态库加载，使用内存中的本地 PDF 字节渲染，不依赖 Unicode 文件路径的系统编码。位图格式及初始化、渲染、释放顺序参考 [PDFium 官方头文件](https://pdfium.googlesource.com/pdfium/+/416cbeab1d93b1261dfb4584e0c8e47d9cd4720f/public/fpdfview.h)。`app/` 独立 UI 壳仍可编译；没有 PDFium 的壳仅保留系统原文打开路径。右侧文档可滚动阅读，外层工作区在 1248×828 的所测空态没有横纵滚动。

[原生 Qt 文库图](screenshots/u5-recording-library-1248.png)和[合同图](screenshots/u5-recording-contract-1248.png)来自同源码的 Windows Qt 测试程序，不是完整包 EXE 直接抓图。一次获准的第三轮修正后截图为 3 Pass、0 Fail，见[日志](logs/u5-006-resource-visual.log)。[资料 16 项回归](logs/u5-004-resource-library-test.log)含 2962 个源文件与预览图哈希、真实 PDF 首／次页、合同分页／搜索／打开与副本；[原生窗口及财税／票据非截图几何](logs/u5-005-resource-viewport.log)验证三板块外层滚动为 0。构建及完整包证据见本文件后续检查点段落。

仍未覆盖：全文检索、录屏全部阅读工具、无工程接口的票据三页、课程真实素材、普通壳的账号服务、54 个算税场景逐页原样和财税原版主总览。测试使用匿名资料和本地受检资源，未用真实企业信息截图。

## 独立构建与 `_22` 完整内部包

应用源码 `4a0c143800d3c18c9124f35ec1dc9ba3da63a744` 在干净独立工作树用 Qt 5.9/MinGW 编译：[资料测试程序](logs/u5-009-resource-clean-library-build.log)、[完整业务 EXE](logs/u5-010-resource-clean-business-build.log)、[主 Qt 测试程序](logs/u5-011-resource-clean-qt-build.log)及[不带业务引擎的独立 UI 壳](logs/u5-017-resource-clean-ui-shell-build.log)均退出 0。[16 项资料回归](logs/u5-012-resource-clean-library-test.log)通过，[文库／合同／财税／票据及现有算税布局](logs/u5-013-resource-clean-geometry.log) 5 Pass、0 Fail，没有新增截图。测试时 PDFium 和资料来自随后打包所用的 `_21` 基线；UI 壳仅验证编译，不等于完整业务包或运行成功。

新包入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_22\START.cmd`。`manifest.json` SHA256 `32cb8f19307762cf2a0c56e96c5f9b6add50d77a03b580dcf9d93b69da10acbb`，业务 EXE SHA256 `3ef5173085c427bd4ae4d91200b4da69fbee7afee52cb3b39a1b26ecba5304db`，5519 个清单文件；上一包 `_21` manifest SHA256 `5657a19189bd01de227aadd30244cb29dde0ffc40bdeb531e8e4faa7f5743e3f` 为受检资料／运行依赖基线。[装配](logs/u5-014-resource-package-stage.log)与[包级验证](logs/u5-015-resource-package-verify.log)退出 0；[包级结果](evidence/u5-resource-package-result.json)含逐件哈希、Windows Qt 启动与四份匿名报告输出。随后以 `_22` **包内**文库和 PDFium 资源重跑[16 项资料测试](logs/u5-016-resource-package-library-test.log)通过。完整包验证不替代生产账号、干净 Windows、真实高 DPI 或各类报告原版同输入同参数对照； `_21` 是整目录回退点。
