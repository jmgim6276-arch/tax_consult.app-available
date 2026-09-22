# 注销财报余额核对与回填

关联 [Issue #35](https://github.com/jmgim6276-arch/caishui-suiyue/issues/35)，父任务 #16 P6。基线 `f50e2830cf856e605097c59375bc374afb52d7e4`，依赖上下文帮助 PR #76。

## 使用结果

企业注销清账分析增加“从财报核对并回填期末余额”。用户选择 Excel 或文本 PDF，在原表中核对企业、报告期间和期末列，明确元／万元单位，再逐项确认 18 个注销科目的来源与金额。确认只回填表单；补齐未映射项后由用户单独点击分析。

- 复用 BusinessWorkbookReader → Calamine / PDFium → FinancialWorkbook，不改变解析算法和税务规则。UI 用独立线程读取文件，取消后读取可继续收尾，已关闭窗口不接收结果。
- 仅明确匹配科目名称和期末／年末表头时给出候选；重复科目或多个候选保持未映射。期初值和利润表本期金额不自动代用。固定资产须核对净额，候选不等于业务核准。
- 用户先选注销科目，再点击原表单元格；键盘可用方向键选择、回车映射。选择单元格时在表格上方展示完整原文，也保留完整工具提示，方便核对被列宽截断的标题。
- 缺项、空白、横杠、错误单元格不当作零；真实数值零可回填。单科目最多 1,000 万元、换算后精确到分，负数仅允许现有注销场景支持的科目。
- 原表单位必须显式选择；更换表页、单位或映射都会取消之前的确认。同一单元格不能映射多个科目。超出 2,000 行、100 列或 50,000 格的页明确拒绝预览，避免填充过大原生表格。
- 确认后未映射金额清空为待填，防止混入旧企业余额。取消、读取失败、权限撤销或表单／场景变化不回填。主表为万元时按六位小数保存输入，与元精确到分一致。

导入过程中只在当前进程保存原表和映射；不上传文件、不写入企业档案。当前仍为内部开发版本。

## 本机实际验证

Qt 5.9 / MinGW GCC 5.3 i686，2026-09-22 续做。不是静态推断：

| 检查 | 结果 |
| --- | --- |
| `closure-balance-test` | 9 passed、0 failed、0 skipped；含初始化／清理 |
| 原表与金额 | 合成年报元、季度万元、乱序、双边表、缺科目、真实零、负数、期初／期末、重复候选、格式错误和金额上下限 |
| 窗口行为 | 确认／取消、修改后重确认、重复映射、键盘回车、空表／超大页、主表万元回填、权限撤销和场景变化 |
| 实际读取程序 | Calamine 读取两份 XLSX；损坏及加密 XLSX 明确失败；PDFium 读取合成文本 PDF 金额；纯图片 PDF 明确失败 |
| 既有算税回归 | 54 场景输入／展示契约、8,745 组原版数值及 1,307 份完整原文通过；QtTest 共 6 pass |
| 业务构建 | `caishui-ui-shell.pro CONFIG+=business_engine CONFIG+=release` qmake／make 编译链接成功 |
| 静态回归 | 9 项源码检查通过；不等同于原生编译或业务验收 |

本轮先用测试复现原表按回车不映射、旧确认不失效的问题，再接入原生 cellActivated 并验证通过。首次续做测试 7 pass，补齐用例后的最终日志为 `build/labor-dialog-test/closure-final-test.txt`。业务构建日志在 `build/taxcalculators-business-verified/closure-final-build.log`。

视觉共用两轮：复核中断前 1080×740／740×600 原生截图；补强后按主程序 Fusion、Microsoft YaHei UI 和样式资源捕获相同两种尺寸。最终截图 `build/labor-dialog-test/capture/closure-import-final-*.png` 已实看，原文、单位、两张可滚动表及确认／取消均可达。未验收其他 DPI、屏幕阅读器或干净 Windows 安装。

本机 Windows PowerShell 5 默认策略与无 BOM UTF-8 解码不适合直接执行现有检查；静态检查使用 `build/closure-static-checks/` 的临时 UTF-8 BOM 副本、原 tests 路径及显式 UTF-8 读取执行，断言不变，未改写现有源码编码。CI 使用 PowerShell 7 原脚本。

## 复现与边界

在构建目录执行 `qmake ../../tests/closure-balance-test.pro CONFIG+=release`、`mingw32-make -j4`。运行前将 Qt／MinGW bin 加入 PATH，并将 `SYY_EXCEL_PARSER_PATH`、`SYY_PDF_PARSER_PATH` 指向真实读取程序；PDFium DLL 须与其 worker 正确部署。执行 `release/closure-balance-test.exe`，没有读取程序时验收测试明确失败，不跳过。

测试默认不截图；仅经相应视觉轮次授权后使用 `SYY_CAPTURE_CLOSURE=1`。输入夹具和生成方式见 [夹具说明](../tests/closure-balance/README.md)。未改变原版注销报告的方案、税额示例、正总额限制或范围；不能由此次导入通过推定任意财报均正确、税法全部现行有效或整包已验收。
