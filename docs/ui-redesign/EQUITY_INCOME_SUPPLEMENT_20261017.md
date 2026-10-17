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

本阶段源码检查点 `checkpoint/20261017-equity-income-supplement`，新02完整候选待生成与身份验证。旧01候选（Runtime539a46e、manifest590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c、EXEa3127fbe215e94db37cbba4bb737d6241b65b61d0d271e6c1af1b7fb6578de48）原样保留；统一existing_fix_02不变。

下一步完成本次原生保存/独立02包验证，更新同一Draft PR后交用户试用。源码回退另建工作树固定fb4bd4f，运行回退旧01整目录；统一包回退仍existing_fix_02。没有用户验收、合并、发布或清理授权。
