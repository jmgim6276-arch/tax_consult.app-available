# 财税体检导入兼容修复

任务 [Issue98](https://github.com/jmgim6276-arch/caishui-suiyue/issues/98)，父任务 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 [PR148](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/148) 固定557b82c865912b23e65a427836936c885bec2cf6。用户确认原临时报告_02验收通过，授权修复另两份无法正确导入的财报并向协调Agent汇报；不增加合并、发布或清理授权。

## 已确认的失败

- 文本PDF两页可读，竖排“行／次”没有合为表头列，行号拼入科目，资产负债表汇总分组为0，误报未选择资产负债表。仅在私有回放中合并表头即可恢复8个汇总分组并配对。
- XLSX两表可读，同单元格的公司、日期、单位没有拆解，日期丢失。仅提取日期可通过现有配对，但权益仍遗漏；对确有金额的权益合计与负债权益总计别名规范后，可恢复合计，但尚不能证明明细完整；本轮进一步逐项核对发现无权益分区标题时首条实收资本仍被丢弃，已用下述红测及修复更正。原件两期会计恒等式成立。
- 原件、公司名、金额、截图、逐格JSON仅在旧工作区ignored build/import-diagnosis-private-20261023，不入库或GitHub。合成测试只复现版式及数值边界，不复制客户内容。

## 基线接入阶段

新独立工作区paseo/financial-import-20261023，分支codex/financial-import-20261023。起点557b82c，按协调ACK接入固定2030657e91e297396b04c0c3f53bd312278d2128，两个父提交保留。唯一冲突docs/current-version.md保留统一入口及现役完整包身份；旧报告版本原文另存[模块历史](report-module-version-history-20261023.md)。没有业务源码冲突，不引入其他模块私有修复。

基线接入检查点checkpoint/20261023-report-import-baseline。运行临时包保持6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d；统一完整包保持33b6de3。临时包与完整包都保留，不以本阶段流程文档提交冒充新运行源码。新草稿PR暂叠向codex/report-review-20261021，依赖PR148，后续整合由协调者另核。

本轮实际工作树文档门禁133链接/10锚点零错误，11项流程测试全过/0跳过，均exit0。旧工作区缺固定tag/脚本，发现0测试的结果保留为未采用，不记通过；协调参考区已另实跑131链接/10锚点、11P/0跳过，均exit0。

## 修复边界与验收

允许parsecwtj.cpp的元数据、期间、汇总别名与诊断块，app/pdfiumfinancialworkbookreader.cpp的多行表头，以及对应模块测试/文档。保持reader/worker公共接口、金额单位与精度、税务规则、UI和主构建清单。共享reader需覆盖注销消费者，Issue96私有映射不自动带入。

先锁定匿名红测，覆盖年度/月度/季度、元/万元、列/行调序、负数/真实零值、缺表、缺失/冲突日期、竖排表头及复合字段。有效完整报告期间不得被报送日期覆盖；汇总别名需有金额和位置依据，不能将权益合计混为负债权益总计。实际两原件及已验收输入做解析模型与HTML/PPT分别验证。后续候选用新目录，旧包与证据不覆盖。

执行会话01a15c67-2155-7281-88ca-6fb203b2dccf；协调01a157d5-3dae-77d0-a7fa-9a2c58db1c86，均已实证核对。开工回执与ACK在Issue13/98，未执行的验证与后续工作不记为完成。

## 2026-10-23 修复验证阶段

Draft [PR152](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/152)，源码检查点checkpoint/20261023-financial-import-fix，起点2656dea4fcf090845ec68c85c1b0d8d157f122b4，回退该基线或已验收临时_02完整目录。当前完整产品运行身份33b6de3不变，尚未整合或发布。

实际修复：PDF已识别财务表头附近按同物理列与字体高度合并精确“行／次”，保留既有数值归列；公司/日期/单位分别读取，日期不使用系统时间补齐，金额单位中的“精确至分”不视为期间；有效明确期间优先保留。权益别名仅在负债合计之后、有实际权益明细、两金额栏存在时归一化，权益总计还需先出现权益合计。省略权益标题的表以负债合计及精确权益合计界定分组，保留第一条明细。识别到表但解析失败时直接定位工作表及解析错误，避免冒称“未选择”。公共reader/worker接口、税务公式和UI未改变。

tests/pdf-financial-layout-test.cpp先红后绿：纵向表头exit2、复合元数据exit2、无权益标题漏实收资本exit1、相似负债行误归权益exit1。当前14种模式全过：年度/季度/月度、元/万元、列/行调序、负数与真实零、缺表、缺失/无效/冲突日期、复合头部、别名、有/无权益标题、首明细正/负/零和含零金额分区标题、非权益相似行。每一通过均检查关键逐项金额，非仅统计项目数量。

真实本地PDF/XLSX与原已验收季度PDF都经实际worker、BusinessWorkbookReader和ParseSelectFiles，无诊断RAM变换，三者均完整一期/8个分组。逐来源金额与模型对账：资产负债30/61/30个金额单元格、已建模利润14/21/12个金额单元格（含非零行的零对期值，按既有元金额到分的精度）；权益明细3/3/1条。两份新增材料属于不同公司，不跨文件比较金额。公司元数据无日期/单位串入。新增PDF另2个税种分项金额单元格保留于worksheet；原LRB没有独立字段，税金及附加总额匹配，本轮不扩公共模型和税务规则，不能声称所有源字段均成为独立报告分析。

真实单功能UI三输入均完成校验、分析和四种导出，共12个实际HTML/PPTX，内部流程exit0。按输入/类型/格式分别记录，不以PPTX为ZIP格式检查替代Office视觉验收。私有逐项JSON、截图、报告保留在ignored build/import-verification-private及build/import-stage-private，不提交原件、公司名和金额。

共享reader消费回归采用独立detached测试工作区：Issue96固定f2c70511f00598dd94f858e0026cefec7a43ddf3，仅覆盖本轮app/pdfiumfinancialworkbookreader.cpp；未拉其未提交代码或并入本分支。qmake ../../tests/closure-balance-test.pro CONFIG+=release、mingw32-make -j4、release/closure-balance-test.exe，Qt5.9/MinGW5.3，windows平台和既有完整PDF/Calamine workers，未设置SYY_CLOSURE_PRIVATE_*。11 passed/0 failed/0 skipped，包括宽表、header右沿/金额中心相邻列、真实worker和扫描PDF拒绝。此为隔离组合消费测试，不代表96已整合。

本轮还通过pdf-segment-parts实际worker测试（定位parts/旧V1文本与边界保留）、三项静态回归input-pipeline/business-adapter/report-period。运行包候选及最终源码/清单身份将在下一交付检查点登记；旧_02保留。远端检查点暂为同名分支，本地为annotated tag；无远端tag接口时如实保留差异，不冒称tag已同步。

## 桌面交付检查点

交付检查点checkpoint/20261023-financial-import-desktop-verified，源码与运行固定81eccc3a365740483eb41a32d7589d6efb2becd3；本检查点后续仅补交付文档/计数证据，不冒称文档head已编入EXE。内部新包`Desktop/财税报告临时测试_20261023_01`，桌面“财税报告测试”快捷方式已更新并读回目标；旧_02和原件均保留。包入口为开始报告测试.cmd，报告输出/复核样例中已放入新增PDF、新增Excel、原季度PDF的12份复核报告和配套资源，逐导出SHA256一致；原件未复制到包内。

固定清单SHA256 f2cc0317b47ea3af13143c0185b1456a4efc91f36ec0a63f60e8d895d42ede58，EXE b651be35ba068dac0adcd081b275d4483ebfbee51ecb24c9c5ecb63d91208cf9，PDF worker仍369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。清单声明2560项，运行前全部尺寸/哈希匹配，三输入实际包UI均exit0，各4种导出后复查2560项仍全部匹配；新增的私有报告输出不属于不可变依赖清单。临时包使用清单实际声明的caishui-report-test.exe，执行独立逐文件校验；未把仅适配完整caishui-ui-shell.exe的verify-runtime-package.py冒充本包通过。

导出检查包括实际文件名称/类型/章节、HTML负债与权益内容、恢复的实收资本、活动PPT内容、CRC与全部XML；原模板可按数据展示权益总额或资本及留存收益分项，已分别核对其实际显示金额，未强迫全部模板重复显示合计。三个输入HTML表数为6/7/6，分项由源数据决定；不以不同数据的表数差异推定随机遗漏。原季度PDF固定私有预期再验53资产负债行+32利润行、170金额单元格；零收入的HTML费用表和活动PPT费用页也通过。相关报告仍待用户及Office视觉验收。

[脱敏证据](evidence/report-import-20261023/verification.json)只含身份/计数，不含客户原件、金额或报表内容。源码81eccc3远端3个regression-checks均failure；最新job步骤为空、日志404 BlobNotFound，annotation接口被连接器拒绝，具体原因未知，不报CI通过。原生Git仅推本轮tag尝试exit1，schannel SSL/TLS握手失败；保留本地annotated tag和远端同名checkpoint分支，后者不是tag，交协调者另行核同步。未改全局TLS/认证设置。

后续先核PR152远端head与本交付检查点、运行仍81eccc3、完整产品仍33b6de3；由协调者确认依赖PR148和96共享消费的整合路线。用户验收新包、完整产品整合、干净Windows、Office像素级布局、其他全部财报模板和独立历史报告严格等价均不在本轮已验结论中。回退使用旧桌面_02整个目录；源码回退另开工作区到2656dea或557b82c，不删除现场。

交接文档门禁再次执行：134链接/10锚点/0错误，流程测试11通过/0跳过，均exit0。

## 用户验收（2026-10-23）

用户在本交付会话回复原文：“ok，验收通过”。按紧邻的交付内容，登记为本轮PDF/XLSX导入修复及Desktop/财税报告临时测试_20261023_01单功能包验收通过；不额外推断用户逐项执行了全部测试或指定Office/Windows环境。本条更新覆盖此前“新包待用户验收”的阶段快照，不重写历史测试结果。

验收文档检查点checkpoint/20261023-financial-import-user-accepted，base/文档回退825855aaea04efecbe0ace4679a65dfb066ab8c0；运行源码仍81eccc3a365740483eb41a32d7589d6efb2becd3。登记前实核实际包manifest/source/EXE与原固定身份一致；本阶段只改文档/验收状态，无重编、启动GUI或重复生成报告。旧包与统一完整产品仍保留。既有运行与金额证据继续归属于81eccc3及原交付检查点，非本次新跑。

验收登记后协调者更正Issue96证据：早期探针不代表当前源码，当前Qt红测证实空金额误取竖排行号，已重新启用固定81eccc3的reader相关差异条件移植，补真实worker/竖排行号/空金额与补偿回归，不取parsecwtj。依据[协调更正](https://github.com/jmgim6276-arch/caishui-suiyue/issues/96#issuecomment-6359757017)，未来整合需按81eccc3固定来源去重。此前对f2c7051的隔离组合消费回归仍仅为历史组合验证，不代表其最新源码已集成本轮改动。下一步协调者源码评审、核依赖PR148/PR152、远端tag与CI，再按另行授权整合。用户验收不视为合并、客户发布、部署或清理授权。CI既有失败/原因未知、远端tag未同步及两项税种仅worksheet的边界均保留。

本依赖更正文档检查点checkpoint/20261023-financial-import-acceptance-dependency，base/文档回退0ac54d2eb679eda13277b95c8b4e4659599ef2dc。仅修正过期协作状态，用户验收结论和运行身份均不变，无重编或重复业务验证。
