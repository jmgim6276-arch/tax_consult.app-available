# 税参谋桌面历史回归门禁

仓库清单 `scripts/regression_gate/catalog.json` 定义必验项。Codex 和 Antigravity 从同一份 `.agents/skills/shuicanmou-regression-gate/SKILL.md` 获取入口。发现曾修过而尚无覆盖的现象时，把匿名反例和校验加入对应组；不要用增加文档行数替代测试。

| 系列 | 可以追溯的历史修复 | 放行前核对 |
| --- | --- | --- |
| 报表导入 | 1120 `9e1042f` 处理纵向拆分的表头；`81eccc3` 保存财报元数据；#287 `f1bd0ff` 修复带空格表名和多利润表选取 | 单表、多页、季度比较页、小企业版式、唯一有效主表和歧义保护。只造版式，使用虚构名称和数字。区分解析、选表和报告入口。 |
| 操作区与字号 | `04fcc29`、#265–271，特别是 `874e59e` | 十一页加相关页；首开、还原、最大化、窄窗，100/125/150/300%，字形实绘、点击目标及响应。同屏保存前后移动或点击证据。 |
| 页底与社保 | `8c81718` | 41 页 217 项，区分只读/禁用样式；小屏首次打开社保、公积金编辑与底部合计。 |
| GIF 与财务看板 | #246 原片；`8634bb6`、#258 `ef60407`，#285 `2405385`、协调 #177 | 115 份教学、两份指定原片、22 合同热点、末帧、重播、重开。以 `8ef6731e` 作为看板视觉基准，逐帧比对无字图层。四档 DPI 检查八卡四按钮和环形绘制范围，读数滚动结束后核对真实数值和静止文字像素。 |
| Word | `97f28e6`、#259、#261–264、#266、#270、#272；1211 `b2f5b5b` | 独立进程与分段写入，152–264 字符路径、四张原表、真实 Word 打开、错误与取消、保存完整性、短锁与恢复。诊断固定在测试用户的 `%LOCALAPPDATA%\税参谋2.0\日志\Word导出`，前端生成失败仅显示“请重新尝试”。 |
| 安装、多副本与进度窗 | `3622210`、`e016001`、`b9f4753`、`fde64bc`、`90ca454`；#286 `b046d4b` | 九档 ICO、首装单入口、自定义链接、七份混装全卸载/失败重试、进度窗与无关应用焦点、“稍后”复查。区分安装器解包、安装自检及业务启动。 |
| 账号、文案、日志 | `371c57a`、1209 `c056eda`、1211 `e362a38` | 登录/会话核验拆分、可恢复错误只重试核验；去除已废弃设备文案，客服称呼统一。签名目录只读，检查 syylog。 |
| 大额计算 | 1209 `c056eda` 相对 `8ef6731` 的五份算税源文件，22 行旧阈值变更 | 十场景上限十亿；五百万上下、合法业务上限、穷举对照和 200 行混合批量输入，三个金额档的实际耗时。哨兵检测限定在算税求优逻辑。 |
| 系统与升级 | `3f5481d`、`be69512`、`0bf4ac0`、`cccbd7a`、`083a421` | 程序身份/最小权限、PE 保护、签名与冻结启动器；旧整包、增量、1209 桥梁、1210 新启动器、主动升级和失败回滚。360 厂商判定单独取证。 |
| 输入与输出边界 | 报告期间、缺失和冲突、Excel 独立构建、发票输入、报告落盘目录 | 以仓库原有静态守护交叉验证，仅在相应运行场景有真实业务证据时标记该功能实测通过。 |

## 在两种 Agent 中运行

Word 保存路径门禁模拟第三方在导出子进程交付成品时独占临时文档 600 毫秒。释放后主程序应继续完成同一次保存，并核对完整内容。持续占用、主动取消和回执不符仍须终止保存。

Word 进程门禁用实际业务程序的单次子进程，在普通目录及新建的重定向目录分别生成第一份报告，检查坏输入之后的继续导出。以同一匿名输入核对长度、SHA-256、ZIP、四张原表、图片及真实 Word 回读；记录每份耗时。另以正式桌面文件名调用导出，在 64 位助手存在与缺失时均须生成文档且未启动常驻助手。交付包仍包含的 64 位程序另做安全属性与兼容测试。

1212 之后的 Word 安全门禁检查封包待签目录与实际安装目录中的 `program/runtime/native64/word-export-worker.exe`。文件必须为 AMD64，保留版本资源，启用 ASLR、DEP、LAA，含可用的 DIR64 重定位和 ID 1 的 asInvoker 清单。Word 导出与真实 Word 回读也使用同一目录的子进程。CI 对实际编译的 EXE 运行 `python -B tests/word-worker-hardening-test.py <exe>`，逐项破坏样件验证门禁会失败。

可用 `python -B scripts/regression_gate/history.py --ref HEAD --out <D盘新文件.json>` 重建历史索引。首次以 `f9be24e` 为基线查到 810 个可达提交，标题命中修复/回归等词的有 271 个。索引仅保存 SHA、标题内出现的 PR 引用及按变更路径匹配的候选测试组。此索引用于查漏，每条修复的业务行为仍需通过针对性测试证明。

