# U6 验收矩阵

执行包 `ACCEPTANCE.md` 的 A01–F08 共 55 项在 2026-09-24 的当前 Qt 工作树逐项核对。状态沿用原清单：`Pass`、`Fail`、`Blocked`、`NotApplicable`、`NotRun`。`Pass` 只覆盖证据列写明的输入和环境，不代表现行税法核准或逐页视觉原样验收。当前 100% DPI 桌面为 2560×1440 / Qt 逻辑 96 DPI；125%/150% 尚无实际系统环境。执行包本身只读，实际日志和截图在本仓库 `TEST_RESULTS.md` 及本表所列路径。

## A 工程与来源

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| A01 | Pass | `BASELINE.md` 记录 `.pro`、Qt 5.9.0、MinGW 5.3 i686 和 UTF-8 编译选项；U6 构建日志再次显示 `-ffloat-store` |
| A02 | Pass | U0 原壳 `logs/u0-baseline-shell.log`；U6 原口径业务 EXE `logs/u6-floatstore-build.log`、内部候选清单和 `logs/u6-bundled-windows.log`；包含 149/1506 资料及四报告实物。不是干净 Windows/客户安装器 |
| A03 | Pass | 任务在独立工作树；U0 基线用户改动未覆盖；U6 `git diff` 无组织名或授权配置变化 |
| A04 | Pass | U5 三种 Qt 构建成功，`sourceinfo.qrc` 和 5 个说明的数据在 QtTest 中实际加载；U6 完整业务编译成功 |
| A05 | Pass | `checkpoint/20260923-ui-redesign-u0..U6` 的引擎公式、税率、授权文件无修改；仅显示层、测试和文档变化。原历史业务源码警告不等于改动 |
| A06 | Pass | `BASELINE.md`、`DECISIONS.md`、`U3_LEDGER.md`、`U4_LEDGER.md`、`U5_LEDGER.md` 分开写录屏、执行包、工程和新设计来源 |

## B 导航与首页

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| B01 | Pass | `smart-tax-test` 的 `shellNavigationAndHomeFeatures`，五个现有模块加课程/我的两种真实缺口状态；U5 截图 |
| B02 | Pass | `NAVIGATION_MAP.md`、`catalogNavigationAndCapture` 的 24 卡对应真实 scenario ID |
| B03 | Pass | `scenarioContracts` 枚举并运行 54 场景；与执行包“52”差异已登记 |
| B04 | Pass | `catalogNavigationAndCapture`、资料 QtTest 覆盖中文场景/分类搜索与无结果；资料搜索仅标题/分类 |
| B05 | NotApplicable | 用户在 U2 纠偏明确去掉新增的收藏/最近使用可见区；现有隐藏代码不作为本次页面功能验收 |
| B06 | Pass | `sessionDraftsAcrossTemplates`、`catalogNavigationAndCapture` 覆盖返回与场景会话草稿；不落盘敏感输入 |
| B07 | Pass | `presentationContracts`、`catalogNavigationAndCapture` 覆盖场景页签数据和到达；超长标签的所有实机组合另见 F04 |

## C 输入与请求兼容

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| C01 | Pass | U2 两样板默认/空值合同与 `scenarioContracts`；录屏初始值只在 Qt 层，原 Engine 默认未动 |
| C02 | Pass | `scenarioContracts` 的 54 场景合法请求及无效输入、`samplePagesAndCapture` 的完整结果哈希 |
| C03 | Pass | `scenarioContracts` / `presentationContracts` 核对 Choice 真值与默认选项 |
| C04 | Pass | `boundaryAndValidation`、`retirementDateRegression` 及各场景字段错误反馈 |
| C05 | Pass | `scenarioContracts`、U3 表单回归覆盖元/万元和非金额字段不缩放 |
| C06 | Pass | `samplePagesAndCapture` 和 `presentationContracts` 覆盖开票、薪资等条件显隐 |
| C07 | Pass | `samplePagesAndCapture` 的 errorField 定位、`tabularImportExport` 表格错误；不能据此宣称每个弹窗均逐项手动验完 |
| C08 | Pass | `samplePagesAndCapture` 的重置确认、清结果与默认恢复 |
| C09 | Pass | `tabularImportExport`、`monthlyPayrollWorkflow`、`sessionDraftsAcrossTemplates` 的行表和顺序 |
| C10 | Pass | `sessionDraftsAcrossTemplates` 的切换/返回恢复，草稿仅会话内存 |

