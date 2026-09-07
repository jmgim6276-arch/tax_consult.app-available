# OpenXLSX 替代 LibXL 可行性记录

## 结论

截至 2026-09-03，**OpenXLSX 不能作为 LibXL 的直接等价替换，也不作为当前首选实现**。项目已采用独立 Rust/Calamine worker 同时覆盖 `.xls` 与 `.xlsx`；OpenXLSX 保留为未来可替换的 `.xlsx` 只读候选。

主要阻塞有四项：

1. OpenXLSX 官方只明确承诺 `.xlsx`；它不读取旧版二进制 `.xls`，也不应在验证前对 `.xlsm`、加密工作簿作支持承诺。[项目 README](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/README.md)
2. v0.5.x 强制 C++17，并称 GCC 7 起应可编译；本项目当前是 Qt 5.9.0、MinGW GCC 5.3.0 i686、qmake `c++11`。因此不能在现有工具链中原位替换。[OpenXLSX CMake 配置](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/CMakeLists.txt)；[本项目构建基线](build-windows.md)
3. OpenXLSX 没有公式计算引擎。它能读取单元格 XML 中已有的缓存值，但读取共享公式或数组公式本身会抛出 `XLFormulaError`；缓存缺失或过期时不能自行重算。[公式限制](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/OpenXLSX/headers/XLFormula.hpp)；[公式读取实现](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/OpenXLSX/sources/XLFormula.cpp)；[单元格值读取实现](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/OpenXLSX/sources/XLCellValue.cpp)
4. 项目仍自称 work in progress；v0.5.2 的 README 记录 14 组测试中仍有 4 组、616 个断言中仍有 14 个失败，参考手册也尚未完成。它可以试验，但不宜未经样本门槛就承担财务数值的唯一生产解析职责。[当前状态与待办](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/README.md)

