# 算税日期本地化转换修复（2026-09-22）

关联 [Issue #16 / P5](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)，基线 `2b62ec10e4942919d2708f973902a362bb913956`（PR #69）。本阶段修复默认退休测算日期为零、有效日期在界面提交后被拒绝的问题，不修改退休年龄、养老金或税费规则。

## 复现与根因

原命令：`smart-tax-test.exe scenarioContracts`，在 retirement-age 失败；`uiLifecycleAndCapture` 同场景导出按钮未启用。此前未修改基线也可复现。

新增聚焦测试发现：QDate::currentDate() 的年/月/日为 2026/9/22，但 Qt 5.9 在本机系统数字格式下将 `toString("yyyyMMdd")` 生成为非 ASCII 字符，UTF-8 十六进制为 `e38089e38087e38089e3808de38087e38090e38089e38089`；随后 QString::toInt() 失败返回 0。固定输入 20260922 则立即通过，排除退休公式及出生年月校验问题。

两个转换点均存在同一缺陷：smarttaxrestoration.cpp 的默认日期、smarttaxworkspace.cpp 的 QDateEdit 请求取值。因此只修复默认值不足以恢复真实 UI。界面截图还证实日期框也显示了异常数字。

## 修改

- 日期请求统一用 year × 10000 + month × 100 + day，取消本地化字符串往返。
- 日期编辑框使用明确的中文（中国）locale，避免继承系统覆盖的异常数字，保留中文日历。
- 测算单输入日期使用 ISODate；生成时间和建议文件名使用 C locale 的固定数字格式。
- 不改计算公式、税率、出生年月限制或原版输出基准。

## 验证

新增 retirementDateRegression：默认日期的年月日编码、2024-02-28/29/03-01 与 2026-09-22、非法日期 0/-1/2023-02-29/2026-13-01；从真实退休表单选择闰日并计算，核对日期框显示 2024-02-29、结果非空且测算单包含同一日期。

测试先红：默认日期实际 0，对照年月日编码为 20260922；修复后通过。调试日志已删除。

最终验证命令（Qt 5.9 / MinGW GCC 5.3 i686）：

```powershell
# build/taxcalculators-smart-verified 内，先 qmake ../../tests/smart-tax-test.pro CONFIG+=release
mingw32-make -j4
./release/smart-tax-test.exe retirementDateRegression scenarioContracts uiLifecycleAndCapture restoredDialogOracle
```

最终结果：6 passed / 0 failed（含初始化、清理）。覆盖新回归、52 场景输入/单位/非法值契约、全部场景 UI 生命周期与 1,307 组原版完整对话框输出。业务版重新编译链接成功。最终截图位于 build/taxcalculators-smart-verified/capture/retirement-date-fixed.png。

该结果取代前两阶段把退休日期失败列为遗留问题的当前状态；其历史失败记录不删除。这里没有执行全部仓库测试，没有改变参数库或交付安装包。

后续独立阶段：逐月工资缺源功能的规则/样例基线与重建；随后接入有来源、生效日期的参数查询。与本修复分开提交，不以本项通过代替这些功能验收。