## D 计算、异步与结果

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| D01 | Pass | U6 `scenarioContracts` 运行 54 场景；历史 worker 414、表格 924、工资 88 组原版 oracle 继续通过 |
| D02 | Pass | `boundaryAndValidation`、`retirementDateRegression` 及原引擎既有边界集；政策正确性另行核准 |
| D03 | Pass | `samplePagesAndCapture` 核对完整 `detailHtml` 哈希、错误/字段/保存；结构化 rows 仅实际存在才显示 |
| D04 | Pass | 原计算引擎未改，`historicalIntegerTruncation` 与 U2 两样板输出哈希通过 |
| D05 | Pass | U2 空/清/失效/错状态截图与 `samplePagesAndCapture`；计算前无假税额 |
| D06 | Pass | U4 `analysis-workspace-state-test` 于 U6 重跑，重复选择/请求和无假进度；算税后台线程仍在回归中 |
| D07 | Pass | `uiLifecycleAndCapture`、U4 request-lifecycle 的旧请求丢弃 |
| D08 | Pass | `samplePagesAndCapture`、`sessionDraftsAcrossTemplates` 的输入变更失效 |
| D09 | Pass | U3 54 场景请求/结果按 ID，`presentationContracts` 覆盖多页签；个别录屏布局差异另列 |
| D10 | Pass | 两 U2 样板仅 `detailHtml` 时完整显示原过程，无推断指标卡；`reportSourceOracle` 269 组通过 |
| D11 | Blocked | HTML 保存和文件存在回归通过；当前桌面剪贴板不可用，复制断言显式跳过；取消保存、外部程序打开和全部导出失败路径未逐项手动验收 |
| D12 | Pass | `sessionDraftsAcrossTemplates` 股东表/预览共用状态，股权合法样本和校验回归；独立对话框外观仍有 U3 差异 |

## E 辅助模块与真实性

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| E01 | Blocked | U4 匿名双表 Excel 成功及期间冲突拒绝，U6 真实四报告包验证；PDF 正例、取消导入与真实重复选择桌面操作未完成 |
| E02 | Pass | U4 `analysis-workspace-state-test` 的参数/请求快照和当前 Qt 界面 |
| E03 | Pass | U4 结果组件仅加载实际 HTML；没有无源趋势或假统计；全部行业组合另属报告核准 |
| E04 | Blocked | U6 候选生成财务/税务 HTML/PPTX 四实物；`docs/report-parity.md` 明示跨格式严格同输入及所有固定模板逐页仍待验 |
| E05 | Pass | U4 四页签及禁用页状态测试，进销项 Excel 真导入/HTML/PPTX 输出 U6 重跑；另三能力缺接口，明确不可用 |
| E06 | Blocked | U5 文库 149 项、原文打开和标题/分类搜索通过；PDF/HTML 正文全文索引不存在 |
| E07 | Pass | U5 合同 1506 项文件/哈希、外部打开 URL、字节副本与缺文件状态通过；默认程序逐件实开未执行 |
| E08 | Pass | U5 课程无资源/播放器的真实空态，无课时/封面/播放假数据；课程业务未交付 |
| E09 | Blocked | 账号版沿用真实接口且本地演练编译通过；生产账号、设备及授权服务本轮未连接验收 |
| E10 | Blocked | 五入口可达；个体户 16 条、分红 11 条原文有 SHA 来源，三处只有缺失动画引用；另十弹窗无内容来源，只登记 |
| E11 | NotApplicable | 现有工程无可核验问卷内容与评分契约，U0–U6 不启用该入口；`GAPS.md` |
| E12 | Pass | U5 缺文件/无权限、课程缺素材/接口、三说明缺动画均分别有文字状态 |

## F 视觉与可达性

| ID | 状态 | 实际证据与边界 |
| --- | --- | --- |
| F01 | Pass | B 蓝白配色 Qt 截图；U2 原紫/黄绿/金状态改色未去控件。U3 逐页录屏外观不据此判完成 |
| F02 | Pass | U6 Windows Qt 100% DPI 的 1248×828、1366×768、1920×1080 三张 `MainWindow::grab()`；窗口实际尺寸与请求一致，首页未见重叠/裁切；1920 宽屏保留大面积留白 |
| F03 | NotRun | 仅真实 96 DPI / devicePixelRatio 1；125%/150% 系统缩放未在此桌面会话切换，不能用 Qt 像素尺寸代替 |
| F04 | Blocked | 原文说明长内容可滚动/搜索，记录表可滚动；54 场景的长标签/报告/所有页签未逐页实机核对 |
| F05 | Blocked | U5 说明 Ctrl+F、Enter、Esc 与场景按钮可键盘访问；全模块 Tab 焦点次序/表格回车未完整手动巡检 |
| F06 | Pass | 空、错误、缺文件、缺权限、缺接口均有文字提示；U2/U4/U5 Qt 状态截图 |
| F07 | Pass | 当前 Qt 结果立即显示原引擎明细，说明不依赖缺失动画播放；无 QTextBrowser CSS 动画 |
| F08 | Pass | 截图由 Windows Qt `grab()` 输出，尺寸/96 DPI 在 `logs/u6-smart-tax-test.log`，无网页替代或图像拼接 |

`G01–G04` 属 U7 可选增强，用户尚未批准在 U0–U6 验收前启动，因此本表不把它们计入 55 项。
