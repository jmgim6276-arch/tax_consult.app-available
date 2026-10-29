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

## 年薪自动回显与工资页签模块阶段（2026-10-29，未整合）

[Issue104](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104)已获用户方案确认及协调范围ACK。独立工作区 `C:/Users/22865/Documents/CaishuiDev/worktrees/annual-planning-20261029`，分支 `codex/annual-planning-20261029`，[Draft PR163](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/163)目标main；固定起点/整体源码回退 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`，已由Issue99及远端确认。当前模块检查点 `checkpoint/20261029-annual-preview-visibility`，本阶段base/局部回退 `0e0765e74986bfbfc676f970f43dba924b9ddccf` / `checkpoint/20261029-annual-live-deductions-tabs`，前阶段保留，不改写历史。

本分支确认配置后的年薪社保/公积金在停止输入约300ms后按原规划引擎自动回显，正式结果仍点测算后显示；单社保手填、旧任务/权限/规则隔离保留。工资分类11页签统一14px测量与绘制。协调审查后补齐隐藏/快速恢复同workspace的旧回复隔离，隐藏停止计时器，返回仅在无正式结果时重新排预览，输入与正式结果保留。最终原生定向15通过（其中一个槽内含88原工资基准）、Qt125/150%各5通过、头文件/UI静态检查及增量业务EXE链接通过；前阶段九静态证据保留。两张真实Qt集成截图、首次失败、对象来源及未验范围见[模块交接](ui-redesign/ANNUAL_LIVE_DEDUCTIONS_20261029.md)。

模块Runtime为 `pending:checkpoint/20261029-annual-preview-visibility`，尚无新完整包/用户验收。本机最新链接EXE SHA256 `feed9646713262ed8a6d39fe82adea07c57bfe896b63f79fd512779b3cfcc114` 不替代运行交付；统一旧02及上文manifest/EXE身份未变。已验报告05仍独立保留（运行源码92cd5d2、交付54670d9，未合链），本分支不叠加报告链。下一步核验模块Draft PR head/tag/实际CI并复核隐藏/返回审查项，再协调独立组合候选，不覆盖05、不合并或发布。
