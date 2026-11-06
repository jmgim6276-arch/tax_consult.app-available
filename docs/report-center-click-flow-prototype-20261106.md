# 报告中心点击流程原型

## 用户确认的发票选表规则

用户在调查两个入口差异后，明确要求沿用票据处理既有策略：扫描所有Sheet表头，按可识别发票字段数量评分，名称含“信息汇总”额外加优先级，同分采用靠前工作表，自动采用一张参与分析。此决定取代先前“将同向互补Sheet全合并”的建议；仅因同向Sheet记录不同，不再要求用户选择版本。

在报告中心保留进项/销项分组语义：拟在每个文件的各方向候选内分别应用上述策略，一进一销仍分别分析，避免自动选表时丢弃另一方向。方向无法确定仍询问；不能识别有效表头的可读工作表仅进附件；读取失败按现有错误处理。身份、期间、权限和数据校验保留。生产实现须复核并复用现有Importer的实际评分/门槛/同分顺序，不能只按表名或另造宽松规则。

原型仅在“查看资料”中增加“采用工作表：信息汇总表（演示）”“其他Sheet仅附件”和短规则说明，主页面不堆长文。它展示合成采用结果，不执行真实表头识别/评分。生产Qt/Python/Importer和完整运行包尚未修改。

检查点 `checkpoint/20261106-report-center-sheet-policy`，base/文档回退 `fd92d1c295ee2536b4f3d243f3160da3018ddb4c`，Runtime unchanged `cb3cbaac1901463ffe39b80e63569bbde9465236`。本次无新截图，既有3图和limited ship仅绑定下述旧原型9a4283，不外推新增详情。新DOM点击记录位于证据根 `walkthrough06/result.json`，记录15条状态及当前HTML SHA `456ac60f7cf7903aeb23fe7b1535fa00d31d301d8953383f312f21e20f82fceb`，不能证明真实解析评分。此前03–05为私有走查脚本情景重置/诊断表达式问题，失败原目录保留，不记产品失败或通过。下一步用户确认完整设计后再定生产实施。

## 首次交互原型交付（历史）

原型源码固定 `bdedbf765dcbaf82f24d1d101460bc3c9f3c870f` / `checkpoint/20261106-report-center-prototype-supplement`，HTML SHA `9a4283727876697e2bf0833a1e8119f7824980d754a28b7a67166b53894154ec`。桌面 `C:/Users/22865/Desktop/报告中心交互设计预览_20261106/打开预览.html` 同hash，可双击试用。[Draft PR179](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/179) 为设计稿，用户尚未验收原型，生产Qt及0.4.3.1105完整包均未修改。

协调核准capture-plan02后一次捕获3图，均1366×768/DPR1/Edge156.0.4314.58：空、正常就绪、单项待处理；根逐张查看有效，无补拍。独立fresh finish reviewer为ship，严格限此3态合成浏览器预览，未提供QUALITY BAR card，评判以用户已选择的Operate契约为准；不是全流程视觉、原生Qt、真实文件/保存选择器、高DPI或产品引擎验证。14条DOM点击记录另证明原型路径。缺资料允许部分生成的既定要求保留，待核对/期间未确认/异企/股权比例不足明确阻止模拟生成。

同证据根 `capture-plan02.json`、`capture/result.json`、`walkthrough02/result.json`、`finish-review.md`、`documentation-review.md`、`delivery.json` 记录来源及范围。全局PRODUCT、DESIGN与sidecar保持原文件，原有漂移只披露。下一步用户点击试用并确认/修正设计，再按协调基线实施真实Qt。无新生产能力、合并、发布或清理授权。

[Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125)。用户要求优先改善不会操作、只愿简单点击、不愿阅读长文字的问题，并认可“上传资料→生成报告”的方向。本阶段交付可点击设计稿，供用户试用；未授权把模拟逻辑接入生产。

## 原型与方向

打开 [单文件演示](../app/prototypes/report-center-click-flow-20261106.html)，点击“上传资料”载入合成资料，再点击“生成报告”。顶部“试试其他情况”展开六种情景，当前状态以业务文字展示。所有内容仅在内存中，刷新即重置，不读取真实文件、不连接网络、不生成正式报告。

THESIS: 一次上传自动归类，只有不能判断的项才问用户；常规任务只需上传与生成。

