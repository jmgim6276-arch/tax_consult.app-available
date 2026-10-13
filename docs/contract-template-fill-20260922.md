# 九类合同与收据模板填写验证

关联 [Issue #36](https://github.com/jmgim6276-arch/caishui-suiyue/issues/36)，依赖 PR #77，起点 `2f4acf496a81602259731edfa74805ea82f134e4`。这是原版模板填写功能，保留条款及格式，不调整合同内容、税务规则或计算金额。

## 交付行为

合同资料列表和对应算税资料增加“填写模板”入口。支持劳动、劳务、居间、借款、销售、开票加点、租车、租房合同及收据，共九份原版模板、314 个字段。`app/contract-templates.json` 记录模板 SHA-256、占位符和中文标签，原始 DOCX 继续使用独立本地资料包，不提交到源码仓库。

填写时可查看字段所在原句，不适用项须明确勾选留空；缺项阻止正文核对及另存。核对区展示已填写正文，改值使核对结果失效。关闭再打开同一模板保留本次填写；清空按钮和权限失效会清除填写与预览。回到算税页保留原算税输入、结果。账号版现有机制要求退出后重新启动才能再登录。

`ContractTemplate` 按经指纹核对的模板处理跨 Word 文本 run 的占位符，区分一位、两位编号及重复位置；仅改变 `word/document.xml` 的相关文本，其他 ZIP 文件条目的解压内容逐字节保留。ZIP 重新压缩，未承诺压缩字节或目录条目元数据完全相同。新文件通过 QSaveFile 原子保存；禁止覆盖原模板及向资料库内保存。原文件变化、缺件、未知版本、无效 XML 和保存失败均明确失败。

## 本次执行结果

工具链为 Qt 5.9 / MinGW 5.3 i686。本次重新运行，未以历史记录代替通过结果。

| 检查 | 结果 |
| --- | --- |
| contract-template-test | 7 passed，0 failed；九模板、314 字段、全文、未修改条目、跨 run、特殊字符、重复编号、长名称、留空、源文件保护、入口保留和权限撤销 |
| smart-tax-test scenarioContracts uiLifecycleAndCapture | 4 passed，0 failed；54 场景契约、金额单位和界面生命周期 |
| smart-tax-test materialLinksAndLibraryNavigation | 配置真实迁移资料库后 3 passed，0 failed，0 skipped |
| 业务版 qmake / make | `CONFIG+=business_engine CONFIG+=release` 编译链接成功 |
| 九组源码静态回归 | 全部通过；不等同于 Windows 运行或业务核准 |
| 原生表单 | 实测 960×740、740×600；中文标签、滚动表格、正文和操作按钮可达 |
| WPS 文档兼容性 | 九模板合成样例及长名称收据共十份 DOCX 均成功打开并转 PDF，共 43 页；已查看全部页面的概览图及表单截图 |

续做时最后一份旧日志停在第二项，进程已不在运行。使用新输出目录完整重跑通过，无法从现有日志确认旧中断原因。首次资料入口回归未配资料库而跳过；第二次误指向测试构建目录失败；使用真实资料包后通过，以上最终结果没有跳过该项。

Windows PowerShell 5 对无 BOM UTF-8 脚本的默认解码导致静态检查解析失败；最终按 UTF-8 读取脚本并固定原 tests 路径执行相同断言，未修改源文件编码。CI 使用 PowerShell 7 执行原文件。

## 复现

在独立构建目录执行 `qmake ../../tests/contract-template-test.pro CONFIG+=release` 和 `mingw32-make -j4`。将 Qt bin 加入 PATH，设置 `SYY_CONTRACT_TEMPLATE_ROOT` 指向包含九份已核对 `*.zip` 模板的本地目录，再执行 `release/contract-template-test.exe`。缺少原模板时测试明确失败。`SYY_CONTRACT_OUTPUT_DIR` 可指定合成 DOCX 输出目录。

本次复用了 `build/labor-dialog-test` 的公共对象；最终日志为 `contract-verified-test.txt`。业务日志为 `build/contract-business-build.log`；资料入口和算税回归日志位于 `build/smart-tax-test/contract-library-verified.txt` 与 `contract-regression.txt`。原生表单两轮证据包括续做前截图及本次最终截图；本次仅查看后者并核对前者遗留的字段乱码已消失，不追加第三轮视觉修改。

## 验证边界

正文核对区是纯文本，不预览 Word 分页。文档版式保持原模板，包括收据样例末尾空白页、劳动合同的续订及变更页，长输入可能改变分页。WPS 渲染验证不等同于 Microsoft Word、其他字体、所有长输入或最终合同业务核准；本次不发布这些合成文档，不把旧条款认定为现行法规。缺源辅助计算、完整地区参数、股权交互及干净 Windows 内部安装包仍另行验收。
