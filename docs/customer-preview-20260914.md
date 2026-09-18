# 客户验证安装包（2026-09-14）

历史基线：本页记录 0.1.0.914 首轮安装验证；PPT 路径问题已由[0.1.1.914 修复版](customer-feedback-fix1-20260914.md)处理。当前交付与用户确认的更新结果见[A 阶段记录](auto-update-phase-a-20260914.md)，下述验收数字只属于本页版本。

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。用户本轮授权范围：把业务程序、运行库、原版 PPT 环境／模板、文库及合同资料统一打包，创建桌面快捷方式，并验证安装、分析、报告导出和卸载。

原有可执行文件使用本机绝对路径访问外置 Python 和 PPT 模板，单独复制程序目录不能保证客户机可用。首版安装器在当前用户目录安装完整依赖，并按实际安装位置写入 PPT 配置；后续发现非 UTF-8 系统编码下的中文路径兼容性缺口，见[客户修复版记录](customer-feedback-fix1-20260914.md)。主程序旁的 `library` 包含 149 篇正文与 1,506 项合同／模板。

## 安装产物

- 安装器：`CaishuiAnalysis-Preview-20260914-Setup.exe`，安装版本 `0.1.0.914`。
- SHA-256：`6041f27a0ccca76616b285fc60aa63efc14b5276d6b8ea2d8740e90f27e902a9`。
- 大小：258,232,122 字节，约 246.3 MiB。
- 目标：x64 Windows 10/11；主程序和 PDF worker 为 x86，Excel worker 为 x64。
- 默认目录：当前用户 `LocalAppData/Programs/CaishuiAnalysisPreview`，无需管理员权限。
- 快捷方式：桌面和开始菜单“财税分析工具（客户验证版）”。
- 卸载移除安装文件、快捷方式与安装目录日志，保留文档目录报告及用户另存的资料。
- 本次为未签名验证包；账号、设备限制、自动更新以及正式客户发布仍有独立待办。

原版 PPT 已按用户授权成为本验证包内的外置子进程运行环境。这一授权覆盖旧 Issue 中“部署不得携带 Python”的早期约束；Excel/PDF 解析边界及业务计算没有迁回 Python。

## 文件边界与依赖

`scripts/stage-preview-package.py` 仅接收明确指定的业务程序、两个 worker、PDFium、Qt 部署工具、独立 Python、十份原模板和经哈希核对的资料库。输出目录必须新建，不清理或覆盖旧交付包。

文库只复制索引实际引用的正文、合同、模板和预览图，共 2,962 个资源文件。索引保留显示信息与关联关系，去掉迁移现场来源和复核元数据；不复制旧加密原包、客户输入、生成报告、源码快照、账号文件或运行日志。安装清单覆盖 5,519 个文件，另有清单文件自身及安装时生成的配置／卸载文件。

PPT 环境以官方 CPython 3.8.10 x86 embedded ZIP 和 PyPI 二进制包重新组装。依赖固定在 `packaging/ppt-requirements.txt`，包括 python-pptx 1.0.2、Matplotlib 3.7.5、NumPy 1.24.4、Pillow 10.4.0、lxml 6.0.1。补入 Microsoft 签名的 x86 MSVCP140/VCRUNTIME140 14.44.35211.0，安装测试确认实际从包内加载；文件哈希固定于 `packaging/msvc-runtime-files.json`。未复制 Windows 核心系统 DLL。

Qt、GCC runtime、Calamine 32 项依赖、PDFium 及其依赖许可随包提供。CPython 及 Python 包许可保留在官方发行文件／dist-info 元数据内。MSVC 来源、版本与许可链接位于 `third-party/msvc`。这些材料不替代正式商业发布时的完整分发许可核对。

## 构建入口

先用现有业务构建脚本取得当前源码的业务 EXE 和两个 worker。准备已固定版本的 Python embedded 目录及第三方资料后，使用：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File scripts/build-customer-preview.ps1 `
  -ProgramDirectory <业务部署目录> -LibraryDirectory <完整资料库> `
  -TemplateDirectory <十份原版PPT模板目录> -PythonRuntime <独立Python目录> `
  -BuildPython <Python3.11或更新版> -InnoCompiler <InnoSetup6.7.3的ISCC.exe> `
  -ChineseMessages <ChineseSimplified.isl> -QtRoot <Qt5.9目录> -MingwRoot <MinGW5.3目录> `
  -PdfNotices <PDFium对应许可目录> -SyntheticWorkbook <合成财务样例.xlsx> `
  -OutputRoot <新的输出目录>
