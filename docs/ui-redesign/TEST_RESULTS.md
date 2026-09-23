# U0–U2 实测记录

环境：Windows、Qt 5.9.0、MinGW GCC 5.3.0 i686；源码起点 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。测试截图使用 Qt `MainWindow::grab()`，合成输入，不含客户资料。

| 阶段/验收 | 实际命令或步骤 | 状态 | 证据与限制 |
| --- | --- | --- | --- |
| U0 / A01 工程与工具链 | `qmake -query QT_VERSION QT_INSTALL_PREFIX`；`g++ -dumpversion -dumpmachine`；读取 `.pro` | Pass | Qt 5.9.0、GCC 5.3.0、i686、C++11；见 `BASELINE.md` |
| U0 / A02 UI 壳基线构建 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | 退出 0；`logs/u0-baseline-shell.log`；仅 UI 壳 |
| U0 / D01 算税引擎与原版对照 | `tests/run-smart-tax-test.ps1 -QtRoot C:\Users\10255\Qt\5.9\mingw53_32 -MingwRoot C:\Users\10255\Qt\Tools\mingw530_32` | Pass | `logs/u0-baseline-verified.log`：21 Pass、0 Fail、2 Skip；54 场景合约、金额单位、历史计算样本。Skip 为无 Excel worker 的独立导入测试及无资料包的文库测试 |
| U0 / A03 用户改动保护 | `git status --short` 对比主工作树和当前工作树 | Pass | 主工作树的大量未提交改动未修改；本任务在独立工作树 |
| U0 / A06 旧录屏与当前工程 | 执行包旧帧、当前 Qt 截图和代码清单分别登记 | Pass | `EVIDENCE.md`（执行包）及 `baseline/`（当前 Qt） |
| U1 / B01–B05 主框架和首页 | `scripts/build-ui-shell.ps1 -Configuration release -Deploy ...`；`tests/run-smart-tax-test.ps1 ...`；查看 Qt `MainWindow::grab()` 截图 | Pass | `logs/u1-shell-build.log` 退出 0；`logs/u1-smart-tax-test.log` 22 Pass、0 Fail、2 Skip；`screenshots/u1-*.png`；24 卡对应 54 场景。普通 UI 壳课程和账号服务明确显示不可用，实际账号构建仍接原页面 |
| U2 / 两个样板及状态 | 尚未实施 | NotRun | U1 后开始 |

首次原算税测试有 19 Pass、2 Fail、2 Skip，日志 `logs/u0-baseline-smart-tax.log`。旧测试使用导航行号而非 `moduleId`，并把股权专用对话框入口误当通用详情。修正测试假设后完整重跑为上述 21 Pass；原始失败记录保留。此测试通过是计算兼容性证据，不是政策正确性背书。
