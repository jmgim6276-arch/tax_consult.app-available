# 报告中心下拉选择器可读性修复

关联[Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125)。用户确认方案实施；base/源码回退2f7280b2462c37c04261a8b478db8ce7e9d66d78，叠未合PR186，独立树report-center-dropdown-20261109。只改报告核对弹窗的版本/类型/方向选择器与构建登记、定向测试，不改算法、解析或报告输出。

## 原因与实现

使用真实匿名重复财报自动打开核对框，选中第一个版本行。原生QWidget像素检查selected row深色文字数0，明确失败；在同一路径只指定popup前景/选中底色后为271并通过，确认原局部白底与系统HighlightedText混用。先前等待自动弹窗的测试竞态以QTRY修正，未更改产品行为。首次试运行缺MinGW/plugin路径后补齐，记录保留。

新增局部ReportChoiceCombo：同一次绘制决定底色与文字，普通白底/悬停浅蓝/选中蓝底深色字及勾，保留键盘焦点。财报版本保留原DisplayRole、文件UserRole与Sheet UserRole+1，另用+20后私有role呈现文件名/工作表两行；PDF显示文档类型；长文字中间省略及完整来源提示，切回不分析清理旧提示。候选行至少54、普通项34，最多8项视窗/440高，宽上限900且限制屏幕边界，纵向滚动。人工资料类型和发票方向使用同一绘制，不改变对应值。

## 本次验证与边界

tests/report-choice-test.pro原生Qt5.9/Fusion/微软雅黑10定向6P：白行像素回归（最终深色文字261）、键盘选择/鼠标选择、真实worker应用后文件与Sheet索引/附件2份、多候选滚动/最后一项可达、900宽及920弹窗不被超长名撑大、完整提示与无旧提示、禁用值保留。普通business_engine产品构建exit0，未使用账号或报告test_entry。

固定首轮4张原生popup截图已查看；发现极长标签把popup撑到屏宽，补宽限制后仅补1张long代表态，累计5。Excel短名/资料类型/方向3图只按visual01旧输入绑定复用；long最终绘制由visual02验证。最终后续仅清理Tooltip，不改变绘制。匿名实际导入Excel，PDF/超长名/类型/方向图是代表标签fixture，不声明这些图证明真实PDF解析或导出。两个helper快照及final-helper/source hash私有保留，原始客户截图不入Git。

本轮不重复旧阶段29项和HTML/Word全报告测试，不借历史结果称本轮全量回归。报告生成器/解析未改；实际选择到worker映射有本次定向证据。完整候选/前后校验和桌面入口待完成，无合并/发布/清理。

## 检查点与续做

checkpoint/20261109-report-choice-readable，base/回退2f7280b，Runtime pending:同标签。旧报告体验02仍1f1c1e7/manifest7cbcd62d66cf8d8fe469a5dc6b1bd246082fa204cec35a73a4ced21a77af0191，统一外测入口未替换。下一步独立完整包前后身份/启动、同源码helper对新runtime定向回归及桌面测试交付。无新流程制度修改；只是既有Qt seam加实际选中行可读性回归，不增全局门禁。

## 独立测试交付

[Draft PR189](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/189)，运行源码a13096cb0230900a3a59e901385cadf015e02f6e，完整内部Caishui_20261109_report_center_dropdown_01；manifest e6a815b8e8e476656755e317747a13a9066b69182cd4168e304824a485c60ccb，EXE3c80edc8600aba5afd9839b19be46c0985b07e4149523893c08643a751a8b0ff，5577项前后全匹配，实际program/root health0、根启动响应/关闭通过。桌面“报告中心下拉修复测试_20261109_01/开始测试.lnk”，附匿名资料与四步说明。详[固定证据](evidence/report-center-dropdown-20261109/delivery.json)。

最终补强映射断言：键盘选重复财报最后一张副本（非0 Sheet），要求返回字段确实存在并等于原Sheet索引；防止缺字段被toInt默认为0误判成功。新包runtime下6P/0F，mapping-helper与源码绑定保留。此交付提交仅测试/文档，app树与a130完全相同，不重编业务。

源CI42583323144结论failure，首job129047047845返回0steps/日志404，重试job129049720672仍failure/0steps；原因未定，不宣称绿色或计费原因。本机native6P、产品编译、header静态、11项workflow测试及文档门禁通过。后续精确文档head CI另核。用户试用待反馈，无合并/发布/清理；云端未通过状态必须在交接保留，未以本地通过覆盖。

## 用户验收

2026-11-09，用户原话：“好的。核验通过”。本阶段下拉可读性修复记为用户验收通过；没有补充具体资料或逐项步骤，因此不扩大原有测试范围。验收运行包仍为a13096c/完整dropdown01及原固定身份；桌面入口与包保留。详[验收凭证](evidence/report-center-dropdown-20261109/acceptance.json)。

本次为文档记录，检查点checkpoint/20261109-report-choice-accepted，base/回退a2671ea；不重编业务。交付head CI42585954133失败/0steps状态保留，新文档head另核；用户验收不代表合并或发布授权。下一步接收新阶段需求，云端执行问题留协调待查。
