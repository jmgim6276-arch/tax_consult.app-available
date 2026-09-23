# 股权转让与分红对话框迁移

关联 [Issue #16](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16) 的对话框迁移与 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10) 的桌面工作流。此前卡片进入通用表单，本次改为独立 `QGQDlg`；增资、减资、年终奖等后续对话框不在本阶段范围。

## 输入与原版边界

- 提供的旧 `qgqdlg.cpp` 为 78,487 字节，包含所得类型、四种投资者身份、三种被投资主体、企业所得税口径与逐行输出。未找到旧 `.ui`；新布局按这些业务分组和 DESIGN.md 重建，不声明像素级复刻。
- 默认股权转让，保留第一页分红／转让切换及第二页个人股东分红。个人／企业选项传给引擎的原数值与场景 ID 不变。
- 新增双方（选填）、本次价格、对应原始实缴投资、持股比例和关联关系。**金额均按本次转让部分填写；价格减对应实缴成本传入原模型，比例不重复乘算。** 这是向用户说明后采用的默认口径，可选澄清未获回复。
- 元输入先换算为整数分求差，各金额非负且不超过一万亿元，最多两位小数；比例须大于 0 且不超过 100。原模型只接收正所得；平价或亏损转让明确提示暂不提供税额，不伪装为税额为零。
- 双方、比例与关联关系只作复核记录，经过 HTML 转义后随结果保存；不据此调整价格或判断交易性质，不采集纳税人识别号，也不跨启动保存输入。
- 未修改税率、计算分支或原文。印花税计税基数等原版说明与历史疑点照旧保留；本次界面迁移不构成现行税法核准。

## 界面与生命周期

MainWindow 只创建一个实例，以 qgq、equity-income、dividend 注册；卡片与搜索打开对应页签。既有 `OpenScenario` 程序接口保留。QGQDlg 组合 CalculatorDialogSession，沿用异步 CalculatorController、权限检查和 StepPlainText；会话仅新增可选预检和冻结到请求的文字上下文，既有对话框不传这两项。

任一输入变化均清空旧结果，关闭／Esc 取消待回调与动画，重开保留本会话输入。权限失效清空交易信息及结果。默认 940×760、最小 720×520，输入和输出各自滚动，操作与返回始终可达；13px 系统等宽字体，保留显示全文、清除和另存 HTML。见 [DESIGN](../DESIGN.md#equity-transfer-dialog) 与[表面约定](../.impeccable/surfaces/app-dialogs-qgqdlg-cpp.md)。

## 实际验证

- Qt 5.9.0 / MinGW 5.3.0 i686，`release business_engine`、`-ffloat-store` 实际编译通过。
- 新股权对话框测试 6 PASS（含初始化／清理）：162 组原股权输出 SHA256 基准、换算与边界、四种投资者／两种所得模式、转义与 Unicode 保存、分红切换、重复点击、关闭重开、输入失效与权限清空。未更新黄金数据。
- 既有对话框选择性功能回归：劳务 4 PASS、个体户 3 PASS、开票 3 PASS、工资综合 5 PASS，均含初始化／清理；未运行其中另带截图的测试槽，不扩张旧界面视觉结论。
- UI 壳静态回归通过。日志在忽略目录 `build/equity-dialog-verification`；offscreen 测试的字体目录／raise 警告不作为 Windows 启动证据。
- 两种尺寸、初始／结果／滚动／错误／分红共八张真实 Qt 图，数据合成，几何零失败，Consolas 13px。第 1 轮要求修复表单暖灰底；第 2/2 轮仍为 `fix`：页签已白，输入滚动表单仍暖灰。额外一轮已询问但未获答复，暂停该外观修正与捕图；功能通过不代替视觉通过。最终图在 `round1`，原图保留于 `round1-before-fixes`。

复跑：独立目录中对 `tests/equity-income-dialog-test.pro` 执行 qmake `CONFIG+=release`、mingw32-make，再运行测试 EXE；无桌面时可设置 `QT_QPA_PLATFORM=offscreen`。既有对话框由对应 `tests/*-dialog-test.pro` 构建，本次选用不捕图的生命周期、入口、验证和逐行输出测试槽。

## 完整包与续做

起点 `46c1d1a03b0d5004bd66304b7bc74bd6373b8957`，依赖 [PR #85](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/85)。资源基线为已验“报告内嵌预览_20260922_完整业务版”，必须保留 149 篇文库、1506 项合同资料、workers 和 PPT 环境；构建目录不可替代完整交付。应用源码、清单、入口与回退统一见[当前版本](current-version.md)。

后续按用户指定继续其他对话框，先核对标签与完整包。不改变历史报告问题、独立账号阶段结论，也不代表干净 Windows、真实断网、生产账号、客户业务核准或客户发布。

完整包收尾：应用源码 `f55ce769cd5160af3536435b01016ce524d15ca2`，清单 SHA256 `7ed487409cdf20bd0e656779afd734aeff48f6e969293fa34700e57aae1e5987`。5518 文件哈希、Windows 启动、149/1506 资料及四份财务／税务 HTML/PPTX 均通过；除 EXE 外 5517 依赖与基线一致。新股权测试在 Windows 平台、随包 Qt 库下再次 6 PASS，测试专用 Qt5Test.dll 位于 acceptance，黄金数据仍来自本机仓库；首次缺测试 DLL 的失败日志保留。包内测试日志和截图不能解除上述视觉 `fix`，PR #86 保持草稿。
