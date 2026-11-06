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

## F1：全部展开时操作区底部留白

首轮固定五图已按协调批准各捕获一次；原尺寸独立fresh review结论fix，仅F1：expanded有外层滚动，生成按钮y728–768贴边，原0范围预检不足以证明稳定布局。原图、索引和review01完整保留，不改写为通过。详私有visual/finish-review01.md。

检查点 `checkpoint/20261106-report-center-flow-inset`，base/源码回退 `46d15117a71f26b8a0dee0ac773c0d3fc562e4ff`。产品仅将股东表最高可视高度154改126，仍可内部滚动到第10行；未改上传/内容/算法或其他公共文件。测试先加5轮LayoutRequest/事件收敛后的滚动条可见性、底留白断言，原产品在visual/inset-red.txt明确失败（按钮底留白不足10）；修复后五态无图green全部通过，expanded底留白10、两向外滚范围0且不可见。原生24P/1专用视觉skip。捕获fixture新增前/后geometry一致性检查，实际补拍仍待批准，当前累计5图。

原首轮helper181678f8e6f2b2321a08a37f616e223ddac32d6b8680b51d648d730c163686d6在红测同目录重链时未先归档，已被新红测78327753473db7928b275caec5ff12c1b2195d5845de1e9a90a626b540440e0a覆盖；旧binary缺失，不能称552输入当前仍全部匹配，也不能重编假称恢复。原当时核验、5PNG、Git46d源归档、01完整产品E302及所有失败日志保留。该证据限制须随交付披露，详visual/legacy-evidence-limit.json。后续使用独立center-inset-test/word-inset-test构建目录，固定前将helper及524项源码/构建输入复制为只读快照visual/inset-inputs-02，不再把活动构建目录当历史binary保存位置。

新业务EXE `20a73651b737b22904cc0ec1a131ae65438009089a824e2b8aefb4e09d1996e6`，build-binding02.json另封516项app输入。Runtime pending:本F1独立02候选；下一步新完整包5575项前后核验、实际导出、两轴续审和固定expanded单图增量计划。其他四图仅可列为原46d代表态，不能冒称新源码截图。无合并/发布/清理授权。

## 独立内部候选02交付

文档交付检查点 `checkpoint/20261106-report-center-flow-delivery`，base/文档回退cfa16a4c2cb7306c32432c9b9dd5060b23b0cfe0；Runtime verified同cfa，仅以下内部候选验证范围，未重编业务。固定[交付凭证](evidence/report-center-flow-20261106/delivery.json)区分文档head与产品source。

完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_report_center_flow_02`，5575项声明文件，manifest `a37ca2a8e33bea6731e2513f0b2fa6698508803025c0cea1331d7ee978a7f79b`，EXE `20a73651b737b22904cc0ec1a131ae65438009089a824e2b8aefb4e09d1996e6`。运行前、实际导出后、捕获后及最终实际启动后四次全项通过；协调另独立核前验。实际program/root health均0；实际根入口启动到带v0.4.3.1105标题的响应主窗并响应关闭请求，root exit0，子退出码未获取；不是原生报告页鼠标验收。首试提前关启动页受控终止，次试无版本精确标题谓词false但实际带版本主窗存在，原回执和解释均保留。

同源不可变快照helper原生24P/1专用视觉入口明确skip，实际HTML/Word导出3P。当前02匿名成品为9章、37表、34图、附件6个原工作表，两节均竖版；37已直接计DOCX w:tbl并与原生回执相符。此前02交接文本误沿用01的38，另有count-correction说明且桌面记录已更正；旧绑定包不改写，01的38只属其历史结果。结构校验不替代Word/WPS人工视觉。

按协调批准首次5图及F1单图补充，累计6图，无自动重拍。fresh reviewer independently判F1 resolved/ship：新cfa expanded无外层滚动、按钮完整且底留白10，捕获前后geometry一致，无观察到修复引入回归。其他四图只复用旧46d代表态；旧失败expanded保留，不宣称五态均为新cfa截图。fresh documenter已完成普通扩展核对，PRODUCT/DESIGN/sidecar不变；既有窗口最小尺寸/账号叙述漂移仅披露，未顺带修复。首轮181678 helper缺失限制随桌面验收记录披露，当前b35a helper/524输入只读快照完整；不再声称旧552输入当前全匹配。

桌面入口 `C:/Users/22865/Desktop/报告中心操作优化测试_20261106_02/开始测试.lnk`，指向本候选根EXE，已核目标/工作目录与根88070ab7哈希；同目录有匿名资料入口、四步说明、实际02 HTML/Word示例（复制哈希一致）、验收记录与版本信息。普通business_engine内部入口、不含账号登录；资源仍1105，不含1106独立密度修复。未新做安装器、真实系统DPI、其他电脑或Office人工复验；不纳入统一外测，不合并/发布/清理。

恢复中断后codex_tui会话消息工具不再可用，未冒称再次直达协调；完整闭环索引与37表更正改写入Issue125及PR182持久记录。此前协调两轴与单图批准均已取得，不因无关统一包范围重复等待。本阶段实现及内部交付完成，用户验收待反馈；下一步按实际使用反馈修正，再由协调按另行授权决定整合。
