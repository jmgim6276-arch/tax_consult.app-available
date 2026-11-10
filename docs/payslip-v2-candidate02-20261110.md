# 工资条第二版候选02与修后五帧计划

当前结果见[五帧复判](payslip-v2-visual-verdict-20261110.md)：计划已获准并一次采完，新增5/工资累计18，原三项均resolved；以下提案为固定检查点b480时的历史。包与产品身份不变。

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)和[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。本阶段固定完整1110候选、私有验证工具及证据；不改变已固定的产品源码f186，不替换旧统一入口。五帧计划仍待协调批准，当前新增截图0，工资条累计13，票据历史36另记。

## 可恢复身份

产品源码 `f18697d2342fa2c6999ec6da59065a118f7c0f76` / `checkpoint/20261110-payslip-visual-fixes`；本工具/文档检查点 `checkpoint/20261110-payslip-candidate02`，base和源码回退f186。包为 `Caishui_20261110_payslip_v2_candidate_02`，版本0.4.3.1110，5793项，Qt5.9/MinGW5.3 i686 Release-O2，business_engine/account_client/account_local_rehearsal；没有临时版本覆盖或float-store。主程序、原生根启动器、生成头、recipe、说明及manifest均1110。

| 项目 | SHA256 |
| --- | --- |
| manifest | a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19 |
| 主EXE | b14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c |
| 根启动器 | f3dba33cd9089311cb3f0e40dd852fed5b49d1cd7c12a59b485534c56a6e4e70 |
| 精确recipe源码 | 65f851855105aa6c30e1b0c12ca7201a335b99a4e4ac4861988ba64fb84c9156 |
| 私有视觉helper | 65ae81ebde06701d184ae47f50d83f425bce2ed4ea118a472b8ce1d22246cc1f |
| 五帧计划 | 2caba062873ba9dd73b63577045b57f300fc6dca0078c1d7cc49a4ee4163756a |

原父包manifest446c30…的5570项中5567原字节保持，替换EXE/launcher/说明3项；从manifest7e1c3a…只加入221项program/payslip-deps，再加匿名工资表和recipe2项。目标创建前固定独立expected清单，复制后/封单前实核，实际运行前后同身份5793P。协调端另独立5793P。最终未声明文件0；旧统一5570、所选依赖221、旧candidate01的5793项再核原hash全部通过，没有重写清单。

归档[1110 recipe源码](../packaging/payslip-v2-candidate-1110.recipe.txt)是本机历史执行来源，非通用安装入口。7项守卫测试通过，其中原6项反例及正例覆盖inside/check；新1项固定1110源码SHA且验证与1109守卫AST相同。未声称prepare/stage/PE所有分支都经自动化测试。

## 实际运行和无图核验

外部证据根为 `paseo/artifacts/payslip-modern-assembly-20261109`。

- candidate-build-1110：全新构建主程序和原生根launcher退出0；529个tracked app输入及launcher输入执行前后固定；实际PE/生成头与源版本相符。
- candidate-package-1110：独立来源/复制/封单及pre/post-runtime5793P。独立expected SHA24b09bc98f4f485b95e16396c704c02649b04761919848f02916ddd16d956c25。
- candidate-runtime-1110：最小PATH仅Windows，实际根launcher health0、主程序1110 health0、错误1107版本拒绝21；包内Python3.8/i686 worker13P，两人匿名样例生成各自附件通过。account_client入口不支持verify-install，未运行或声称install通过；worker测试取固定源文件而非从EXE提取。
- candidate02-closeout：四组原hash清单复核及未声明文件检查通过。故意错误plan SHA在建凭证前拒绝；实际helper读表后故意宽1249而实际1248，保留AssertionError及post5793P，新增图0。这是两个定向失败场景，非穷尽测试。
- visual-helper-1110：复用实际1110生产164对象（仅排除main.o），保留生产qrc/QSS；私有入口、不限权UI授权及VisualMail mock不同，没有实际登录或SMTP。Qt5Test.dll仅外部helper环境使用，未加入候选。
- visual-preflight-1110-normal/small：1248×828与1024×650客户端，各六态×继承1/1.5，共24态无图通过。邮件编辑区990px月份130/标题376且同排，小窗口766px换行；完成提示及三个中文按钮元数据通过。字段、操作及任务末行经正常祖先滚动后完整可达，换tab保留同一私有模拟任务。
- visual-plan-1110/bound-preflight：绑定下述精确计划的五态再次无图通过，pre/post同f186/a964/b14身份5793P，未生成PNG。网络计数0只指私有mock边界，不是抓包结论。

继承1和1.5都被生产密度策略归一为有效DPR1；主窗口/预览Microsoft YaHei UI13px，消息框12px。小客户端不等于小屏幕或OS150%实测。以上不构成三个finding的修后像素验收。

## 待批准的五帧修复复验

精确计划位置 `paseo/artifacts/payslip-modern-assembly-20261109/visual-plan-1110/plan.json`，同字节[源码归档](../tests/fixtures/payslip-v2-visual-delta-1110.json)。[私有执行器](../tests/payslip-v2-visual-delta.py)只接受固定顺序、13张原图加5张、工资累计18/票据36，原七帧执行器不改。

| 顺序/状态 | 输出像素 | 字体px | 验证既有修复 |
| --- | --- | --- | --- |
| 1 loaded | 1248×828 | 13 | 同排月份/标题 |
| 2 task | 1248×828 | 13 | 已完成提示、同排布局、末行 |
| 3 preview | 700×570 | 13 | 关闭中文 |
| 4 confirmation | 337×228 | 12 | 展开详情中文 |
| 5 sender | 409×95 | 12 | 确定中文 |

全部继承1/有效DPR1，不追加1.5新图或OS150结论。计划绑定helper cpp/pro/EXE、167项构建输入、tracked产品输入、包manifest/EXE/launcher、匿名表、QSS/worker/密度策略、实际字体、外部testDLL、环境、recipe和原13图清洁索引。原13图尺寸/SHA均已核，原带finding的索引保留；不得覆盖或自动补拍。未批准前不得调用capture；任何helper启动尝试后finally同身份核包，错误与post错误分别留证。

获准后只一次采这五帧，逐图original检查，并回同一新上下文视觉reviewer做三项修复的verdict pass，不重开问题搜寻。其初次为通用角色、harness未注入shipped角色且提前看到一条索引finding，均已披露，不能称完全盲审或业务Spec。最后由新上下文documenter对照既有设计取证；普通扩展保留DESIGN与sidecar，不擅自修复既有漂移。

## 限制与下一步

源码f186的定向6P和全套34P为已执行历史（visual-fixes-*），不是本工具阶段重跑。f186云端Source checks42742863876 failure，job129587931536无steps/logs，原因未取得；本工具阶段精确云端另查。原Standards对f186无新确定项，不替代本工具审查或Spec。独立Spec自动安全审核拒绝，已停止，不重试/换人，作者测试和视觉不能代替。

普通AccountClient.Check仍会使本地工资表失效；未引入PR190保留输入。包指向本机18087，未启动后台，不是生产登录包、干净Windows或真实SMTP就绪结果。真实邮箱连接/认证/投递、部署及用户验收未完成；历史071三进程不能改称本候选结果。已获准的f6df/tree807face匿名实际Django+本地fakeSMTP联调尚未启动，另由owner固定端口18086、三人XLSX、真实AccountSessionFlow、计数及退出证据后执行，无新图。

旧统一入口仍Caishui_20261106_window_assets_01（f2f1714/5570），桌面入口未替换；整目录回退用该包，candidate01保留作历史。用户当前go on手动继续与goal usageLimited分开，未重建/恢复goal或称整体完成。无新增流程规则。下一步固定远端检查点/PR及当前状态，提交精确五帧计划给协调；随后完成受限视觉复验和匿名联调。
