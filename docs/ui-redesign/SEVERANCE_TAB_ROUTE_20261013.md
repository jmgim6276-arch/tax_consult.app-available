# 补偿金与逐月页签切换修复（2026-10-13）

任务 [Issue60](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60)，续做提交 `9504a6b71e2e00e9ac22cb8d6584260ad0733d62`，同分支 `shaggy-cheetah`／[Draft PR112](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/112)。固定批次祖先仍为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，依赖未合入 Draft PR103，目标 `codex/integrated-financial-payroll-20261010`。

## 原问题与原因

用户实际从逐月页点击补偿金：正文仍为逐月，而左侧显示补偿金两篇资料。修改前原生鼠标红测复现，2 Pass／1 Fail／0 Skip，退出 1：命中补偿金 index 9；tabBarClicked=9、ScenarioChanged=severance，随后 currentChanged=10，最终正文 monthly-payroll、severancePanel 不存在而侧栏可见。反向点击也复现选回原页。[保留的失败证据](evidence/severance-tab-user-red-20261013.txt)。此前只用 OpenScenario 直入验证资料映射，绕过用户鼠标入口，漏掉这一真实故障；旧 21 Pass 不能证明页签点击正确。

`tabBarClicked` 在 Qt 完成鼠标命中／选中之前同步调用 OpenScenario。补偿金私有布局改变页签宽度，导致同一鼠标坐标最终落到相邻页；`currentChanged` 原来只重建正文，没有发送 MainWindow 所消费的 ScenarioChanged 通知。两处路径合起来造成正文和侧栏不一致，文章 ID 映射本身正确。

## 已协调范围

[slick-emu 范围确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137967083)允许仅修改 workspace 构造函数两处页签连接槽、对应导航回归及补偿金私有焦点边框。currentChanged 统一走已有 OpenScenario，复用其 QSignalBlocker；clicked 使用有 QObject receiver 的零延时回调，补同 index 从额外隐藏场景返回。回调校验当前模块／详情可见、category、index、tabData 和场景仍为点击时状态，已同步则不重建。没有改 mainwindow、公共接口／信号签名、场景 ID、标签、公式、全局样式、编译或资源清单。

受影响消费者为全部分类页签和 MainWindow 的侧栏同步。回归保留真实鼠标失败用例，覆盖 11 工资标签／ID、双向鼠标和键盘、多次切换的工资草稿、同 index 隐藏场景返回、快速点击，以及首页／分类／模块切换后过期回调退出；其他类别按其原目录逐个点击实际可见页签，并核对通知和正文。

## 实际验证与截图

本阶段原生 QtTest 和完整 business_engine 实际重编译退出 0；Qt 5.9／MinGW 5.3 i686、Release `-O2`、无全局 `-ffloat-store`，原单文件规则保留。[最终完整回归日志](evidence/severance-tab-regression-final-20261013.txt)为 **24 Pass／0 Fail／0 Skip**，含 init／cleanup。覆盖新导航及旧模块、年度／批量／逐月、草稿和目录合同；6297 原函数／完整输出 oracle、54 场景合同、22 批量行均仍通过，原 oracle 和业务判定未改变。九项静态检查实际通过，单独记录，不作为运行结论。

[扩大回归首次日志](evidence/severance-tab-regression-initial-20261013.txt)为 21 Pass／3 Fail，原失败保留：新导航测试曾误把分类卡记住最近场景的行为断言成每次首场景，已改为必须属于对应分类并逐项核对所有可见 ID；旧目录测试在同 index 返回尚未分派回调时立即断言，改 QTRY 等实际页面出现；旧年度页签按 widget 字体及固定 18px 留白判断，未对应 stylesheet 14px 和补偿金私有 padding。用修改前 `9504...` 的原 workspace 独立编译原断言，仍为 [2 Pass／1 Fail](evidence/severance-baseline-annual-labels-20261013.txt)。新断言采用 Qt `SE_TabBarTabText` 实际内容区域及样式字体字宽／字高，并要求内容区域在该 tab 内、全部 tab 在窗口内；最后追加的区域包含检查 [3 Pass／0 Fail](evidence/severance-tab-text-bounds-final-20261013.txt)。没有删除真实失败复现、缩小字宽条件或跳过原机械合同。

