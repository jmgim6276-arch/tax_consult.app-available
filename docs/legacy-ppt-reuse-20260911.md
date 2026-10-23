# 原版 PPT 运行环境复用

更新与用户验收：2026-09-11。关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本页是本地 PPT 复用的配置、交付与验证入口，各格式验收边界由 [report-parity.md](report-parity.md)汇总。

本页保留已验收的 PPT 复用阶段证据。简报／按需导出流程见[阶段记录](analysis-result-flow-20260911.md)，当前安装入口与更新验收统一见[A 阶段记录](auto-update-phase-a-20260914.md)。下述外置环境配置用于开发复用；现役验证安装包已包含 PPT 环境和模板。

## PPT 复用阶段交付与验收

用户明确要求“旧运行环境先复用”，并澄清“彩色”是不同页面混用已有配色；五套固定模板及跨页“彩色（混合）”本地版本已于 2026-09-11 确认“好的通过”。这份验收不扩张为完整 HTML/PPTX 内容等价、全部固定模板逐页核准或客户安装包发布。

本阶段验收时的本地程序为 `build/legacy-ppt-20260911/program-with-color/caishui-ui-shell.exe`。验收当时桌面“财税分析工具（原版PPT复用）”及交付目录内“启动原版PPT复用版”均指向它；旧 `program/`、`program-with-templates/` 仅保留复核现场。该阶段 EXE 的 SHA-256 为 `efa75faeb3755b9bebd0577b492fcdd19857c7ace4c0e86eb7a5674e12a39aae`，与本轮业务 release 编译产物一致，收尾时进程有响应。

交付目录内 `五套模板样例/` 提供十份固定模板合成数据报告，`彩色混配样例/` 提供财务 17 页、税务 23 页报告，`使用说明.txt` 记录本机启动和外置依赖。该目录整体由 Git 忽略；原环境、模板本体、报告和现场截图不提交到源码。

## 配置与使用

使用 `scripts/build-ui-shell.ps1 -EnableBusinessEngine` 构建业务版，再为该程序配置本机旧运行环境：

```powershell
./scripts/configure-legacy-ppt.ps1 `
  -ProgramDirectory C:/path/to/program `
  -PythonPath C:/path/to/original-python/python.exe `
  -TemplateDirectory C:/path/to/report/tempt `
  -FinancialTheme color -TaxTheme color
```

若 PowerShell 阻止直接执行脚本，按 [Windows 构建说明](build-windows.md)用当前进程的 `-ExecutionPolicy Bypass -File` 调用。配置工具实际导入依赖、检查所需模板后写入程序旁的 UTF-8 `legacy-ppt.ini`；测试可用 `SYY_LEGACY_PPT_CONFIG` 指向其他配置。当前本机已验证 Python 3.8.10 x86、python-pptx 1.0.2、Matplotlib 3.7.5、NumPy 1.24.4、Pillow 10.4.0、lxml 6.0.1 和 squarify。

财务、税务 PPT 可独立选择 `commercial`、`dark`、`red`、`green`、`white` 或 `color`。五套固定模板使用各自的 `cw_*.pptx`、`sw_*.pptx`。彩色按可见页顺序循环商业、暗黑、红色、绿色、白色，完整保留所选原页面、图表与样式；它需要五套固定模板，不需要 `cw_color.pptx` 或 `sw_color.pptx`。归档仅保留这两个文件名的选择分支，未找到自动混配实现；当前混配是按用户要求新增的适配器行为，不声称恢复了归档混配算法。

现行简报页只在配置复用模式且选择 PPTX 时显示所选报告的模板。首次读取配置默认值，保存的界面偏好优先；失效偏好回到有效配置值或商业模板。简报后切换模板保留缓存分析和业务参数；生成期间禁用选择，外观进入导出请求快照。交付配置默认两类彩色，已有偏好仍优先。

缺少配置时使用既有通用 PPTX；显式配置错误，或已明确选择原模板却丢失配置时，生成失败且清除部分报告。HTML 使用已验收渲染器，生成不依赖 Python。

