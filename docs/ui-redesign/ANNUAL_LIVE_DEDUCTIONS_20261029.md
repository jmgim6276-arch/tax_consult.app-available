# 年薪自动回显与工资页签修复（2026-10-29）

任务：[Issue104](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104)。用户在原因分析后明确确认按方案实施；协调确认范围见任务评论。共同源码起点及整体回退为 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`。当前阶段 `checkpoint/20261029-annual-preview-visibility`，base/本阶段回退 `0e0765e74986bfbfc676f970f43dba924b9ddccf`；上一阶段 `checkpoint/20261029-annual-live-deductions-tabs` 保留。分支 `codex/annual-planning-20261029`，[Draft PR163](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/163)目标main。主线、独立模块源码与运行包身份分别记录，统一入口仍见[当前版本](../current-version.md)。

## 行为

确认地区规则并填写有效年收入后，停止输入约300毫秒，后台使用现有年薪引擎按最终候选月工资自动回显社保/公积金。完整方案仍须点击“测算”；自动回显不发布HTML、不启用正式导出、不移动结果区。仅社保联动保留手填公积金，双联动两项只读。两条路径共用年薪请求构造和金额回填，保留元/万元、配置确认、专项扣除与原算法的精度/范围校验。

预览有独立工作线程、定时器与版本号，正式测算仍使用原 `m_worker`。连续输入合并为最新待办；新输入立即清除旧自动金额。已开始的旧计算自然结束，其回复须同时满足输入版本、场景、可见性、单位、当前授权指针/Revision和规则内容核验才可回填；清空/切页/关闭/撤权再授权均拒绝旧回复。取消配置不提交新状态。授权对象仍遵循宿主拥有并覆盖工作区生命周期的既有契约，回调只在当前指针匹配后读取当前授权。

取消是丢弃旧回复，不强制终止线程。析构先断开回复，再无超时地等待实际工作结束，随后删除线程；没有“wait超时但销毁运行中QThread”的路径。原引擎限制年收入不超过500万元、发薪1—12个月、候选月工资每次50元递增，最多约100001个候选后退出。此为计算步数边界，**不是硬性墙钟超时保证**；线程不调用网络，核心AnnualWorker和数值/扣除状态均为请求局部副本，本轮检查所涉调用链无可变静态缓存。真实待运行工作区析构探针以4999999元/1个月启动预览后立即销毁窗口，确认有待完成线程，本机等待212毫秒正常退出，见证据；不外推所有电脑耗时。

工资分类11页签的QTabBar本体和::tab均明确14px；水平留白6px，保留蓝白色、原文字和顺序。逐月页采用同样字号，其他分类的全局QSS不变。之前本体按约13px度量、子控件14px绘制，四字只裁出52px却需56px；现在用真实文字绘制裁剪断言，而非只测外层tabRect。

## 验证

下列均为本轮实际执行，完整命令及stdout/stderr/退出码见[证据目录](evidence/annual-live-deductions-20261029/)。

| 范围 | 结果 | 凭证 |
| --- | --- | --- |
| 修复前新增回归 | 2通过/4失败，exit4；失败对应自动回显和两尺寸裁字 | [red.json](evidence/annual-live-deductions-20261029/red.json) |
| 首阶段原生Qt定向套件 | 14通过/0失败/0跳过，exit0；其中一个测试槽比较88个完整原工资/表格基准，88不与14相加 | [green.json](evidence/annual-live-deductions-20261029/green.json) |
| Qt125%与150% | 各5通过/0失败/0跳过；两尺寸、11页签、选中/未选/焦点/悬停实际裁剪及边界 | [scale-125.json](evidence/annual-live-deductions-20261029/scale-125.json)、[scale-150.json](evidence/annual-live-deductions-20261029/scale-150.json) |
| 原生界面视觉 | 1批2张，1248×828，自动回显后/逐月页；正式结果仍空 | [年薪](evidence/annual-live-deductions-20261029/annual-before-click.png)、[逐月](evidence/annual-live-deductions-20261029/monthly-tabs.png) |
| 回显耗时 | 本机777777元335ms、500万元357ms，含300ms定时等待；均未发布正式报告 | [preview.json](evidence/annual-live-deductions-20261029/preview.json) |
| 活跃预览中析构 | 待完成线程存在，近上限收入/1个月，212ms退出，exit0 | [destruction.json](evidence/annual-live-deductions-20261029/destruction.json) |
| 业务版编译链接 | Qt5.9/MinGW5.3 i686 business_engine Release -O2，exit0 | [business-build.json](evidence/annual-live-deductions-20261029/business-build.json) |
| 九项既有静态检查 | 全部exit0 | [static-checks.json](evidence/annual-live-deductions-20261029/static-checks.json) |

Qt命令以开发工具链DLL/原生Windows插件运行，最终测试目标是 `green02/smart-tax-test.exe annualAutomaticPreview annualPreviewInvalidation annualTabPaintBounds annualPreviewVisibilityABA annualPreviewRulesAndUnits annualAdjustedDeductions annualOptionalFundAndAlignedInputs annualTabLabels annualFieldIcons historicalIntegerTruncation deductionAnnualBridge restoredPayrollOracle`。125/150%使用独立进程的 `QT_SCALE_FACTOR=1.25/1.5`，只运行页签两尺寸及旧标签槽；不是修改Windows系统DPI或另一台机器验收。

功能覆盖缺/错/零/负数/超分位输入、单位转换、同参预览/正式金额、单社保手填、配置确认/取消、连续新请求、规则版本更新、权限撤销再授权、运行中正式测算/切页/关窗。预览与正式测算并发的原生集成用例通过，正式请求和HTML不被旧预览覆盖。

## 构建与交付边界

首阶段业务EXE SHA256：`a94fd45d1312ba705449561f5d835141a0c434c0c55b06101bbc9f5a63c836ad`；当前隐藏/恢复修正业务EXE为 `feed9646713262ed8a6d39fe82adea07c57bfe896b63f79fd512779b3cfcc114`。均为独立目录内的业务EXE链接产物，未组装/安装新完整包，也未以该EXE执行用户业务GUI验收。上述原生功能/截图来自同源码的Qt集成测试与取证目标，身份不冒充业务EXE。

本轮增量重编workspace、mainwindow及workspace moc，其他未变依赖复用固定主线业务树的原构建对象；实际改动未包含mainwindow。测试同理重编受影响对象与新测试，通过源码SHA256校验后复用同内容对象，未称全量clean构建。完整原始编译/链接命令、对象来源和首次失败保存在本机 `C:/Users/22865/Documents/paseo/evidence/annual-planning-implementation-20261029-01a186ac`。诊断阶段首次Qt插件、缺字体和探针失败另保留在原diagnosis目录，不冒充产品失败或成功。

统一旧02包仍为Runtime `33b6de3b8532541433c8d59cef46ad1b3ce77f72`、manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`。已验报告05为独立未合开发链，Runtime `92cd5d289793cf71f933fad25a60fa8de04891bb`、交付 `54670d95572a04465e9d71b7b4b8e3e9ae59990f`，原目录/进程不动；本阶段从main构建，不声明包含报告05。无新完整包，故本轮包级前后校验不适用。

