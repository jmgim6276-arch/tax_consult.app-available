# QGTHDlg 个体户主流程迁移

关联 [Issue #32](https://github.com/jmgim6276-arch/caishui-suiyue/issues/32)，父任务 #16 P5。基线 `cde95e4bb8863fa6dafec8f9bfba998100d28339`（PR #73）。

`qgthdlg.h/cpp` 原档可得，无 .ui。新增 app/dialogs/qgthdlg.h/cpp/ui，重建四页主计算容器；共用上一阶段的 CalculatorDialogSession 和 CalculatorController。全部金额、税率和分支仍由已有 SmartTaxEngine / taxcalculators 计算，UI 不复制税务算法。五个顶级模块及 54 个算税场景数量不变，ModuleCatalog 增加专用对话框入口。

| 原 slot / 字段 | 新版对应 |
|---|---|
| `on_pushButton_calcdqde_clicked`；`lineEdit_sr/gshded/gsmzed/sl` | individual-fixed：定期定额，收入、月核定/免征额度及核定税率 |
| `on_pushButton_calchdlrl_clicked`；`lineEdit_lrl` | individual-profit：核定应税所得率 |
| `on_pushButton_calchdfzl_clicked`；`lineEdit_fzl` | individual-levy：核定附征率 |
| `on_pushButton_calcczzs_clicked`；`lineEdit_cbfy/sb/gjj/zxfjkc`、`checkBox_kcx` | individual-books：成本和个人扣除；不计入个人扣除时禁用对应字段 |
| 地区、收入取得方式、计税方式、各文本变化与四个计时 slot | 页面独立参数、显式截至季度、原版跨季度/同季选项、输入失效及 StepShowPlainText |
| `ReadIni`、扣除/社保查询 | 不读取旧私有 INI；新参数查询及手填 |
| 下载/显示资料、额度查询、五级税率讲解、个体户类型/注册/风险与征收方式演示 | 原版外部辅助待恢复，窗口明确说明；排除 QNetworkAccessManager、旧服务器路径、QDHDlg/QRDQDlg 等缺源依赖 |

原头文件有 36 个 private slot、2 个网络 public slot。主计算、输入和计时按上表映射；缺源辅助不建空壳可点击按钮。原根据系统日期取当前季度的计算，继续使用现有引擎的显式截至季度参数，可回溯重算。表单恢复的是可核对的主流程，未声明原版像素布局等价。

## 验收

- `individual-dialog-test`：4 passed / 0 failed，Qt 5.9 / MinGW GCC 5.3 i686。
- 四模式各从既有 `tests/smart-tax/dialog-oracle.json` 选择首、中、末三组，共 12 组；比较全部原版数值字段，真实窗口触发计算后核对完整显示文本。
- 真实 ModuleCatalog/MainWindow 入口、切页输入保留、负值失败不留下旧结果、HTML 另存、撤销权限清空通过。重复点击及旧回调由 PR #73 已验证的共用 Controller 负责，本阶段未改变其实现。
- 每个模式实际请求并断言 940×680、740×600 窗口尺寸，查看定额与查账两页小窗口截图；长表单/正文可滚动，计算和返回按钮可达。截图在 build/labor-dialog-test/capture/individual-*.png；该构建目录复用了共用对象，当前测试目标为 individual-dialog-test。
- 业务版 `app/caishui-ui-shell.pro CONFIG+=business_engine CONFIG+=release` 编译链接通过。

独立复现可在任意新 build 目录对 tests/individual-dialog-test.pro 执行 qmake、mingw32-make 和 release/individual-dialog-test.exe。测试只用合成基准，无原私有目录依赖；无 Python/网络运行依赖。

跨季度累计模型和核定适用条件的原有提示保持不变；这不是重新核准政策，也不证明缺源辅助/清洁 Windows 安装/其他 DPI 已完成。
