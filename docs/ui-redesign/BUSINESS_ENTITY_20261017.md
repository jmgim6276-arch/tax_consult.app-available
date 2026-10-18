# Issue91：开公司类型选择

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/91 。父任务 Issue88；范围确认：https://github.com/jmgim6276-arch/caishui-suiyue/issues/91#issuecomment-6233003101 。负责人为本模块 Codex 会话 `01a1446c-cb7b-7773-9c99-d6eebce9b3ab`；协调会话 `01a14461-d238-7520-8213-166ec1adb15f`。

## 基线和边界

- 固定基线 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5` / `checkpoint/20261017-local-development-handoff`，本地与远端 peeled SHA 已实核。
- 工作树 `C:/Users/22865/Documents/CaishuiDev/worktrees/business-entity-20261017`；分支 `codex/business-entity-20261017`；Draft PR 目标 `integration/20261017-existing-functionality`。
- PR140 内容已在基线内，仍保留未合入依赖；不导入 PR121。mainwindow、引擎、构建清单、全局 QSS 均未改。
- 统一完整入口保持 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`。Runtime `4796a156c58f162790ae065f26479a31c76e8ef5`，manifest `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`，EXE `2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`。本模块候选不替代该统一入口。

## R1：布局和控件

用户参考图为 `屏幕截图 2026-10-17 170323.png`（原状）与 `170839.png`（目标）。只参考布局、交互、控件和文案，保留蓝白配色、原字体、公式及默认金额。四组输入同行，未来股权变化为复选框，开始评估/清空结果居中；移除问号帮助控件、全部分类与金额单位选择，固定元。成本仍表示有票成本费用及人员工资，保留原含义 tooltip。

私有 `BusinessEntityPanel` 接入原 `CalculatorController`、权限与请求代次；共享 workspace 只增加本场景分发和生命周期。宿主样式/控件可见性/边距/伸展在离开时恢复，页面输入及有效结果在同会话往返保留。清空仅清结果；改参清结果；切页和首页使在途回复失效。

## R2：完整正文与导出

原 `HistoricalSmartTaxFlows::BusinessEntity` 和 `SmartTaxEngine` 保持不变。结果栏直接显示完整 `detailHtml`，允许内部滚动，并保留内嵌原图。页面提供全文查找、复制与保存，不需打开完整报告。保存仍通过宿主 `RenderResult` 生成原完整测算单，HTML 字节及 CSV 转换保留。

首轮核图发现原转换器将无颜色 `<strong>` 源标记转义为可见文本；私有预览仅把该格式标记转成强调样式，正文数字/措辞不变。原输出/导出仍保留原始内容，不能把这种格式解释记为引擎原文已改。测试分别检查未改原始输出 SHA、预览去格式标记的全文，以及保存完整原始 HTML 字节。

## R3：动画、状态与限制

原 `qkgsdlg.cpp` 五入口调用：`QJYZTLXDlg::StartMovie`、`edh_gs_3dsz`、`edh_gth_2dsz`、`edh_ybr_zzssl`、`edhxz_xgm_zzssl`。本机原源码压缩包/解压源码与统一完整运行包未提供相应三个动画类实现及五项原动画素材，资料索引也没有相同标题的可用映射。五入口保留标签并禁用，页面常驻说明缺件；不拿其他动画替代，不算原讲解动画已恢复。

结果完成有180ms轻量淡入反馈，切页/隐藏停止；不延迟显示正文。这只是界面反馈，不是上述原动画。缺少素材不阻塞本页计算和导出。

## 实际验证和历史失败

