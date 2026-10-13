# QGZCHDlg 主计算流程迁移（2026-09-22）

关联 [Issue #16 / P5](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)。本阶段基于 `d0d7e38455e51e2bf9d5541c8ab6f219f5a27803`（PR #68 的 taxcalculators），首先迁移优先级最高的 QGZCHDlg；不包含 QLWBCDlg、QGTHDlg、QKPJSDlg。

本页是 2026-09-22 迁移历史，下面 slot 表和三种模式样例按当时状态保留。2026-10-10 两个模式勾选已接社保配置，规则确认必选，个人社保只读；地区参数隐藏但仍传给引擎。扣除项已接八组原生窗口且可选，手填保留。历史固定扣除仅保留引擎基准，不作为当前 UI 可提交方案。现役行为与入口见[年薪台账](ui-redesign/ANNUAL_PLANNING_V11_AUDIT.md)和[当前版本](current-version.md)。

## 原件与本次范围

原类虽被任务称为“工资综合计税”，实际功能为工资与年终奖的年薪规划，包含固定扣除、仅社保联动、社保与公积金联动三条分支。

直接检查桌面原归档 `岁月财税专家算税代码.zip`：只有 qgzchdlg.h（2,419 字节）与 qgzchdlg.cpp（47,066 字节），没有任何 .ui。源文件 SHA256 分别为 `c35cb292810685582e73e4c01a4f6bec6d6778780f9a5636c45e6e047916211d`、`a933dc019d0588864e9cc313d5eb3ed9629ea78996418570fb205ea3320bf8b8`。

用户明确确认：“重建 .ui，继续迁移主计算流程”。因此 `app/dialogs/qgzchdlg.ui` 是根据源码的控件名称、字段、行为重建的 Designer 文件，并非找回的原文件，不声称像素等价。缺源辅助功能在窗口底部列为待恢复。

## 分层与调用路径

- `ModuleCatalog::CalculatorDialogs()` 注册 qgzch 工具入口，位于智能算税首页；保留现有五个顶层模块。
- `MainWindow` 管理 QGZCHDlg 的实例与显示，入口和计算均检查智能算税授权。
- `QGZCHDlg` 只收集输入、展示原计算正文和三行六列表格、处理互斥选项和逐字播放；不复制税率公式。
- `AnnualPlanningController` 将输入复制为不可变请求，后台 QThread 调用 `SmartTaxEngine::Calculate(annual-planning)`；复用已经恢复的 `HistoricalSmartTaxPayroll::Annual`。数值函数通过历史兼容头转调 `taxcalculators.*` 中的 GetMingsGZNZJ / GetGZOptgs 等唯一实现。
- 生命周期：运行期间拒绝重复提交；输入变化、清除结果、关闭窗口使旧请求失效；结果返回时复核权限。清除结果保留输入；检测到授权撤销时清空输入和结果并关闭窗口。取消使结果失效，不强行终止计算线程；析构等待有界计算完成。
- StepShowPlainText 的 QPlainTextEdit 重载单独放在 dialogs/stepplaintext.*，保留逐字/逐行呈现，删除 CountCtrl 账号计数，增加空列表边界保护。使用“显示全部”可跳过播放；最终内容不截断。
- 不链接 func.cpp、不引入旧版网络/加密/日志/剪贴板工具，不读写 bsyycw.ini。扣除与地区联动参数在本次窗口内显式填写；关闭后本次进程可保留输入，重启不持久保存。

## 原版全部 21 个 slot 与去向

| 原版 slot | 分类 | 新版去向 |
|---|---|---|
| on_timer_timeout | UI | AdvanceText + 独立 StepShowPlainText；计数器不迁移 |
| on_pushButton_calc_clicked | UI + 计算 | 原名保留；Controller → 已恢复计算流程 → taxcalculators |
| on_pushButton_reset_clicked | UI | 原名保留；停止播放、失效旧回调、清结果并保留输入 |
| on_pushButton_zxfjkc_clicked | 外部辅助窗口 | 缺 QZXFJKCDlg，标注待恢复；可手填专项扣除 |
| on_pushButton_sb_clicked | 外部参数窗口 | 缺 QSBGJJDlg/地区库；主窗口显式录入基数、比例、个人金额 |
| on_pushButton_gjj_clicked | 外部参数窗口 | 同上，补充公积金比例单独录入 |
| on_checkBox_sbgjj_change_clicked | UI | 保留，和仅社保联动互斥 |
| on_lineEdit_sb_textChanged | UI + INI | 接 Invalidate，不写旧 INI |
| on_lineEdit_gjj_textChanged | UI + INI | 接 Invalidate，不写旧 INI |
| on_lineEdit_zxfjkc_textChanged | UI + INI | 接 Invalidate，不写旧 INI |
| on_pushButton_ldht_clicked | 外部辅助窗口 | 缺 QLDHTDlg，劳动合同自动填写待恢复 |
| on_pushButton_rzlc_clicked | 外部帮助 | 缺 QRZLCDlg，入职流程待恢复 |
| on_pushButton_nzj_clicked | 外部帮助 | 缺 QNZJSSDlg，年终奖讲解待恢复 |
| on_pushButton_gz_clicked | 外部帮助 | 缺 QGZSSDlg，工资讲解待恢复 |
| on_pushButton_gzhg_clicked | 外部帮助 | 缺 QGZHGDlg，工资合规待恢复 |
| on_checkBox_sb_change_clicked | UI | 保留，和双联动互斥 |
| on_pushButton_srzc_clicked | 原版空实现 | 只有已注释调用，不伪造动作 |
| on_pushButton_sr_clicked | 外部动画 | 缺 QDHDlg，收入组成讲解待恢复 |
| on_pushButton_gzdg_clicked | 外部动画 | 缺 QDHDlg，工资发放讲解待恢复 |
| on_pushButton_qysx_clicked | 外部动画 | 缺 QDHDlg，企业涉险讲解待恢复 |
| on_pushButton_month_clicked | 外部辅助窗口 | 缺 QGZMonthDlg，逐月工资辅助窗口待恢复 |

其余成员依赖：TlsSubWidget 替换为 QDialog；ui_qgzchdlg.h 由本次 .ui 经 uic 生成；SBGJJ_INFO/全局地区 map 替换为请求字段；ReadKCXIni/UpdateSBGJJInfo 不导入旧账号目录；AddHeader 使用既有结果表的六列描述；CutDoubleStringTailZero 已由现有 HistoricalSmartTaxSupport 提供，不依赖 func.cpp。Enter 使用 QDialog 默认“测算”按钮。

## 验收样例与结果

原版独立基准 `tests/smart-tax-restoration/payroll-oracle.json` 在迁移前已存在。新测试从中选择以下三组：全年收入 300,000 元、12 个月、每月社保 1,000 元、公积金 500 元、专项扣除 2,000 元；社保基数 5,000—30,000、个人比例 8%/2%/0.5%；公积金基数 2,500—30,000、比例 5%+2%。三组仅改变联动模式：

| 模式 | 原版正文 SHA256 |
|---|---|
| 固定扣除 | 49f53e8857e65df1eae051d3262f824d3a723f2e51bfa9a7c7b9b2718fee08c6 |
| 仅社保联动 | 31431f0a29691ea2fbccc2fcc18dfbb1616f60ef3a7c35fce403b1fa623a4307 |
| 社保与公积金联动 | e720ab7ab99216c971900e8d1d165b4797c58f9d7e9235edabcb23bd2ac55f8f |

每组验证 Controller 输出正文与原版摘要完全一致、窗口正文转换后的文本完整、表格每个单元格与原版一致，不只比较一个税额。固定扣除组显示月工资 22,000 元、年终奖 36,000 元、个税 16,560 元；双联动组显示月工资 7,700 元、年终奖 207,600 元、个税 23,046 元。这是旧行为兼容验收，不是本次重新核准政策。

- 新测试 `qgzch-dialog-test`：6 passed / 0 failed（含初始化、清理），覆盖以上三组、重复提交、输入变化旧回调、错误输入、授权撤销、清结果保留输入、ModuleCatalog/MainWindow 真实入口、互斥模式、逐字输出与空列表。
- Qt 5.9 / MinGW GCC 5.3 i686 业务版编译链接成功。
- 回归：原版数值函数 3,564 例通过、工资表原版 88 例通过、既有目录导航通过。
- 已实际查看 940×680、740×600 的原生 Qt 截图（本机 DPI），正文、六列表格、滚动输入区可阅读。截图在 build/qgzch-dialog-test/capture/，仅包含合成数据。未做其他 DPI 或原版像素对照。
- 完整旧 UI 生命周期测试仍在退休年龄场景失败（导出按钮未启用）；在未修改的 7b16ad5 基线归档副本上运行同一 UI 测试，也在相同行失败；日期有效性错误此前同样已复现。本阶段不修改该无关场景，不宣称全套算税测试通过。

复现（先把 Qt/MinGW bin 加入 PATH）：

```powershell
New-Item -ItemType Directory -Force build/qgzch-dialog-test | Out-Null
Set-Location build/qgzch-dialog-test
qmake ../../tests/qgzch-dialog-test.pro CONFIG+=release
mingw32-make -j4
./release/qgzch-dialog-test.exe
```

业务构建继续用 app/caishui-ui-shell.pro 的 CONFIG+=business_engine CONFIG+=release。dialogs/dialogs.pri 同时接入业务工程与集成测试工程；不需要原私有 ZIP 即可编译与执行测试。

## 迁移清单

- [x] 读取原 .h/.cpp，核对 21 个 slot 与依赖。
- [x] 区分 UI、计算、外部辅助依赖。
- [x] 主计算经现有恢复层调用 taxcalculators，没有重复计算实现。
- [x] 排除 func.cpp 的加密、网络、系统工具与账号计数。
- [x] 在 app/dialogs 创建 .h/.cpp/.ui，用户批准按源码重建 UI。
- [x] 接入 .pro、编译、三组原版数据对照和窗口生命周期验证。
- [ ] 缺源辅助窗口、地区/参数查询库恢复，原版布局资料到位后的视觉等价验收。

本阶段仅交付用户确认的主计算流程。未合并、未发布安装包，其他三个优先对话框待后续独立迁移。

后续状态更新：上述退休日期遗留失败已定位为本地化日期字符串转整数失败，修复与最新验证见[日期修复记录](smart-tax-date-fix-20260922.md)。本页原测试结果保留为阶段历史。

后续状态更新：独立逐月工资已接入本窗口入口，支持累计预扣、到手倒算及连续月份导入导出；不从年薪结果自动推断月度数据。验收与缺源重建边界见[逐月工资记录](monthly-payroll-20260922.md)。

后续状态更新：已接入[版本化参数查询](tax-parameter-query-20260922.md)，含全国扣除标准及有限地区核对数据；个人资格计算和地区参数扩充仍单列待恢复。