源码通过本阶段Draft PR交付；云端检查在任务/PR按最终head另核，不沿用历史成功或失败原因。未验干净Windows、生产账号、全业务套件和报告严格等价；未合并、客户发布或清理。下一步核对Draft PR实际head/tag/CI，由用户试用或协调后另建独立组合候选。回退从固定a1f9671另建工作树；运行回退保持原完整包，不能只替换EXE。

## 导航隐藏/恢复审查修正

协调规格审查指出隐藏后快速恢复同一工作区的ABA：MainWindow模块导航只切换QStackedWidget，不重新调用ChangeScenario。真实工作线程已经完成、GUI回复仍排队时，导航到财税体检再立即回到智能算税，旧版本只检查回复时可见，错误回填隐藏前回复。新回归先在0e0765e失败（2通过/1失败、exit1），见[visibility-red.json](evidence/annual-live-deductions-20261029/visibility-red.json)。

最小修正仅workspace的hideEvent/showEvent：Hide使独立预览版本失效并停止待触发计时器，Show只在没有正式结果时重新排入最新预览；两者均调用QWidget基类事件。不清输入、手填公积金、正式版本号或正式HTML。旧线程完成后仍可合并最新Show待办，不因隐藏触发后台重算。

最终[15通过/0失败/0跳过](evidence/annual-live-deductions-20261029/visibility-green.json)，包含88个原工资基准；新槽以实际MainWindow模块导航、close/show、待触发计时器隐藏停用/显示重排、正式结果及单社保手填保持验证。真实工作线程wait完成后仅延迟GUI投递，确保ABA复现不依赖调度速度。Qt[125%](evidence/annual-live-deductions-20261029/visibility-scale-125.json)/[150%](evidence/annual-live-deductions-20261029/visibility-scale-150.json)各5通过；当前[业务EXE构建](evidence/annual-live-deductions-20261029/visibility-business-build.json)及本阶段[头文件/UI静态检查](evidence/annual-live-deductions-20261029/visibility-static.json)退出0。前阶段9静态及两张视觉证据分别保留；此修正没有视觉样式变化，未新增截图或扩大原预算。当前仍没有独立完整候选。

流程未新增制度或脚本；本轮采用已有开工/交接门禁、检查点、独立工作树与失败证据保留约定。设计辅助索引过期仅记录，未扩大为设计文档修复。