OWN-WORLD: 继承现役蓝白桌面操作面、微软雅黑、标准按钮/复选/下拉和文字状态。浏览器演示不是原生 Qt 成品。

STORY: 空态上传→识别反馈→必要时单项选择→默认正文/可选股权→格式选择→生成反馈与恢复。

FIRST VIEWPORT: 保留左侧模块导航；上方一个上传入口，中部简短正文勾选与可见参数摘要，底部固定格式和一个生成按钮。股权仅选中后展开，长股东表局部滚动；小窗口允许页面纵向滚动。

FORM: Operate，已有视觉体系中的流程精简，用户已选择此方向；code-led，seed: none (user-pinned)。默认HTML，前四正文组选中，股权未选；参数默认值明确标注并可展开修改。图文主题仅为示例，不映射全部生产主题。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## 状态与范围

- 正常：上传演示资料自动归类，直接生成。资料清单按需展开，正文取消勾选不移除附件。
- 识别不清：只问一张发票方向，未处理不能生成。选择后保留来源，重新展示可生成状态。
- 缺少资料：沿用用户已确认规则，允许按已有内容生成并明确提示缺失章节将标注；不把缺失当作全部资料齐全。
- 期间不同：明确显示两个演示期间，确认各自期间后才能继续；可以重新上传。
- 企业不同：明确指出演示文件，移除其他企业文件后才能继续。
- 股权：1–10位，比例合计100%，取消再勾选保留本次输入；参数和股东身份修改同样保留。
- 生成：格式选择、生成中、取消、失败后换位置重试、打开演示反馈。重试不弹真实保存选择器。

无生产Qt、上传解析、参数默认值、授权、异步任务、算法、报告内容或全局样式改动。真实保存选择器、引擎进度、后端授权、真实文件识别等在生产实施时另做映射与验证；本原型仅回答是否容易操作。

## 基线与证据

固定base `040e79124a27a64ab02caebb3a18b0e06be383cc` / `checkpoint/20261105-desktop-delivery-verified`，树 `report-center-ui-20261106`，分支 `codex/report-center-ui-prototype-20261106`。设计稿PR叠 `codex/desktop-delivery-20261105`，显式依赖PR176→174未合。运行仍0.4.3.1105/source `cb3cbaac1901463ffe39b80e63569bbde9465236`，原包未变；文档回退040。

原生旧界面证据为桌面交付 `04-report-150.png`（Qt fixture/DPR1.5），不能证明新HTML原型。浏览器连接host不可用，实际使用本机Edge独立临时profile做无截图DOM点击走查：六情景及编辑/取消/修正/Word选择共13条状态记录通过；不是实际Qt、真实文件选择器或生产路径验证。`impeccable detect`已执行一次，三项设计色advisory，分别为预览专属警示条颜色与继承文字色提示；非业务缺陷，不修改全局设计规范。

私有证据根 `C:/Users/22865/Documents/paseo/artifacts/report-center-ui-20261106`。`walkthrough/result.json`绑定HTML SHA `bab19ceb2b2a5ee4ac16294d6559aa6bb1994150bdf1217595539f7e7404520d`，当前0截图；后续锁定3态1366×768/DPR1预算（空、就绪、待处理），先向协调提交完整计划再采集。全局DESIGN及sidecar保持历史证据，不因单原型刷新漂移。

下一步固定原型源码、执行批准的有限视觉复核并交用户试用；用户选择/修改意见是设计验收，之后另行确定生产实现。无合并、发布或清理授权。

## 继续补充资料

首次预览尚未采图；交付前补齐上传后的“补充资料”入口，可继续载入合成补充文件，不清空本次正文勾选、参数或股权。缺资料情景可由此演示补齐，仍保留全部合成附件。当前源码检查点 `checkpoint/20261106-report-center-prototype-supplement`，base/回退9b63a8f917f87ca247e1e198ffb3303b2cfad3ff；Runtime unchanged cb3。

`walkthrough02/result.json`为最终14条状态记录，HTML SHA `9a4283727876697e2bf0833a1e8119f7824980d754a28b7a67166b53894154ec`。原13条记录保留为修复前证据。旧capture-plan不得用于新源，固定新计划后才采同样3图，当前仍0图。
