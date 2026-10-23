# 企业注销导入与紧凑排版续做（Issue96）

任务：[Issue96](https://github.com/jmgim6276-arch/caishui-suiyue/issues/96)，继续[Draft PR153](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/153)。用户已认可自动回填流程，新增反馈为文本PDF的两位数错填、Excel整表拒绝，以及顶部文字裁切。

## 原因与修正

- PDF竖排“行／次”在通用reader中分成两行。模块映射的邻列补偿误把行号作为空期末金额。最小匿名5行4列矩阵在当前代码稳定重现：资本公积空白被填为行号49，exit1；现在同列相邻两行内的精确“行／次”配对标为行号列，禁止补偿使用。已有金额格、真实0和负值保持，空金额为0。
- Excel已经读到并映射18科目，失败源于原单项1,000万元上限及三位小数被拒绝。按协调ACK，仅注销18项金额复用既有Money上限10亿元，原6项可负数及其余非负约束不变；换算元后按分四舍五入并明示，先校验原始金额范围，避免舍入掩盖超限。正负半分的一次ULP修正只处理二进制表示误差。
- 顶部采用参考图文字顺序：“一键从【资产负债表】导入以下数据／企业类型／企业属性／所在地区”。保留完整下拉选项和原选项值，按最长文字留宽；分组边距12降为8、网格间距收紧，金额输入框能容纳最大金额。
- 自动识别、无确认、默认元、缺项0、失败或取消不覆盖旧输入、权限和版本防过期回填均保留。公式、原报告正文、全局样式、公共reader及worker未改。

早期QtCore小探针未从当前f2c7051邻列版本重建，其PDF PASS已撤回为当前判断依据，旧凭证原样保留。当前Qt原生实际代码路径红测和修后18项验证才是本轮依据。用户补充截图中的两位数与行号误填模式一致，截图只在本机。

Issue98固定81eccc3的reader已参考，但其依赖PR148的物理表头/parts实现；本轮未移植该文件，也没有引入parsecwtj或报告分支依赖。后续整合仍需重跑两种reader组合的邻列/宽表回归。

## 实测

Qt5.9 / MinGW5.3 i686，原生windows插件，Release。完整business_engine编译exit0，公式实现保持；非扫描PDF使用现有实际PDFium worker，Excel使用实际Calamine worker。

- 匿名导入13P/0F/0Skip：宽表、已对齐/邻列、真实0/合法空、歧义、单位、取消、权限/场景变化、扫描PDF拒绝、竖排行号、较大金额；正负半分及相邻值、万元、10亿元上下界、NaN/Infinity均覆盖。
- 原有注销UI8P/0F/0Skip：1248×828与1360×860实际窗口尺寸相等，横纵滚动范围为0，全部顶部标签及下拉选项文字宽度满足原生样式内容区，字段/按钮均在视口。
- 新PDF、新Excel、旧季度PDF分别独立18项参考：PDF原页私有渲染人工核对；Excel直接读取原XLSX XML的固定期末单元格并用Decimal按分舍入，不从应用结果生成预期。三输入均实际选文件无确认→18项UI字符串→引擎inputsInYuan→完整报告HTML匹配。导入后两个尺寸也无滚动，底部链接、所有者权益和状态均可见。状态是输入面板内的滚动区兄弟控件，按窗口边界验证；首次错误地把状态归入滚动视口的断言及失败记录保留。
- 选定算税/报告回归9P/0F/0Skip：54场景、3564原函数、8745原对话框、269股权/注销报告模板及图表程序指纹、边界、报告验证和历史整数截断。仅已执行范围，不宣称所有场景UI及全部报告格式严格等价。
- 9项静态检查exit0；布局范围Impeccable检测结果`[]`、exit0。未新增应用截图、UIA业务导航或重置历史2/2截图预算；本轮为原生字体/样式/几何证据，不冒称像素视觉验收。
- 开工文档门禁133链接/10锚点、流程11P/0Skip均exit0；交接另留新凭证。所有失败日志保留，未删用例/降断言/新增跳过。

命令从`build/closure-balance-test`执行，先qmake相应`tests/closure-balance-test.pro`、`company-closure-ui-test.pro`、`smart-tax-test.pro`，再`mingw32-make -s -j2`及原生exe；私有样本路径/参考通过本机环境变量传入。实际命令、退出码、stderr/stdout在本机`CaishuiDev/evidence/20261023/closure-revision`；客户原件、公司名、实际金额、参考JSON、截图不入库。公开小型证据位于[本轮凭证目录](evidence/closure-import-layout-20261023/verification.json)。

## 检查点与运行

共同起点/功能回退仍为2030657e91e297396b04c0c3f53bd312278d2128；续做起点/本轮源码回退为54918ecdce1a51dccb08df6b030e343e5383ecd3。本轮运行源码为5d451ee1549044a7598d35b9b02694e6b12cde39 / `checkpoint/20261023-closure-import-layout-source`，远端annotated tag已解引用核对。交接文档检查点`checkpoint/20261023-closure-import-layout-verified`只补凭证，app/tests与运行源码相同。

独立候选入口为`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_closure_import_layout_01/START_ABSOLUTE.cmd`，不覆盖之前任何包。manifest SHA256为`cf12adf1aab1d65590468f1fa1089f2163a061486faec80ff74bc0a97072485b`，EXE SHA256为`d742cb192ab21412b4a0090ceba82ee53b6622c8c1d222dc7e3e038b45b5f097`。同一固定源码/manifest/EXE在运行前后分别独立校验5564/5564，exit0。仅系统PATH健康exit0；实际START新进程31376/包装19176，窗口响应、完整标题、本包qwindows插件通过，正常退出0、自有进程释放，无强杀/截图/业务导航。START只验证启动；实际18项业务链路归属原生Qt测试。

首次后验沿用了健康检查的系统PATH，5564文件已验证，但校验器调用Git解析源码引用时因缺Git报invalid-or-unreadable-package；失败凭证保留，恢复校验器正常环境后以相同固定预期和新凭证通过，包及manifest未改。首次隐私审计将既有历史用例的常见整数金额判为新数据，已按旧版本出现次数检查无新增，未改旧用例或真实参考。

源码5d451ee的Source checks / regression-checks为completed/failure，jobs返回无步骤/日志，当前原因未取得；不冒称云端通过。最终文档head随PR远端另核。公开运行凭证与测试凭证同目录；本轮采用Issue95既有流程并实际执行开工/交接门禁，未增通用流程制度。

最新运行身份、PR远端head/tag和实际CI见[当前版本](current-version.md)。新候选用户验收、干净Windows、其他DPI、全部财报格式及严格原报告等价均不在已验范围。保留原统一02及前轮注销候选02，回退使用整个原目录；没有合并、部署、客户发布或清理。
