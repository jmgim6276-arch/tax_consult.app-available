# 逐月测算按人12列表：模块阶段

关联 [Issue61](https://github.com/jmgim6276-arch/caishui-suiyue/issues/61)，父任务[52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。用户2026-10-12给出原生对比截图，并确认上期累计、本期增加5000元减除费用／全年最多60000元，以及无滚动分页保留全部员工。共享范围由slick-emu在Issue61评论6122828977及6123189139确认。

固定起点 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`／`checkpoint/20261011-knowledge-closeout`，独立worktree／分支 `maniacal-monkey`。PR目标 `codex/integrated-financial-payroll-20261010`，保留未合入的Draft PR103依赖，不追随浮动main或其他模块。旧连续月核心、CSV导入契约、税率、公共worker、年薪算法、mainWindow及全局样式保持。

## 行为与范围

新页为员工各占一行的本期工资测算，不再以同一员工的连续月份表代替截图。四条说明、三个导入／清列按钮、12列表格、汇总及分页、测算／Excel导出／清空与反馈同页显示，使用现有蓝白配色。空态不生成虚构员工；表格右键可添加／删除员工或保存输入模板，Ctrl+Insert可添加。结果直接回填工资和税额列，计算方向由最近编辑的发放工资或到手工资确定；更改任何输入使全批旧结果失效，非法行不给部分有效结果。清空工资列不将已算出的另一工资列偷偷转换成新输入。

数据均为同一纳税年度、同一扣缴单位的居民个人工资，导入及表内金额为元，内部整数分，最多200人。五项累计为上期累计；社保、公积金、附加扣除为本期个人金额。社保及公积金扣款影响到手，专项附加不重复从到手扣减。累计税额差为负时本期税为0。沿用既有预扣率及速算扣除，四舍五入到分，到手倒算回代到分。

依[总局2018年第61号第六条](https://www.chinatax.gov.cn/chinatax/n810341/n810765/n3359382/201812/c4182700/content.html)核对累计扣除和不退税规则，适用自2019-01-01起的居民工资、行业和扣缴单位类型不限；[2020年第19号](https://shanghai.chinatax.gov.cn/zcfw/zcfgk/grsds/202012/t456203.html)的资格不能由导入金额自行判定。来源实际读取日期2026-10-12；本模块不变更政策规则、不输出风险等级，不包含非居民、跨单位／跨年累计、年终奖单独计税或年度汇算退款。上期已使用60000元减除费用时不继续增加；特殊资格应先核对真实申报口径。

`monthlyemployeeio` 复用真实Calamine worker读XLS/XLSX，严格识别完整且唯一的表头，金额缺项／非法负值／多候选工作表／万元标记拒绝，失败保留原输入及有效结果。含非零未表示的免税／其他扣除／减免字段拒绝，不能默默忽略。工资两列同时填写的导入行拒绝并说明方向。没有全部自然人扣缴端版本的真实匿名导出样本，**只声明已验证列结构与格式**；未知表头明确提示，需要真实匿名样本再核对，不能声称任意扣缴端版本兼容。原 `gzzycs.xls` 用真实worker读取确认13列（含序号）的两行表头，但它是空模板，不证明原缺源函数等价。

分页仅改变显示行；导出全部员工，包括其他页的修改。长姓名增高行并减少每页行数，所有支持视口内金额及姓名完整可见，页内没有隐藏行或滚动。导入在后台执行，检查权限、页面活跃状态和revision，过期回复不覆盖；离页时保留该页内存数据和结果，返回恢复，年薪输入不会自动当成员工数据。

## 实际验证

- 私有模型／IO／编辑状态：`tests/monthly-employee-test.pro`，Qt5.9／MinGW5.3 i686 Release -O2，8 Pass／0 Fail／0 Skip，含六业务方法和初始化／清理；边界前一分／精确／后一分、正算倒算、零／负值、不退税、事务性失败、真实worker写读Excel、失败与过期导入、权限检查。
- 真实MainWindow专属：`tests/monthly-payroll-panel-test.pro`，6 Pass／0 Fail／0 Skip；1248×828／1360×860及125%Qt缩放均执行，检查全部列名、上下操作、所有祖先可见范围、横纵滚动最大值0、指令紧接页签、长姓名／最高接受金额实际行在视口内。200人分页改参、全员Excel回读／记录数、旧结果失效及年薪入口／返回草稿、批量／个税切页恢复均通过。
- 全量SmartTax最终56 Pass／0 Fail／1按需截图Skip（batchPlanningLayoutCapture），旧连续月引擎元／万元等价和CSV乱序／缺项／超行／失败保留断言原样执行。本轮UIonly、fullbusiness、SmartTax各消费者均实际编译链接；Qt5.9／MinGW5.3 i686 Release -O2，无全局-ffloat-store，注销单文件-fno-float-store保留。
- 首轮native编译遇到Qt5.9不支持qEnvironmentVariable，改为qgetenv；首功能测试将年薪字段错误命名total，修正为实际gross后通过。首两次全量55／1／1均为catalogNavigationAndCapture仍查旧月表／隐藏旧表单几何；在确认的monthly限定分支替换为真实12列表、空态、操作及边界断言后全量通过，失败日志保留。
- 两轮原生视觉：首轮`fix`（旧隐藏布局保留伸展，造成大留白与长行截断）；单批修正本页host stretch并增加真实行包含断言，第二轮`ship`，只确认这两项修正，无新可见回归。原图和新图保存在`.impeccable/review/monthly-payroll/round-1`、`round-2`，默认和125%各6张。没有第三轮捕获；不扩写为原版像素或用户验收。
- 静态检查、git diff --check与源码编码按实际结果交接。原工程仍有历史未使用变量／参数及libpng iCCP告警，不靠修改业务代码消除。

## 检查点、运行与续做

预定源码检查点 `checkpoint/20261012-monthly-employee-ui-source`；源码Runtime pending，独立完整候选尚待装包验证，统一Runtime仍 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`。后续候选拟入口 `C:/Users/10255/Documents/财税分析工具验收/逐月测算_蓝白同屏_20261012_01/START.cmd`；不替换统一已验收 `_02`。源码／EXE／manifest及包证据将在装包后补齐，未构建或仅文档变化不改真实运行SHA。

回退源码固定检查点另建工作树，回退模块候选运行使用已验收 `_02` 整目录。尚未用户验收、干净Windows、生产账号、全原版报告等价；不合并、不客户发布、不清理、无其他工作树覆盖。下一步保存独立源码／标签／Draft PR，装包逐件校验和健康／实际入口验证，再向用户交付独立START。

## 独立完整候选已交接

实际候选源码 `444d5378b3b4b48eb37972da854c79d3ee848255`／上述源码标签；预定交接标签 `checkpoint/20261012-monthly-payroll-package-handoff`。此前pending只记录源码阶段，现由本条交接更新承接，不改统一验收结论。[Draft PR113](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/113)仍待用户验收／评审／获授权整合。

独立入口 `C:/Users/10255/Documents/财税分析工具验收/逐月测算_蓝白同屏_20261012_01/START.cmd`；manifest `086688d6be6bc1e8549738f9c03ab13630b0433af72f4403b4aac7323c0cf3cb`，EXE `b71a1fa5caa88e8660f0c639ac2f98b5e5422fd1663afb537d6db95a275053b3`。5521运行及START条目、4辅助文件共5525逐件长度／哈希通过，继承统一库／workers／Qt／PDFium／PPT及两份工资配置；原5521条和2辅助基线已重核，原manifest／EXE保持原哈希。初次装包遗漏独立auxiliaryFiles两项，交付前补齐并修正本模块打包脚本；既有目录未覆盖。

包内健康退出0、实际安装验证退出0（149文库／1506合同、原PPT运行环境、匿名分析与两类HTML／PPTX四导出）；START实际启动新目录主窗并正常关闭。入口首脚本的launcher等待和路径分隔符比较修正为归一化路径核对，不是应用故障。原生本页操作验证来自同源码MainWindow测试程序，尚未自动操作候选EXE中的本页或取得用户验收；未额外截第三轮图。包证据见[evidence JSON](evidence/monthly-payroll-package.json)，本轮最终[source日志](logs/monthly-payroll-full-final.log)及[主窗日志](logs/monthly-payroll-native.log)可复核。源码提交后仅打包脚本辅助条目处理和文档／证据补齐，应用／规则／解析／构建配置无差异，真实Runtime SHA不改。

试用时打开上述START → 智能算税 → 工资个税规划 → 逐月测算，先导入根目录monthly-input.xlsx，三名匿名员工各填10000发放工资，应各税60、到手8940，总税180；再核对个人真实匿名原始导出表。超过一屏分页，导出全员，清列／清空／改参旧结果失效。root README.txt为本候选说明；继承的原试用说明仅保留基线现场。下一步记录用户具体试用结论和必要匿名表头，不自动将所有扣缴端格式或其他环境登记通过。
