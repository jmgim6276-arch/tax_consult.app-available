# QKPJSDlg 开票计税主流程迁移

关联 [Issue #33](https://github.com/jmgim6276-arch/caishui-suiyue/issues/33)，父任务 #16 P5。基线 `49b76901553ce68e120755374706baf3b76091e8`（PR #74）。

原 qkpjsdlg.h/cpp 可得，无 .ui。新增 app/dialogs/qkpjsdlg.h/cpp/ui，重建一般纳税人、小规模两页主流程，复用 CalculatorDialogSession/Controller 调用既有 invoice-general/invoice-small。不复制或修改开票税务公式；印花税含税基数、全部分红等原有假设保留提示。

| 原方法/控件 | 去向 |
|---|---|
| `Calc`、`on_pushButton_calc_clicked`、`keyPressEvent` | 两页既有场景，按钮或数值输入框回车提交请求 |
| `lineEdit_kphsje/cbhsje/fy` | 含税销售额、含税采购成本、其他费用 |
| `radioButton_ybnsr/xgmnsr` | 两个分别保留输入的页签 |
| `radioButton_ybqy/gxqy/xwqy` | 企业所得税口径选择，沿用已有三类分支 |
| `comboBox_xx/jx/dq` | 销项、进项和地区选择；保留全部已有选项 |
| `on_timer_timeout`、reset 及输入变化 slot | StepShowPlainText、显示全文、清结果保留输入、编辑失效 |
| `ReadIni` | 不读取旧私有账号目录，使用明确输入 |
| goto、进项抵扣、企业涉险、纳税人比较、税种讲解、销售合同按钮 | 外部辅助仍待恢复，窗口明示；不导入旧动画/网络依赖 |

头文件 20 个 private slot 按上表处理；主要输入与计算/重置按钮建立原名称映射，未声明像素等价。此阶段不增加算税场景（仍 54 个），四个优先独立主对话框 QGZCH、QLWBC、QGTH、QKPJS 均已注册。

## 本次发现并修复

- 数值框 Return 原先既触发计算，又触发 QDialog 的自动默认关闭按钮，导致在途结果被失效。共用会话关闭按钮的 autoDefault，保留数值框专有的回车计算；这是实测失败后修复，不是仅静态判断。
- 三个共用会话对话框按原主入口拒绝零/负的主要收入或到手输入。场景引擎本身的零值数学行为未改。
- 目录测试仍硬编码 52 个场景，实际已 54。改为核对注册集合和数量，仍检查每个场景只出现一次，未降低覆盖要求。

## 验收

- `invoice-tax-dialog-test`：4 passed / 0 failed。一般/小规模各三组原版数值样例，核对全部结果字段及窗口全文；真实入口、回车、清结果保留输入、零收入拒绝、小规模超过 500 万拒绝、HTML 保存。
- 共用会话调整后重新执行 `labor-dialog-test` 5 passed、`individual-dialog-test` 4 passed；包括前述原版对照和生命周期。
- `smart-tax-test catalogNavigationAndCapture`：目录导航和场景覆盖通过（初始化/清理共 3 项）。
- Qt 5.9 / MinGW GCC 5.3 i686 业务版编译链接成功。
- 两页分别实测 940×680、740×600 尺寸，实际查看两页小窗口截图。字段区与结果区可滚动，计算与返回操作可达。截图 build/labor-dialog-test/capture/invoice-*.png，仅合成样例，本机 DPI。

复现工程 tests/invoice-tax-dialog-test.pro；在独立 build 目录执行 qmake / mingw32-make / release/invoice-tax-dialog-test.exe。当前本机复用了 build/labor-dialog-test 的共用对象，日志 invoice-test.log 保留本阶段结果。未做原版布局像素对照、其他 DPI 或清洁 Windows 安装验收；缺源辅助及合同填写不包含在“主流程完成”结论内。
