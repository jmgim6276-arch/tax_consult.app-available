# QLWBCDlg 主流程迁移

关联 [Issue #31](https://github.com/jmgim6276-arch/caishui-suiyue/issues/31)，父任务 #16 P5；基线 `6338f6c63a6646fe497edd18fd2b09ab48645020`（PR #72）。

归档含 qlwbcdlg.h/cpp，无 .ui。新版 `app/dialogs/qlwbcdlg.ui` 重建主容器，计算页由现有字段元数据构成；并非原版像素布局恢复。保留原主要控件名称与输入意义，将五种工作流分为可分别保留输入的页签。ModuleCatalog 的算税工具入口可打开，未新增顶级模块。

## 原方法及依赖去向

| 原方法／控件 | 新版去向 |
|---|---|
| `on_pushButton_dcjs_clicked`；`lineEdit_dbzfje`、`lineEdit_dbbs`、`comboBox_dq` | 新 `labor-payments`：税前总额／等额笔数，调用既有 GetLWBC_yjse，列出每笔与汇总税费 |
| `on_pushButton_dcsqje_clicked`；`lineEdit_dcds` | 已恢复的 `labor-net`，保留原计算正文 |
| `on_pushButton_hsqj_clicked`；`lineEdit_lwbc/gz/sb/gjj/zxfjkc` | 已有 `labor-settlement` 原版汇算对照；原口径疑点继续提示，未修改公式 |
| `on_pushButton_jysd_clicked`、`JYSDSS/JYSDDS/JYSDJSDS/JYSDHDDS` | 已恢复的 `personal-business` / `personal-business-net`；实际成本／核定利润率选项与正倒算 |
| 四个 timer timeout | 共用 `StepShowPlainText`；可立即显示全部，关闭/切页停止逐字计时 |
| 四个 Reset | 清结果、保留输入，失效在途请求 |
| 收入、扣除、前期税额变化与地区选择 | 页面字段直接形成不可变请求，编辑使旧结果失效 |
| `ReadKCXIni`、地区/扣除辅助按钮 | 不读取旧账号目录；手填参数，现有版本化参数查询入口 |
| `SetFPInfo`、申报／代开发票／收据／合同按钮及动画讲解 | 本阶段未恢复，窗口明确列出；不创建虚假的可用入口 |

原头文件声明的 34 个 private slot 中，计时、计算、清结果和输入变化由上表分组替代；不保留仅转发旧缺源辅助窗的空 slot。外部依赖 TlsSubWidget、CountCtrl、全局 g_dFJS_YHBL、INI 和缺源弹窗不进入新版。附加税减免由现有明确参数提供。

## 层次和生命周期

`CalculatorDialogSession` 负责字段绑定、每页阅读/保存状态，不拥有税额公式；`CalculatorController` 启动独立 QThread，对请求复制并按修订号丢弃编辑、切页或关闭后的旧回调；计算继续经 SmartTaxEngine 调用 taxcalculators 或既有历史适配层。权限在启动和返回时检查，撤销后清除输入与结果。表单金额固定为元，不能为空；明确无金额填零。原模式中的空白隐式零不延续。

等额多笔是源码中已有行为的迁移：`gross / payments` 每笔调用原函数，然后税费乘笔数；未改变单次 `labor` 场景。笔数 1—100 且须整数，总额须大于零。各笔是否构成独立一次劳务须按业务事实核对，不能以分笔输入替代按次认定。此阶段是旧版行为恢复，不重新核准旧版税法口径。

新增场景后共 54 个。汇算疑点依然独立记录，不能把本次通过当成法定汇算正确性结论。结果可以逐字阅读、显示全文、另存 UTF-8 HTML；其中含本次不可变参数和计税口径。

## 实际检查

- `labor-dialog-test`：5 passed / 0 failed。1,638 组原函数 oracle × 1/2/100 笔数比较每笔及汇总税额；非整数、0、负数和超限笔数拒绝。
- `labor-net`、经营所得正算/倒算各从既有原版完整输出基准选取首、中、末三例，比较原文 SHA256，并在真实对话框触发计算、显示全文后核对正文；汇算三例比较原版数值基准及疑点提示。
- 生命周期验证：重复点击、编辑、切页、关闭后旧回调不展示；页签输入保留；撤销权限后清空；MainWindow 真实入口。
- `smart-tax-test scenarioContracts presentationContracts dialogOracle restoredDialogOracle uiLifecycleAndCapture`：7 passed / 0 failed，覆盖 54 场景元／万元和字段契约、8,745 原对话框数值、1,307 原完整正文、全场景界面流程。
- Qt 5.9 / MinGW GCC 5.3 i686 业务版编译链接成功。
- 实看 940×680、740×600 的原生窗口，字段区与结果区独立滚动、页签可切换、按钮可达。截图 build/labor-dialog-test/capture/labor-*.png，合成数据，本机 DPI。无原 .ui，未声明原版像素等价或其他 DPI 验收。

复现工程 `tests/labor-dialog-test.pro`，执行 qmake / mingw32-make / release/labor-dialog-test.exe；主程序工程不变。本阶段不迁移缺源的申报、合同、收据及操作演示，不引入 Python 或网络依赖。
