# 财税报告临时测试入口

桌面双击 **财税报告测试**，或进入 `C:/Users/22865/Desktop/财税报告临时测试_20261022_02` 双击“开始报告测试.cmd”。启动后只有财税体检功能。原 `_01` 和其中用户已生成的报告保留。

1. 点击“导入财务报表”，选择自己的Excel／文本型PDF，也可先用包内“匿名示例.xlsx”。两份报表分开时请选择同期间文件。
2. 校验后核对行业、纳税人类型、企业规模和地区，点击“出具财税分析报告”。
3. 选择图文或PPT模式及主题，点击“生成财务状况分析报告”或“生成税务风险评估报告”。生成后由默认浏览器／演示程序打开。

报告统一保存在测试包内“报告输出”。本次用户原PDF复核报告已放入“报告输出／原PDF复核”。匿名示例为合成数据，仅用于测试。可重点查看PDF负债／权益金额、1.2／1.3分析、零收入时费用明细、负数／零值关键科目、多明细PPT续页，以及HTML／PPT风险等级。随机说明模式不得省略资产／负债明细；实际不适用的收入／费用组成用说明代替，不能仅凭表数判断遗漏。

测试包源码 `6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d`，对应 `checkpoint/20261022-zero-revenue-expenses`；交付记录检查点 `checkpoint/20261022-pdf-desktop-verified`。运行身份及实际验证见[当前版本](current-version.md)和 `docs/evidence/report-test-entry-20261022/pdf-desktop-validation.json`。

构建：Qt5.9／MinGW5.3对 `app/caishui-ui-shell.pro` 使用 `CONFIG+=business_engine CONFIG+=report_test_entry CONFIG+=release`；输出独立 `caishui-report-test.exe`。测试配置不与account_client组合。正常产品构建不包含临时自检入口，MainWindow单工作区参数默认为false，Adapter可选输出根目录默认为原设置。

封包：使用 `scripts/package-report-test.ps1`，传入原20261018 _02目录、全新目标目录、精确源码SHA及同源码构建的 `-PdfParser <pdf-parser.exe>`。脚本验证固定依赖清单，复制所需运行环境与许可、匿名输入、新EXE、新PDF worker及启动命令，生成独立manifest；遇已有目录拒绝覆盖。`-Staging`仅供未提交源码验证，manifest明确不标记为已提交候选。

最终目录真实Windows UI分别使用原PDF及匿名Excel完成校验、分析和四类导出，均exit0；2560声明文件生成后hash未变。原PDF的170金额及HTML／PPT负债、权益和费用已核对；中文与界面操作区域已检查。Office实际排版及更多用户文件仍待用户试用。本包为临时内部测试，不覆盖原ZIP／完整产品，不代表合并或客户发布。