```

本轮已实际运行这个完整入口，最终输出位于 `build/customer-preview-final-20260914/delivery`。编译器只在制作安装包的电脑上需要。

上游来源：[Inno Setup](https://jrsoftware.org/isdl.php)、[Python 3.8.10 embedded](https://www.python.org/downloads/release/python-3810/)、[简体中文安装器翻译](https://github.com/kira-96/Inno-Setup-Chinese-Simplified-Translation)、[Microsoft 部署说明](https://learn.microsoft.com/en-us/cpp/windows/deployment-in-visual-cpp)。下载的 Python ZIP SHA-256 为 `760dc79bcb434ee80b1001a30bb6f798287881851bac6d8137867894d40ef1fc`；Inno Setup 安装器为 `9c73c3bae7ed48d44112a0f48e66742c00090bdb5bef71d9d3c056c66e97b732`，已核验有效发行方签名。

## 验证入口与边界

`packaging/Test-CustomerInstaller.ps1` 安装实际成品到新建的中文／空格目录，验证快捷方式，清除子进程的开发环境路径与 SYY/Python/Qt 覆盖变量，检测窗口消息响应、运行库来源及全部安装哈希，然后执行业务 EXE 的 `--verify-install` 入口，生成四份真实财务／税务 HTML/PPTX。随后检查 PDF worker、HTML 本地资源和 PPTX 包／幻灯片结构，最后卸载并核对报告保留。

该入口仅在明确传入命令行参数时执行。普通启动仍进入已接入的业务窗口。本轮修正了验收工具自身的隐藏窗口识别、WOW64 模块枚举、进程退出码读取及自检入口的临时列表生命周期／主题标识问题。Windows 隐藏进程的 `MainWindowHandle` 为零是[已记录的系统行为](https://learn.microsoft.com/en-us/dotnet/api/system.diagnostics.process.mainwindowhandle)，验收现用进程所属 Qt 窗口的消息响应作为判据。

`verify-local.cmd` 运行本机隔离验证；`verify-clean-windows.cmd` 标记在用户指定的干净电脑上验收，若检测到开发工具则拒绝把该环境视为干净电脑。为避免替换已有预览安装，该完整安装／卸载工具在同 AppId 已安装时会停止。结果保留到执行电脑的桌面。

本机是 Windows 11 Home，没有 Windows Sandbox 或可用虚拟机。本机隔离检查和导入／导出成功不能替代干净 Windows 实机验收。干净 Windows 验收仍需在另一台合适的电脑或虚拟机上执行。

最终安装包的本机实测结果为 **passed**，证据位于 `build/customer-preview-final-20260914/verification-local/`：

| 项目 | 实际结果 |
| --- | --- |
| 安装和快捷方式 | 中文／空格路径安装成功，桌面目标正确 |
| 主窗口与 Qt 依赖 | 窗口响应消息，相关运行库来自安装目录 |
| 安装文件 | 5,519 个文件逐项 SHA-256 通过 |
| PPT Microsoft runtime | MSVCP140 与 VCRUNTIME140 均实际从包内加载 |
| 资料库 | 149 篇文库和 1,506 项合同／模板可用 |
| 财务分析 | 合成财务样例完成真实解析及分析，税务评分 96 |
| 报告导出 | 财务／税务 HTML 各一份；彩色财务 PPTX 17 页、税务 PPTX 24 页；包／XML／幻灯片结构通过 |
| PDF worker | 合成文本 PDF 由安装的 PDFium worker 正常提取 |
| 卸载 | 成功；注册信息、程序和快捷方式移除，四份报告保留 |
| 干净 Windows | **未执行**；本机隔离结果不升级为干净系统证据 |

业务 Adapter 与 UI 壳静态回归通过；现有分析结果页可执行回归通过。该 UI 回归是既有已编译测试的运行结果，主业务程序在本轮已重新编译。未重跑全部税务规则矩阵或逐页报告视觉验收。

尚未覆盖：全部客户报表格式、会计核准门槛、所有 PPT 固定主题逐页视觉核对、升级／回滚、代码签名、账号后台及正式分发许可。继续由原 Issue #10、#12、#13、#14 跟踪，不因验证包生成而关闭。
