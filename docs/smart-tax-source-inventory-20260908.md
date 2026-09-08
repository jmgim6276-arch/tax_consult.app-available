# 智能算税缺件、可复用资料与启动核查

核查日期：2026-09-08。关联 Issue #10；本次结果用于补齐原算税工程，并修正验收网页无法启动程序的问题。

## 核查结论

- 已检索 `C:/Users/Public/syycszj` 中的 25,726 个文件，检查 33 个 ZIP 的成员清单；未发现嵌套压缩包。另一个 7z 已确认只是 7-Zip 工具分发包。
- 跳过 `.git`、`node_modules`、`.venv`、`venv`、`__pycache__` 目录及目录链接；没有读取客户数据库、账号配置内容或上传资料。
- 原 ZIP 88 个源文件直接引用的非 Qt/Windows/标准库头文件中，81 个不在原 ZIP 内；最初在本目录找到 4 个，用户随后在桌面补齐 `cwtjgq.h/.cpp`、`cwtjzx.h/.cpp`，当前共有 6 个直接依赖头文件可用，另外 75 个未找到。40 个原界面的 `.ui` 和生成头文件均未找到。
- 已找到 4 份直接引用的 Excel 模板、9 份合同/收据模板包、旧程序运行库，以及 24 个内嵌图片的 Qt 资源名称。不能把这些统称为“没有资料”。
- 现已接入 28 个场景：原有 26 个测算入口，加股权设计、企业注销清账报告。剩余原版功能既包括已有源码尚未迁移的工作，也包括确实缺业务源码的路径。

这是对现有 88 个文件的直接依赖盘点。未知缺失文件自身的进一步依赖无法在没有源码时穷举；Qt 资源名称匹配也不等同于图片已经完整提取。

## 1. 最关键的缺件

| 项目 | 检查结果 | 对后续的影响 |
| --- | --- | --- |
| `cwtjgq.h/.cpp` | 用户已补至 `C:/Users/10255/Desktop/财税岁月代码` | 已接入一层直接持股的股权设计分析报告 |
| `cwtjzx.h/.cpp` | 用户已补至 `C:/Users/10255/Desktop/财税岁月代码` | 已接入手工余额的注销清账报告；自动导入表格尚未迁移 |
| `tlssubwidget.h/.cpp` 等原版公共控件 | 未找到 | 原界面不能直接编译；当前 28 场景已使用新界面，不受此项阻塞 |
| 原始 `.pro` / `main.cpp` / `.qrc` | 没找到能对应这套旧算税界面的完整原工程 | 当前 `app/` 已有可构建入口，不能因此声称原始工程已寻回 |
| 40 个 `.ui` | 均未找到 | 可以依源码重建；不是所有计算迁移都必须等待它们 |

## 2. 找到的共享源码

| 文件 | 可用位置 | 说明 |
| --- | --- | --- |
| `tlsset.h` | `C:\Users\Public\syycszj\.scratch\original-tax-20260907\tlsset.h` | 已在现役/历史工作树中留存；不是新找回的缺失业务算法 |
| `cwtjbase.h` | `C:\Users\Public\syycszj\.scratch\original-tax-20260907\cwtjbase.h` | 已在现役/历史工作树中留存；不是新找回的缺失业务算法 |
| `parsecwtj.h` | `C:\Users\Public\syycszj\.scratch\original-tax-20260907\parsecwtj.h` | 已在现役/历史工作树中留存；不是新找回的缺失业务算法 |
| `parsecwtjpdf.h` | `C:\Users\Public\syycszj\.scratch\original-tax-20260907\parsecwtjpdf.h` | 已在现役/历史工作树中留存；不是新找回的缺失业务算法 |

## 3. 75 个未找到的直接依赖头文件（完整列表）

下表列出原文件中的实际 include 名称和引用位置。除第三方 `libxlnew/libxl.h` 外，还核对了同名 `.cpp`；未找到这些配套实现。单独补空头文件不能恢复业务行为。

