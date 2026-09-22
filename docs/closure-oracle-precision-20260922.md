# 注销原版报告整数截断对照修复

关联 [Issue #38](https://github.com/jmgim6276-arch/caishui-suiyue/issues/38)，基线 `eed282dbe38569bddf4882172789b48a7dca1eea`，依赖股权核对 PR #79。

## 问题与修复

完整报告对照在 `closure-065` 失败：应交税费示例为 9000 时，迁移报告分配企业所得税 2700、附加税 1300，已保存原版指纹分别为 2600、1400。此前旧构建也能复现。后续 `closure-178` 暴露相同类型的整数边界问题。

独立清洁重建原版报告 harness，保留原始输入和公式进行比较。原版 x87 乘积的中间精度延续到整数截断；迁移代码先保存为 double，可能舍入越过整数边界。仅在两处税种分配及 `transformNumber1dot1` 中显式使用 long double 中间乘积，随后执行原有截断。未改变全局浮点控制状态，未修改 `oracle.json`，未放宽正文或图表比较。

新测试覆盖乘积边界上下侧、零、负数和 9000 元完整正文中的税种分配。报告指纹失败时额外保存合成实际正文，方便定位差异。此处恢复历史示例行为，并非将示例比例认定为现行税法或推荐计算方式。验证平台为 Qt 5.9 / MinGW 5.3 i686；其他编译器和浮点实现必须重新运行同一对照。

独立原版 harness 还有系统区域数字字形差异，不能直接将新生成的全部文件替换为金样；本次逐项核对数值并继续使用原有受控指纹。

## 实测

- 新增边界测试及完整报告指纹：4 passed / 0 failed / 0 skipped；269 组股权、注销正文和图表全部一致。
- 完整 `smart-tax-test`：23 passed / 0 failed / 0 skipped，116216 ms。包含原版数值、对话框、优化器、行业表、工资表、54 场景契约、资料入口、真实 Excel worker、UI 生命周期和报告输入校验。
- Qt 5.9 / MinGW 5.3 i686 完整业务版增量编译链接成功；`git diff --check` 通过。

本地日志为 `build/smart-tax-test/closure-verified.txt`、`closure-full-regression.txt`，业务构建日志为 `build/closure-business-build.log`。完整测试设置了真实 `SYY_LIBRARY_PATH` 和 `SYY_EXCEL_PARSER_PATH`，没有把缺依赖的跳过记为通过。

[股权阶段记录](equity-review-20260922.md)中的注销遗留失败在本阶段补验通过。该记录保留当时事实；本文件提供后续状态。业务核准、缺源辅助内容和干净 Windows 验收仍不在本修复的通过范围。
