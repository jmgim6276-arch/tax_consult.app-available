# 财税体检导入兼容修复

任务 [Issue98](https://github.com/jmgim6276-arch/caishui-suiyue/issues/98)，父任务 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 [PR148](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/148) 固定557b82c865912b23e65a427836936c885bec2cf6。用户确认原临时报告_02验收通过，授权修复另两份无法正确导入的财报并向协调Agent汇报；不增加合并、发布或清理授权。

## 已确认的失败

- 文本PDF两页可读，竖排“行／次”没有合为表头列，行号拼入科目，资产负债表汇总分组为0，误报未选择资产负债表。仅在私有回放中合并表头即可恢复8个汇总分组并配对。
- XLSX两表可读，同单元格的公司、日期、单位没有拆解，日期丢失。仅提取日期可通过现有配对，但权益仍遗漏；对确有金额的权益合计与负债权益总计别名规范后，恢复两条非零权益明细，汇总与来源一致。原件两期会计恒等式成立。
- 原件、公司名、金额、截图、逐格JSON仅在旧工作区ignored build/import-diagnosis-private-20261023，不入库或GitHub。合成测试只复现版式及数值边界，不复制客户内容。

## 基线接入阶段

新独立工作区paseo/financial-import-20261023，分支codex/financial-import-20261023。起点557b82c，按协调ACK接入固定2030657e91e297396b04c0c3f53bd312278d2128，两个父提交保留。唯一冲突docs/current-version.md保留统一入口及现役完整包身份；旧报告版本原文另存[模块历史](report-module-version-history-20261023.md)。没有业务源码冲突，不引入其他模块私有修复。

基线接入检查点checkpoint/20261023-report-import-baseline。运行临时包保持6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d；统一完整包保持33b6de3。临时包与完整包都保留，不以本阶段流程文档提交冒充新运行源码。新草稿PR暂叠向codex/report-review-20261021，依赖PR148，后续整合由协调者另核。

本轮实际工作树文档门禁133链接/10锚点零错误，11项流程测试全过/0跳过，均exit0。旧工作区缺固定tag/脚本，发现0测试的结果保留为未采用，不记通过；协调参考区已另实跑131链接/10锚点、11P/0跳过，均exit0。

## 修复边界与验收

允许parsecwtj.cpp的元数据、期间、汇总别名与诊断块，app/pdfiumfinancialworkbookreader.cpp的多行表头，以及对应模块测试/文档。保持reader/worker公共接口、金额单位与精度、税务规则、UI和主构建清单。共享reader需覆盖注销消费者，Issue96私有映射不自动带入。

先锁定匿名红测，覆盖年度/月度/季度、元/万元、列/行调序、负数/真实零值、缺表、缺失/冲突日期、竖排表头及复合字段。有效完整报告期间不得被报送日期覆盖；汇总别名需有金额和位置依据，不能将权益合计混为负债权益总计。实际两原件及已验收输入做解析模型与HTML/PPT分别验证。后续候选用新目录，旧包与证据不覆盖。

执行会话01a15c67-2155-7281-88ca-6fb203b2dccf；协调01a157d5-3dae-77d0-a7fa-9a2c58db1c86，均已实证核对。开工回执与ACK在Issue13/98，未执行的验证与后续工作不记为完成。