| 缺失头文件 | 原始引用位置 | 类型 |
| --- | --- | --- |
| `aes256.h` | `func.cpp:10` | 通用/账号/计数/缓存依赖 |
| `base64.h` | `func.cpp:11` | 通用/账号/计数/缓存依赖 |
| `countctrl.h` | `func.cpp:14`、`qgkdlg.cpp:7`、`qgzplchdlg.cpp:12`、`qjzdlg.cpp:17`、`qkgsdlg.cpp:8`、`qlwbchlwdlg.cpp:13`、`qzxnewdlg.cpp:19` | 通用/账号/计数/缓存依赖 |
| `cswkinfo.h` | `qgthdlg.cpp:11` | 通用/账号/计数/缓存依赖 |
| `libxlnew/libxl.h` | `qgkdlg.h:6`、`qgzplchdlg.h:5`、`qjzdlg.h:6`、`qlwbchlwdlg.h:6`、`qzxdlg.h:5` | 第三方 SDK 头文件；仅有 DLL 不足以重编译旧路径 |
| `md5.h` | `func.cpp:8` | 通用/账号/计数/缓存依赖 |
| `netcache.h` | `qjklxdlg.cpp:6`、`qlzbcjdlg.cpp:13`、`qyljdlg.cpp:8` | 通用/账号/计数/缓存依赖 |
| `qavegzdlg.h` | `qlzbcjdlg.h:14` | 辅助业务或说明对话框 |
| `qbsrgzdlg.h` | `qlzbcjdlg.cpp:9`、`qlzbcjdlg.h:8` | 辅助业务或说明对话框 |
| `qdhcontroldlg.h` | `qgzchmultidlg.h:11`、`qlwbcdlg.h:17`、`qzxnewdlg.h:9` | 辅助业务或说明对话框 |
| `qdhdlg.h` | `qczdlg.h:5`、`qgqdlg.h:5`、`qgqsjdlg.h:11`、`qgscsdlg.h:15`、`qgsdbcsdlg.h:9`、`qgthdlg.h:6`、`qgthvsgsdlg.h:8`、`qgzchdlg.h:13`、`qgzchdrdlg.h:8`、`qgzchmultidlg.h:9`、`qjjfdlg.h:11`、`qjklxdlg.h:7`、`qjzdlg.h:7`、`qkgsdlg.h:9`、`qkpjddlg.h:5`、`qkpjsdlg.h:5`、`qlblgzdlg.h:7`、`qlwbcdlg.h:15`、`qlwbchlwdlg.h:11`、`qlzbcjdlg.h:13`、`qmmcdlg.h:5`、`qnzjchdlg.h:7`、`qsfldsdlg.h:5`、`qsflkzdlg.h:5`、`qyljdlg.h:7`、`qzcdlg.h:5`、`qzfdlg.h:6`、`qzxdlg.h:8`、`qzxnewdlg.h:5` | 辅助业务或说明对话框 |
| `qdhxzdlg.h` | `qkgsdlg.h:10`、`qkpjsdlg.h:6`、`qlwbcdlg.h:18`、`qmmcdlg.h:6`、`qzcdlg.h:6` | 辅助业务或说明对话框 |
| `qdqdlg.h` | `qlzbcjdlg.h:6` | 辅助业务或说明对话框 |
| `qgqsmxdlg.h` | `qgqsjdlg.cpp:8`、`qgqsjdlg.h:12` | 辅助业务或说明对话框 |
| `qgqzrjsdlg.h` | `qgqdlg.h:7` | 辅助业务或说明对话框 |
| `qgthsldlg.h` | `qgthdlg.h:8` | 辅助业务或说明对话框 |
| `qgzadduserdlg.h` | `qgzchdrdlg.cpp:6` | 辅助业务或说明对话框 |
| `qgzhgdlg.h` | `qgzchdlg.h:9` | 辅助业务或说明对话框 |
| `qgzmonthdlg.h` | `qgscsdlg.h:13`、`qgzchdlg.h:16` | 辅助业务或说明对话框 |
| `qgzssdlg.h` | `qgscsdlg.h:7`、`qgzchdlg.h:7` | 辅助业务或说明对话框 |
| `qgzzycsdlg.h` | `qgschdlg.h:16` | 辅助业务或说明对话框 |
| `qhydlg.h` | `qkgsdlg.h:6` | 辅助业务或说明对话框 |
| `qjjfdedlg.h` | `qjjfdlg.cpp:11` | 辅助业务或说明对话框 |
| `qjjfhgdlg.h` | `qjjfdlg.cpp:12`、`qjjfdlg.h:9` | 辅助业务或说明对话框 |
| `qjjfhtdlg.h` | `qjjfdlg.cpp:10` | 辅助业务或说明对话框 |
| `qjkgrdlg.h` | `qjklxdlg.h:5` | 辅助业务或说明对话框 |
| `qjkgsdlg.h` | `qjklxdlg.h:6` | 辅助业务或说明对话框 |
| `qjkhtdlg.h` | `qjklxdlg.cpp:7` | 辅助业务或说明对话框 |
| `qjyztlxdlg.h` | `qkgsdlg.h:8` | 辅助业务或说明对话框 |
| `qjzadduserdlg.h` | `qjzdlg.cpp:8` | 辅助业务或说明对话框 |
| `qjzlcdlg.h` | `qjzdlg.h:8` | 辅助业务或说明对话框 |
| `qkgbhdlg.h` | `qlzbcjdlg.cpp:10`、`qlzbcjdlg.h:9` | 辅助业务或说明对话框 |
| `qkpjdhtdlg.h` | `qkpjddlg.cpp:8` | 辅助业务或说明对话框 |
| `qldhtdlg.h` | `qgzchdlg.cpp:9` | 辅助业务或说明对话框 |
| `qldhtdqdlg.h` | `qlzbcjdlg.cpp:11`、`qlzbcjdlg.h:11` | 辅助业务或说明对话框 |
| `qlwbchsqjssdlg.h` | `qlwbcdlg.cpp:12`、`qlwbcdlg.h:11` | 辅助业务或说明对话框 |
| `qlwbcsbdlg.h` | `qlwbcdlg.cpp:8`、`qlwbcdlg.h:7` | 辅助业务或说明对话框 |
| `qlwbcssdlg.h` | `qlwbcdlg.cpp:11`、`qlwbcdlg.h:8` | 辅助业务或说明对话框 |
| `qlwhtdlg.h` | `qgzchmultidlg.cpp:9`、`qlwbcdlg.cpp:10` | 辅助业务或说明对话框 |
| `qmlldlg.h` | `qkpjddlg.cpp:6` | 辅助业务或说明对话框 |
| `qnobcdlg.h` | `qlzbcjdlg.cpp:8`、`qlzbcjdlg.h:12` | 辅助业务或说明对话框 |
| `qnorn1dlg.h` | `qlzbcjdlg.cpp:7`、`qlzbcjdlg.h:10` | 辅助业务或说明对话框 |
| `qnzjdlhbjsdlg.h` | `qgscsdlg.h:11` | 辅助业务或说明对话框 |
| `qnzjhbjsdlg.h` | `qgscsdlg.h:10` | 辅助业务或说明对话框 |
| `qnzjjsdlg.h` | `qgscsdlg.cpp:8`、`qgscsdlg.h:9` | 辅助业务或说明对话框 |
| `qnzjssdlg.h` | `qgscsdlg.h:8`、`qgzchdlg.h:8` | 辅助业务或说明对话框 |
| `qnzjzysxdlg.h` | `qnzjchdlg.h:5` | 辅助业务或说明对话框 |
| `qqysdssldlg.h` | `qgqdlg.h:8` | 辅助业务或说明对话框 |
| `qrdqdlg.h` | `qgqsjdlg.h:10`、`qgthdlg.cpp:9`、`qgthdlg.h:5`、`qjjfdlg.h:7`、`qkgsdlg.h:5`、`qzxdlg.h:7` | 辅助业务或说明对话框 |
| `qrzlcdlg.h` | `qgzchdlg.h:6` | 辅助业务或说明对话框 |
| `qsbgjjdlg.h` | `qgscsdlg.cpp:6`、`qgsdbcsdlg.cpp:6`、`qgthdlg.cpp:6`、`qgthvsgsdlg.cpp:9`、`qgzchdlg.cpp:6`、`qgzchdrdlg.cpp:7`、`qgzchmultidlg.cpp:7`、`qjjfdlg.cpp:6`、`qlwbcdlg.cpp:6`、`qlwbchlwdlg.cpp:6`、`qnzjchdlg.cpp:6`、`qyljdlg.cpp:6`、`qzcdlg.cpp:5`、`qzxchdlg.cpp:7` | 辅助业务或说明对话框 |
| `qscjysdsldlg.h` | `qgqdlg.h:9` | 辅助业务或说明对话框 |
| `qsdssfldlg.h` | `qsfldsdlg.cpp:7` | 辅助业务或说明对话框 |
| `qsjcontentdlg.h` | `qlwbcdlg.cpp:13` | 辅助业务或说明对话框 |
| `qsjdlg.h` | `qzcdlg.cpp:8`、`qzfdlg.cpp:12` | 辅助业务或说明对话框 |
| `qxshtdlg.h` | `qkpjsdlg.cpp:7` | 辅助业务或说明对话框 |
| `qyljdqdlg.h` | `qyljdlg.h:5` | 辅助业务或说明对话框 |
| `qzchtdlg.h` | `qzcdlg.cpp:9` | 辅助业务或说明对话框 |
| `qzdgzdlg.h` | `qgzchmultidlg.cpp:6`、`qnzjchdlg.cpp:8` | 辅助业务或说明对话框 |
| `qzfdkfpdlg.h` | `qjjfdlg.h:8`、`qlwbcdlg.cpp:9`、`qlwbcdlg.h:10`、`qmmcdlg.h:8`、`qzfdlg.h:8` | 辅助业务或说明对话框 |
| `qzfhtdlg.h` | `qzfdlg.cpp:6` | 辅助业务或说明对话框 |
| `qzflcdlg.h` | `qzfdlg.cpp:11`、`qzfdlg.h:5` | 辅助业务或说明对话框 |
| `qzfwszbdlg.h` | `qzfdlg.cpp:9`、`qzfdlg.h:9` | 辅助业务或说明对话框 |
| `qzxfjkcdlg.h` | `qgscsdlg.cpp:7`、`qgsdbcsdlg.cpp:7`、`qgthdlg.cpp:7`、`qgthvsgsdlg.cpp:10`、`qgzchdlg.cpp:5`、`qgzchdrdlg.cpp:8`、`qgzchmultidlg.cpp:8`、`qjjfdlg.cpp:7`、`qlwbcdlg.cpp:7`、`qlwbchlwdlg.cpp:7`、`qnzjchdlg.cpp:7`、`qzcdlg.cpp:6`、`qzxchdlg.cpp:8` | 辅助业务或说明对话框 |
| `qzxlcdlg.h` | `qzxdlg.h:9`、`qzxnewdlg.h:7` | 辅助业务或说明对话框 |
| `qzzssfldlg.h` | `qkpjddlg.cpp:7`、`qsfldsdlg.cpp:6`、`qsflkzdlg.cpp:6` | 辅助业务或说明对话框 |
| `tlsdoublevalidator.h` | `qgthvsgsdlg.cpp:6` | 公共控件/主界面/文档辅助 |
| `tlsimagewidget.h` | `qgqsjdlg.h:5` | 公共控件/主界面/文档辅助 |
| `tlsnewword.h` | `qzfdlg.cpp:5` | 公共控件/主界面/文档辅助 |
| `tlsqmovie.h` | `qgqfhzrjsdlg.h:5`、`qgthcbdlg.h:5` | 公共控件/主界面/文档辅助 |
| `tlsrectwidget.h` | `qgqsjdlg.h:6` | 公共控件/主界面/文档辅助 |
| `tlsroundrectwidget.h` | `qgqsjdlg.h:9` | 公共控件/主界面/文档辅助 |
| `tlssubwidget.h` | `qcgbjdlg.h:5`、`qczdlg.h:7`、`qgkdlg.h:5`、`qgqdlg.h:11`、`qgqsjdlg.h:13`、`qgschdlg.h:14`、`qgscsdlg.h:16`、`qgsdbcsdlg.h:10`、`qgthdlg.h:9`、`qgthvsgsdlg.h:10`、`qgzchdlg.h:15`、`qgzchdrdlg.h:9`、`qgzchmultidlg.h:10`、`qgzplchdlg.h:9`、`qjjfdlg.h:12`、`qjklxdlg.h:9`、`qjzdlg.h:9`、`qkgsdlg.h:11`、`qkpjddlg.h:7`、`qkpjsdlg.h:8`、`qlblgzdlg.h:8`、`qlwbcdlg.h:16`、`qlwbchlwdlg.h:5`、`qlzbcjdlg.h:15`、`qmfdlg.h:6`、`qmmcdlg.h:9`、`qnzjchdlg.h:8`、`qsfldsdlg.h:7`、`qsflkzdlg.h:7`、`qyljdlg.h:9`、`qzcdlg.h:8`、`qzfdlg.h:10`、`qzxchdlg.h:6`、`qzxdlg.h:10`、`qzxnewdlg.h:6` | 公共控件/主界面/文档辅助 |
| `tlstableitem.h` | `qcgbjdlg.cpp:4`、`qjzdlg.cpp:9` | 公共控件/主界面/文档辅助 |
| `widget.h` | `qgschdlg.cpp:6`、`qgthvsgsdlg.cpp:7`、`qgzchdlg.cpp:4`、`qjjfdlg.cpp:9`、`qkpjsdlg.cpp:4`、`qlblgzdlg.cpp:8` | 公共控件/主界面/文档辅助 |

