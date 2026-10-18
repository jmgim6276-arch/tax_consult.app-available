# Issue92 R8 商品周转 Excel

基于 7d1e0c134acea83745f252e3caddbdde1a49b0d4；检查点 `checkpoint/20261018-invoice-turnover`。父任务 Issue88，模块 https://github.com/jmgim6276-arch/caishui-suiyue/issues/92 ，草稿 PR145，目标 integration/20261017-existing-functionality。R7/R9 已单独提交。本阶段为内部候选，未用户验收。

恢复生成旁的设置：名称、规格、单位、单价四项区分条件和仅进/仅销两项展示条件，默认全部勾选。至少一侧 Excel，至少一项区分条件。选定条件组成商品键；进项键排序后再列销项独有键。未勾选的键列留空。期初/期末沿原输出留空，不添加库存推算。不同条件组合只有匿名行为验证，不能声称与未提供的原版组合输出等价。

私有 worker 使用包内 Python 3.8 `-I -S`、标准库和现有 excel-parser.exe JSON 协议；未增加 openpyxl 生产依赖。openpyxl 仅开发独立对照。UI 私有临时目录隔离，授权指针/代次、输入版本、请求身份复核，文件/条件变化、取消/超时停止自有进程树；保存新文件，拒绝覆盖。

## 原模板来源与类型证据

`app/assets/invoice/spzsbg.xlsx` 来自用户指定原程序 hts/spzsbg.xlsx，只有标题/表头/样式，未含客户明细。SHA256 `ad9a54360d9a4df550f2d83676df7da5d52f745eeda1f1263aafa3cce24934b9`。保持原样式ID、合并区域及所有其他 ZIP 成员解压内容；唯一修改成员 `xl/worksheets/sheet1.xml`。超过原模板范围使用第5行样式扩展并调整 dimension；不改其他成员。该文件的既有打印设置保持，超出模板行数的打印分页未核原版。

用户同输入原输出默认四键有191行，573个数量/金额/价税合计单元格实际为字符串，按原两位小数去末尾零后的文本保存；保留前导0、空字符串、空单元格和0的区别。生产worker读取同输入生成后，使用独立openpyxl逐格比较整表值及类型一致，合并区/原行样式一致，模板其余16个ZIP成员内容未变。客户Excel/报告/单元格未复制进仓库或上传。

## 验证

- `tests/invoice-turnover-test.py`：实际包Python -I -S及excel-parser调用，匿名匹配商品/负数/中文与特殊字符/字符串类型/前导0/空与0、维度选择、单侧筛选、单文件/双空/坏文件、禁止覆盖、1000行扩展全部通过；本机参考191行全部单元格值和类型通过。
- `tests/invoice-turnover-panel-test.pro`：真实进程生成/保存、防覆盖、撤权后重新授权仍丢弃旧结果、换文件/条件、取消、超时，8P0F0S。强制取消发生写管道关闭诊断，结果及无输出断言通过。
- 完整主窗口导入/报告/两尺寸布局/授权回归5P0F0S；business_engine Release -O2构建通过。未新增原生或截图槽。
- 保留失败：首次1000行测试错误地将新增行样式与模板末行比较，改为设计规定的第5行后通过；首次C++构建使用Qt5.9不存在的qEnvironmentVariable，改qgetenv后通过。未删除失败日志。

Runtime 仍 invoice_fix_01，源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4。新包pending，下一步绑定新独立包、完整文件/健康/报告及零图启动验证。源码回退7d1e0c1，运行回退整个旧包。未合并、部署、客户发布或清理。

## 批量功能实况

PDF合并/1、2、4张拼版已接现有PDFium，匿名11项先前通过。报销单填报、发票明细识别/Excel导出、PDF图片及OFD转换尚未接接口；不把置灰当完成。用户暂不能提供批量PDF/OFD，原报告等价无样本。当前交付先包括已核验的R7/R8/R9，缺口继续保留，不能宣称票据模块全部完成。

## 独立完整候选 invoice_fix_02

运行源码 `adea45c0a06a14f4080a6e23997d2deabb2f7974` / `checkpoint/20261018-invoice-turnover`。入口 `C:\Users\22865\Documents\CaishuiDev\packages\Caishui_20261018_invoice_fix_02\START_ABSOLUTE.cmd`。manifest `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`；EXE `c8b6189b003d32e722247fc097bd99cbeca7ba34c14d27b70a007094df25798f`。包内新增标准库worker SHA256 `b34f2f9a413442d8bdb6f041d17e6023bfd4e6c14e92d7c41bf8a46b44b531b2`，模板同前述来源hash。共5564文件全量hash通过；精确包健康/安装exit0，149资料/1506合同及财税HTML/PPTX四报告通过。包内Python -I -S匿名周转/取消/授权8P0F。证据在 invoice-processing-20261018-r8/package。Source checks run39128542655实际failure，job无steps，不称CI通过。

实际START B01已通过：app12900/wrapper5024均释放，exit0、2318ms、forced=false、0图；完整标题含v0.2.0.914、窗口响应及精确qwindows路径/hash通过。用户验收/生产账号/干净Windows待验。旧包保持原样，不合并发布清理。
