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