## 4. 40 个缺失的原界面文件（完整列表）

文件名根据 `ui_*.h` 反推；`.ui` 是界面设计源文件，`ui_*.h` 是 Qt 生成的头文件，不能把两者重复统计为 80 个独立界面。

| 应补原界面 | 对应现有源码 |
| --- | --- |
| `djzlcdlg.ui` | `djzlcdlg.cpp:2` |
| `qcgbjdlg.ui` | `qcgbjdlg.cpp:2` |
| `qczdlg.ui` | `qczdlg.cpp:2` |
| `qgkdlg.ui` | `qgkdlg.cpp:2` |
| `qgqdlg.ui` | `qgqdlg.cpp:2` |
| `qgqfhzrjsdlg.ui` | `qgqfhzrjsdlg.cpp:2` |
| `qgqsjdlg.ui` | `qgqsjdlg.cpp:3` |
| `qgschdlg.ui` | `qgschdlg.cpp:2` |
| `qgscsdlg.ui` | `qgscsdlg.cpp:2` |
| `qgsdbcsdlg.ui` | `qgsdbcsdlg.cpp:2` |
| `qgthcbdlg.ui` | `qgthcbdlg.cpp:2` |
| `qgthdlg.ui` | `qgthdlg.cpp:2` |
| `qgthvsgsdlg.ui` | `qgthvsgsdlg.cpp:2` |
| `qgzchdlg.ui` | `qgzchdlg.cpp:2` |
| `qgzchdrdlg.ui` | `qgzchdrdlg.cpp:2` |
| `qgzchmultidlg.ui` | `qgzchmultidlg.cpp:2` |
| `qgzplchdlg.ui` | `qgzplchdlg.cpp:2` |
| `qgzvslwbcdlg.ui` | `qgzvslwbcdlg.cpp:2` |
| `qgzzcdlg.ui` | `qgzzcdlg.cpp:2` |
| `qjjfdlg.ui` | `qjjfdlg.cpp:2` |
| `qjklxdlg.ui` | `qjklxdlg.cpp:2` |
| `qjzdlg.ui` | `qjzdlg.cpp:2` |
| `qkgsdlg.ui` | `qkgsdlg.cpp:2` |
| `qkpjddlg.ui` | `qkpjddlg.cpp:2` |
| `qkpjsdlg.ui` | `qkpjsdlg.cpp:2` |
| `qlblgzdlg.ui` | `qlblgzdlg.cpp:2` |
| `qlwbcdlg.ui` | `qlwbcdlg.cpp:2` |
| `qlwbchlwdlg.ui` | `qlwbchlwdlg.cpp:2` |
| `qlzbcjdlg.ui` | `qlzbcjdlg.cpp:2` |
| `qmfdlg.ui` | `qmfdlg.cpp:2` |
| `qmmcdlg.ui` | `qmmcdlg.cpp:2` |
| `qnzjchdlg.ui` | `qnzjchdlg.cpp:2` |
| `qsfldsdlg.ui` | `qsfldsdlg.cpp:2` |
| `qsflkzdlg.ui` | `qsflkzdlg.cpp:2` |
| `qyljdlg.ui` | `qyljdlg.cpp:2` |
| `qzcdlg.ui` | `qzcdlg.cpp:2` |
| `qzfdlg.ui` | `qzfdlg.cpp:2` |
| `qzxchdlg.ui` | `qzxchdlg.cpp:2` |
| `qzxdlg.ui` | `qzxdlg.cpp:2` |
| `qzxnewdlg.ui` | `qzxnewdlg.cpp:3` |

