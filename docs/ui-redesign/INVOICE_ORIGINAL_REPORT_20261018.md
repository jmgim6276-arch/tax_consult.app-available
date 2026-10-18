# Issue92 R7/R9：恢复原进销项报告（2026-10-18）

续做起点93c03714ee3ab3f0685f5eb0c6e06c02a04c751f；检查点`checkpoint/20261018-invoice-original-report`；PR145，目标integration/20261017-existing-functionality。用户补充票据处理2.txt，新增不需要额外参数核对、原报告一致性、商品周转和批量真实功能要求。本阶段完成前两项，R8/R10另阶段续做。

## 原因与修改

原CJxxtj::GenerateReport仅接收进/销记录和行业，支持单侧；现适配器先执行财税四参数门槛，再调用通用InvoiceReportRenderer，因而不同于原报告。实跑新回归：行业单参数/单侧/原模板/整体分析4F。改为票据独立行业校验，至少一侧有效；财税四参数不变。单侧固定两槽空位，非空坏文件不能视作未选择；双空、企业不一致拒绝并清掉部分结果。清空报告后行业保留，旧请求失效。

私有HistoricalInvoiceSource源于仓库原cjxxtj.cpp，原分析方法逐字比较一致（仅类名改写），只去除生成Python脚本和磁盘输出耦合。辅助数字函数照搬func.cpp对应原方法。HTML经私有HistoricalInvoiceRenderer接已有离线HistoricalHtmlRenderer，共享渲染器未改。私有层等价展开两处Python列表重复、显式赋值两处grid.add；不改阈值/公式/正文。旧InvoiceReportRenderer::Render及通用PPTX保留，新增RenderOriginal入口只替换HTML；PPTX未宣称原版等价。

InvoiceRecord新增原始税率/数量/单价字符串，旧double和ParseNumber保持（百分比文本3%旧数值为3，不是0.03）。原税率文字包括免税/不征税/3%，不能从double猜回。授权及请求代次不变，Generate新增文件版本比对，变更要求重新导入。workspace仅票据行业栏和报告门槛；主pro仅登记私有适配。额外invoicereportrenderer.h新增RenderOriginal声明，其实现放私有historicalinvoicerenderer.cpp，旧.cpp无变化；两个直接链接adapter的测试pro补源依赖。

## 实际证据

- 匿名回归12项通过：行业单参数、单侧、原报告、双空、坏文件无部分结果、企业不一致、税率标签、空/零及旧数字语义。
- 完整MainWindow queued链路5P/0F/0S：单侧行业后可生成、无额外参数按钮、真实报告/完整查看、两尺寸无外滚/无裁切、坏文件/清空/乱序、授权撤销续租换对象等。
- 原财税queued3P/0F/0S；原状态测试通过。状态测试把迟到回包ID固定为清空前ID（现在清空一侧会产生新的有效单侧请求），不削弱迟到隔离断言。
- 用户本机同输入实际adapter输出对原成品：136进/92销，软件/互联网行业，25标题/正文（排除script/style/title元信息）/12表全部单元格/15图series与轴数据零差异。摘要见local-parity-summary.json，不含原明细。原成品、真实输入和派生报告均只在本机，不入git/远端。
- 原分析方法字符契约见source-contract.json。原版随机颜色/图形样式和JS表现回调不在此次数据差分范围，不宣称逐像素一致或政策正确性认证。
- 保留失败：初始4F；私有图表编译两次不支持表达式（后由私有等价展开解决）；首次制造业与参考软件行业比较两条阈值线不同（同一行业后通过）；新测试错误把旧3%期待为0.03导致1F，核原ParseNumber后改为原语义3；主窗清空行业导致1F，票据保留行业后通过。原失败记录在本目录及build私有诊断，不删除。
- business_engine Release -O2编译通过；无本轮新增原生截图。旧截图预算不重置。

## 运行与下一步

本阶段Runtime仍为已交付invoice_fix_01，源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4。新交付包pending，不把源码测试等同已打包。回退源码93c03714，旧包不变。

下一步按已批准R8范围接商品周转设置/Excel输出，使用原无客户信息spzsbg模板和同输入原表对照；期初/期末原表为空，不自编库存。R10批量缺真实样本，使用匿名合成验证可独立能力，原报销/明细识别等价待证。未合并、部署、客户发布或用户业务验收。
