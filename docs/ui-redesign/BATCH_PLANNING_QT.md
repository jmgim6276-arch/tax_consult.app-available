# 工资个税批量规划：Qt 接入与验收

关联 [Issue #51](https://github.com/jmgim6276-arch/caishui-suiyue/issues/51)、[PR #102](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/102)。依赖年薪工作分支和 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)，起点为 `b85382391e43cfd63a8863673fb4f4a207b03021`。代码检查点为 `checkpoint/20261010-batch-planning-bluewhite`，运行交接为 `checkpoint/20261010-batch-preview-handoff`；2026-10-10 用户确认本阶段验收通过，验收文档检查点为 `checkpoint/20261010-batch-accepted`。

## 用户确认的界面合同

- 保留现有蓝白 App 样式；深色参考图只决定排列。输入、输出格均使用现有浅蓝 `#EDF5FE`，没有深色主题切换。
- 页面一张十列表：姓名、税前年收入、月个人社保、月个人公积金、月专项附加扣除、月工资、年终奖、个税、综合税率、税后到手。前五列可编辑，后五列只读。
- 初始无人员与样例结果。用户可下载模板、导入或新增人员；最多 200 人，重复姓名允许，姓名选填。
- 标题、模板下载、导入、人数、汇总和底部测算／导出／清空在页面内。多人时仅表格纵向滚动，前五列和后五列在同一张表内。
- 结果输出文字同时以 300ms 淡入；表头、输入文字和背景不动画。`SYY_REDUCE_MOTION=1` 时直接显示完整结果。
- 当前 App 最小窗口实际为 1248×828；尝试缩为 1120×720 会被最小尺寸约束。此阶段不宣称 1120 宽窗口通过。

## 数据与操作

全年固定 12 个月，社保／公积金按固定月个人金额计算，专项附加扣除手填。年收入必须大于 0 且不超过现有引擎上限 500 万；每月扣除空值按 0。工资与年终奖优化复用历史批量算法，不改变税率、税制或地区政策。本次没有企业税负比较，没有批量社保配置弹窗。

| 操作 | 状态变化 |
| --- | --- |
| 编辑输入、新增或删除人员 | 清除整批旧结果与汇总，停掉旧动画，禁用导出；等待重新测算 |
| 导入成功 | 完整验证后一次替换人员；清除旧结果 |
| 导入取消、文件错误、超过 200 人 | 保留原输入和原结果；指出文件／工作表／行／字段错误 |
| 导入期间编辑输入或切换场景 | 旧导入响应不得覆盖当前方案 |
| 计算期间编辑输入或切换场景 | 旧计算响应不得回填当前表格 |
| 切换场景并返回 | 恢复输入草稿，结果需重算 |
| 清空 | 有人员时确认后清空；空页清空按钮禁用 |

结果结构与不可变请求同序传递，UI 与 Excel 都消费 `SmartTaxResult::batchRows`，不重新计算税额。汇总综合税率是整批个税总额除以整批税前年收入总额。

## Excel 兼容

原始 `工资个税批量导入模板_184853.xls` 仅作只读结构核对：真实 BIFF XLS，前三个工作表中仅 Sheet1 有表头；原输入 A:E、结果 F:J，另三列企业比较不在本次范围。未修改原文件。

新下载与结果导出为真实 OOXML `.xlsx`，不是改扩展名的 CSV：

- 第 1 行单位与固定发薪说明、第 2 行输入／输出分组、第 3 行十列表头、第 4 行起为人员；冻结前三行。
- 模板 200 个空人员行，没有伪数据。只填写前五列，后五列由 App 测算。
- 金额为数字且显示两位小数；综合税率保存为比例数字并用 `0.00%` 显示。
- 姓名写入文本单元格；即使以 `=` 开头也不成为公式。
- 支持 XLS、XLSX、CSV 导入，包括原模板的输入表头。导出结果可以再导入，输出列忽略。
- 没有末尾合计人员行，防止再次导入时混入假人员；批次汇总在 App 中显示。

`BatchPlanningTable` 负责十列显示和结果文字动画；`BatchPlanningWorkbook` 负责工作簿打包；`SmartTaxTabularIo` 使用已有隔离 Excel worker 读取输入。共享 qmake 依赖写在 `smarttaxreports.pri`，没有新增第三方依赖。

## 验证证据与边界

| 检查 | 实际结果与证据 |
| --- | --- |
| 修改前基准 | [5 Pass、0 Fail](logs/u8-batch-baseline.log)，包括原 XLS 导入及 88 组原工资基准 |
| 最终完整 Smart Tax 原生回归 | [54 Pass、0 Fail、1 Skip](logs/u8-batch-smart-native.log)；Skip 是按需布局捕图，在下面单独执行通过 |
| 最终原生布局 | [3 Pass、0 Fail](logs/u8-batch-layout-native.log)；外层／表单纵向滚动为 0，代表性 200 人表格横向滚动为 0 |
| 最终 125% Qt 缩放布局 | [3 Pass、0 Fail](logs/u8-batch-layout-scale125.log)，同上；逻辑窗口 1248×828，物理捕图 1560×1035 |
| 最终测试程序／完整业务版编译 | [测试程序](logs/u8-batch-test-build.log)、[业务版](logs/u8-batch-business-build.log)均退出 0；Qt 5.9 / MinGW 5.3 i686 Release，实际参数 `-O2`，没有 `-ffloat-store` |

截图：[空页](screenshots/batch-planning-qt-empty-1248.png)、[已导入](screenshots/batch-planning-qt-input-1248.png)、[淡入早帧](screenshots/batch-planning-qt-reveal-early-1248.png)、[完整结果](screenshots/batch-planning-qt-result-1248.png)、[200 人](screenshots/batch-planning-qt-200-1248.png)、[125% 的 200 人](screenshots/batch-planning-qt-200-125pct.png)。早帧与终帧核对结果文字由浅变深，输入与背景保持稳定。

首轮完整回归发现的场景切换按钮禁用和共享间距回归均已修复；失败日志保留在本地 `build`，不计为通过。原有素材的 libpng 色彩配置警告仍出现在测试日志，最终没有失败项。布局自动检查执行一次返回空发现，C++ 静态工具结果不替代上述原生画面与行为验证。视觉自动修正共两轮，完成后停止追加轮次。

自动测试覆盖历史工资基准、结构化金额、真实 XLS/XLSX 导入、工作簿 XML 数值／百分比／文本安全、输出再导入、空值、200／201 人、结果失效、失败导入保留、过期响应、草稿恢复和清空确认。原生与 125% Qt 缩放画面来自同一控件的测试程序；不等于另一机器或干净 Windows 的系统 DPI 验收，也不扩大报告格式等价范围。

运行入口唯一依据 [当前版本](../current-version.md)。代码回退 `checkpoint/20261010-annual-knowledge-closeout`；完整资源与运行回退保留年薪试用整目录和 `_19` 整包。旧试用、快捷方式、失败日志和其他工作树保持原样。

## 独立试用与交接

桌面 `批量规划_蓝白_内部试用.lnk` 和 `build/batch-preview-20261010/START.cmd` 打开同一完整资源目录。进入智能算税 → 工资个税规划 → 批量规划后试用。源码 `f5a09047bf6c36f0fbc1eba975c12eba7bac72c7`，运行交接提交不重编译或改应用逻辑。

[身份凭证](evidence/u8-batch-preview-identity.json)核对全部 5521 文件：5520 继承文件不变，仅换 EXE；manifest 和 EXE 哈希在当前版本中记录。[启动凭证](evidence/u8-batch-runtime-startup.json)记录包内 EXE 存活、隐藏启动的全尺寸 Qt 窗口响应、桌面目标及测试进程关闭。隐藏启动时 Get-Process 主窗口句柄为 0 是首个探针的限制，后用 EnumWindows 与 WM_NULL 复核，没有额外捕图。

最终独立只读布局审查通过：阅读顺序、同屏动作、单行人数、空页清空灰态、完整金额和早帧／终帧均符合确认合同。超长姓名提供工具提示，但没有本次独立专项截图。

2026-10-10 用户回复“ok验收通过”，[验收凭证](evidence/u8-batch-user-acceptance.json)记录其对应源码与运行身份。Issue #51 按完成关闭，PR #102 转为待评审 OPEN。前序交接 head 的远端 Source checks 全部 SUCCESS；本轮只更新文档，不重新编译或修改运行清单。清单内创建时的 pending 描述保留为原交付快照，当前验收状态由本记录维护。用户验收范围是本次批量功能，其他功能及报告验收仍按各自台账。
