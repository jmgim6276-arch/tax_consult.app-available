# 1211 64 位报表与票据运行库

32 位主窗与文库继续使用根目录的 32 位 Qt 与 PDFium。PDF 文本提取、拼版、图片导出使用 `program/runtime/native64` 的 AMD64 组件。Qt 子进程沿用现有标准输入、输出、请求号、资源限制和取消契约。Python 搜索路径通过 `python311._pth` 固定在包内。

## 构建

以 64 位 Windows 和 MinGW-w64 GCC 8.1.0 制作。Qt 使用 Qt 5.15.2 未修改的 LGPL 开源源码。发布记录包含源压缩包 SHA-256 `6bc369d0a9d24f185abcd718ee0f003b8da09ddeef4f90b35088bd46152b7507`。[Qt 源码](https://download.qt.io/archive/qt/5.15/5.15.2/submodules/qtbase-everywhere-src-5.15.2.zip)

在独立构建目录内，用 `configure.bat -opensource -confirm-license -platform win32-g++ -release -shared -nomake tests -nomake examples -opengl desktop -no-widgets -no-openssl -no-icu -no-dbus -no-angle` 配置，再编译 Core 和 Gui。源码包与该 Qt 构建配置随产品保存在发布归档中，方便接收者获得对应源码及重新链接。使用既有 x86 UI 安装时的 Qt 目录应单独保留。下列变量均指向独立构建空间，`$old` 是验签通过的 1210 R2 payload 中的 program。

```powershell
./packaging/windows/build_native_pdf_helpers.ps1 -QtBuild $qtBuild -Mingw $mingw -Build $build
python packaging/prepare_native_runtime.py --helpers "$build/helpers" --qt "$qtBuild/bin" --qt-source $qtSource --mingw "$mingw/bin" --previous-program $old --cache $cache --output $overlay --fetch
```

准备工具在写入前核对所有上游下载的 SHA-256，默认离线。Windows AMD64 CPython 3.11.18 来自 [python-build-standalone](https://github.com/astral-sh/python-build-standalone/releases/tag/20261208)。PDFium 来自 [bblanchon 8035](https://github.com/bblanchon/pdfium-binaries/releases/tag/chromium%2F8035)，与原版使用相同源码修订。科学计算与 PPT 依赖保留原包版本，采用 PyPI 的对应 AMD64 wheel。Microsoft C++ 运行库采用 CPython 归档内的 VCRuntime 文件及微软固定的 VC++ 14.44.35211 AMD64 可再分发组件内的已签名 MSVCP140。来源、哈希和许可证随安装目录交付。组装后可用资源管理器打开 third-party/native64/component-licenses.zip，按内部原相对位置检查 PDFium、Qt 与 MinGW 授权。三份 wheel 许可证保留完整上游文本；命名空间 .pth 保留原执行行。准备时同步更新 wheel RECORD 的摘要及长度。

## 合入交付树

从经过校验的独立副本开始，完整替换 `program/runtime/python`，移除根目录旧的 `pdf-parser.exe`、`invoice-processing-pdf-worker.exe`，然后合入 overlay。保留 `program/pdfium.dll`、根目录 Qt 与所有客户数据。Word 团队交付的 `word-export-worker.exe` 与 QtGui 放在同一 native64 目录，同名依赖逐一核对 SHA-256。调用 `prepare_managed_pe.py` 时，1211 及后续必须传入 `--require-native64` 及已固定的启动器哈希，核验三个原生子进程后再生成清单。回滚使用签名版本目录的完整切换。

## 已覆盖范围

Windows x64 实测比较旧版与新运行库的 PDF 文本坐标和内容、100 次批量请求、票据拼版和转图、单 JVM 多张 OFD、工资表隐藏行/合并/精度，以及 Qt 32 位调度生成五主题财务与税务 PPTX 和 HTML。复现主套件使用 staged `runtime/python/python.exe -B tests/native64-runtime-smoke.py --program <program> --previous <1210-program> --work <fresh> --xlsx <fixtures…> --ofd <anonymous-fixtures…>`。PDF 细节用 `tests/invoice-processing-pdf-test.py`。记录运行时 MSVCP140 路径，校验 x64 Python 未借用系统已安装的 VC++ DLL。Windows 7 及 32 位 Windows 未确认支持。