最终决策：**不复用竞品的 LibXL DLL、授权或封装；保留现有财务领域解析逻辑，通过独立 Calamine 进程读取 `.xls`/`.xlsx`。** OpenXLSX 研究记录保留用于未来重新选型，当前客户发布门槛见 [Issue #12](https://github.com/jmgim6276-arch/caishui-suiyue/issues/12)。

## 能力矩阵

| 能力 | OpenXLSX v0.5.2 | 对本项目的影响 |
| --- | --- | --- |
| `.xlsx` | 官方主格式；支持打开、保存、单元格、工作表、合并单元格和样式等 | 一份文件含资产负债表、利润表、现金流量表、利润表季报的场景具备基础读取能力 |
| `.xls` | 不支持；代码面向 ZIP/XML 的 OOXML 包 | 不能覆盖金蝶、云账房或历史客户导出的旧版 XLS |
| `.xlsm` | 源码识别宏启用工作簿和 VBA Project 内容类型，但 README 只承诺 `.xlsx`；历史上出现过保存时损坏 VBA 的缺陷 | 只读兼容性可以单独测试，首版不应宣称支持，更不能用其改写后覆盖客户原文件。[内容类型实现](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/OpenXLSX/sources/XLContentTypes.cpp)；[历史 XLSM 缺陷](https://github.com/troldal/OpenXLSX/issues/65) |
| `.xlsb` / CSV | 未承诺 | 不在此候选覆盖范围 |
| 普通公式 | 可读取/写入公式字符串；不计算公式 | 财报解析应优先读取缓存数值，并检测“存在公式但没有可用缓存值” |
| 共享公式、数组公式 | `formula().get()` 明确抛错 | 解析 Adapter 不得为取数而访问公式对象；如需检查公式，只能将其列为不支持场景 |
| 加密工作簿 | 没有工作簿解密接口；“工作表保护密码”只是编辑保护，不是文件加密 | 应在导入前识别并明确提示“文件已加密，请取消打开密码后重试”。加密 OOXML 的内容位于 OLE 复合文件中的 `EncryptedPackage`，并非普通 XLSX ZIP 包。[Microsoft MS-OFFCRYPTO](https://learn.microsoft.com/en-us/openspecs/office_file_formats/ms-offcrypto/b60c8b35-2db2-4409-8710-59d88a793f83) |
| 样式 | 支持较多单元格和边框格式、合并、条件格式；颜色主题、富文本及部分便利接口仍在待办或实验状态 | 当前 `ParseCWTJ` 只依赖单元格类型、行列范围、字符串和数值，样式缺口不是首要阻塞；不能把样式识别作为稳定的报表判型依据 |
| 中文路径/中文文本 | 内部字符串按 UTF-8 使用，Windows 借助 Nowide；2026 年仍持续修复 Unicode 路径问题 | 必须用中文企业名、中文长路径和非 ASCII 临时目录实测，不能只测英文路径 |
| 超大文件 | PugiXML 以 DOM 方式把 XML 整体读入内存；官方建议 64 位，32 位地址空间会显著限制大工作簿 | 必须放在 UI 线程之外，并使用超时、进程退出和文件大小/解压后大小上限防止卡死或内存耗尽 |

## 与当前 C++/Qt/MinGW x86 的兼容性

当前业务版在 [`app/caishui-ui-shell.pro`](../app/caishui-ui-shell.pro) 中使用 qmake 和 `CONFIG += c++11`，验证编译器为 MinGW GCC 5.3.0 i686。OpenXLSX v0.5.2 的根 CMake 文件设置 `CMAKE_CXX_STANDARD 17`，其公开头文件直接使用 `std::variant`、`std::string_view`、`if constexpr` 和 `_v` 类型特征。[构建配置](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/CMakeLists.txt)；[值类型头文件](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/OpenXLSX/headers/XLCellValue.hpp)

本机检查结果：

- Qt kit：Qt 5.9.0 / `i686-w64-mingw32` GCC 5.3.0；
- `std::variant` / `std::string_view` / `if constexpr` 的语法检查在该 kit 中失败；
- 本机没有可直接使用的 CMake 或新版 MinGW，因此本记录没有声称完成 OpenXLSX 编译或样本运行。

OpenXLSX 文档称 32 位可用，但推荐 64 位；官方 Windows 安装步骤使用 MSYS2 MinGW 64 位环境。也就是说，**32 位并非源码层面的禁区，但“本项目现有 GCC 5.3 x86 kit 可用”没有成立**。[兼容性与内存说明](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/README.md)

不建议用新版 MinGW 单独编出 OpenXLSX DLL 后直接塞进旧 Qt 进程。OpenXLSX 的公开 Interface 传递 `std::string`、`std::variant` 等 STL 类型，官方也提醒 Windows 上编译配置不一致会造成问题；跨不同 MinGW/libstdc++ 版本直接链接存在 ABI 风险。可选路线只有：

1. 整体升级 Qt/MinGW 工具链后在进程内静态链接；或
2. 用现代 C++17 工具链构建独立 `excel-parser.exe`，通过版本化 JSON 输入/输出与旧 UI 通信。

就当前项目而言，第 2 条风险更低，也能让损坏、恶意或超大工作簿只终止解析进程而不拖死 UI。

## 链接方式与许可证

OpenXLSX 是 BSD-3-Clause，允许商业闭源软件使用、修改和以源码或二进制形式分发。二进制分发必须在文档或随附材料中保留版权声明、条件和免责声明，不得用作者或贡献者名称为产品背书。[OpenXLSX LICENSE](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/LICENSE.md)

构建默认生成静态库，`BUILD_SHARED_LIBS=ON` 可生成动态库；`OPENXLSX_MONOLITHIC_LIBRARY=ON` 可生成合并依赖的静态库，但目前仅适合 miniz，且产物不会自动安装。项目依赖 PugiXML、miniz（或可选 libzip），Windows 还使用 Nowide。[构建选项](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/CMakeLists.txt)

默认依赖同样是宽松许可证：PugiXML v1.14 与 miniz 3.0.2 为 MIT，Nowide v11.3.1 为 Boost Software License 1.0。[PugiXML LICENSE](https://github.com/zeux/pugixml/blob/v1.14/LICENSE.md)；[miniz LICENSE](https://github.com/richgel999/miniz/blob/3.0.2/LICENSE)；[Nowide LICENSE](https://github.com/boostorg/nowide/blob/v11.3.1/LICENSE)

发布时仍应生成第三方软件清单并随安装包附带各许可证文本。静态链接不会把本项目源码变成开源，但不会免除保留声明的义务。

## 维护与成熟度判断

项目在 2024 年恢复开发，2026 年仍有连续提交；官方 GitHub 仓库在 v0.5.1 后迁至 Codeberg。GitHub 的正式 Release 页面显示 v0.5.1 于 2026-06-15 发布，Codeberg 又在 2026-09-01 打了 v0.5.2 标签，说明维护活跃。[迁移说明与变更记录](https://codeberg.org/lars_uffmann/OpenXLSX/src/tag/v0.5.2/README.md)；[GitHub Releases](https://github.com/troldal/OpenXLSX/releases)

但成熟度仍低于财务生产解析器所需门槛：

- 官方描述仍是 work in progress；
- 文档中仍标注测试失败；
- 公式、格式和宏文件存在明确边界；
- DOM 模型在 32 位进程中放大超大文件风险；
- 发布节奏与 README 版本信息曾不同步。

这不代表不能采用，而是必须把它视为一个可替换的 Implementation，不能让 OpenXLSX 类型渗入财务领域模型或 UI。

## 对“复用竞品方案还是尝试新方案”的建议

如果“复用竞品方案”指复用其 `libxl.dll`、授权、Python 环境、可执行文件或反编译实现，结论是不合适：商业授权归属、再分发权、可维护性和客户数据处理都无法由现有证据保证。可以借鉴的只有架构思想，例如底层解析与报告生成分开。

项目已按“自己的隔离解析方案”落地，而不是机械替换 include：

1. 先建立不暴露 `libxl::Sheet` 或 `OpenXLSX::XLWorksheet` 的 `FinancialWorkbookReader` Interface；
2. 将现有 `ParseCWTJ` 的表名识别、企业/期间提取、科目匹配与合计值读取移到该 Interface 之上；
3. 以独立 Rust 进程实现 Calamine Adapter，同时读取 `.xls`/`.xlsx`；
4. OpenXLSX 若将来重新评估，只能作为该 JSON Interface 后的另一 Implementation；
5. PDF 继续由 PDFium 文本提取路径处理，与 Excel 解析器共用统一的财务报表结果；
6. 不覆盖客户上传的原文件，只读解析并输出自己的结构化结果。

这里最关键的工程概念是 **ABI 兼容性**：两个 C++ 二进制即使都能在 Windows 运行，只要编译器、标准库或编译配置不同，跨 DLL 传递 STL 对象也可能崩溃。独立进程用 JSON 通信，可以把这种二进制兼容问题改成可测试的数据协议问题。

## OpenXLSX 重新进入候选池的门槛

OpenXLSX 只有满足以下条件，才可进入生产替换：

1. 用现代 C++17 工具链成功构建 x86 独立解析进程，并在干净 Windows 上运行；
2. 使用现有“一份 XLSX 含四张报表”的样本，核对企业名称、期间、工作表识别、关键科目与合计值；
3. 再覆盖至少 10～20 份脱敏金蝶、云账房样本，并单列 `.xls`、`.xlsx`、公式缓存、中文路径和不规则工作表；
4. OpenXLSX 对所有纳入支持范围的 `.xlsx` 与既有基准结果一致；
5. 共享/数组公式、有公式无缓存、加密文件、损坏 ZIP、ZIP 炸弹和超大工作表均返回明确错误；
6. 解析超时或崩溃不影响 UI，且下一次上传不串用上次结果；
7. 安装包不含 LibXL DLL、LibXL 密钥或竞品文件，包含 OpenXLSX 及传递依赖的第三方声明。

在这些条件通过前，OpenXLSX 的准确定位是“备用解析 Implementation”，不是当前生产路径。
