# 三模块源码整合（Issue99）

用户授权合并桌面文档列出的报告、进销项及注销三块。来源为PR151 f68f9d5、PR152 cc855d5（依赖PR148 557b82c）及PR153 784d93b；共同基线2030657e。独立整合分支保留全部父提交，只有current-version阶段记录文本冲突，双方历史均保留。

## 审阅与修复

Standards：唯一版本入口的旧源码/运行等同及旧协调地址已修正；金额上限两处定义是非阻断维护性判断，本轮不扩大重构。Spec：发现短期末表头的显式万元单位及25行后的单位可能丢失，以及导入期间撤权后重授权旧结果可能被接受；已统一表头识别与全表单位扫描，按读取启动时授权对象和Revision验证结果。

新增匿名回归覆盖12个支持的期末表头×早/晚行×元/万元、冲突/不支持单位及撤权重授权。保持公式、公共worker接口及其他场景不变。

## 实际组合验证

- Qt5.9/MinGW5.3 i686 business_engine Release -O2：独立整合目录qmake/make及修复后增量重编exit0。
- closure-balance-test：14P/0F/0Skip，使用组合reader及当前mapper、真实Calamine/PDF workers；含新增单位及授权回归。
- company-closure-ui-test：9P/0F/0Skip；equity-report-auto-open-test：6P/0F/0Skip。
- invoice-report-auto-open-test：11P/0F/0Skip。
- pdf-financial-layout-test --test：14模式通过。初次未传参数进入合成worker输出模式，该次不计测试通过；实际--test执行日志单列。
- smart-tax-test定向scenarioContracts/sourceOracle/boundaryAndValidation/reportSourceOracle/reportValidation：7P/0F/0Skip，含54场景、3564原函数及269报告模板/图表。
- 流程测试11P/0Skip；文档链接与静态管线最终结果在Issue99交付回执登记。

原始回归日志见[evidence目录](evidence/integration-three-modules-20261023/)。没有把URL捕获当作浏览器真实展示，没有重跑私有样本/Office视觉。

## 保留的失败与限制

额外旧smart-tax综合套件67P/14F/4Skip，未记全套通过。包含未配置资料/旧图资源、旧导航和旧页面断言。与本次注销布局相关的uiLifecycleAndCapture失败已在未整合的注销模块原测试EXE独立复现同一taxpayer断言；专属当前注销页面9项回归通过，旧通用断言未删除/降标准。其余综合套件失败保留日志，未全部逐项归因或修复，属于本轮验证限制。

初次原模块对照运行因DLL搜索路径缺失无法启动，补齐既有Qt/MinGW/包内依赖后得到上述真实对照失败。完整业务构建和约定受影响模块回归通过，不等于所有历史套件或全产品验收通过。

本轮没有生成新的三模块整合运行包，统一02仍保留原身份。未来封包必须采用整合源码并包含报告依赖的新PDF worker及对应资源，不仅替换EXE。云端CI失败单列；用户授权源码合并不视作客户发布、生产部署或清理授权。回退2030657e另开工作区，旧候选与所有现场保留。

最终门禁：默认9文档124链接/8锚点零错误，新增整合说明单独链接检查通过，流程11项通过。input-pipeline/business-adapter/report-period三个静态管线在既有PowerShell7中全部通过；最初系统PowerShell执行策略/UTF-8解释失败保留工具记录，未修改机器全局设置。
