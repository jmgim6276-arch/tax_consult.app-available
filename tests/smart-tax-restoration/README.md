# 智能算税原版细节对照

Issue #10；范围与限制见 [补全记录](../../docs/smart-tax-restoration-20260908.md)。

常规回归使用仓库内合成基准，不需要私人 ZIP、原账号、LibXL 或 Python。`tests/run-smart-tax-test.ps1 -QtRoot <Qt kit> -MingwRoot <MinGW kit>` 实际编译并运行 Qt 测试。设置 `SYY_EXCEL_PARSER_PATH` 指向已构建的 `excel-parser.exe` 才执行真实 XLS/XLSX 导入组；没有解析器时仅该组跳过，不得称全部通过。本轮带实际解析器运行，17 组测试全部通过、零跳过。

`dialog-oracle.json` 1,307 例；`worker-oracle.json` 414 例；`table-oracle.json` 924 例；`payroll-oracle.json` 88 例。运行器编译原完整方法，保留原输入控件读取与计算分支，输出目标改为收集器或真实 Qt 表格；不链接待比较的迁移实现。原共同数值函数由独立的 3,564 例公共函数基准继续约束。原日期／地区外部数据作为固定输入；32 位数值精度和减资文本格式修复见补全记录。

开发重建需要原归档解压到 `build/tax-calculation-inspection-20260908/source`；各 `*-source-hashes.json` 会拒绝来源不符。执行顺序：

```powershell
python tests/smart-tax-restoration/generate-dialogs.py
python tests/smart-tax-restoration/generate-flows.py
python tests/smart-tax-restoration/generate-workers.py
python tests/smart-tax-restoration/generate-payroll.py
python tests/smart-tax-restoration/generate-help.py
python tests/smart-tax-restoration/generate-oracle.py
python tests/smart-tax-restoration/generate-worker-oracle.py
python tests/smart-tax-restoration/generate-table-oracle.py
python tests/smart-tax-restoration/generate-payroll-oracle.py
```

生成器需要源树的 `func.cpp`；行业插图的原字节从 `C:/Users/Public/syycszj/seps` 读取。生成器当前的 Qt/MinGW 开发机路径可调整，但应记录工具链差异。`generate-help.py` 必须在 `generate-flows.py` 后执行，以将原说明资源加入 QRC。

`fixtures/` 均为合成数据，无客户信息：XLS/XLSX 列重排、空的额外工作表、两个可用工作表导致歧义。CSV 在测试中临时生成，覆盖原中文表头、空的选填值、非法数值、分精度、重复表头、引号、并发导入与旧结果失效。

Qt UI 测试把每个场景的 HTML 保存到运行目录 `capture/`。执行 `node tests/smart-tax-restoration/browser-check.cjs build/smart-tax-test/capture` 用本地 Playwright 和 Edge 断网打开实际保存文件，检查脚本异常、外部请求、破图及无效字符，并保存代表页面截图。浏览器检查属于实际渲染检查；文件 SHA 比较属于数据／静态检查，二者不混用。
