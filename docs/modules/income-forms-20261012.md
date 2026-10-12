# 多形式领收入：完整四卡与扣除弹窗

关联 [Issue #57](https://github.com/jmgim6276-arch/caishui-suiyue/issues/57)、[父任务 #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。目标和[共享范围确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/57#issuecomment-6121463715)来自 2026-10-12 用户四张对比图；用户随后确认专项只回填月度专项附加扣除。模块执行会话 hellish-bobcat，整合协调 slick-emu。

## 实现与边界

- 仅修改 `income-forms`：原先 `CompactCardPreview(...,4,true)` 截成四行，工资缺税后到手，其他三卡缺税负率、税后到手及个人缴费/条件说明。现在按原引擎四个分段全文展示，保留每段文字和数字，去掉结果框内额外标题；通用摘要和居间费六卡不变。
- 四卡固定在两列两行，保持蓝白配色；本页直接显示结果，取消本页揭示动画。仅本页根据实际文档和 viewport 尺寸选用 15—11px 字号，保留所有段落，不以截断或隐藏滚动条冒充完整显示。数字输入右对齐，独立单位和底部资料保持同屏。
- 社保按钮复用 `SocialContributionDialog`，确认后回填固定月度个人社保、公积金预览金额；专项按钮复用 `DeductionItemsDialog`，只回填 `monthlySpecialCents`。面板总额中的其他/年度扣除不转入本页。没有添加工资联动或改变四种原公式。
- 两类确认状态只保存在本页私有成员，不借用年薪的 `m_socialRules`/`m_deductions`；取消不改值，手工编辑解除对应确认状态，切页保留本页输入，配置过期或权限失效拒绝测算，旧结果清除。新增控件/文档设置只作用于本页新建的输入及四个结果浏览器，退出时原生命周期删除这些控件，不向所有其他页面施加全局复位。
- 原引擎、历史函数、金额/税率字段、解析器、保存 HTML、mainwindow、全局样式、构建与资源清单均未改。`app/historicalsmarttaxdialogs.cpp` SHA256 保持 `f2e6dec85c2a55206da27b2ee777ce18ce497918f362dfa9f3443596f7035a16`。

## 同输入验收样本

年收入 300000 元；县城/镇；月社保 2011.28、月公积金 2112.48、月专项 5833.67 元；非工资方式不缴社保/公积金；单位额外承担勾选；劳务按月发；核定率 1.5%、免税额 20000 元/月；查账成本 20000 元。

| 模式 | 核对值（元） |
| --- | --- |
| 工资+年终奖 | 月工资 22000.00、年终奖 36000.00、个税 7011.08、税负 2.34%、税后 243503.80 |
| 劳务 | 增值税 2970.30、附加 74.26、个税 8234.55、合计 11279.10、税负 3.76%、税后 288720.90 |
| 核定个体户 | 合计 450.00、税负 0.15%、税后 299550.00 |
| 查账个体户 | 合计 9749.60、税负 3.25%、税后 290250.40 |

用户图左侧使用不同社保、专项、地区及成本，不能把两图数值差异当同输入公式差异。新增测试从相同原函数生成完整预期段落，与每个结果框全文逐段比较。

## 本轮实际验证

- 新全文测试先红：旧工资卡缺 `税后到手：243503.80 元`。修正后新两项 Qt 测试通过，包含三个缴费模式、单位额外承担、一次/月发劳务、160 万长条件说明、500 万上限、零/负数/个人社保边界及元/万元；文档完整、所有祖先可见矩形、滚动范围 0、滚轮不移动、较大窗口、自定义弹窗确认/取消/过期/拒绝及年薪状态隔离均有实际断言。
- 全量 Qt：**58 Pass / 0 Fail / 1 Skip**，唯一 Skip 为按需批量工资截图。覆盖 54 场景、3564 原数值函数算例、8745 原对话框算例、1307 原对话框完整输出、414 优化/对话框输出、924 行业表输出、88 工资/表格输出；既有年薪、社保、专项、批量、资料等消费者断言保留。
- 首轮完整测试在嵌套 build 目录运行时出现 1 个样本相对路径失败、2 Skip；按约定 `build/smart-tax-test` 目录并指定已有 Excel worker 后复测至上述结果，没有修改/跳过原断言。初始 PS qmake 日志把正常 stderr 提示当终止错误、第一次新测试使用了较新 Qt wheel 构造签名，均修正命令/测试适配后实际重编；不把这些尝试记为通过。
- 九项静态检查全部 exit 0。PowerShell 脚本初次受进程执行策略限制，后续按单次 `powershell -ExecutionPolicy Bypass -File` 运行，不改机器策略。静态检查不替代原生编译/运行。
- Qt 5.9 / MinGW 5.3 i686 `business_engine` Release `-O2` 实际编译 exit 0；CXXFLAGS 无全局 `-ffloat-store`，注销报告既有单文件 `-fno-float-store` 规则保留。业务 EXE SHA256：`6678652b9cbd69a357025f0f4b54b95fcb4150abf645733fc5ad64474c719f80`。
- 本页原生视觉 **1/2 轮**：一次批次六图覆盖 1248×828 空态/参考样本/长说明、1360×860 参考样本和两个弹窗；实际测试 4 Pass/0 Fail，已检查完整文字、四卡、输入单位和底部同屏。来自同界面源码 Qt 测试程序，测试 EXE SHA256 `fd983eb7481d6b32cc9ae92664a744ed11d053320d64dad05b4e64b0542dc29a`；不是已交付包 EXE 直接截图。机械扫描 C++ 返回空项，不能当 Qt 视觉质量证明。
- Qt scale 1.25 / 1.5 无截图定向回归各 4 Pass/0 Fail；这是 Qt 覆盖参数，不证明真实 Windows 高 DPI 验收。

复现：在独立 build 目录用同 Qt kit 构建 `tests/smart-tax-test.pro CONFIG+=release` 和 `app/caishui-ui-shell.pro CONFIG+=release CONFIG+=business_engine CAISHUI_APP_VERSION=0.2.0.914`。全量测试的运行 cwd 使用 `build/smart-tax-test`，设 `SYY_SKIP_CAPTURE=1`、`SYY_LIBRARY_PATH` 指向已验收包文库、`SYY_EXCEL_PARSER_PATH` 指向其 worker；只有指定 `SYY_INCOME_FORMS_CAPTURE_DIR` 才捕获本页六图。不要无意打开其他模块截图环境变量。

## 源码检查点与候选

- 固定祖先 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，实际独立 worktree/分支 hellish-bobcat。
- 本源码阶段标签预定 `checkpoint/20261012-income-forms-source`；实际 SHA 通过标签解析，PR 目标 `codex/integrated-financial-payroll-20261010`，声明 PR103 OPEN/Draft/未合入依赖。远端 PR/标签验证在后续候选交接中补齐，不沿用 PR103 的 checks 当本模块新 head 结果。
- 模块完整候选拟使用 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_01/START.cmd`，此源码阶段尚未装包验证，Runtime 为 pending；继承统一 `_02` 清单文件，只在新目录替换实际重编 EXE，逐件重新哈希，保留全部文库、workers、Qt/PDFium/PPT 和两份工资配置。
- **统一已验收包不变**：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`；运行源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。

## 明确的保留与下一步

已有三条资料仍无明确原文对应：左栏“核定个体户如何计算个税”、底部“工资劳务报酬缴税对比”和“个体户老板又在其他公司上班，个税如何缴”。保留既有禁用说明，不绑定相似标题文章或补造正文；本轮没有扩展资料资源任务。既有 libpng 色彩配置 warning 保留，无新业务失败。

本轮不证明现行税务政策、全部原版报告等价、生产账号、干净 Windows、真实系统高 DPI 或客户发行。内部候选的用户验收尚待用户试用；没有合并、清理或覆盖授权。

下一步保存源码提交/附注标签和 Draft PR，核对独立候选实际 EXE/manifest/源码身份、健康/安装/资料及本页实用行为，补交接记录和真实远端检查。源码回退固定祖先另建 worktree；候选运行回退 `_02` 整目录，不能只覆盖 EXE。

## 最终源码状态防护（2026-10-12）

交付前新增确定性用例：在点击测算后、GUI 接收 worker 返回前更新配置版本。旧实现缺返回阶段的本页版本检查，实际录得 2 Pass/1 Fail。现在 `CalculationFinished()` 仅在 `income-forms` 成功结果分支再次核对两类私有快照，过期时保留空结果/禁用导出，不改变原金额计算或其他场景。

最终重新编译并完整运行：58 Pass/0 Fail/1 按需批量图 Skip；九项静态再验通过。第二轮同批次六图已逐一检查，参考样本及长说明仍完整同屏，实际测试 4 Pass/0 Fail；本页视觉预算 **2/2 用尽**，不继续自动捕图。图片仍来自同界面源码 Qt 测试程序，不称包内 EXE 图。

源码状态防护阶段标签预定 `checkpoint/20261012-income-forms-state-guard`，阶段起点为 `2de3f5ef0e1960fd568dadc571ecb3715146f698` / `checkpoint/20261012-income-forms-source`，固定祖先仍为 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。最终业务 EXE SHA256 `00ba40ecfdc6f9e1133f860a404df316a89ba39b782f0cdaa32c6a881a5af8c1`，测试 EXE SHA256 `0599c3045bab95fbcae093f81eedecc70f77f6471a53b1052b6641878863d505`。

[Draft PR111](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/111)承接各阶段，目标及 PR103 未合入依赖保留。首个模块 `_01` 候选已通过健康/安装四报告和实际 START 创建窗口，但因缺此返回阶段防护而保留为先前候选，**不作为最终交付**。最终独立目录拟为 `C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_02/START.cmd`，此阶段待装包验证。

归档编译日志转为 UTF-8 后暴露 GCC 原输出尾空格，源码阶段提交未拦截该检查失败；本阶段仅规范化归档日志行尾空格，`git diff --check` 已通过。原始本机日志和源码阶段标签保留，不改写历史或隐藏诊断。统一已验收 `_02` 不受影响。

## 原版文字与算式疑点（不作政策判断）

完整显示长说明后可见：查账个体户增值税原文写“(不含税收入-90万的部分缴纳)”，但 `FormsBooks` 的原算式为 `dzsr/1.01*0.01`，未减 90 万。合成 160 万输入显示增值税 15841.58 元；若只按该句字面减 90 万，则为 6841.58 元，相差 9000.00 元。这里只记录同一原函数内部文字/算式不一致，没有据此判断现行税法或修改数值/原文。修正须用户另行确定业务口径及规则来源，不混入本次前端恢复。

## 最终独立完整候选交接

本页最终试用入口：`C:/Users/10255/Documents/财税分析工具验收/多形式领收入_蓝白完整结果_20261012_02/START.cmd`。启动后进入智能算税 → 工资个税规划 → 多形式领收入；使用上方同输入样本检查四卡、社保/专项编辑、清空/改参与切页返回。专项窗口面板总额含其他/年度项目，本页只按用户确定的月度专项回填。

- 实际运行源码 `d76b257458a82da16a6eb7181cf2f9b9b97571c8` / `checkpoint/20261012-income-forms-state-guard`，业务 EXE `00ba40ecfdc6f9e1133f860a404df316a89ba39b782f0cdaa32c6a881a5af8c1`。
- manifest SHA256 `51cec5353cbaf64d26a6991258d553b12b098865751d8cabf300d3368c3c815c`；包继承统一 `_02` 的全部清单资源，只替换新目录中的程序，并追加本页验收说明。**5521 运行文件 + 3 辅助文件 = 5524 项**实际长度/SHA256 全部相符，0差异。统一资源基线 manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`；原资源来源 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38` 保留。
- 真实候选在 PATH 去开发工具条件下使用 Windows Qt 平台插件：健康 exit0、安装/匿名工作簿财务与税务 HTML/PPTX 四实物 exit0，确认149文章/1506合同及随包 PPT 运行时。健康/安装通过不作为四报告严格原版等价证明。
- 实际 `START.cmd` 已启动本候选主窗口，路径与源码 manifest 相符，创建 PID26984、标题含 v0.2.0.914，后续轮询仍存活；没有将这次启动观察说成包内本页操作或截图。外部 UIAutomation 不提供 Qt5 子节点，未猜坐标、未用这一限制替代本页 Qt 工作流测试；本页视觉证据仍是最终同界面源码测试程序的第二轮六图。
- 首个模块 `_01` 和统一已验收 `_02` 均保留；本模块候选不改统一已验收入口/结论，未修改其 manifest/EXE。当前交接为文档和证据，Runtime `unchanged:d76b257458a82da16a6eb7181cf2f9b9b97571c8`，不产生另一个 EXE。

交接检查点预定 `checkpoint/20261012-income-forms-package-handoff`，阶段起点为上述实际运行源码；[PR111](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/111)保持 OPEN/Draft，目标整合分支/PR103依赖不变。最终新 head 的 remote tag/PR head/checks 必须在推送后另行核对，不沿用源阶段 SUCCESS；默认 Git 连接重置后使用 GitHub 官方 meta 已列地址的单次解析选项重试，TLS/全局网络设置不改变。

下一步由用户通过该独立 START 试用并在 Issue #57 留下本页结论，再由整合负责人按授权评审/整合。没有模块用户验收、合并、客户发行或清理授权。回退依然是固定祖先另建工作树和统一已验收 `_02` 整目录。
