# 年薪修复与报告中心 05 独立试用组合

关联 [Issue104](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104)。用户已确认按方案修改；协调授权固定版本组合试用包。组合 [Draft PR164](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/164) 目标 codex/report-center-batch-import-20261028，依赖 [PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161) 与 [PR163](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/163)，均未合并。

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

实际包 EXE health exit0、CHECK_COPY exit0。sky 与 cua 均报 native pipe unavailable，未完成实际 EXE 交互或视觉检查。隐藏启动 PID472 曾显示 splash、响应后主窗口属性为零；校验其路径后终止本轮无输入的472，重新正常启动 PID26120。实际主窗口“凯旋创智财税专家v3.  v0.2.0.914”、handle2432390、Responding true。此为启动/响应证据，不等于实际 UI 交互。现有报告05 PID25332未操作、未终止。最终进程处置及前后清单收尾另补。

运行前 package-before.json、运行后 package-after.json 均按同固定 source/manifest/EXE 验证5572/5572通过，未声明 program 文件为空。原05前后 report05-before.json / report05-after.json 也均5572/5572通过。实际新包启动进程472、26120均已在精确路径校验后终止，仅为本轮无输入测试；原05 PID25332仍运行。处置证据 process-disposition.json。尚未用户验收或干净 Windows 验证。

源码 f6d95c1 的三次 CI 均 completed/failure；PR run40869731763、job123433422110 无 steps，日志404 BlobNotFound，原因未知。交付 head 的远端身份与 CI 另查。

## 回退与后续

保留原报告05包及旧入口：runtime source `92cd5d289793cf71f933fad25a60fa8de04891bb`，manifest `c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7`，EXE `63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc`。原包只读前验5572/5572通过，report05-before.json。

新桌面目录 `C:/Users/22865/Desktop/报告05+年薪内部试用_20261029` 已独立准备，启动脚本为“启动报告05+年薪内部试用.cmd”，指向独立01包，配套校验脚本、说明及身份文件；不替换旧入口。协调独立核验完成前不给用户新入口。

交付文档检查点 `checkpoint/20261029-annual-report05-trial-delivery`，base/源码回退 f6d95c1，Runtime unchanged:f6d95c1。本阶段仅说明、证据及 UTF-8 文档修正；不是从交付 head 重建的 EXE。精简回执见[证据目录](ui-redesign/evidence/annual-report05-trial-20261029/README.md)。下一步协调独立核验远端PR/head/tag及完整包，再供用户试用；不清理旧包、历史失败或客户发布。交付 head 的即时 CI 状态在 PR164 回执单独记录，不能沿用源码结果冒充。
