# 算税上下文帮助验收（2026-09-22）

关联 [Issue #34](https://github.com/jmgim6276-arch/caishui-suiyue/issues/34)，基线为 PR #75 / `b42f69b`。本阶段只补帮助入口和阅读行为，不改税率、计算、原文或旧规则疑点。

## 可观察结果

- 54 个场景均可从“操作与计税帮助”打开内置阅读窗口；字段旁 `?` 定位到对应字段。表格有键盘可达的“表格填写帮助”，也可双击表头定位列说明。
- QGZCH、QLWBC、QGTH、QKPJS 主对话框有帮助入口；后三者共用字段入口。帮助不重新计算、不修改表单和结果。
- 复用 ReadingView 的查找、上/下一处、缩放、复制及章节按钮。每个场景缓存独立窗口，本次运行中关闭再打开保留查找词、缩放和滚动位置；字段入口主动定位。仅既有阅读字号偏好落盘，不写用户输入。
- 内容由当前场景的字段、单位、范围、提示、计算口径和行为来源组成；原版 `source-help.json` 原文单列为历史对照。源码提示不是法规依据，不把无生效日期的旧文字自动认定为现行政策。
- 无原版提示的场景明确说明缺件。讲解视频、缺源专题、专项附加扣除资格计算及完整地区参数库并未因此恢复。

## 实际验证

Qt 5.9 / MinGW 5.3 i686 原生执行，非静态推断：

| 检查 | 结果 |
|---|---|
| `scenario-help-test` | 6 pass：54 场景字段/表格锚点、原文保留、查找复制缩放、位置缓存、表单及结果不变、四类共享入口 |
| `smart-tax-test scenarioContracts uiLifecycleAndCapture` | 4 pass；54 场景输入契约、单位换算和界面生命周期 |
| `qgzch-dialog-test` | 6 pass |
| `labor-dialog-test` | 5 pass |
| `individual-dialog-test` | 4 pass |
| `invoice-tax-dialog-test` | 4 pass |
| `caishui-ui-shell.pro CONFIG+=business_engine CONFIG+=release` | qmake / make 编译链接通过 |

帮助窗口 900×680、640×480 均断言实际尺寸并截图；人工查看 640×480 查找/字段长文和工资 740×600 主窗口，工具栏及返回按钮可达。工资主窗口另有 740×600 实际尺寸断言。测试中的独立 SmartTaxWorkspace 未包主窗口滚动容器，月度长表触发 Windows 最小尺寸提示；正式 MainWindow 中的 54 场景回归通过。

构建 `qmake ../../tests/scenario-help-test.pro` 后 `mingw32-make -j4`，执行 `release/scenario-help-test.exe`。本地复用了 `build/labor-dialog-test` 公共对象，依次 qmake 对应测试工程；结果记录在该目录 `*-help-test.txt`，工资和主工作区记录各自在原有测试构建目录。截图和构建产物不入 Git。

本阶段是内部验证提交，不代表其余缺源辅助功能或干净 Windows 安装包已验收。