## 5. 找到的模板、运行库和数据位置

| 位置（相对 `C:/Users/Public/syycszj`） | 内容 | 当前状态 |
| --- | --- | --- |
| `hts/gzplcl.xls` | 工资批量处理模板 | 文件存在，原 `qgzplchdlg.cpp` 直接引用；尚未迁移批量流程 |
| `hts/lwbc.xls` | 劳务报酬模板 | 文件存在，原 `qlwbchlwdlg.cpp` 直接引用 |
| `hts/jz.xls` | 减资模板 | 文件存在，原 `qjzdlg.cpp` 直接引用 |
| `hts/gk.xls` | 工程费用模板 | 文件存在，原 `qgkdlg.cpp` 直接引用 |
| `hts/gzzycs.xls` | 工资相关模板 | 文件存在；辅助源 `qgzzycsdlg.*` 缺失 |
| `hts/ldht.zip`、`lwht.zip`、`jjht.zip`、`jkht.zip`、`xsht.zip`、`kpjdht.zip`、`zcht.zip`、`zfht.zip`、`singlesj.zip` | 劳动、劳务、居间、借款、销售、开票加点、租车、租房合同及收据模板包 | ZIP 内存在 Word 文档 XML 结构；模板文件找到，填充/生成逻辑仍需接入 |
| `csyh.zip` | 785 个目录/文件项，主要为图片及文本资料 | 未找到 `.h/.cpp/.ui/.pro/.qrc`，不是工程源包 |
| `libxl.dll`、`ForQTNew.dll`、`python3.dll`、`python38.dll`、`Qt5*.dll`、`3810/` | 原程序运行库与 Python 环境 | 二进制存在；不等于 SDK、源代码或新版程序可以直接使用；未复制到新程序 |
| `bsyycw.ini`、`bsyycw.db`、`cities.dll` 等 | 原版配置、数据库与地区数据候选 | 只确认文件存在，未读取账号、企业资料或断言地区/LPR 数据的有效日期 |