## 代码与运行边界

- 原 `cwtjdccwppt.*`、`cwtjdcswppt.*`、`cwtjbaseppt.*` 位于 `app/legacy-ppt/`；归档 SHA-256 与适配清单见 `source-manifest.json`。原计算、绘图、坐标、文字/表格填充、风险分支和条件删页保留。
- `LegacyPresentationRenderer` 接收现有财务数据、财务/税务结果和四项业务参数，仅在副本上转义 Python 字符串。`LegacyPptRuntime` 以`-I -B`调用隔离的外置 Python 进程，Qt 不嵌入 CPython、不链接 `Python.h`，也不引入 LibXL 或原账号组件。
- 隔离模式会忽略`PYTHON*`环境变量；包内禁写字节码须使用解释器显式`-B`，不能只依赖环境或sitecustomize。商品周转同样使用`-I -B -S`。封包清单不在运行后重算以掩盖漂移；记录本次验证并在运行前后逐文件核对，历史诊断见[本机缓存修复](local-development-20261017.md)。
- 每份 PPT 使用独立临时目录和模板副本，结束后清除脚本、中间图和中间报告。执行有启动、总时长和输出大小限制；错误信息不暴露财务数据。
- 彩色先由原生成器产生同输入的五套报告，组合器按相同逻辑页序选择页面并复制全部关系依赖，包括母版、版式、主题、图片、图表及附属资源。五套模板的页 ID 不同，不能按 ID 对应。组合器作为 Qt 资源嵌入，使用旧环境已有 lxml，不新增运行依赖。单份混配报告的五次生成与组合共用 120 秒预算，耗时高于单套模式。

Excel/PDF 解析、已验收 HTML 和税务规则未在这次适配中改动。用户本轮明确要求优先复用旧环境，因此 Issue #13 早期的无 Python 计划在此显式本地模式下已被覆盖；默认原生模式继续保留。

## 验证证据与复跑

- 五套固定模板各生成财务/税务报告，同输入税务评分均为 96；特殊字符串另生成两份，包含引号、反斜杠、花括号表达式和换行，输出保留字面内容。共十二份通过包关系、尺寸、幻灯片身份、母版、版式、主题及新增图表检查。
- C++ 实际调用生成彩色成功，税务评分仍为 96。混配检查对财务 17 页、税务 23 页确认全部五种来源，逐项比对原页面、资源字节及改写后的关系。缺运行环境、缺模板、财务成功但税务模板缺失和超时均明确失败，无部分 PPTX 遗留；混配缺模板与超时也已验证。
- 默认与配置启用的 `native-report-smoke` 均通过。INI 默认两类商业、本次请求财务暗黑/税务白色时，实际输出分别匹配相应原模板；明确选择模板但无运行配置时失败并清除部分报告。
- 界面状态测试编译运行通过，覆盖六项选择、配置默认值、独立偏好保存/恢复、失效偏好、请求快照、过期校验、生成锁定和未配置时隐藏。完整业务 release 编译成功，Adapter 和构建就绪静态检查通过。
- 商业、彩色两组最终样例分别由 PowerPoint 12.0 实际打开、渲染，每组财务 17 页、税务 23 页均逐页查看。1360 宽新版窗口的两类六项菜单及选中“彩色（混合）”已实看，标签完整显示，现场截图为 `mixed-ui-final.jpg`。五套全部页面的逐页视觉矩阵仍未完成。

复跑专用测试：用 Qt 5.9 / MinGW 构建 `tests/legacy-ppt-reuse.pro`，运行 `legacy-ppt-reuse.exe <python.exe> <模板目录> <新输出目录> <主题枚举6至11> <模式>`。模式为 `regular`、`special`、`missing-runtime`、`missing-template`、`missing-tax-template`、`timeout`。固定主题包检查用 `python tests/legacy-ppt-package.py <矩阵输出目录> <模板目录>`；混配检查用 `python tests/legacy-ppt-mix.py <矩阵输出目录> <新输出目录>`。构建和测试日志保留在本地交付目录。