- `originalOracle`：564组原版经营主体完整输出 SHA 对照通过，原断言未改。
- 私有功能及集成：最新离屏10P/0F/0S，包含原文、HTML/CSV、无效值/边界、权限、改参/清空/过期回复、两尺寸、21其他场景往返及首页重开。
- 首轮原生 `I91-NATIVE-20261017-R1`：9P/0F/0S，Windows DPI96/DPR1，PID7588，7.485秒，exit0，无强停；两张截图已用。首轮截图发现的格式标记问题已修。
- 最终原生 `I91-NATIVE-20261017-R2`：10P/0F/0S，Windows DPI96/DPR1，PID22392，8.547秒，exit0，无强停且PID释放；1248×828、1360×860两图已核，强调标记正常，无外层滚动。协调回执为Issue91评论6233411422。预算2/2轮、4/4张已用完；不再新增截图。
- 首次测试启动未产生有效日志，exit3，不能记通过；配置明确 Qt 插件路径并改用有超时/退出码的 Python runner 后正常。最初 shell 执行策略和静态命令引号错误保留为启动器失败，不算源码测试通过。
- Qt5.9不支持测试中初用的 `qEnvironmentVariable`，编译失败已保留，改为 `qgetenv` 后通过。接入最初8P/1F暴露宿主样式残留，补偿恢复后通过；没有降低断言。
- 原生日志 `QFSFileEngine::open: No file name specified` 警告保留。`originalRendererProbe` 在不创建私有panel/动画/workspace的情况下，单独用原引擎 HTML 和 `QTextBrowser` 显示即可复现；尚未进一步定位 Qt 内部的空路径来源，不称警告已修。
- 九项源码静态检查实际通过；完整 `business_engine` Release -O2 编译退出0，没有全局 `-ffloat-store`。
- 原生保存对话框的人工确认/取消、所有输入组合的页面视觉、动画逐帧、干净Windows及整包全部报告等价未验。无本页专属确认/取消弹窗，不凭源码推定人工验收。

原生视觉预算最多2轮×两尺寸=4张，按协调串行槽执行。用户提供的两张参考图不算本次新截图；历史证据保留，不重新起算。

## 交付与续做

应用源码 `395727106243328cee74c07ef3f05caba04aa2d8` / `checkpoint/20261017-business-entity-inline` 已推送。[Draft PR143](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/143) 目标为约定整合分支。完整独立候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_01/START_ABSOLUTE.cmd`；EXE SHA256 `03c3ea37cc3e86d5929deee0a9446767a9fe2188cb3cf3517c31d915974023a7`。

5562个声明文件全量长度/hash通过；仅系统PATH、包内插件的offscreen健康exit0，PID26336正常释放，1.563秒，健康之后全部文件再次匹配。初始manifest `42080185fbd328acfadf39c1dc9823524298d01c4020297960e126d4bd2c1b39`，原生启动核验后另记最终manifest。打包器首跑误把Makefile的DEFINES当CXXFLAGS内容，已改为分别核查；首跑在创建目录前拒绝，不是构建或依赖检查通过记录。

源码提交的远端三项checks实际FAILURE，annotation均为账户付款/额度原因未启动。不是CI通过，本机结果单独记。仅内部试用，用户验收待记；不合并、不部署、不客户发布、不清理任何旧目录。

最终包manifest SHA256 `50adaf8df6d9550e8bb20929f9c8f3efb7471bd963e2e71518e54ecff8eea072`。基线清单未列START_ABSOLUTE/CHECK_COPY，首次复制漏入口；协调复核发现后补齐固定hash的START_ABSOLUTE，并生成本候选CHECK_COPY（不沿用旧包固定manifest判断）。最终5564声明文件全量匹配；CHECK_COPY实际exit0，最终验证记录见 `evidence/business-entity-20261017/package-final.json`。

`I91-PACKAGE-20261017-B01` 经协调评论6233748819批准，0截图直启同EXE/cwd一次：主窗标题及WM_NULL响应通过、包内qwindows路径/hash匹配、PID4364正常退出exit0，2.063秒含退出，无强停。启动时manifest为 `62d4dede87bfa5d94fe6992c89c93a46c37c13aa03b1db96de74f6c3eb94fc1b`；随后只在manifest补验证记录，EXE及所有声明文件不变。没有实跑START脚本外层，入口内容静态核对，不能把直启称为脚本端到端通过。

交接检查点 `checkpoint/20261017-business-entity-handoff` 仅补打包脚本、验证日志与文档，应用Runtime仍3957271。源码回退在固定e3d6881另建工作树；运行回退统一existing_fix_02整目录。下一步用户从独立入口按参考图试用；原动画需提供对应原素材后另续。
