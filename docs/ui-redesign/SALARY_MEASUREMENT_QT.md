# 个税测算：Issue #56 模块阶段

需求及续做入口：[Issue #56](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56)，父任务 [#52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。执行者 decent-turkey；共享范围由 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/56#issuecomment-6116691855)。本阶段标签 `checkpoint/20261012-salary-measurement`，固定起点 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` / `checkpoint/20261011-knowledge-closeout`。模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖未合入的 [Draft PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)，不采用 PR104 文档交接提交作为源码起点。

## 本阶段行为

`salary` 页使用私有 `SalaryMeasurementPanel`，同页提供工资单独计税、年终奖单独计税及合并比较三个操作和三个结果区。沿用统一蓝白配色，字段及编辑入口按用户已提供的参考图排列。年度输入表示全年工资，不含另填年终奖，固定 12 月；月工资模式显示 1—12 发薪月份。金额内部使用整数分，换算保留分位，年度收入除以月份后的余分放在月表末月。

- 社保和双联动模式互斥，打开现有 `SocialContributionDialog`；确认才写回，取消恢复旧勾选、输入和结果。单社保模式的公积金可手填或留空，双联动仍按工资和已确认规则计算且只读。版本和内容指纹仍由现有规则校验。
- 扣除按钮复用 `DeductionItemsDialog`，保留资格确认、版本校验和年度扣除项；手改月度专项附加金额取消先前明细快照，避免沿用隐含年度扣除。
- 工资、奖金可独立计算。工资参数改变清除工资及合并结果，保留奖金；奖金改变清除奖金及合并结果，保留工资。清空结果保留输入；切换场景保留本页输入但清除结果，不与其他场景串用。
- 说明按钮打开本包实际存在的文库文章；侧栏仅新增 salary 的六条既有文章映射。原版动态说明缺件，没有宣称动画等价。
- 逐月入口打开本页同参数的累计预扣表，复用 `MonthlyPayroll`，不把全年税额平均分摊。表内明确等额发薪、同一单位居民个人及不含奖金的假设。年度一次性证书扣除尚未提供月份时不擅自分配，年度大病医疗不计入月度预扣，并说明与年度测算的差异。

年薪规划只修正五行数字输入的尾部、同宽动作槽及图标裁切；社保／公积金改用普通 QLineEdit，清除可见提示而保留无障碍描述及原校验。原 HintLineEdit 会绘制无障碍描述，仅清空 placeholder 不足以消除框内文字。单社保模式空公积金按 0，双联动保持自动计算；不修改年薪搜索、公共引擎、税率或地区数据。

## 结果编排仍待新样例

用户已确认追加要求针对页面内的工资、奖金及合并三个结果区。新引用路径 `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-12 102337.png` 不存在，样例尚未重新附上。

当前三个结果区的位置及文字是依据先前截图和原版源码的暂存实现；**最终内容次序、换行及视觉核对仍待该样例，不构成完成或验收声明**。已有 HTML 保存接口仅接入本页结果，不改变共享导出路径或报告模板；用户此次“输出”澄清不指导出或程序包。

原版只读依据为 `qgscsdlg.cpp` 的工资、奖金、合并按钮及月／年模式事件，文件 SHA256 `196c6f2916e47b6fa947fa429eb2db32a87399ce45c51cd362f8898d74d5ffc0`。私人归档未提交。原版部分动态说明及月表窗口缺件，重建月表不作为原窗口等价证明。

## 本轮实际验证

精简证据、命令和本地日志哈希见 [模块证据](evidence/salary-measurement-20261012.json)。所有测试均实际运行在 Qt 5.9 / MinGW 5.3.0 i686；结果与历史包验收分开。

- 私有模型及真实 Qt 组件：**50 Pass / 0 Fail / 0 Skip**。覆盖工资／奖金税率边界、负数／零／非有限值／单位和分位、独立结果失效、月表余分及累计预扣、社保及扣除弹窗确认／取消、手改快照失效、权限及字段／图标几何。
- 主窗口定向回归：修正后 **14 Pass / 0 Fail / 0 Skip**。包含三块接入及 HTML 保存、6 个侧栏链接、年薪空公积金与显式 0 等价、非法值拒绝、双联动、原年薪与草稿切换、54 场景契约、3,564 原函数算例及 88 工资 oracle。最后一次私有 UI 状态修正后对 7 个受影响槽重跑：**9 Pass / 0 Fail / 0 Skip**（含初始化／清理）。
- 本轮首个主窗口测试为 **13 Pass / 1 Fail**：无动作按钮的年薪行比其他行宽 5 px；以实际同宽 QWidget 槽替代 addSpacing 后原断言通过。失败日志保留，没有削弱判定。
- 独立测试和主窗口测试编译，以及完整 `business_engine` Release 编译均退出 0。完整业务 EXE 为本工作树构建产物，SHA256 `4704bd02265858b55085de22e2c56b51969a84ef8db8f796fefee0cb36809470`；**尚未装成完整候选包、未运行包级验证**。构建保持 `-O2`，无全局 `-ffloat-store`，原注销报告单文件 `-fno-float-store` 保留。完整首次编译有历史源码警告；最终增量编译未输出警告。
- 9 项源静态检查通过：header syntax、Python reference、report period/output path/assets、business adapter、input pipeline、Excel parser build、UI shell。最初调用被本机 PowerShell 执行策略阻止，不算通过；按仓库文档以进程级 `-ExecutionPolicy Bypass` 重跑并核对实际退出码均为 0。
- 图示奖金 4,000,000 元：个税 1,784,840.00 元、税负率 44.62%、到手 2,215,160.00 元。工资 400,000 元、月社保 2,486.77 元、月公积金 2,396.88 元时工资税 39,359.24 元；与该奖金合并税 1,744,708.29 元，分别计税合计 1,824,199.24 元，差 79,490.95 元。

截图捕获入口已备好但未运行，本次两页共享视觉预算 **0/2**；收到新样例后批量核对 1248×828、1360×860。几何及业务测试不能替代视觉验收。未验生产账号、干净 Windows、全报告等价和客户发行。

主窗口最后的几何回归同时覆盖上述两种尺寸：三个结果区均在可见窗口内，与输入及彼此不重叠；工资、奖金区左右边界相同；计算前后结果区矩形不变。此结论只证明当前原生控件位置稳定，不证明与缺失新样例的逐项编排等价。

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

当前统一 Runtime 保持 `unchanged:a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，已验收完整入口仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`。本阶段没有新完整运行包或统一交付结论。[当前版本](../current-version.md)末尾单独记录模块阶段。

下次先读当前版本、本 Issue 和协调评论，核对 `decent-turkey` 分支、阶段标签、PR head 及未提交现场；取得新输出样例后完成三块编排和批量视觉核对，再决定本模块候选包验证。源码回退用固定基线另建 worktree；运行回退选已验收 `_02` 整目录，不能只换 EXE。测试生成的未跟踪 `sample-contracts.json` 和 `scenario-registry.json` 留在原现场，不纳入本模块提交。Issue 保持 OPEN，PR 保持 Draft；不合并、发布或清理。
