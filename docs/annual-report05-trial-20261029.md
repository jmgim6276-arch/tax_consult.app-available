# 年薪修复与报告中心 05 独立试用组合

关联 [Issue104](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104)。用户已确认按方案修改；协调授权固定版本组合试用包。组合 [Draft PR164](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/164) 目标 codex/report-center-batch-import-20261028，依赖 [PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161) 与 [PR163](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/163)，均未合并。

## 当前结论：用户已验收，待具体整合授权

2026-10-30用户在本任务会话明确反馈“验收通过”。范围为本包的年薪规划社保/公积金即时回显和顶部11页签文字裁切修复；[Issue104验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104#issuecomment-6513482010)及[PR164登记](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/164#issuecomment-6513594426)为当前验收记录，协调已确认。此前“待用户验收”的交付凭证保留为历史快照，不回写或覆盖。

文档检查点 `checkpoint/20261030-annual-report05-acceptance`，base/文档回退 `b8dc5eeb662f72ecf596bd236e9f1ce5f125921b`，Runtime unchanged:`f6d95c1aee8672870d994c4b5539037fc5a61ceb`。本轮仅同步版本和模块说明，固定01包及下述source/manifest/EXE身份保持不变。PR163/164继续未合并，待具体整合授权；报告客户模板新需求独立待反馈。

源码检查点 `checkpoint/20261029-annual-report05-trial-source`，runtime source `f6d95c1aee8672870d994c4b5539037fc5a61ceb`，base/回退 `54670d95572a04465e9d71b7b4b8e3e9ae59990f`。仅叠加固定 f83e1b9 的 app/smarttaxworkspace.cpp/.h 和 tests/smart-tax-test.cpp，规范化换行后逐文件字节相同。与报告 runtime92cd5d2 的 app 差异也仅两个 workspace 文件。未追入后续报告模板修改。

独立 worktree/branch 为 annual-report05-trial-20261029 / codex/annual-report05-trial-20261029。私有证据根 `C:/Users/22865/Documents/paseo/evidence/annual-report05-trial-20261029` 含原始命令、输出、失败、对象身份和封包脚本。源码阶段新增说明被 PowerShell 管道编码误写为问号，本交付阶段按 UTF-8 修正，不重写源码检查点或 runtime 身份。

## 完整包身份

独立包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261029_annual_report05_01`，包根 manifest.json。source 为上述 f6d95c1，manifest SHA256 `6d42d5e0d277d0c97a81af8d611955131f6cd8dc61c7e69ac2673f9f20749208`，program/caishui-ui-shell.exe SHA256 `7ea921f0ea64cb097ae046fff0773a8f387da1256d37a08ce74527a3c4c8c59c`。不以文档交付 head 冒充 EXE 来源。

Qt5.9/MinGW5.3 i686 Release business_engine -O2，未加 ffloat-store。重新编译 workspace、MainWindow、workspace moc，复用报告05未改的147个依赖对象，完成整个业务 EXE 链接；不是全量干净重建。详见 business/build-receipt.json、cache-provenance.json。

5572项中仅业务 EXE 改变，其他5571项精确沿用05。excel-parser SHA256 `5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b`；pdf-parser `369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d`。养老金503来源 `503f25f7db1cec531a21635e8a652fc7c699325b`，initial.json `f121aa0ded291aee227c1dae982d0ee531f855869cc0b6b0cb60bf30e2977aec`、provenance.json `4448f073b9cb35b95f0d974f0ea3efa61350f802c0b070f3e1c9ee6aa71e3482`。全部资源明细在 preserved-report05-files.json。

## 验证与限制

组合年薪同源原生 helper 使用本包规则和资源：15P/0F/0skip，其中一个 slot 精确比较88项原始 payroll/table oracle；不是15加88个测试。覆盖自动预览、失效、隐藏/关闭再显示 ABA、单位与规则、手工公积金、正式结果不被预览覆盖、11页签实际绘制文字边界。

报告原15P加真实点击往返1P，共16P/0F/0skip。覆盖权限、生成/取消/参数修改、默认打开失败保留文件、1366×768布局及报告768/年薪828最小高度恢复。外部新增 probe 首轮15P/1F：对仍为 currentRow 的行调用 setCurrentRow 不会发送导航信号；改实际鼠标点击后通过，产品未改。失败 result-report.json 与 probe v1 源码保留，最终 result-report-v2.json。

匿名资料通过同源 MainWindow/ReportCenterPage、本包真实 workers 和实际 Edge 生成 HTML、Word：3P/0F/0skip，八章节、表格列及有序图片身份断言通过。输出位于包外 word-output；不重新宣称原报告全部版面已验收。header/ui-shell 静态检查、workflow11项通过。误用不存在的 .py 静态命令失败保留，改仓库现有 .ps1 后通过。

2026-10-29机器验证：实际包 EXE health exit0、CHECK_COPY exit0。sky 与 cua 均报 native pipe unavailable，Agent未完成实际 EXE 交互或视觉检查。隐藏启动 PID472 曾显示 splash、响应后主窗口属性为零；校验其路径后终止当轮无输入的472，重新正常启动 PID26120。实际主窗口“凯旋创智财税专家v3.  v0.2.0.914”、handle2432390、Responding true。此为启动/响应证据，不等于Agent实际 UI 交互；2026-10-30用户的验收反馈另记于上节。

2026-10-29运行前 package-before.json、运行后 package-after.json 均按同固定 source/manifest/EXE 验证5572/5572通过，未声明 program 文件为空。原05前后 report05-before.json / report05-after.json 也均5572/5572通过。实际新包启动进程472、26120均已在精确路径校验后终止，仅为当轮无输入测试；当时原05 PID25332仍运行且未操作。处置证据 process-disposition.json。2026-10-30用户已验收本次两项修复，干净 Windows 验证仍未完成。

源码 f6d95c1 的三次 CI 均 completed/failure；PR run40869731763、job123433422110 无 steps，日志404 BlobNotFound，原因未知。旧交付b8的远端branch/PR164 head/peeled交付tag一致，三次CI40886822308/40886813430/40886813645均failure；PR job123492671729无steps、日志404，原因未知，见[交付回执](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/164#issuecomment-6498802025)。本轮文档head的实际CI在新的PR164交接评论单独记录。

## 回退与后续

保留原报告05包及旧入口：runtime source `92cd5d289793cf71f933fad25a60fa8de04891bb`，manifest `c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7`，EXE `63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc`。原包只读前验5572/5572通过，report05-before.json。

新桌面目录 `C:/Users/22865/Desktop/报告05+年薪内部试用_20261029`，启动脚本为“启动报告05+年薪内部试用.cmd”，指向独立01包，配套校验脚本、说明及身份文件；旧入口保留。协调独立5572/5572及远端/桌面身份核验后已交用户，见[协调核定](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104#issuecomment-6498722098)；用户现已验收上述两项修复。

原交付文档检查点 `checkpoint/20261029-annual-report05-trial-delivery`，base/源码回退 f6d95c1，Runtime unchanged:f6d95c1。该阶段仅说明、证据及 UTF-8 文档修正；EXE不以文档head重建。精简回执见[历史证据目录](ui-redesign/evidence/annual-report05-trial-20261029/README.md)。当前下一步为等待具体整合授权；用户验收不作为CI通过、已合并/已整合、干净Windows验证或客户发布依据。旧包、独立01及历史失败凭证保留。
