# 注销余额导入夹具

此目录只含生成的“合成企业”样例，不含客户名称、财务资料或账号信息。

- `annual-yuan.xlsx`：2025 年报，元；双边资产负债表、期初／年末列、真实零、负数、缺项、乱序，另含利润表。
- `quarter-wan.xlsx`：2026 年二季度，万元；相同经济金额，检查单位换算到分。
- `encrypted.xlsx`：年报样例的加密副本；密码 `synthetic-test-only` 是公开测试常量，应用不支持读取此加密文件，测试断言明确失败。

可用 Python + openpyxl 执行 `generate.py` 重建普通夹具。增加 msoffcrypto-tool 后执行 `generate.py --encrypted` 重建加密夹具；加密盐使文件字节每次不同。Python 和这些包只用于生成测试文件，不是应用依赖。测试还临时生成损坏 XLSX、文本 PDF、纯图片 PDF，不写入客户目录。

对应工程 `../closure-balance-test.pro` 必须使用真实 Calamine 和 PDFium 读取程序运行；测试同时覆盖 UI 回填、取消、权限与过期请求。
