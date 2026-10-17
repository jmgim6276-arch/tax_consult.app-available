# 本机续开发与 PPT 缓存修复

任务：[Issue87](https://github.com/jmgim6276-arch/caishui-suiyue/issues/87)。用户授权恢复本机开发、验证后完善现有功能，不增加产品能力。

## 本机开发基线

- 源码起点：`2dfc08fda9b6a750fe7060828d6166358ebc8ce2` / `checkpoint/20261016-next-integration-closeout-main`。
- 本机开发目录：`C:/Users/22865/Documents/CaishuiDev`；源码在 `source`，工具在 `toolchains`，执行证据在 `evidence/20261017`，完整候选在 `packages`。
- 使用 `Start-CaishuiDev.cmd` 打开开发终端；它只配置当前终端，不改变全局 PATH。保留原桌面迁移包。
- Qt 5.9.0 / MinGW GCC 5.3.0 i686、Make 4.1、Release `-O2`，无全局 `-ffloat-store`。Qt 二进制来自官方在线 SDK 仓库，按官方校验值核对；归档后处理沿用开源安装配置。
- 开发 Python 3.11.9、PowerShell 7.4.21；PPT 继续使用原包 Python 3.8.10 x86 与模板。PowerShell 7 用于正确读取原有 UTF-8 无 BOM 脚本，未转换项目源文件编码。
- Rust/Cargo 1.88.0 Windows GNU x64；使用该 Rust 工具链自带的 `bin/self-contained/x86_64-w64-mingw32-gcc.exe` 链接。Qt 主程序仍使用上述 32 位 MinGW。

原基线完整业务 EXE 已全新编译，随后补齐 Qt Tools / windeployqt 后部署退出0。普通构建不自动包含全部 PPT/模块资料，完整包仍须携带原资源并独立校验，不能把 build/deploy 目录直接视作完整交付。

打开开发终端后，以原包资源继续增量编译业务版：

```powershell
Set-Location "$env:CAISHUI_DEV_ROOT/source"
$program = 'C:/Users/22865/Desktop/Caishui_20261016_02_transfer_02/Caishui_20261016_02/program'
./scripts/build-ui-shell.ps1 -Configuration release -EnableBusinessEngine -Deploy -QtRoot $env:CAISHUI_QT_ROOT -MingwRoot $env:CAISHUI_MINGW_ROOT -ExcelParserPath "$program/excel-parser.exe" -PdfParserPath "$program/pdf-parser.exe" -PdfiumDllPath "$program/pdfium.dll" -LibraryPath "$program/library"
```

本机原基线包：`packages/baseline-20261017/START_ABSOLUTE.cmd`；source `2dfc08f...`，manifest `f113fa067533e30334a1447e8fec77677fdaafe0fc78ebc489f34c689d5fe537`，EXE `ab8b27513f433a07b7d34e35a8ff93ca5ba227c446017a6377bdfb26310bf829`。它成功生成四报告后，原缓存漂移问题再次复现；原始失败记录保留，不作为修复包。

## 既有检查的本次结果

- 九项源码静态检查：PowerShell 7 下9/9通过；Windows PowerShell 5.1初次有三项因UTF-8脚本解码失败，不能将其记为源码断言失败或通过。
- 原有跨模块测试：21场景×两尺寸，44P/0F/0S，offscreen，未新增截图；只覆盖该测试的默认输入、单位、样式、尺寸与恢复约定。
- Excel worker：`cargo test --locked` 3P/0F，`cargo build --locked --release`退出0；产物位于 `build/excel-parser-local`。本轮完整候选保留原已验证 worker，没有夹带替换。
- 原基线新编译 EXE：仅系统 PATH 下健康/匿名安装验证均退出0；149文库、1506合同、财务/税务HTML及PPTX四份实物；PPTX实际17/21页、CRC/XML和HTML本地资源存在性通过。包未完成复制时曾有一次依赖启动失败，完整组装后复跑通过，原记录保留。

## 缓存问题与回归

PPT子进程以`-I`运行，会忽略`PYTHON*`环境设置。包内sitecustomize要在自身缓存编译后才设置禁写，导致陈旧字节码被重写，后续整包校验报CHANGED。本次仅增加解释器`-B`参数，保留隔离、UTF-8、超时、输出限制与全部生成器。

`tests/legacy-ppt-bytecode.pro`编译真实`LegacyPptRuntime::Execute`测试。Python准备器只复制解释器顶层文件及sitecustomize到新的测试目录，通过私有`._pth`读取现有PPT依赖；原运行目录保持不变。将私有sitecustomize时间戳设为2001-01-01，确保缓存陈旧，仍设置`PYTHONDONTWRITEBYTECODE=1`复现隔离进程忽略环境的真实条件。

在源码根目录，以已配置开发终端执行：

```powershell
New-Item -ItemType Directory -Force build/legacy-ppt-bytecode | Out-Null
Push-Location build/legacy-ppt-bytecode
qmake ../../tests/legacy-ppt-bytecode.pro CONFIG+=release
mingw32-make -j2
Pop-Location
python tests/legacy-ppt-bytecode.py --python <完整包/program/runtime/python/python.exe> --runner build/legacy-ppt-bytecode/release/legacy-ppt-bytecode-test.exe --work-dir <新的测试目录>
```

修复前同命令退出2，worker完成但缓存294→248字节；修复后退出0，缓存294→294字节且SHA256不变，原运行目录缓存未变。证据在本机`evidence/20261017/bytecode-before`与`bytecode-after`。

源码检查点：`checkpoint/20261017-local-ppt-bytecode` / `4796a156c58f162790ae065f26479a31c76e8ef5`。修复后的完整业务增量编译及部署退出0，完整候选已按该源码绑定并验证。交接检查点`checkpoint/20261017-local-development-handoff`只补充文档，app树不变。

## 完整修复候选的本次验证

- 入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`。
- manifest SHA256：`5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`；EXE SHA256：`2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`，21,196,288字节。资料、worker、原Python3.8及Qt运行库逐文件沿用原包声明值，没有替换解析器或资料。
- 2026-10-17 14:41（上海）：仅系统PATH、offscreen健康检查exit0，匿名安装验证exit0；财务/税务HTML和PPTX四份报告实际生成，149篇资料、1506份合同可用，样本税务评分94。
- PPTX实际17/21页，ZIP CRC与全部XML/rels解析通过；两份HTML的7/9个本地资源引用无缺失。这不是Office人工视觉验收或全部主题等价验证。
- 导出前及导出后`CHECK_COPY.cmd --no-pause`均exit0，5561个声明文件长度与SHA256全部一致；真实缓存不再漂移。执行证据在`evidence/20261017/fixed-runtime-03`，构建记录为`fixed-build.process.json`。
- 测试启动器最初两次因PowerShell7向Windows PowerShell5.1传递模块搜索路径，导致校验命令找不到Get-FileHash；恢复子进程的Windows PowerShell标准模块路径后重跑通过。没有据此修改产品脚本、跳过校验或改动被校验文件，失败记录保留在`fixed-runtime`及`fixed-runtime-02`。
- 第一次并行组包因路径解析与创建目录竞争而中止，残留`Caishui_20261017_existing_fix_01`保留作证据，不能运行；仅使用上方已完整验证的`_02`入口。

## 边界与回退

本轮未更改税率、公式、报告正文、UI、账号或后台，不增加客户发行能力。单样本生成、结构检查及上述跨模块测试不证明全部输入/主题/Office视觉或现行政策已核准。原有已知失败、干净Windows、生产账号和整包用户验收仍按各自任务记录。

历史已知问题包括个体户清除状态、居间社保测试初始报告状态、买车特定输入3px滚动、奖金额外压缩39px及部分旧测试字段失配；本轮未把这些项目标为通过。下一阶段优先按原输入复现个体户清除状态，再围绕现有行为修复，继续独立Issue、测试和检查点。

源码回退到起点固定提交；运行回退使用保留的桌面迁移包整目录，其manifest仍为`f35e8afc...`、EXE仍为`1ed9ad4d...`。新候选独立目录，测试不覆盖原包；不自行合并、部署、客户发布或清理。
