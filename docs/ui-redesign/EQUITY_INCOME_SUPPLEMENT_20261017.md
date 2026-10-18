# 股权分红转让补充 R6–R9

原任务 [Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89) / [PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144)，在 `fb4bd4fce763968baf172f3c47a386e5a7d528fb` 上续做，分支/目标分支不变。用户提供《模块说明/股权分红转让/股权分红转让.txt》，只覆盖以下对应旧要求，R1–R5其余要求继续。

| 需求 | 实现与证据 |
| --- | --- |
| R6 删除顶部返回及底部原版说明 | 删除控件/连接；侧栏“智能算税”、Escape、跨页返回仍通过导航测试 |
| R7 结果栏不显示参数清单 | 仅在界面呈现时截去“本次参数（金额：元）”及其后内容；18种有效身份/模式组合的其余正文逐字匹配原输出；导出HTML仍完整、逐字保存 |
| R8 结果放大并有颜色 | 正文从13px改为16px微软雅黑UI，标题蓝色、数字绿色，保留白底和原文；测试实际字体及文档字符颜色，两尺寸布局/无横向裁切 |
| R9 不需要个人股东分红板块 | 不再构建该页签，保留股权页分红/转让；旧个人分红搜索显式设mode0/investor0/target0，防止沿用企业/转让状态；原个人分红数值对照通过，普通入口保留草稿 |

共享 [协调许可](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89#issuecomment-6234887789) 限定 mainwindow.cpp qgq dispatch及本模块current-version追加。没有修改shared Session、workspace、engine、全局样式、资源/构建清单，也未删除其他板块的说明入口或原分红计算引擎。

本次实际离屏10P/0F/0S，包含162原文指纹、18有效组合、大小窗口四态、颜色/字号、删入口/页签、参数显示/导出分离、旧分红兼容、输入失效/权限/导航；跨模块21场景两尺寸44P/0F/0S，九项静态全部exit0，完整business_engine Release -O2编译exit0。原生全私有11P/0F/0S（包含Qt保存取消/确认、逐字HTML保存），2026-10-17 23:05:03.206–23:05:12.710，9502ms，PID24416真实exit0、已释放、未强停，PNG增量0。历史失败和PNG颜色配置警告保留。

截图：历史2/2、上一版追加2/2（16图）均保留。已询问本次一轮4图，用户尚未答复时不拍新图；本次没有视觉通过结论。原生功能及无截图布局检测继续。

Runtime `f2efcaa262ec17ae9b26680c3616bec090d0ab7b` / `checkpoint/20261017-equity-income-supplement`；本次文档交接检查点 `checkpoint/20261017-equity-income-supplement-handoff` 不改变运行源码。

新02唯一入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_02/START_ABSOLUTE.cmd`。manifest SHA256 `aecab9edce75ac8aed37b62359817ba0488a4d222339c79e6b50322a4c36e9f8`，EXE SHA256 `6b94a19f25acc5957f804f31ec9ae8212519508f2e833f1e34b4fc08b5f8564a`。5561文件组包及运行后全量长度/hash核验通过；仅替换业务EXE并重建清单，worker/资料/PPT/Qt依赖沿用已核验existing_fix_02。

仅系统PATH/offscreen健康exit0，PID25520已释放。实际START原生0图启动 I89-PACKAGE02-20261017-B01：2026-10-17 23:20:58.236–23:21:00.886，2647ms；wrapper2488/app25568均exit0，主窗口正常响应关闭、全部释放、未强停，包内qwindows精确路径及SHA256 `1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f` 匹配。

[本次证据归档](evidence/equity-income-supplement-20261017/verification.zip)、[逐文件hash索引](evidence/equity-income-supplement-20261017/index.json)、[新包身份](evidence/equity-income-supplement-20261017/package-identity.json)。本次没有重跑四报告安装验证；旧01对应证据只适用于旧运行源码，不扩大为新02报告等价。旧01候选（Runtime539a46e、manifest590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c、EXEa3127fbe215e94db37cbba4bb737d6241b65b61d0d271e6c1af1b7fb6578de48）原样保留；统一existing_fix_02不变。

源码远端Source checks为FAILURE，run39044333267的job117429948209无steps/logs，不记CI通过；最终文档head另外实核并记PR/Issue。下一步用户打开新02入口试用。源码回退另建工作树固定fb4bd4f，运行回退旧01整目录；统一包回退仍existing_fix_02。自测不代表用户验收，不合并、发布或清理。

## 2026-10-18 R10：结果去包装标题

用户明确要求结果栏不展示“股权分红与转让”、原版源码恢复/业务复核提示及“原版计算过程与说明”。只移除开头精确匹配的三段包装文字，不以模糊关键词删业务正文；其他正文逐字比对，公式/数字/完整HTML导出保留。删去这些标题的专属格式，业务正文仍16px、数值绿色；R6–R9其他要求不变。

沿591d84b288f096841d5f4b64489c75fa4a537957续做，仅qgqdlg.cpp和私有测试，无共享产品修改。源码检查点checkpoint/20261018-equity-result-body。当前离屏10P/0F/0S（162原文指纹、18组合、精确隐藏/完整保存、导航权限/两尺寸布局），ui-shell静态exit0，完整业务Release编译exit0。原生11项保存/新03实际START待集中串行核验；不新增截图，历史预算不变。02及更早包保留，候选03待生成；下一步完成新包身份与原生核验后交用户试用，不合并发布清理。
### R10最终交付

新入口：C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_equity_income_03/START_ABSOLUTE.cmd。Runtime17c5a78a7c7bd5bd19caf5461ebcea2553378c6e / checkpoint/20261018-equity-result-body；交接文档检查点checkpoint/20261018-equity-result-body-handoff不改变运行源码。manifest SHA256 2e4cf2b124a2b8ecdd518e9857027382fb7daa7c2d2efb93dc2dbc8942a31025，EXE993053217ef579f3d15918e60154a090930f9128ba6890b5aeba2f9891732b28；5561文件组包及启动后全量核验通过，最终构建EXE与包内hash一致。系统PATH/offscreen健康exit0，PID23224释放。

2026-10-18原生11P/0F/0S、PID12156 exit0，13:51:27–13:51:35，8707ms；实际START wrapper21912/app22940均exit0，13:51:36–13:51:38，2234ms，窗口响应及包内qwindows路径/hash匹配，所有PID释放、未强停、PNG0。两段串行约11.45秒。本次未新增截图，不声称视觉验收；原历史及已用新增预算保持。当前无共享导航修改，上一版跨模块44P/九静态/四报告等历史证据不冒充本次重跑。

证据：[R10归档](evidence/equity-result-body-20261018/verification.zip)、[hash索引](evidence/equity-result-body-20261018/index.json)、[03包身份](evidence/equity-result-body-20261018/package-identity.json)。最终远端head/tag/checks在PR144/Issue89实核记录；下一步用户打开03试用结果正文。源码回退591d84b另建工作树，运行回退02整目录；旧包/统一包保留，不合并、发布、清理，不记用户验收。