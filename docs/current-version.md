# 当前版本与下次续做

本页维护统一源码、实际运行入口和协调地址。合并授权与来源见[Issue99](https://github.com/jmgim6276-arch/caishui-suiyue/issues/99)；此前各模块阶段保留在[整合前版本记录](current-version-pre-integration-20261023.md)，不据其历史状态选择当前源码。

## 唯一现役检查点与运行包

- 三模块整合工作区：`C:/Users/22865/Documents/CaishuiDev/worktrees/integration-three-modules-20261023`；分支`integration/three-modules-20261023`。待交付检查点`checkpoint/20261023-three-modules-evidence`，起点/整体源码回退`2030657e91e297396b04c0c3f53bd312278d2128`。是否已进入main以Issue99的远端合并回执为准；不得从源码分支名推定已交付。
- 固定来源：PR151 `f68f9d5af89f2fe0ee2e71dbf57cd8f1c37726ac`；PR152 `cc855d5bf77065f8933ffeeddff8ea55912608a6`及PR148依赖`557b82c865912b23e65a427836936c885bec2cf6`；PR153 `784d93b299376321faae870a3e24fc32a0f587af`。保留全部原提交，不squash或改写已验收历史。
- 本轮源码与旧统一Runtime已不同。尚未交付三模块整合运行包，现役完整包仍`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`；Runtime `33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。
- 旧统一包manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。5564项资料资源来源清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。源码合并不改变该包身份。
- 构建配置仍Qt5.9/MinGW5.3 i686、business_engine Release -O2，无全局-ffloat-store。报告reader需要与PR148的PDF worker配套，未来整合包不能仅替换EXE；模块包身份见各自说明。

## 当前功能与验证边界

本轮整合报告导入/内容修复、进销项生成后直接打开HTML，以及注销财报自动回填、行号排除、大额/舍入、紧凑布局和直接HTML。授权仅内部源码整合，未授权客户发布、生产部署或清理。

合并前审阅补齐两处边界：注销明确单位的短表头/长表不能默认成元；读取期间撤权后重新授权的旧结果仍须拒绝。规则审阅发现的旧版本入口已在本页纠正；金额上限重复定义为非阻断维护事项，未扩大重构。实际组合验证和遗留失败见[整合验证](integration-three-modules-20261023.md)。

模块原验收结论不自动成为整合验收。云端CI实际failure，不记通过；新整合运行包、干净Windows、全部格式与原报告严格等价仍待验。

## 新 Agent 恢复入口

1. 读取本页、[模块工作流](module-development-workflow.md)及Issue99最新回执，核对远端main、整合PR与检查点。新任务以合后已核验main固定SHA为起点；尚未取得合后回执时保留2030657历史基线，不猜测新SHA。
2. 源码与运行包分别核对。报告、票据、注销独立模块包仍保留作证据/回退，不当作三模块组合包。
3. 开工/交接执行文档门禁和流程测试；完整包首次/最后运行用独立固定source/manifest/EXE校验，不改清单消除漂移。

## 直接协调与本轮队列核对

当前协调真实threadId：`01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，已由环境及read_thread核实，登记于Issue95/PR150。旧协调`01a14461-d238-7520-8213-166ec1adb15f`仅追溯。本次整合同时把已验证新地址纳入版本入口，不再标接管待登记。

任务Issue96（注销）、97（进销项）、98（报告）与99（整合）保存最新状态。共享修改先按模块工作流协调；已确认范围连续执行，不重复索批。通知用真实会话ID，GitHub评论本身不保证唤醒。

## 回退与现场

源码回退2030657时另建工作区；运行回退整个旧统一02或各模块已记录候选。原分支、工作区、旧包、失败记录和私有样本全部保留。下一步完成整合PR合入及合后核对，再按实际整合提交准备配套候选运行验证；未验证前不得更新统一包身份。

本次交付文档/凭证base与局部回退5373bf935c44b0ec4bf671ed5f97142141a2bd86，业务源码同该提交；整体回退仍2030657e。测试生成的report-oracle-output、sample-contracts.json及scenario-registry.json留在本地，不提交为产品源码。

## 退休养老金数据模块阶段 · 2026-10-26

[Issue101](https://github.com/jmgim6276-arch/caishui-suiyue/issues/101)：用户确认沿用现有32地区平均月工资表作为2025年度当前估算数据，纠正37地区全部2025元。固定base/源码回退 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943`，检查点 `checkpoint/20261026-pension-wage-data`，独立分支codex/retirement-pension-fix-20261026，PR→main。映射和边界见[修复记录](pension-wage-fix-20261026.md)。Qt专用12P/0F/1skip（后台项），原648样本和新74地区单位请求通过；实际用户缓存路径加载3P/0F，未修改用户缓存，0截图。

本阶段Runtime候选pending；用户当前报告中心已验包的EXE源码b5885bc、manifest e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8、EXE fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11及原目录保留，5571声明项校验通过。下一步从此数据检查点另建保留原EXE/资源身份的完整候选，单列数据提交并完成前后校验和实际候选加载；后台集成另续，不改变上方统一包身份。未合并、发布或获本次用户验收。

本模块最终交付记录：`checkpoint/20261026-pension-wage-delivery`，文档base/回退 `503f25f7db1cec531a21635e8a652fc7c699325b`，覆盖上段pending候选状态。新完整数据补丁 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_pension_wage_01/START_ABSOLUTE.cmd`，桌面“退休金修复测试_20261026”；数据源码503f25f，运行EXE源码仍b5885bc、EXE仍fc8a6e10…，manifest `3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44`。5572项运行前后全匹配；实际候选/正式用户缓存路径加载3P/0F、37地区双单位及河北6678/3061.75元通过，健康实际exit0/PID释放。只替换initial并新增数据来源，无后台/新截图，原用户程序和旧包保留。[交付证据](evidence/pension-wage-20261026/delivery.json)。下一步从新桌面入口用户复测，再讨论后台数据集成；PR/head/tag/CI由Issue101交接，未合并或获本次用户验收。

用户验收更新（2026-10-26）：本会话回复“ok，验收通过”，确认上述退休养老金数据修复候选通过。验收绑定PR156交付head `2c7de5f3f9029d0fb513572558f8fddfcf8515e5`、数据503f25f、运行EXE b5885bc及同一manifest，不改变程序或包。验收记录检查点 `checkpoint/20261026-pension-wage-user-accepted`，本阶段文档base/回退2c7de5f；[验收范围及续做](pension-wage-fix-20261026.md#用户验收记录)。PR保持未合并；后台维护/集成另立后续任务，下一步讨论数据维护和客户端读取方案。历史交付凭证中的pending属于验收前快照，以本条为准。
