# 2026-10-16 已验收模块整合

任务：[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。用户提供《最终合并资料（以下我均已验收，可以根据信息提示进行合并）》并明确验收、授权合并其中20项模块。该结论只覆盖所列模块；统一整合包试用和环境验证另记。

共同业务起点：`11d49319e2e39cd6be86ecff55def5d5366aa50e`；整合工作树从实际远端 main `a2dc605d79697dafbbfc7f84bc75ce638ddb7157` 建立，两者仅 current-version 文档不同。短期分支 `codex/next-module-integration-20261016`，目标 main。保留模块提交与标签，不改写已验收历史。

核定来源：PR117/118/119/120/122/123/124/125/126/127/128/129/130/131/132/133/134/135/136，以及 Issue78 企业减资本地已交付阶段 a45155d99cc45fe0776adfcc805cd4d52e4afa6e（补推和PR后登记）。个人卖房采用用户所列最新包对应源码 324c9c3f138c73cc8cfc74c0465f943defb2e60e，补推旧PR120；此前包级待验记录不伪造为通过。PR127采用用户指定且远端实际 head 412a2d987a2d04a62db63ab3ad6c4d104e8a353a，后续本地仅证据/测试变更不擅自扩大本次来源。PR121养老金后台维护是独立任务，不在用户本次20项名单内，不自动合并、部署。

共享处理：逐项合入，保留各私有模块；smarttaxworkspace、mainwindow、构建清单和共享测试冲突按双方实际场景意图合并。税负率与开票加点共用 taxburdenpanel.h 时保留两者消费者；current-version 由整合者统一编写，历史模块版本凭证保留。

验证安排：完整 business_engine Release -O2 构建；20模块定向回归及现役工资/共享回归；首先检查新模块 A→B→A 和样式/控件恢复；独立新整合包逐文件清单、健康、匿名安装四报告及正式窗口验证。不追加截图，不修改原数值/全文判定。CI计费失败按实际状态保留，不作为代码通过。

运行回退：保留 `财税工资_全模块整合_20261013_01` 及 `财税工资_统一整合_20261010_02` 完整目录；源码另建工作树回到上述 main/11d。原所有模块工作树、包及未提交现场均保留。历史奖金39px压力失败、干净Windows/生产账号/全部报告等价未验保持可见。

当前阶段：20个来源经独立整合分支合入main，[PR138](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/138)实际MERGED，head d45c55db6ddd1f8300656cd9f8fdd2145265b325，主线提交18a007b13973a941e5341b85d13b3e937ff8dc0f / checkpoint/20261016-next-integration-main。企业减资已补推并建立[PR137](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/137)，个人卖房最新324c已补推PR120。20个模块PR均逐项核实MERGED、head与实际来源一致，见[module-sources.json](integration-20261016/module-sources.json)及主线核对包。每个合入提交各有 `checkpoint/20261016-integrate-issue<编号>`，原模块current-version快照保存在同目录。

## 共享修复及验证边界

各私有app源码与对应已验收来源逐文件比较无差异；共享入口保留各模块装配、单位约定、弹窗和清理路径。整合新增修复仅为ShowTaxCostPanel清空继承样式；原A→B→A两尺寸失败保留，修复后两个定向数据行通过。新增21场景×两尺寸回归检查输入恢复、单位状态、样式、固定窗口、输入边界和外层零滚动。它不替代所有计算/弹窗/报告验证。共享生命周期用例新增个人代开私有面板API适配，保留引擎全文、保存精确内容和输入边界判定。

完整业务及19个新模块/共享目标、6个旧工资目标、新跨模块目标均实际编译成功。九项源码静态检查通过。共享原版源/对话框/worker/表格/工资及报告oracle已运行通过；居间报告插图补入测试运行目录后，两项报告用例通过。工资测算51P、涨薪12P/1S、多来源22P/1S、员工8P；月度面板初次缺worker失败，指定包内worker后失败槽3P/0F。个体公司生命周期旧入口崩溃后，未到达的完整结果/弹窗槽另跑4P/0F。个人代开专项扣除缺外部规则失败，提供随包规则后3P/0F；税负率帮助缺路径失败，配置真实资源后3P/0F。所有退出码、原失败日志均保留。

以下没有改判为通过：

| 类别 | 实际观察与范围 |
| --- | --- |
| 原冻结模块同样复现 | 个体户inlineGeometryAndNavigation清除状态失败；居间intermediarySocialDialog初始report启用超时；买卖车workspaceAndGeometry特定1248输入外层滚动3px。分别运行原模块冻结EXE复现，同一断言失败。 |
| 旧跨模块契约冲突 | 个体户对个体公司的返回按钮期待、出资/采购对借款的可见单位期待、出租对租车的单位期待、挂靠及成本倒算对其他新页单位期待、租车对房屋出租的滚动策略期待，均与该B页本轮已验收设计冲突。原用例/断言保留；新增跨模块测试按实际新契约检查状态可恢复。 |
| 旧测试入口崩溃 | 个体公司workspaceLifecycle仍直接解引用旧个体户smartTaxInput_gross，新个体户已使用私有面板，返回空指针。退出3221225477保留；不当作产品崩溃或通过，其他未到达私有完整结果/弹窗槽另行通过。 |
| 系统剪贴板 | 个人代开复制槽读取HTML为空，日志有COM 0x800401d0；私有源码未变，未断言此为已解决问题。保存与引擎全文的独立用例通过。 |
| 旧通用几何规则 | 共享生命周期在注销三段布局taxpayer条件控件位置失败；新注销专用8项全部通过。旧通用用例失败仍保留，不扩大为所有条件布局已通过。 |
| 截图专用槽 | 租车两个槽要求显式capture目录，首轮未提供目录即断言失败，未执行截图；之后不重复。其它按需截图槽跳过；本整合新增截图0张。 |
| 历史压力与未验 | 奖金extra-height-loss39失败重现；干净Windows、生产账号、完整报告逐页/全主题/全输入等价未验。 |

本阶段源码检查点 `checkpoint/20261016-next-integration-source`。新包须绑定该源码、Qt构建参数、manifest/EXE hash；两份旧包模板漂移仅在新目录从20261010_02恢复到基线manifest期望hash，原目录不变。养老金仅打包客户端初始数据，不夹带未授权后台或服务配置；在线更新依赖另行配置有效服务。

## 统一包实际结果

修复后的完整跨模块回归44P/0F/0S，42个数据行覆盖21场景×两尺寸。原失败及定向修复批次均保留在[机器汇总](integration-20261016/regression-results.json)和[原始日志](integration-20261016/regression-raw.zip)。原始日志的程序hash、PID、真实退出码和释放状态可核对；截图0张。其它私有目标是在样式两行修复前编译执行，其数学与私有实现未变化；样式修复由重建后的跨模块目标和完整业务包验证，不声称所有目标在最终冻结后重跑。

完整入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_20模块整合_20261016_02/START.cmd`。运行源码e88dce922df6f819781d0f732bb259d8b3425b9b，manifest f35e8afcd85bf2aa216fb5a34cef0614aec411e76451eec67c545badb99b4b8f，EXE 1ed9ad4d0afd8ada97d23540a89c1d007e26af1e83962842368b1459cbf7901d；资源基线c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38。新包5559旧/新资源加打印运行库与插件，共5561声明文件，逐个长度/hash全部匹配，唯一未列文件为运行生成的syylog日志。20261013_01原manifest/EXE仍为c5ed9284…/3b1ee5d9…，未改原目录。

第一包 `财税工资_20模块整合_20261016_01` 在去除开发PATH后exit3221225781，导入表定位缺Qt5PrintSupport.dll；失败包保留。第二包从相同Qt5.9工具链补打印库及windowsprintersupport.dll，健康exit0，匿名安装验证exit0：149篇文库、1506合同、财务/税务各HTML与PPTX。17/21页PPTX压缩CRC、全部XML/关系、跨页五色结构通过；没有做全主题/全输入/逐页视觉等价判定。实际START主进程35536由本次launcher8076直接创建，WM_NULL响应、WM_CLOSE正常exit0，两者释放；原生模块枚举确认加载包内platforms/qwindows.dll并匹配manifest hash。健康/安装子进程以Job限定和回收，activeAfterCleanup=0。[包身份/失败记录/执行器](integration-20261016/package-verification.zip)保留具体凭证。

本交付是统一内部开发包，不改变生产账号或部署。用户各模块已验收，统一新包整体试用未验；原失败/待验按上表保留。PR138源码head远端两项检查FAILURE，annotation逐项确认计费/额度导致job未启动。合并后另核main祖先、PR状态和实际checks。

## 合main后核对与续做

PR138最终head d45c55d共有三项远端checks，实际均FAILURE；逐项annotations确认是GitHub近期付款/额度问题，未启动job。之前e88d两项检查是其历史head结果，不能冒充最终三项通过。整合及包凭证如实保留。

主线18a007b已fetch，20个来源均通过merge-base祖先检查。GraphQL一次读取的20个原PR状态全部MERGED且head逐项匹配，不将目录或本地分支当远端状态。app Git树56f76c024ba052c5919d0b10f04900d3c81a1bfc与e88d完全相同；合入后实际qmake/make exit0，复用已有对象、EXE仍为1ed9ad4d…，没有宣称全量重编。主线跨模块目标同样重新执行44P/0F/0S，测试PID释放。首次主线qmake因命令工作目录不正确而找不到.pro，纠正为绝对路径后正常；原错误不属于编译成功证据。

[主线核对包](integration-20261016/main-verification.zip)包含真实PR状态、祖先结果、主线构建日志、合入后回归以及最后head失败注释。交接检查点checkpoint/20261016-next-integration-closeout以18a007b为起点，文档/证据更新不改运行源码和新包。统一新包整体用户验收仍待记在Issue66；PR121后台保持未纳入、不部署。下次先核Issue66、远端main/标签、工作树和未提交文件，然后以本页固定包入口记录试用问题；旧Issue52–61不重做。清理、客户发布、部署或新增业务另按真实授权处理。