此外，旧代码还引用 `Python.h`、`QtGui/private/qzipreader_p.h`、`QtGui/private/qzipwriter_p.h`。这些属于开发 SDK，不能以安装目录里的 Python/Qt DLL 代替。Qt 公共头文件、Windows 头文件和 C++ 标准库由现有开发工具提供，不作为丢失的业务源码统计。

## 6. 图片和帮助资源（全部已识别的静态引用）

对本目录内 3 份原 `bsyycw.exe` 做只读字节检查。下面的“内嵌名称存在”要求 UTF-16BE 名称前的 Qt 长度字段匹配；它是资源目录线索，不代表已取出图片内容、验证原始路径或完成接入。

| 源码资源引用 | 本次找到什么 |
| --- | --- |
| `/bsyycw.ini` | 独立文件存在：`C:\Users\Public\syycszj\bsyycw.ini` |
| `/hts/gk.xls` | 独立文件存在：`C:\Users\Public\syycszj\hts\gk.xls` |
| `/hts/gzplcl.xls` | 独立文件存在：`C:\Users\Public\syycszj\hts\gzplcl.xls` |
| `:/htxx/img/wrong.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `:/new/prefix1/img/gzvslwbc.gif` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `:/new/prefix1/img/gzzc.gif` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/gzss_step1.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/gzss_step2.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/nzjss.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/gshsqj_dnzj.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/gz7jsl.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/nzj7jsl.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:report/rep/lwbc_3dsz.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:report/rep/lwbc_zzs.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/lwbc_fjs.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/lwbc_gs.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/gth3dsz.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/xgm_zzsyh.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/hdgth_gs.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/czgth_gs_step1.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/czgth_gs_step2.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/gth5jsl.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/qyjs_step1.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/qyjs_step2.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/qyjs_step3.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `:/new/prefix1/img/gr.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `:/new/prefix1/img/gs.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `/hts/jz.xls` | 独立文件存在：`C:\Users\Public\syycszj\hts\jz.xls` |
| `<img>:/report/rep/hdgth.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/czgth.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/grdzqy.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/hhqy.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/xgmyxgs.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/ybryxgs.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `<img>:/report/rep/1ryxgs.png` | 没有找到独立文件或原 EXE 中的同名 Qt 资源名称 |
| `/hts/lwbc.xls` | 独立文件存在：`C:\Users\Public\syycszj\hts\lwbc.xls` |
| `<img>:/report/rep/zx_gdzc.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |
| `<img>:/report/rep/zx_gdzc_sds.png` | 原 EXE 内嵌 Qt 资源名称存在，尚未提取图片 |

## 7. 已有源码但尚未全部接入的功能

| 功能 | 原 ZIP 中的源码 | 尚未完成的部分 |
| --- | --- | --- |
| 工资与奖金筹划 | `qgschdlg`、`qgsdbcsdlg`、`qgzchdlg`、`qgzchdrdlg`、`qgzchmultidlg`、`qgzplchdlg`、`qnzjchdlg` | 多方案、多人、批量导入导出和原版专门页面；不能用现有单人分配代替全部功能 |
| 个体户/公司/老板工资比较 | `qgthvsgsdlg`、`qgthvsgsthread`、`qkgsdlg`、`qlblgzdlg`、`qlblgzthread` | 主体选择与综合方案比较；基础征收场景已接入 |
| 居间费比较 | `qjjfdlg`、`qjjfthread` | 工资/劳务/经营主体多方案及原报告 |
| 劳务扩展 | `qlwbcdlg`、`qlwbchlwdlg` | 原界面的更多税前税后、互联网劳务和表格流程；预缴与原版汇算场景已接入 |
| 股权、资本 | `qgqdlg`、`qgqsjdlg`、`qgqfhzrjsdlg`、`qjzdlg`、`qczdlg` | 个人分红及新补齐的一层股权设计报告已接入；股权转让、多层持股树、减资和出资的其余流程仍需迁移 |
| 个人卖房给公司 | `qmfdlg` | 个人将名下房屋出售给公司的税费及条件分支；原 `qmfdlg.cpp:71` 明确交易方向 |
| 养老金、离职补偿 | `qyljdlg`、`qlzbcjdlg` | 退休年龄/养老金、补偿测算及地区工资、参数选择；缓存和辅助页面缺失 |
| 采购报价、开票加点 | `qcgbjdlg`、`qkpjddlg` | 报价、毛利、税负与开票加点专门流程；一般/小规模开票已接入 |
| 注销与清算 | `qzxchdlg`、`qzxdlg`、`qzxnewdlg` | 新版 `cwtjzx.*` 核心报告及手工录入已接入；自动导入和其他注销/清算路径仍需迁移 |
| 房屋、车辆、费用附属流程 | `qzfdlg`、`qzcdlg`、`qmmcdlg`、`qgkdlg` | 已有基础测算；合同、收据、代开发票说明和旧表格/报告未全部迁移 |
| 原帮助页面 | `djzlcdlg`、`qgthcbdlg`、`qgzvslwbcdlg`、`qgzzcdlg` 及其他缺失辅助对话框 | 流程图、税率/优惠说明、动画和资料展示 |
| 原生成器和账号组件 | 多个对话框、`func.*` | Word/Excel 填充、计数、账号和旧主界面依赖；没有用空实现冒充完成 |

详细的 28 个已接入入口和验证边界以 `docs/smart-tax-integration.md`、`docs/smart-tax-equity-closure-20260908.md` 为准。本次不修改税率、计算公式或原资料。

## 8. 验收打不开的核查

- 直接启动交付目录下的 `程序/caishui-ui-shell.exe`：到达 UI 空闲状态、进程存活且响应正常，SHA-256 与上轮交付一致。
- 实际用 Edge 点击原验收页“打开程序”：捕获到下载事件，下载名是 `caishui-ui-shell.exe`。该链接不能直接启动完整程序包；孤立下载的 EXE 也没有附带 Qt 运行库。
- 上轮检查只验证链接文件存在，没有验证点击会启动程序，属于验收入口漏测。现已移除误导性 EXE 链接，改为文件夹内 Windows 快捷方式和明确的启动指引。
- 桌面旧的“财税分析工具（原版HTML）”快捷方式目标仍存在，但指向早期 HTML 版本，不是新智能算税包；本次没有修改该旧入口或新增桌面图标。
- 聊天客户端能否处理本地文件链接仍取决于客户端；如用户指的是聊天链接而非网页按钮，需要按其实际入口继续核对，不把已复现的网页问题说成所有打不开情形的唯一原因。
