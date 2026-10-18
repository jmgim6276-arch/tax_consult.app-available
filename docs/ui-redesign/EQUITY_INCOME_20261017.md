# 股权分红转让算税：嵌入页面（Issue89）

任务：[Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89)，父任务[Issue88](https://github.com/jmgim6276-arch/caishui-suiyue/issues/88)。固定起点及源码回退 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5`；分支 `codex/equity-income-page-20261017`，目标 `integration/20261017-existing-functionality`。依赖 PR140 的源码已在起点中，未重复导入；PR121未纳入。本模块自测不代表用户验收，不合并、不发布、不清理。

## 需求与实现

- R1：原独立股权弹窗改为主窗口内页面，保留卡片、全局搜索、个人股东分红搜索入口；返回、Escape、侧栏回首页及授权恢复均走原工作区导航。只在 `MainWindow::RegisterModule` 的 smart-tax 分支加局部页面容器，其他计算器仍使用原路径。投资身份/被投资者/公司性质改为横向单选，去掉本模块问号帮助；保持原蓝白配色与字体。
- R2：保留原 CalculatorDialogSession、引擎、报告正文和 HTML 保存；计算完成直接显示全部正文，长文在结果栏滚动。162 条原文指纹未修改。四个原股东图标复用已有资源，选择变化播放 220ms 投资箭头反馈，离页停止动画。原 `seps/gqfhjs` 补充动画资源缺失，本次反馈动画不冒称原动画恢复。
- R3：覆盖输入未选/选中、错误、清结果、取消、确认保存、重开、切页、权限变化及其他场景，生成独立完整候选包；用户整体验收仍待试用。
- R4（用户明确裁决）：直接输入“股权转让溢价所得”，不再录入价格/成本/比例及转受让方背景。金额映射到原 gross 参数，公式及金额含义未改。
- R5（用户追加）：新增两轮集中截图核验。历史截图预算 2/2 保留，本轮另行记录；不通过改名或换会话重置预算。

参考为用户 2026-10-17 的六张 175104–175207 截图；不采用深色背景、示例金额或无关入口。参考底部资料入口缺少原文/资源，不虚构资料；现有“混合持股分红汇总·原版说明”入口保留并如实说明原资源缺口。

共享范围获[协调回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89#issuecomment-6233046367)：只改 mainwindow.cpp 上述局部接线，current-version.md 只在末尾追加本模块阶段；没有修改 shared Session、引擎、全局样式、公共头文件、构建或资源清单。

## 验证及失败保留

证据原件在本 worktree 的 `build/equity-page-test/`，交接时提供摘要及证据归档。Qt5.9/MinGW5.3 i686 Release；业务构建保持 -O2、无全局 -ffloat-store。

| 验证 | 实际结果 |
| --- | --- |
| 基线 | baseline-oracle 3P/0F（162原文样本）；baseline-tests-02 7P/0F/0S |
| 首次嵌入 | embedded-tests 7P/1F，权限恢复后页面不可见；补充激活 smart-tax 后 embedded-tests-02 8P/0F |
| 离屏布局 | layout-tests 10P/0F/0S；无截图，两尺寸四态 |
| 原生 R1 | 10P/1F/0S，Windows DPI96、DPR1；8图，1248×828和1360×860各4态；PID14464，2026-10-17 19:41:01–19:41:10，未强停，runner未取得OS退出码，不记exit0 |
| 保存复核 SAVE-B02 | 3P/0F/0S，OS exit0，PID9368，20:01:54–20:01:55，未强停，PNG增量0 |
| 修正后布局 | layout-final 3P/0F/0S；输入区最低290px，新增两尺寸无竖滚动断言，零截图 |
| 原生最终 R2 | 11P/0F/0S，真实OS exit0，PID17724，20:43:19–20:43:28，未强停；Windows DPI96/DPR1，8图逐张检查通过，两尺寸公司身份多余竖滚动消除 |
| 跨模块 | 当前源码重新编译运行 next-module-integration-test，21场景×两尺寸 A→B→A，44P/0F/0S，exit0，offscreen |
| 静态 | ui-shell、business-adapter、header-syntax、input-pipeline、report-period、report-output-path、python-reference、report-assets、excel-parser-build 九项均exit0 |

R1保存失败源于测试对已显示 Qt 文件框使用 selectFile 未正确替换默认名称；测试改为显式目录+fileNameEdit，保留取消无文件/确认存在/HTML逐字一致的原断言后通过。产品保存实现未改。使用 Windows Qt 平台上的 Qt 文件框，不宣称系统原生文件选择器已验。

R1八图逐张检查无文字重叠或横向裁切；1248公司身份输入区有多余竖滚动，后续将最低高度280改为290并增加断言。R2八图逐张检查通过，新增预算2/2轮共16图已用完，历史2/2仍保留。既有PNG颜色配置警告保留；中间缺include、Qt版本API不支持、首次平台配置错误及构建参数LibraryPath误指包根的失败日志均保留，没有改断言掩盖。

## 运行身份与下一步

运行源码 `539a46eee8f59eba670afb16839942479dbc3c7b` / `checkpoint/20261017-equity-income-page`；后续文档证据检查点 `checkpoint/20261017-equity-income-handoff` 不改变运行源码。草稿 [PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144)。源码提交中的本模块末尾中文说明曾经PowerShell默认管道编码变成问号，本次文档提交按UTF-8修复，仅影响该段文字，产品中文源文件没有该问题。

唯一新候选入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_01/START_ABSOLUTE.cmd`。manifest SHA256 `590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c`，EXE SHA256 `a3127fbe215e94db37cbba4bb737d6241b65b61d0d271e6c1af1b7fb6578de48`。5561文件逐项长度/hash复制核验、运行后CHECK_COPY核验通过；只替换EXE并重建清单，原worker/资料/PPT运行时均沿用基线。

仅系统PATH、offscreen健康exit0（PID13596）、匿名安装验证exit0（PID20768），全部释放。149篇文库、1506合同、财务/税务HTML/PPTX四报告生成通过；17/21页PPTX CRC/XML结构与HTML本地资源检查通过。这些是安装冒烟及文件结构验证，不是完整报告等价或客户验收。

统一运行包仍为 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`，源码 `4796a156c58f162790ae065f26479a31c76e8ef5`，manifest `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`，EXE `2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`；也是整包回退入口，原目录保留。

实际START原生0图启动槽 I89-PACKAGE-20261017-B01 通过：2026-10-17 21:20:42.133–21:20:44.315，2180ms；wrapper2456/app24468均exit0，窗口正常响应、正常关闭、进程全部释放、未强停。实际EXE为上述独立候选，加载包内 `program/platforms/qwindows.dll`，SHA256 `1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f`；启动后5561声明文件再次校验通过。仅操作自有新PID，其他包/用户窗口未动。

[证据归档](evidence/equity-income-20261017/verification.zip)、[逐文件hash索引](evidence/equity-income-20261017/index.json)、[包身份](evidence/equity-income-20261017/package-identity.json)、[最终页面](evidence/equity-income-20261017/page.png)。截图为两轮生成的16张原图；页面PNG副本来自R2，不是新增截图。原始失败、构建/测试/启动runner、进程记录均在归档中，源码/EXE/截图身份由索引绑定。

源码提交的远端Source checks为FAILURE，regression-checks没有运行steps，不称CI通过。最终文档head另行实核并记录PR/Issue。下一步请用户从唯一新入口试用，不将本模块测试扩大为全部财税报告等价、干净Windows或用户验收结论。
