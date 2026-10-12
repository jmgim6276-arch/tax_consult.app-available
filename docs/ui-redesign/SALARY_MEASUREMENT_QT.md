# 个税测算：Issue #56 模块阶段

需求及续做入口：[Issue #56](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56)，父任务 [#52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)，[Draft PR105](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/105)。执行者 decent-turkey；共享范围由 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56#issuecomment-6116691855)。初阶段 `00596b231c0457e01f70a24c2fd0f5732edb4018` / `checkpoint/20261012-salary-measurement`；输出编排阶段 `ebb12b166d6c29c16930669b6b9c00f27b634caf` / `checkpoint/20261012-salary-output-layout`；独立试用包交接 `checkpoint/20261012-salary-package-handoff`，无新业务代码。本批固定起点仍为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` / `checkpoint/20261011-knowledge-closeout`。模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖未合入的 [Draft PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)，不采用 PR104 文档交接提交作为源码起点。

## 本阶段行为

`salary` 页使用私有 `SalaryMeasurementPanel`，同页提供工资单独计税、年终奖单独计税及合并比较三个操作和三个结果区。沿用统一蓝白配色，字段及编辑入口按用户已提供的参考图排列。年度输入表示全年工资，不含另填年终奖，固定 12 月；月工资模式显示 1—12 发薪月份。金额内部使用整数分，换算保留分位，年度收入除以月份后的余分放在月表末月。

- 社保和双联动模式互斥，打开现有 `SocialContributionDialog`；确认才写回，取消恢复旧勾选、输入和结果。单社保模式的公积金可手填或留空，双联动仍按工资和已确认规则计算且只读。版本和内容指纹仍由现有规则校验。
- 扣除按钮复用 `DeductionItemsDialog`，保留资格确认、版本校验和年度扣除项；手改月度专项附加金额取消先前明细快照，避免沿用隐含年度扣除。
- 工资、奖金可独立计算。工资参数改变清除工资及合并结果，保留奖金；奖金改变清除奖金及合并结果，保留工资。清空结果保留输入；切换场景保留本页输入但清除结果，不与其他场景串用。
- 说明按钮打开本包实际存在的文库文章；侧栏仅新增 salary 的六条既有文章映射。原版动态说明缺件，没有宣称动画等价。
- 逐月入口打开本页同参数的累计预扣表，复用 `MonthlyPayroll`，不把全年税额平均分摊。表内明确等额发薪、同一单位居民个人及不含奖金的假设。年度一次性证书扣除尚未提供月份时不擅自分配，年度大病医疗不计入月度预扣，并说明与年度测算的差异。

年薪规划只修正五行数字输入的尾部、同宽动作槽及图标裁切；社保／公积金改用普通 QLineEdit，清除可见提示而保留无障碍描述及原校验。原 HintLineEdit 会绘制无障碍描述，仅清空 placeholder 不足以消除框内文字。单社保模式空公积金按 0，双联动保持自动计算；不修改年薪搜索、公共引擎、税率或地区数据。

## 输出样例定位与编排

用户已确认追加要求针对页面内的工资、奖金及合并三个结果区。初阶段只核对截图根目录，原引用路径缺少子目录；续做只读搜索后实际找到 `C:/Users/10255/Pictures/Screenshots/年终奖规划/屏幕截图 2026-10-12 102337.png`，不再需要重新上传。已读图，973×421，SHA256 `0b2e6faa65703390f059c46d6a2b63b11ba209a417f8f68924febcd49fb2bb46`。文件夹名是年终奖规划，画面是个税测算三块结果的局部。

私有 formatter 已按样例的三行顺序恢复：工资总个税／应纳税所得额／税负率、总到手、每月平均个税与到手；奖金个税／税负率／到手、是否踩雷、说明；合并税额／税负／最终到手、分别计税相加含公式／最终到手、较省方式与差额。最后一行根据实际差额选择合并或单独；相等时明确提示相同，不假称节税。沿用蓝白色结果面板及金色税额、暖色税负、白色到手数字层级，不恢复原图绿色文字／按钮。已有 HTML 保存接口仅接入本页结果，不改变共享导出路径或报告模板；用户此次“输出”澄清不指导出或程序包。

新局部图裁掉了工资输入，不能猜地区、社保、公积金或专项扣除参数。三行结构和奖金4,000,000元可按图核对；匿名高收入算例验证同样的单独省15,160元及另一方向，但不作为原截图工资逐数字等价声明。

原版只读依据为 `qgscsdlg.cpp` 的工资、奖金、合并按钮及月／年模式事件，文件 SHA256 `196c6f2916e47b6fa947fa429eb2db32a87399ce45c51cd362f8898d74d5ffc0`。私人归档未提交。原版部分动态说明及月表窗口缺件，重建月表不作为原窗口等价证明。

## 初阶段实际验证（00596b，保留历史）

精简证据、命令和本地日志哈希见 [模块证据](evidence/salary-measurement-20261012.json)。所有测试均实际运行在 Qt 5.9 / MinGW 5.3.0 i686；结果与历史包验收分开。

- 私有模型及真实 Qt 组件：**50 Pass / 0 Fail / 0 Skip**。覆盖工资／奖金税率边界、负数／零／非有限值／单位和分位、独立结果失效、月表余分及累计预扣、社保及扣除弹窗确认／取消、手改快照失效、权限及字段／图标几何。
- 主窗口定向回归：修正后 **14 Pass / 0 Fail / 0 Skip**。包含三块接入及 HTML 保存、6 个侧栏链接、年薪空公积金与显式 0 等价、非法值拒绝、双联动、原年薪与草稿切换、54 场景契约、3,564 原函数算例及 88 工资 oracle。最后一次私有 UI 状态修正后对 7 个受影响槽重跑：**9 Pass / 0 Fail / 0 Skip**（含初始化／清理）。
- 本轮首个主窗口测试为 **13 Pass / 1 Fail**：无动作按钮的年薪行比其他行宽 5 px；以实际同宽 QWidget 槽替代 addSpacing 后原断言通过。失败日志保留，没有削弱判定。
- 独立测试和主窗口测试编译，以及完整 `business_engine` Release 编译均退出 0。完整业务 EXE 为本工作树构建产物，SHA256 `4704bd02265858b55085de22e2c56b51969a84ef8db8f796fefee0cb36809470`；**尚未装成完整候选包、未运行包级验证**。构建保持 `-O2`，无全局 `-ffloat-store`，原注销报告单文件 `-fno-float-store` 保留。完整首次编译有历史源码警告；最终增量编译未输出警告。
- 9 项源静态检查通过：header syntax、Python reference、report period/output path/assets、business adapter、input pipeline、Excel parser build、UI shell。最初调用被本机 PowerShell 执行策略阻止，不算通过；按仓库文档以进程级 `-ExecutionPolicy Bypass` 重跑并核对实际退出码均为 0。
- 图示奖金 4,000,000 元：个税 1,784,840.00 元、税负率 44.62%、到手 2,215,160.00 元。工资 400,000 元、月社保 2,486.77 元、月公积金 2,396.88 元时工资税 39,359.24 元；与该奖金合并税 1,744,708.29 元，分别计税合计 1,824,199.24 元，差 79,490.95 元。

初阶段未运行截图，0/2；后续输出编排阶段的两轮视觉记录另列，不把初阶段静态／几何证明写成当时的视觉验收。未验生产账号、干净 Windows、全报告等价和客户发行。

主窗口最后的几何回归同时覆盖上述两种尺寸：三个结果区均在可见窗口内，与输入及彼此不重叠；工资、奖金区左右边界相同；计算前后结果区矩形不变。此结论只证明当前原生控件位置稳定，不证明与缺失新样例的逐项编排等价。

## 输出编排续做验证

- 私有测试 **51 Pass / 0 Fail / 0 Skip**，新增三行文字顺序、相加公式、两方向节税及相等断言；主窗口受影响槽 **6 Pass / 0 Fail / 0 Skip**，新增月模式重置回年度的矩形恢复断言。计算引擎及税率未改，初阶段 oracle 不冒充本阶段重跑。
- 私有测试工程补用既有 `app/resources.qrc`，让复用扣除窗口的勾选 SVG 真实可用；原生测试先前出现的缺资源警告不隐瞒，补资源后51项全部通过且无该警告。没有改全局资源清单。
- 本次测试及业务 Release 增量编译退出0，业务 EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`。仍仅构建产物，没有完整新候选包／包级验证；统一 Runtime 不变。
- 两轮分别一次捕获同版本14张原生 Qt 主窗口图：1248×828、1360×860各7状态（空态、仅奖金、合并较省、单独较省、月工资、年薪空公积金、年薪结果）。第1轮整批未通过：1360空态抓图在重置月份行后未等布局，残留31px；其他13张未见实质问题。仅修捕获等待并补恢复断言，第2轮复核，不据截图时序无依据改业务布局。两轮截图及失败证据原地保留，预算2/2。
- 这些是测试程序的真实 Qt 截图；视觉结论仅限本任务两页及两个尺寸，不是正式 EXE 部署、用户验收或全报告等价。最终 finish-review verdict 和14张哈希见证据。

第2轮14张图片原样保存在[模块截图目录](screenshots/salary-measurement-20261012)，例如[个税合并结果1248](screenshots/salary-measurement-20261012/salary-combined-1248x828.png)、[单独较省1360](screenshots/salary-measurement-20261012/salary-separate-cheaper-1360x860.png)、[年薪空公积金](screenshots/salary-measurement-20261012/annual-empty-fund-1248x828.png)。证据路径已在模块Issue登记，逐件复制哈希与原捕获相同；没有新拍或加入应用资源清单。

## 复跑与续做

设置进程 PATH 为 `C:/Users/10255/Qt/Tools/mingw530_32/bin` 和 `C:/Users/10255/Qt/5.9/mingw53_32/bin`，再运行：

```powershell
qmake.exe tests/salary-measurement-test.pro -o build/salary-measurement-test/Makefile CONFIG+=release
mingw32-make.exe -C build/salary-measurement-test -j2
qmake.exe tests/smart-tax-test.pro -o build/smart-tax-test/Makefile CONFIG+=release
mingw32-make.exe -C build/smart-tax-test -j2
qmake.exe app/caishui-ui-shell.pro -o build/salary-business/Makefile CONFIG+=business_engine CONFIG+=release
mingw32-make.exe -C build/salary-business -j2
```

测试环境详见证据；`SYY_LIBRARY_PATH` 使用已验收 `_02/program/library`，工资规则使用本分支既有两份 JSON，`SYY_SKIP_CAPTURE=1`，`SYY_REDUCE_MOTION=1`。运行私有测试全套及证据列出的主窗口槽。视觉轮次另通过 `SYY_SALARY_CAPTURE` 指定新目录，运行 `salaryMeasurementCapture`；同一轮的捕获交 finish reviewer 复核，不能以恢复会话重置预算。

统一 Runtime 保持 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，已验收完整入口仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。上述源码／输出阶段没有新完整包；用户追加要求后已另建下列模块候选，不改写统一交付结论。[当前版本](../current-version.md)末尾单独记录模块阶段。

下次先读当前版本、本 Issue 和协调评论，核对 `decent-turkey` 分支、包交接标签、PR head 及未提交现场；用户试用下列候选并记录结论。视觉预算已2/2，不自动追加截图轮次。源码回退用固定基线另建 worktree；运行回退选已验收 `_02` 整目录，不能只换 EXE。测试生成的未跟踪 `sample-contracts.json` 和 `scenario-registry.json` 留在原现场，不纳入本模块提交。Issue 保持 OPEN，PR 保持 Draft；不合并、发布或清理。

## 独立试用包（2026-10-12）

用户指出缺少直接可打开的交付入口，本轮补独立内部试用包；[打开START.cmd](../../build/salary-measurement-preview-20261012_01/START.cmd)，进入 **智能算税 → 工资个税规划 → 个税测算**，旁边的“个税测算试用说明.txt”有匿名金额及预期结果。完整本机入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/decent-turkey/build/salary-measurement-preview-20261012_01/START.cmd`。build目录不入Git，源码评审证据仍在本PR。

- Runtime源码 `ebb12b166d6c29c16930669b6b9c00f27b634caf`；交接文档提交不会改变运行源码。manifest SHA256 `a6ee37a07ce449e229b8c9d59361efa2beb99896c6bd8c7c86274d673dbbdd50`；EXE SHA256 `e9afb8ce44e085c0688aa80a872b4589de6dd154289a621c5443b2f9698cdf99`。本轮业务构建核对目标已最新，退出0，沿用该源码已编译的Release EXE。
- 从已验收_02清单逐件复制，5521个运行项（5520program＋START）、3个辅助文件，5524项长度／哈希全过，program无额外未声明文件。两份工资配置与当前源码哈希相同；Qt／PDFium／workers／全部文库／合同／PPT完整保留；不采用老板收入PR106的源码或包。
- 本轮实际包内EXE健康命令退出0，开发Qt路径移除，仅包内依赖和Windows路径；会检查workers及PPT模板并导入包内Python的pptx／matplotlib／lxml／PIL。组件51／主窗口6通过，合计57 Pass、0 Fail、按需截图1 Skip；测试使用候选Qt DLL／plugins及主窗口文库和规则JSON，组件部分规则夹具读相同SHA源JSON。Qt5Test.dll仅放独立核验目录，不纳入program清单；没有新拍。
- 本地完整证据 `build/salary-package-verification-20261012/package-verification.json` 和组件／主窗口txt/xml，精简记录归入[模块证据](evidence/salary-measurement-20261012.json)。尚未实际用户验收、干净Windows、生产账号或全报告等价；包内install verification／四类报告导出未重跑，健康检查不声称报告验收。已验收_02清单及EXE再次核对未变。