用户明确追加本次一轮，[截图实跑日志](evidence/severance-round3-20261013.txt)为 **5 Pass／0 Fail／0 Skip**。最终同一源码一次批量 **29 PNG**，正常鼠标入口覆盖两种窗口 1248×828／1360×860、补偿金七方式／空／错、逐月无补偿资料、工资表和六帮助；四个原 GIF 通过真实播放到末帧 255／68／142／212，并点击实际暂停控件取证。完整清单、尺寸和 SHA256 见 [本阶段证据](evidence/severance-tab-route-20261013.json)，截图目录 `.impeccable/review/severance/round-3`。检测器执行一次 `[]`；它不证明原生 UI 视觉通过。旧目录截图改为显式 `SYY_CAPTURE_CATALOG`，没有新增自动截图。当前累计 3 轮，原两轮证据保留；不重置预算、不自动新增第 4 轮。独立评审复用本批图，判定见 `.impeccable/review/severance/round-3-verdict.json`。

独立 reviewer 已读取同批全部 29 图：补偿金按钮／日期／七方式／长说明／N+1 及完整结果同屏、32 工资行、六帮助与完整末帧可读；焦点边界可区分；两篇侧栏题目完整且只在补偿金出现，逐月两图无该资料。本轮补偿金视觉布局通过，仍不代表用户验收。`severance-1360-empty.png` 实际是参数变更后的失效状态，1360 的真实未测算态由 `severance-1360-navigation-focus.png` 覆盖；不由文件名代替实图状态。逐月 1248 的减除费用下拉选中文字有原有截断，本轮只验页签／正文／资料归属，不声称逐月整页排版已验。

其他分类加载既有图片出现非致命 libpng iCCP profile 警告，原日志保留，未替换资源。Builder／reviewer 同批查看发现原 GIF0 末帧示例一行写税率 10%，但圈选 20% 档、算式 `200000×20%-16920=23080` 一致；这是恢复原字节中的文案不一致。本次没有修改原动画／税务规则，不声称法规或动画逐帧内容已经核定；单独保留为原材料限制。

## 包级身份与续做

实际已提交构建源码／Runtime `1f43f99cf8a5a9e7f846d0c8caf76c013c1674d6`／`checkpoint/20261013-severance-tab-source`。完整新候选入口 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261013_03/START.cmd`；最终 manifest SHA256 `15f4723e30f405cce08077d623241d3291e84d3389ddcd166ee4c82667cc7a0b`，EXE SHA256 `6fed36c9ed7a61d8a64fa487d422778ba1ec93b46e950c7aca104394597cad3f`。装包时基线 5523 清单文件全哈希通过，四 GIF 恢复仅签名差异再次核实；新候选 5526 运行文件＋3 辅助文件全哈希通过。包内实际 health／install exit 0、匿名 fixture 四真实 HTML／PPTX 导出、ZIP／XML／17／21 页和五风格循环通过，149 文章／1506 合同／Qt／PDFium／workers／PPT 环境完整保留。最终清单采用包验证后的哈希，不沿用装包时 pending 清单哈希。

源码阶段分支、远端 peeled source tag和 PR112 head 实际均为 `1f43f99cf8a5a9e7f846d0c8caf76c013c1674d6`，该提交三项 Source checks completed／SUCCESS。包级文档检查点 `checkpoint/20261013-severance-tab-handoff` 仅保存上述事实，不重新构建、改变 Runtime 或写入旧包；其最终 PR head／peeled handoff tag及 checks 提交后另核对，不能沿用源码阶段成功。下一步用户用正常鼠标点击补偿金／逐月核对页面和资料，交整合负责人评审；本模块阶段不改写统一已验收结论。

已验收统一 `_02` 的入口、Runtime `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`、manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5` 和 EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4` 实际再核对一致；模块旧 `_20261012_01` 和 `_20261013_02` 均保留。回退源码使用固定批次基线另建工作树，运行回退使用已验收统一 `_02` 整目录，不能只覆盖 EXE。未验干净 Windows、生产账号、全报告等价或系统 PDF 查看器；用户验收待定。无合并、发布、清理或旧包覆盖。