## PPT 阶段知识收尾与剩余边界

以下为增加简报页之前的收尾快照；后续简报代码见[流程记录](analysis-result-flow-20260911.md)，现役安装入口及最新收尾以[A 阶段记录](auto-update-phase-a-20260914.md)为准。

2026-09-11 收尾核对：

| 事实面 | 状态 | 结论 |
| --- | --- | --- |
| 代码 | `verified-current` | 五固定模板及跨页彩色实现、请求接线和测试与当前源码一致；本次收尾只修改文档 |
| 运行态 | `verified-current` | 用户已验收；快捷方式、EXE 哈希、配置、十份模板及当前响应进程已核对 |
| 文档 | `changed-and-verified` | README、架构、构建、恢复计划和阶段入口统一到本页，清除“PPT 未接入”现役描述 |
| 规则 | `verified-current` | 根 `AGENTS.md` 为普通文件，无下级规则或声明的 CLAUDE 镜像；规则引用有效，未改规则 |
| 记忆 | `out-of-scope` | 未发现本项目可维护的记忆入口；未写平台或生成记忆 |
| 工作区集成/清场 | `pending` | 本次改动未提交，工作树保留唯一改动；旧程序仍有运行窗口，未删除或停止 |

2026-09-11 该阶段续做位于 `migrate-resource-library-20260909` 工作树，HEAD 为 `0cc5c58`；它不是当时未提交改动的版本证明，应以源码文件清单与上述 EXE 哈希对应本地验证。当时快照远端 `available/main` 仍为 `fdef13c`，Issue #13 为 open，该阶段没有推送、合并或关闭 Issue。完整盘点及本机核验凭证保留在交付目录的 `neat-inventory.json`、`neat-closeout.json`。2026-09-18 已补整体源码快照和草稿 PR，见[当前开发快照记录](development-checkpoint-20260918.md)；这不补足之前缺失的逐功能提交历史。

仍为 `pending`：完整 HTML/PPTX 指标/内容对照、全部固定模板逐页视觉矩阵、会计核准规则/样本和分发许可。客户独立安装包、签名/干净 Windows 验收、其他模块与其他工作树的集成/清理属于本轮 `out-of-scope`。

保留 warning：原模板文字、署名、风险标签、随机行为及部分折线/雷达图标签重叠；既有编译告警；Git 对部分原有工作区文件的 LF→CRLF 提示。模板控件上轮静态复核未扩展处理样式表其他区域的 25 条既有颜色提示。这些不因本地验收而宣称已消除。

本次文档链接检查覆盖 84 个相对链接，均存在；根规则的文件引用也已检查。构建就绪与业务 Adapter 两项静态门禁、`git diff --check` 通过。收尾没有修改运行逻辑，沿用上述已运行的编译和报告验证证据，不把本次静态门禁写成重新编译。

清理预览（路径均相对本地交付目录，尚未删除）：

| 候选 | 约占用 | 原因与前提 |
| --- | --- | --- |
| `program/`、`program-with-templates/` | 126.3 MiB | 已由彩色版替代，但仍有运行窗口；须先保存工作、关闭并确认无需回退 |
| `mixed-final/` | 5.8 MiB | 两份 PPTX 与 `彩色混配样例/` 的文件哈希完全相同，正式样例保留 |
| `脱敏样例/` | 4.2 MiB | 两份 PPTX 与 `五套模板样例/商业/` 的文件哈希完全相同，正式样例保留 |

该阶段要求保留的 `program-with-color/`、外置 Python、十份原模板、回归矩阵/渲染证据及唯一未提交源码继续作为历史复核依据。上述约 136.3 MiB 是当时的候选估算，不属于本次自动更新收尾的删除清单，也不代表获准删除。清场须在完整结果汇报后得到用户明确确认。