Windows 使用本机 Python 3.11+。配置文件放在 D 盘仓库之外；顶层用 `visual`、`desktop`、`reports`、`finance` 分别指向只读工具链、程序和 D 盘隔离测试资源，并设 `evidence_root`。这些配置不可指向真实客户档案、生产账号或生产服务。首次接手可读取已配好的 `D:\CaishuiDev\regression-field\local.json`。没有工具链、已安装历史版或可用的 Windows 桌面时，记录缺项。

```powershell
python -B scripts/install-regression-skill.py --profile D:\CaishuiDev\regression-field\local.json
python -B scripts/install-regression-skill.py --check --profile D:\CaishuiDev\regression-field\local.json
python -B scripts/shuicanmou_regression_gate.py run --config D:\CaishuiDev\regression-field\local.json --program $ProgramDir --out $NewEvidenceDir
```

新证据目录必须不存在。总门禁执行视觉、报表、桌面、算税和现场五组，校验源码、业务 EXE 及 program 全树，保存每项状态和证据 SHA-256。`field.build_receipt` 指向构建回执，其 sourceCommit 和 businessPeSha256 必须对应 Qt 输出及实际 program；运行源码改变后要重新构建。脏工作区允许查错，不能据此封包。历史业务验收只作对照，放行须保留本轮回执与关联文件。

## 自动执行及放行

- 每次改完代码或资源，两种 Agent 都运行完整命令。新克隆先运行安装命令登记本地 Git hook；已有 hooks 需要串接，安装器会保留原配置。
- 本地 post-commit 每次提交后自动运行全套。pre-push 绑定源码与运行目录，复验已有全绿回执或运行全套。普通评审分支可提交带失败证据的工作以便修复；门禁阻止这种提交推到本地所管理的集成、主线和发版引用。CI 单独测试门禁自身。测试通过与远端 CI 是否实际启动分别记录。
- 自 1211 起，使用公司正式密钥的 `seal-managed` 读取 `--regression-receipt`。只有“成品七起点升级”和“360 默认防护实装”可以在还没有本提交安装器时记为待成品；这只允许制作候选。其余检查（包括旧读取器及升级事务）须先通过。来源不符、证据被改、业务文件或资源不符均退出。原有签名、DPI 和冻结启动器核验继续执行。
- 对同一成品可在配置的 `field.antivirus_install` 指定 D 盘见证回执，填写 schema=1、source、installerSha256、product=360、antivirusVersion、带时区的 observedUtc、cleanWindows/defaultProtection/exclusionsAdded 与 observations。install/firstLaunch/secondLaunch 三阶段记录 success 和 alertCount。保存去身份化记录，切勿上传客户现场原图。官方复核和测试机见证分开登记。
- 上传前运行 `python -B scripts/shuicanmou_regression_gate.py release-check --help` 查看参数。针对实际安装目录重新跑全套，将该回执连同真正交付的安装包、启动器、公钥配置、两份签名及 blobs 传给 `release-check`。它只做离线核对，无发布操作。网页后台能否强制执行需由服务端另行部署，不能用本地技能声称线上已有此限制。
- 遇到失败要记录能重现的输入结构与阶段。不得把客户 PDF、名称、金额或原文件路径写入仓库、Issue、测试输出或 Skill。交付时区分干净 360 机器实测、隔离模拟、源码检查、历史证据。

本清单侧重已校正的重复故障。旧整套 smart-tax 测试曾有既有失败与跳过，不能用本页的专项通过数替它销账。取消 Edge 压测也曾出现一次超过 15 秒的记录，后续提交保留原门槛，保留失败及串行/并行对照证据。

Word 路径专项须在 Windows 实测成品独占 0.6 秒及 2.6 秒后恢复、取消与持续占用有界返回、短路径 TEMP 无法作为目录时通过私有位置实际生成文档、陈旧 Edge 安装项之后仍能找到受支持的安装。
持续独占首份临时成品须在新任务自动恢复一次；两个任务均被占用须有界失败，授权改变时不得重做。

## 2026-12-13 补充验收

- 财税体检初次显示、生成财务与税务 HTML/PPTX 后不出现第二个打开按钮，仍应只自动打开一次。报告中心首次导入和补充相同资料后，保留上传、查看、清空，不创建文件备注入口或弹窗。由 financial-review-visual-test、input-feedback-test 及专项 analysis-result-flow-test、report-upload-guidance-test 验证。

- Word 使用合成原表，在正常环境和 Windows 的 DetectorsAppHealth 兼容标志下分别验证两种渲染进程。报告必须带完整校验回执。读出 DOCX 内部 PNG 核算左上、右下色块像素和图外长标签，不能只数图片。机器配置 reports.image_python 指向装有 Pillow 的 Python，默认使用门禁解释器。
- 进销项在票据处理和报告中心分别核对 50,001 张发票的笔数、金额与税额，测试 200,001 行及跨文件重叠。保留损坏工作簿、容量、财务原表和用户取消保护。超出 Word 原表容量时须先确认，禁止无提示截断。
- 同时验证 Windows 四档缩放最大化无留白、备注样式、上传及误操作提示。错选、无效拖放和取消不得破坏已有输入。
- 现场仍需在原故障电脑从报告中心直接生成 Word 并核实图内文字、正文与原表。任何阻断均停止分发。
