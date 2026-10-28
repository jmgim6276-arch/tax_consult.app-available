# 报告中心批量资料与附件优化

关联 [Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102)。用户已确认实施；本记录为进行中的源码检查点，不代表最终验收或新包交付。

基线 ad3461f1854e9e38ff54b3c37c1f65dcf32904cb；分支 codex/report-center-batch-import-20261028，目标 codex/report-center-word-feedback-20261027，依赖 PR160→159→158→157→155 未合并。检查点 checkpoint/20261028-report-center-batch-foundation。旧03包、养老金503资源和原始资料保留。

## 本次实现

私有批量导入接收文件夹、ZIP、多文件，冻结到任务专属目录，按内容归类并核对重复财报、发票方向及排除项。原文件哈希进入生成检查。所有保留的可读资料进入附件，分析只使用已选择版本；余额表本阶段仅作附件。

页面使用左右两区、底部 HTML/Word 两个按钮，去掉补充上传、企业名输入、格式下拉及独立打开按钮；成功仍自动打开。附件去实现说明、发票投影11列，Word原生可编辑表格不横向分列，保留纵向分页与重复表头，小表按估计高度绑定。

协调负责人 01a157d5-3dae-77d0-a7fa-9a2c58db1c86 已 ACK 私有路径和新增资源/构建注册。另两项明确共享例外：InvoiceImportController 新增 AnalyzeRecords，旧文件入口读取后委托且原算法不变；MainWindow 工作栈 currentChanged 仅在报告中心允许最小高768，离开恢复828，最小宽1248不变，不主动缩小大窗口。

## 本机证据

- 批量导入 Python 12P；发票附件投影2P；生产解析器附件14P（旧parser对照使用已验收一期包）。日期、负数、前导零、空缓存与缺缓存区分、隐藏表/行值、合并空格坐标仍覆盖；技术说明断言按用户新要求更新。
- 原发票文件入口6场景输出指纹与扩展前一致，5个可读取场景 records/alias 路径一致；额外覆盖同发票多行、源内重复、跨文件重叠和跨企业失败。空输入/文件失败是预期失败结果，不称业务成功。
- Qt5.9/MinGW5.3 Release -O2 完整 business 编译通过。Word 17P/0F/1skip；skip为实际浏览器取消，须最终固定版复跑。
- 真实样表2个发票文件的5张工作表全部保留，所有附件行11列，行数含表头为109/110及19/20/2。结构核验不替代逐格或视觉验收。
- 同源码 MainWindow 页面测试10P：1366×768及1600×900、10股东、两按钮、纯股权、授权变化、取消/参数变更、模块和账号往返、已有大窗口不缩小。首次2项因外壳828下限失败已留档，修正后通过。
- 同源码原生页面 helper 分别以匿名XLSX/PDF财报和进销项资料，实际批量导入、HTML/Word生成、期间确认、自动打开回调各3P。八章、目录、11列与附件无横向重复通过；图数按本次Word冻结HTML再采集对账。原税务随机版式会改变图数，旧固定35图断言失败保留，不改随机算法来迎合测试。
- helper首次缺配套DLL停在loader，未进入测试；仅隔离build目录补旧03运行DLL和同工具链Qt5Test后通过。旧包未改。helper不是新完整EXE的端到端验收。
- 本地证据在 build/native-acceptance、build/word-tests、build/invoice-records*、build/appendix-results.txt、build/real-projection-results.json；原资料与报告不提交Git。

## 导入边界复核修正

检查点 `checkpoint/20261028-report-center-batch-guards`，base为foundation `3fa75545ff0e1406275b00bcc013aa86161cdf3d`，继续Draft PR161。协调评审指出的混合企业漏税号、整工作簿错误投影、导入缺权限门禁三项已修正：按已知税号/名称共同检查主体；逐工作表识别发票表头后才投影11列；双权限允许混合目录/ZIP，单权限只选择对应模块文件，无权限不创建读取任务。权限版本、到期及撤权在启动、读取和结果采用时检查，重新授权不恢复旧任务。

新增跨文件同一发票行金额/数量/状态冲突拒绝，保留源内重复、多价格行及子集重叠；冻结副本与原文件分别验证SHA256。缺公式缓存明确作为资料错误；手动指定发票方向后候选统计更新，其他附件计入分类。

本机当前源码：批量13P、逐表投影3P、生产worker读取4P、原生界面/权限14P、冻结副本及原表两项定向测试连同init/cleanup共4P；发票实际reader混合主体拒绝及同主体缺税号接受、重叠/冲突检查exit0；原LegacyBusinessAnalysisAdapter真实worker验证exit0。Word实际取消三次的定向测试3P（沿用未变Word引擎）。基础编译/生成证据仍属于3fa，最终完整包尚未重建。

证据：build/native-acceptance/final-guard-results-configured.txt、build/batch-reader-results.txt、build/integrated-guards/results.txt、build/invoice-records-edge.json、build/legacy-invoice/results-configured.txt、build/word-tests/cancel-results.txt。复跑时曾缺测试环境变量导致2F，配置后14P；legacy首次误填parser路径失败，改为实际excel-parser.exe后exit0，失败日志保留。新增边界测试不冒称全部先红后绿。

纠正foundation结构记录：发票文件中的非发票辅助工作表保留完整原格，不要求全部表都11列；上文“5表全部11列”是修正前证据，不能作为最终验收。实际每表每格、图形语义、Word/WPS与完整包仍待后续验证。

## 尚待完成

界面复核补充：源码5462534的三张Qt QWidget同源截图及身份在本机artifacts/report-center-batch-20261028/ui-guards；独立review提出F1核对原因仅tooltip、F2英文按钮。检查点 `checkpoint/20261028-report-center-batch-review-ui` 修正为只读可滚动原因/文件/处理说明和中文按钮；ui-fix只补核对框1张（协调ACK），默认/十股东不重拍，几何与说明可见性helper3P。ui-review.md保留FIX，ui-verdict.md将F1/F2评为resolved、有限ship，非完整报告或EXE结论。

03回退包首次本轮前校验发现唯一sitecustomize.cpython-38.pyc长度/hash漂移，原manifest和其余5571文件不变。保留base-before.json与base-drift-sitecustomize.pyc，从02包取与03清单SHA256精确相同的原字节恢复，仅修复该缓存，base-restored-before.json为5572项通过。未将重算manifest当修复，具体触发进程尚未认定；后续测试明确PYTHONDONTWRITEBYTECODE=1。

1. 导入边界、冻结/授权、混合主体、冲突及原legacy adapter回归已完成上述定向验证；最终固定完整包再运行端到端资料组合。
2. 核对目录跳过记录可读性、公司/期间展示及状态视觉；重复财报不能在无法证明等价时自动任选。
3. 实际Word/WPS宽表、长表重复表头、窄序号列、完整数值与小表分页视觉验证；PDF表头及附录行距一并复核。HTML浏览器实看和原表逐格对账。
4. 完整新包固定源码/manifest/EXE身份，前后清单校验、实际EXE健康及报告入口；桌面入口、样例和使用说明。当前无新交付包。
5. 最终实际浏览器取消测试、Impeccable finish review/verdict/DESIGN.md及文档交接。页面3张预算已ACK：默认/10股东/核对对话框，在1366×768/100%；CUA原生pipe两通道不可用，尚未捕获，不将其算产品失败。报告页数固定后另核变化页范围。

原规则/金额单位不变；RAR/7z/加密及嵌套压缩包、扫描PDF OCR不在本期承诺。最终交付前保持Draft，不合并、不发布给客户。
