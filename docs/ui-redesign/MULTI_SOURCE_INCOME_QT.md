# 多地领收入 Qt 模块

关联 [Issue #58](https://github.com/jmgim6276-arch/caishui-suiyue/issues/58)。
固定起点 `checkpoint/20261011-knowledge-closeout` /
`7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，分支 terrible-dugong，
目标 codex/integrated-financial-payroll-20261010；PR103 OPEN/Draft 未合入依赖保留。

## 当前完成核验：获准追加的一轮画面（2026-10-12）

用户明确回复“允许追加1轮”；按单次批量核验1248×828/1360×860的空态、
完整结果、当地2540元选项、自定义3200元，共八图及最低工资/社保/专项三弹窗。
11图逐一查看：未选圆圈蓝色描边清晰，选中蓝色填充；自定义紧邻金额和单位，
当地金额与编辑入口紧邻；结果无原标题/完整报告链接，全文及底部同屏、无滚动。
原两轮+本次获准一轮合计3/3，未继续自动捕获或源码视觉微调。所有图带哈希
登记在JSON，入口主题与main.cpp的Fusion/字体/qss一致。它是本轮画面核对，
不声称像素等价或用户验收；缺正文资料仍禁用，干净Windows等限制保持。

同一最新测试执行23 Pass/0 Fail/0 Skip，日志visual-round3-choices.log。
交接检查点checkpoint/20261012-multi-source-income-choices-visual；源码/实际Runtime仍b9d9ab5b69850990b01a28fd7775018d668c8018，
_03清单19a7dafa1a49eb7531f47f4c4c5fbcb469ecdad7c86af3e86536a48889dc9de8、
EXE ecfc2947c64ce4aa79de80e2069d8d5aba7b2cf6df4e1297d2a5c8093decdb8b保持。
下文“尚无答复”是获准前阶段记录，本节覆盖该等待状态；文档提交不重新构建
或改变候选Runtime。Git HTTPS多次重置后，使用gh REST上传相同blob/tree/
commit/tag对象，逐对象完整SHA断言一致，branch仅force:false快进，无改写历史。
最终head/peeled tag/checks仍逐一核对，实际回执在Issue58/PR109。

## 上一补充修订：清晰单选与紧邻金额（2026-10-12 185216反馈）

用户185216／185341／185510反馈：未选模式看不出可以选择，自定义标签与
金额框相隔过远，并重申移除结果标题和完整报告入口。实际进程20836仍来自
旧模块_01；_02磁盘EXE哈希与已提交去标题版本一致。本轮保留原窗口、输入
和两个旧候选，不覆盖其目录。标题／链接隐藏的既有修订继续保留。

修改只在本页私有panel和专属测试：局部单选indicator为16px蓝色描边，
未选白底空心、已选蓝色填充，不借用全局未选绘制；三个单选控件不扩张，
自定义标签与110px金额框相隔6px，剩余空间留在整组之后。当地选项显示
已确认第一档金额（元），紧邻编辑按钮重开地区表；取消仍保留原模式／
自定义草稿。自定义金额框仅在自定义模式显示草稿，其他模式保持空白禁用，
避免把当地标准误认为自定义金额。最低工资快照、公式及六项尾部对齐保持。

失败复现：controls-red-test.log记录1248主窗自定义单选宽165px、实际hint58px；
控件内107px空白导致标题远离输入。修订后controls-focused-final.log为4/0/0，
实际宽／hint60px，1248和1360紧邻间距6px，并实际点击编辑入口确认／取消。
首次增量链接仍带旧workspace对象；qmake依赖清单此前未包含新私有header，
已刷新全部受影响目标的生成依赖后重编译，旧失败日志保留，不修改构建源码。
新增测试曾因把activeModalWidget当QDialog而编译失败，修正为关闭窗口后通过。

当前专属22 Pass/0 Fail/1按需捕获Skip，18组原计算全文SHA及实际主窗全文
一致；结果无额外标题、报告入口隐藏，1248/1360结果282高、正文14px、
文档212高，结果／表单／整页零滚动。既有定向39/0/0；第一次启动错cwd且
未设真实worker导致37/1/1，正确目录与实际worker、关闭捕获后复测通过。
9静态检查与局部layout detector exit0，business_engine Release -O2构建exit0，
无全局-ffloat-store，注销报告单文件规则保留；不把静态检查当运行验证。

起点e8e218bdeae994bf96bf308abbb8873c4456ac58，固定祖先仍7edebb；
源码／实际Runtime b9d9ab5b69850990b01a28fd7775018d668c8018 / checkpoint/20261012-multi-source-income-choices；
交接检查点checkpoint/20261012-multi-source-income-choices-package，继续PR109及原目标／PR103未合入依赖。
当前独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_03/START.cmd`。
manifest SHA256 `19a7dafa1a49eb7531f47f4c4c5fbcb469ecdad7c86af3e86536a48889dc9de8`；
EXE SHA256 `ecfc2947c64ce4aa79de80e2069d8d5aba7b2cf6df4e1297d2a5c8093decdb8b`。5521运行+3辅助逐件哈希、5520原运行项
不变，最终无未列文件；健康/install exit0，149文章/1506合同，四报告生成，
两PPTX40/107页ZIP/XML有效。复制旧日志及生成日志保留在独立证据目录，
不纳入候选或源码，未删除原包日志。前模块_01/_02及统一验收_02保留；
统一manifest/EXE最后再次核对仍与固定值一致，文档交接不改变候选Runtime SHA。
最终branch／PR head／两peeled标签和新head checks须推送后核对；实际回执
在Issue58及PR109，不继承前head的成功。下一步从_03试用三个模式和完整结果，
获授权组合整合仍由slick-emu协调；不合并、客户发行、清理或覆盖旧包。

历史两轮视觉仍2/2；本次已请求追加一轮批量核验，尚无答复，不额外捕获。
当前圆圈描边／紧邻几何已在源代码及实际Qt控件结构核对，实际新画面和用户
验收仍未核定；历史图片不作为本次新画面证据。干净Windows、生产账号和
全报告等价继续未验。一条缺正文资料仍禁用，不替换成无关内容。
以下两阶段版本与图片为历史，最新续做先读本节和current-version模块末节。

## 上一补充修订：隐藏标题与报告链接（2026-10-12）

用户提供181311截图后明确：结果预览去掉“原版计算过程与说明”标题，
本页不展示“打开完整报告”链接。仅移除精确匹配的开头h3；18组引擎
完整SHA256保持，纯文本期望仅扣除该标题及其分隔换行，计算正文／
数字／顺序全部一致。保存的原HTML仍包含原标题，其他场景入口按原规则恢复。

修订起点2117c7cad1620c45b2123bcb18840ebd0c477ce8，仍源于固定7edebb，
继续PR109；源码检查点checkpoint/20261012-multi-source-income-trim。
最新专属20 Pass/0 Fail/1按需捕获Skip，既有定向39/0/0，9静态检查exit0，
business_engine Release -O2实际make exit0。空态、完成、清空和返回均无
报告入口；salary/bonus/boss/raise入口恢复也验证。1248/1360结果均282高，
正文14px、文档高212，表单／结果／整页maximum=0，底部资料完整可见。
日志trim-test.log、affected-regression-trim.log和build-trim.*.log保留。

当前独立试用入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_02/START.cmd`。
实际Runtime `8daa8ab0d3b619208fc1aaba32373d6a9d66e126` / checkpoint/20261012-multi-source-income-trim；
交接检查点 `checkpoint/20261012-multi-source-income-trim-package`，继续PR109 OPEN/Draft及原目标／依赖。
manifest `ff66ec40707d2e144e59bbd4986d3cf58cd5a92e95b85910974a7f45c52458ec`；EXE `af8cd94ece383625a88e11e5b70e4a149874f451129bf2f1505a8cdc217d992e`。
健康/install exit0，5521运行+3辅助逐件核对，5520原运行项不变；149文章／
1506合同和四报告生成，PPTX40/107页ZIP/XML有效。完整验证本机候选，
不构成全报告原版等价或客户Windows验收。前候选_01、其已记录Runtime／
hash和统一已验收_02均保留；下文_01属于历史，不是最新模块入口。
首次推送连接重置，恢复后另核对远端head/tag/checks，不以本地提交代替远端。
此前两轮原生截图是旧版本历史，
本轮未追加自动捕获，不声称新修订视觉验收。用户截图SHA256：
e6bf6ba7f1148978179c6db4704564ab396526631fc4cfef9451d3d64a9d18b8。

## 实现与范围

原先本页使用下拉工资模式、问号帮助和通用逐字结果。现在三种下限
同排互斥，六项输入尾部对齐；社保／专项使用年薪同一 Qt 弹窗，分别
回填固定月个人金额与 monthlySpecialCents。最低工资使用用户32行快照，
双击任何列取第一档。结果直接展示原版全文，蓝色层级只改变预览；
原算法、文字／数值／顺序和公共 HTML 导出保持。按实际表单视口扣除
输入、按钮、资料与报告入口的空间，再调整结果高度和字号，避免裁切。

[slick-emu 已确认精确共享范围](https://github.com/jmgim6276-arch/caishui-suiyue/issues/58#issuecomment-6120615592)。
已在本工作树接入，不再等待重复确认。修改范围仅私有 panel、专属
test/pro、模块说明／JSON／surface，workspace 本场景装配／生命周期／
结果几何，mainwindow 本页八篇侧栏映射及 current-version 模块末尾。
未修改共享构建／资源／全局样式、公共算法或其他模块分支。

结果滚动策略在进入本页前保存，只在退出旧本页时恢复；样式／高度
沿用宿主原复位，清理本页文档属性。元万元同步自定义草稿；确认／取消、
切页销毁、改参失效、过期回调及开始／完成时权限与规则新鲜度均有守卫。
私有配置与年薪隔离。缺正文的一条资料禁用并说明，其他入口使用既有授权。

## 实际验证

| 检查 | 本轮实际结果 | 证据 |
| --- | --- | --- |
| 专属 Qt5.9/GCC5.3 i686 Release | 21 Pass / 0 Fail / 0 Skip | build/multi-source-income-test/visual-round2.log |
| 原版全文 | 18组完整SHA256和纯文本；实际1248主窗口18组全文一致、无重叠、内外滚动0 | 专属测试 |
| 主窗口同屏 | 1248×828及1360×860，表单／结果／整页maximum=0，末段、每个底部入口完整可见 | mainWindowFullTextAndVisibility |
| 跨场景 | salary/annual/bonus/boss/raise/batch切换返回；草稿／私有配置／单位／退出恢复 | 专属测试 |
| 既有定向回归 | 39 Pass / 0 Fail / 0 Skip；414 optimizer、88 payroll及其他原版oracle | build/smart-tax-regression/affected-regression-final.log |
| 静态检查 | 9项exit0，独立于编译和运行 | build/module-multi-source-task0-20261011/static-checks.log |
| business_engine | qmake和make exit0，Release -O2，无全局float-store，既有注销单文件规则保留 | build/business-engine/build-final.*.log / Makefile.Release |
| 原生画面 | 两轮批量；第二轮已加载与main.cpp相同Fusion／字体／qss，正文及三弹窗已核对 | build/multi-source-income-test/visual-round2 |

1248主窗表单视口955×586，结果955×267；1360主窗视口1067×617，
结果1067×282。700000样例两处14px、文档高245，全文和尾段均可见。
独立650×220紧凑组件使用11px，正文不截断；组件证据不代替主窗证据。

失败和限制保留：首次真实接入18 Pass/1 Fail/1截图Skip发现自定义下限
未换算，已修复并复测；正式样式下再次18/1/1发现11px表单溢出，改用
真实视口和完整保留区后通过。第一轮画面发现单位缺省主题、正文行距
重叠及1360空态标错；第二轮分别匹配正式入口、去除Qt误解的无单位
line-height、计算前清空结果。相关失败日志／原图均原地保留。
最初私有14项与草稿西藏档位修正是历史，不冒充最终主窗口结果。
原生单选沿用现有全局绘制，未选轮廓较淡，留客户试用确认；不改全局样式。
视觉预算2/2，未声称像素等价、用户验收、干净Windows／生产账号或全报告等价。
既有39项是按受影响范围选择，不宣称完整旧视觉／uiLifecycle旧坐标套件全跑。
未削弱既有测试或修改其期望；新页面由专属新合同覆盖。

## 参考来源


三张用户截图保留在本机，不改写或把示例金额当成计算答案：

| 文件 | SHA256 |
| --- | --- |
| 屏幕截图 2026-10-12 114321.png | `66fdf298ba39df106d60fde2da677bd104ee7332cb6b4b7649ac7e8eff09b90e` |
| 屏幕截图 2026-10-12 115535.png | `b7dcfddde3b0f7f7c47ad28ec8c12e0fe904be31236866e529ab10ed656bcb7c` |
| 屏幕截图 2026-10-12 115542.png | `b31d3259a4e10ba75d09878c2258412542625b3bd0363690f8fd3ae8e4216b49` |
| 屏幕截图 2026-10-12 140222.png | `a9e62e2d0f40b309c60c603b9e8dda0b8ff03da3bf7b37c39c0bd1e92de03c48` |
| 屏幕截图 2026-10-12 140232.png | `d2994de2451c7abc883c3835bc01d85df145178ab693e01545e7b980c9b1574f` |

原源码 `qgzchmultidlg.cpp` 的当地工资模式打开 QZDGZDlg，并读取
`/sbgjj/zdgz_value`，不由“市区／县城镇／其他”自动提供最低工资。
当前迁移场景的 2500 是字段默认参数，不能解释成经核定的当地政策值。

最低工资数据按用户两张截图逐格抄录，属于原版界面快照，不宣称为
最新法规或已核定生效金额。双击任意列均选择该行**第一档**，其他
档位只展示；空白档保持空白。弹窗表格允许滚动，不改变主页面和结果
均不滚动的验收目标。关闭或取消不提交预览中的地区，重开保留此前
已确认地区。该地区与计税所在地区（市区／县城镇／其他）是不同参数。

| 地区 | 第一档 | 第二档 | 第三档 | 第四档 |
| --- | ---: | ---: | ---: | ---: |
| 北京 | 2540 | | | |
| 天津 | 2510 | | | |
| 河北 | 2200 | 2000 | 1800 | |
| 山西 | 2150 | 2050 | 1950 | |
| 内蒙古 | 2270 | 2200 | 2140 | |
| 辽宁 | 2100 | 1900 | 1700 | |
| 吉林 | 2120 | 1920 | 1780 | |
| 黑龙江 | 2080 | 1850 | 1750 | |
| 上海 | 2740 | | | |
| 江苏 | 2490 | 2260 | 2010 | |
| 浙江 | 2490 | 2260 | 2010 | |
| 安徽 | 2320 | 2170 | 2100 | 2000 |
| 福建 | 2265 | 2195 | 2045 | 1895 |
| 江西 | 2000 | 1870 | 1740 | |
| 山东 | 2400 | 2210 | 2020 | |
| 河南 | 2100 | 2000 | 1800 | |
| 湖北 | 2210 | 1950 | 1800 | |
| 湖南 | 2200 | 2000 | 1800 | |
| 广东 | 2500 | 2080 | 1850 | 1750 |
| 深圳 | 2520 | | | |
| 广西 | 2200 | 2040 | 1870 | |
| 海南 | 2010 | 1850 | | |
| 重庆 | 2330 | 2200 | | |
| 四川 | 2330 | 2200 | | |
| 贵州 | 2130 | 1980 | 1890 | |
| 云南 | 2170 | 2020 | 1870 | |
| 西藏 | 2100 | | | |
| 陕西 | 2160 | 2050 | 1950 | |
| 甘肃 | 2020 | 1960 | 1910 | 1850 |
| 青海 | 2080 | | | |
| 宁夏 | 2335 | 2080 | | |
| 新疆 | 2070 | 1890 | 1750 | |

已在统一包目录找到劳务计税、工资与劳务区别／比较、工资计税、奖金
计税、劳务证据、手机开票、劳务／劳动关系共八篇真实文章及劳务合同。
“一家公司能同时领工资+劳务报酬吗？”未找到明确对应的目录正文，
不得用另一篇文章替代或自行编写税法解读。

## 验证与续做

专属target：在独立build/multi-source-income-test，用Qt5.9 qmake指向
tests/multi-source-income-test.pro，CONFIG+=release CONFIG-=debug；MinGW5.3
mingw32-make -j2。SYY_LIBRARY_PATH指向完整包program/library；测试自动定位
两份规则数据。仅按需设置SYY_MULTI_SOURCE_CAPTURE触发批量捕获，追加
视觉轮次需先遵守技能预算。当前已用2/2，不自动新增轮次。

[PR109](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/109) 为 OPEN/Draft，目标及PR103未合入依赖不变。
源码／实际运行提交 `eea874c56167ea1acca497200fb2b05592b952ca` /
checkpoint/20261012-multi-source-income-ui；交接文档检查点 `checkpoint/20261012-multi-source-income-package-handoff`。
本文与JSON的后续文档提交不改变EXE的Runtime SHA。

独立内部试用入口：
`C:/Users/10255/.paseo/worktrees/1j4cssp1/terrible-dugong/build/multi-source-income-preview-20261012_01/START.cmd`。
manifest SHA256 `8d518fc404aacc94b9e577bd80df836f573a20cf0ede801e6df210bcaa96697e`；
EXE SHA256 `730d20b053f28bae9e4312685822cb466dcb39f3d372d4d30b0afc4b2587f9df`。
逐件核对5521项运行文件和3项辅助文件；5520项原运行依赖保持哈希，
全部库、workers、PDFium、PPT模板／Python及两份工资规则保留。

实际包内 --update-health-check 0.2.0.914 和 --verify-install 均exit0。
安装验证使用包内匿名样例，确认149文章／1506合同，实际生成两HTML、
两PPTX；PPTX分别40／107页，ZIP校验和所有XML／rels解析通过。
它证明本机生成和包结构，不证明全部报告原版等价、客户Windows安装器
或生产账号验收。完整证据位于模块JSON及build/module-multi-source-task0-20261011。
清单首次检查发现复制的旧日志和新运行日志两份未列项；已在本工作树
candidate-unlisted-logs保留，未删除或修改已验收包；复核交付目录无额外文件。
不把这些日志加入源码、公共Issue或客户材料。

源码阶段已提交、推送、建PR；本轮文档只追加候选身份与实际证据。
最终交接标签及PR head须在推送后核对，实际Source checks见PR／Issue，
不继承起点或源码第一提交的成功状态。下一步用户在指定入口试用本页
并记录验收，后续组合整合由slick-emu按获授权精确diff执行。

统一验收入口仍为_02/START.cmd，Runtime a69e2da8b21be0b051d036f2d3283ab1a45d2dbc。
源码回退在固定7edebb标签另建工作树，运行回退用_02整目录。无合并、
客户发行、清理、旧包或其他工作树覆盖。本模块用户验收仍待做。
