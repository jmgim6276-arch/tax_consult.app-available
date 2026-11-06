# 报告中心简化流程实施

[Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125)。用户已确认[交互原型及自动选表方案](report-center-click-flow-prototype-20261106.md)，进入生产实施。

## 固定范围

独立树report-center-flow-20261106，分支codex/report-center-flow-20261106，固定base `1ba26235f359bd5ba805e87b2f8173ccb58cd0b8`，PR叠实际PR179分支codex/report-center-ui-prototype-20261106，显式依赖179→176→174未合链。运行回退仍完整0.4.3.1105/source `cb3cbaac1901463ffe39b80e63569bbde9465236`，包Caishui_20261105_desktop_delivery_02，manifest `e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5`，EXE `b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73`。不暗含显示密度修复或票据批处理独立包。

本阶段改报告中心局部UI/上传核对与自动Sheet选择，保持正文、算法、身份/期间/权限校验、取消和过期结果隔离、全部原Sheet附件。统一上传/补充，默认四正文组，股权可选，参数摘要可修改，HTML默认/Word可选，单生成动作与明确结果反馈。未知方向仍询问；同文件各方向各选1，跨文件保留已有行为。

## 阶段1：共享字段/评分提取

协调允许新invoiceheaderpolicy.h为唯一canonical字段、归一化、前30行、信息汇总+3、最低8及必需字段定义。invoiceimportcontroller.cpp仅委托原CanonicalField与评分，金额读取/身份/计算不改；reportbatchimport.h将version1/schema invoice-header-policy真实C++合同注入Python请求。Python消费与错误合同处理是下一阶段，本提交不冒称报告行为已完成。

Qt5.9/MinGW5.3 Release编译actual importer probe。提取前11组合成Excel，经真实excel-parser及原Importer冻结记录hash/选表；提取后同11组输出完全一致。覆盖字段多优先、summary加分、同分先表、重复alias不额外计数、表头30/31行边界、最低7拒绝/summary7+3接受、必需字段、别名与括号空白归一化。实际C++ --policy导出供后续Python消费，禁止手写第二份字典冒称跨语言验证。

私有证据根 `C:/Users/22865/Documents/paseo/artifacts/report-center-flow-20261106`，policy-before03/result.json与policy-after02/result.json及policy.json。before前两次是测试运行时PATH/输出编码准备问题，证据保留。初次policy导出归一化字符串转义已在提交前修复，再导出和对比通过。

当前无新业务EXE/完整包/产品截图；旧原型3图不能证明真实产品。下一步Python实际消费合同与候选自动采用、原生UI实现、定向验证和完整候选。无合并/发布/清理授权。

## 阶段2：真实导入与原生操作流程

检查点 `checkpoint/20261106-report-center-flow-native`，局部base/源码回退 `20888c6109cba646457a3b33ca009851ec93f67d`。PR182继续叠179，不合主线。普通business_engine开发入口由协调确认，区别于旧financial-only report_test_entry及account_client外测产品；main/MainWindow未改。仅独立内部验收，统一交付入口不变。

Python只消费Run注入的真实C++合同，缺失/错误合同立即失败。每个文件每个已确认方向，按canonical唯一字段数+信息汇总3分选最低8分以上的最佳Sheet；同分取较早Sheet，不再显示发票版本选择。各Sheet仍参加企业身份核验，低分未采用Sheet也不绕过身份检查；原表完整附件、跨文件资料和未知方向询问保留。

原生页面改为统一上传/补充，文件夹/ZIP收在其他方式；资料卡显示六类状态，查看资料展示所有Sheet及“已采用/仅附件”，必要时才打开待确认。五组正文勾选、默认四组；参数摘要可展开，股权勾选后填写且保留输入；HTML默认/Word单选，单一生成/打开报告按钮，取消、重试和更换保存位置接原任务。1366×768全展开预检发现按钮越界后，仅压缩报告中心局部间距；五态无图预检02全部通过且外层横纵滚动范围为0。

实际验证：Python单元25P，真实reader21P；原生policy→Python→实际Importer的11组结果一致、6种错误合同明确失败。Qt5.9/MinGW5.3 Release-O2业务构建exit0；原生MainWindow测试24P、1专用视觉入口明确skip。原生用匿名Excel/PDF覆盖自动选择、只读详情、四Sheet同传、版本、方向、授权/撤权、取消和结果隔离，修改测试等待排队重选完全收敛；旧固定最小高度断言改为本分支既有AdaptiveWindow的240最小高度语义及1366无外层滚动，未修改公共适配。

核对弹窗UAF：native-test04出现0xc0000005；最小oneWorkbookChoiceFillsTheOtherFinancialRole连续8次复现1次，GDB第3轮定位到ReviewContents finished第二槽调用已释放ReportBatchTask::Active（reportbatchpanel.h原275行）。Run第一槽已deleteLater，两个队列槽之间可能处理延迟释放。修复让Run先保存授权接纳/角色状态，deleteLater后不再读取job；弹窗只消费Run已应用/拒绝的页面结果，不持有任务裸指针。取消/撤权仍由Run判定并显示错误，关闭弹窗由QObject连接上下文自动取消回调。原最小复现32次全绿，另加核对取消、撤权、关闭弹窗及关闭页面时取消读取的真实测试。失败日志和GDB栈保留，不以次数代替生命周期分析。

私有证据根同上：policy-python/result.json、native-test07.txt、lifecycle-red-7.txt、lifecycle-gdb-3.txt、lifecycle-green-1..32.txt、preflight02-*.json。QtTest初次缺插件PATH/测试入口适配失败保留为准备/失败证据；不是通过凭证。build-binding.json绑定516个app输入，SHA256 `0d43238363922944bf06bd4db3c139b0c41475a4cc5f38226241a0c03ed59a50`，新EXE `e3023e3fecdf006b3cf9f4e8949f756e3f76acdf072928c9c0e71a758fc84e98`。主界面对象及Word helper重用同源Release业务对象；生命周期诊断helper为同源-O2 -g，区别于产品EXE。

当前0张新截图。下一步固定此源码送两轴续审，再以完整1105基线5570项独立复制候选、固定清单/EXE身份；完成实际入口与同源原生HTML/Word导出、新候选前后核验，再核定五态采图计划。未验证其他电脑、真实系统缩放、Word/WPS人工排版或新安装器，不宣称已交付。
