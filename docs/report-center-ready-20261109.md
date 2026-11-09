# 报告中心就绪状态与上传体验实施

关联 [Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125)。用户已授权完整方案及边界实施。

## 验收范围

- 上传主按钮选多文件，箭头选文件夹/ZIP；正常操作蓝色，禁用含原因。
- 识别结束仅未解决事项自动弹出局部蓝色核对框；关闭保留选择，避免重复弹窗。
- 行业参数始终展开并标识默认值；股权默认选择/待填写，权限不足除外。不填默认比例，其他报告就绪时提供去填写/本次不含股权；不生成空分析报告。
- 可生成性独立于用户勾选；缺资料禁选解释，补传保留手工取消。财务/税务共用资料，全部保留的原Sheet仍在附件。
- 首次单Excel、单PDF、多Sheet、大表和补传提速；立即反馈已加入/正在核验，文件名不作为就绪结论。保持既定发票评分和全部Sheet身份检查。
- 企业切换股权重确认；不同期间确认；企业冲突定位；扫描/加密/损坏/公式缓存缺失明确恢复；1366×768、100%布局生成按钮完整可见。

## 基线与范围

独立树/分支report-center-ready-20261109，base236f4f779a3e44cbca48b99c57df8cc5023bd017，叠未合PR182及其依赖。仅报告中心局部源码/测试/文档，不改mainwindow、全局样式和业务公式。普通business_engine内部候选；旧完整包和统一外测不变，无合并/发布/清理。消息工具缺失，Issue持久交接不代表直接唤醒协调。

## 阶段1：行索引

先冻结原describe_workbook七类合成结果，再消除表头/企业读取的重复全表排序。保留列顺序、单元覆盖、日期显示、公式缓存缺失、30/31行边界、稀疏行、多Sheet身份及既定评分语义。包含年度/季度、元/万元和负值。

实际通过tests/report-classification-parity-test.py、report-center-batch-test.py（25）、report-batch-reader-test.py（21）。真实读取使用原候选02的Excel worker。私有证据C:/Users/22865/Documents/paseo/artifacts/report-center-ready-20261109/classification-benchmark.json：同一10002行60012单元七次分类中位226.79→25.37ms，结果相同；仅内存分类，不是整次上传提速。

默认python为Store占位，使用既有toolchains/Python311；缺openpyxl后隔离安装3.1.5在私有test-deps，未改产品依赖。特征测试初写括号错误修正后，在产品改动前通过。文档首次管道编码错误发现后以UTF8恢复。完整构建/运行/视觉/内部试用包尚未完成。下一步实现其余已授权范围，无新流程制度修改。
