# 老板领收入：原版单列与完整结果

关联 [Issue #54](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54)，父任务 [#52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。用户于 2026-10-12 给出参考图，确认蓝白配色、结果框按全文自动增高且无内部滚动条、底部四篇缺正文先禁用并说明。共享路径经 [slick-emu 协调](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54#issuecomment-6117352246)确认；不改其他并行模块的实现。

## 最终行为

公司与领工资人员两组单列输入，保留预计利润口径原说明；三类企业以互斥单选连接原枚举。六项默认值、计算、税率及原 worker 段落不变。实际后台测算耗时只在有效本次结果完成后显示；修改、清空或失败会清除旧耗时。

Qt 结果直接使用原 `detailHtml`，只按既有年薪蓝白配色映射颜色，并修正 Qt 的行高单位。保留全部原计算过程、说明和最终金额；不经过三行摘要、省略号或文字滑动。结果按当前宽度和真实文档高度展开，无内部横／纵滚动条；超出窗口通过该工作区已有的外层页面到达。切到其他场景恢复高度、显隐、文档边距和原滚动策略，不扩大应用最小窗口。保存 HTML 仍由同一原结果生成，未改公共导出或原正文。

左侧五篇资料按原图顺序接真实文件：`article-1-32`、`article-1-37`、`article-1-9`、`article-1-5`、`article-1-6`。计算权限和文库权限分别按原授权边界检查。底部四条原说明保留名称并禁用，页面常驻说明缺少正文，tooltip 给出各自原因；没有替代文章或新编原文。

## 本轮验证

- 固定起点：`checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本地和远端附注标签实际 commit 相符；模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 PR103 OPEN/Draft、未合入。PR101 历史三个 FAILURE 保留，不能继承 PR103 的 SUCCESS 为本模块结论。
- 原基线 Qt 测试实际 56 Pass / 0 Fail / 1 Skip；最终 Qt 测试实际 **57 Pass / 0 Fail / 1 Skip**。唯一 Skip 为按需批量截图；模块专项及其两轮捕获均 3 Pass / 0 Fail / 0 Skip（含 init/cleanup）。全套保留 414 个原 worker 输出对照，其中 boss-income 54 例，未改 oracle 预期值。
- 专项验证同输入全文与原引擎 `detailHtml` 的纯文本逐项一致、保存 HTML 含未改全文，覆盖 1248×828 与 1360×860、真实五篇资料打开、三企业单选、人数 20 的元／万元同输入输出一致、零输入失败、计算中改参与切页拒绝旧回复、清空保留输入及 salary／annual／bonus／batch 返回与状态恢复。
- Qt 5.9 / MinGW 5.3 i686 `business_engine` Release 实际构建通过；全局 `-O2`，无 `-ffloat-store`，注销单文件 `-fno-float-store` 保留。全局构建、资源、样式、接口及计算文件没有修改。
- 自动视觉预算 **2/2**：第一轮帮助图标、正文边距、缺件原因三项需修；第二轮六张原生截图的独立 finish reviewer 为 ship，仅确认这些问题已解决及本页两种尺寸的可读性。不是逐像素原版对照、用户验收或全产品等价；机械 layout detector 的空列表只是静态结果。详见 [证据 JSON](evidence/boss-income-20261012.json)。

首次新增测试编译误用不存在的查询方法，后续两个断言分别误设数字字符串格式和文库授权，均修正后重跑。第一轮全套中旧通用测试要求 boss 外层零滚动而失败；只将该场景改为用户确认的“全文完整、无内部滚动”契约，加入完整高度及最末段断言，其他场景原判定保留。两轮截图和失败日志均保留本地，没有削弱原公式或 oracle 判定。

本地日志在 `build/boss-income-task0/`；第一轮图在其 `visual-round1/`，第二轮图在 `build/smart-tax-test/capture/boss-*.png`。参考图后移动到 `C:/Users/10255/Pictures/Screenshots/老板领收入/`，第二张 SHA256 仍为 `fe6bd9ae6bcbb7235779eadb192b4f8151900b9c0e31df039248a6e7765ec86e`；未自动上传原图。

## 交付与续做

源码阶段检查点：`checkpoint/20261012-boss-income-ui`。已提交 [Draft PR106](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/106)，目标整合分支。独立内部试用入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/chatty-bumblebee/build/boss-income-preview-20261012_01/START.cmd`；运行源码 `fa0412eff37604d3c49e315cacee8837ea6fb1d8`，manifest `02897af97bfdfbea65481b53ecdf8a317bdb179cb65f817860618b3d0f19f514`，EXE `425240bb92dbcdf532afc7c79fa1e0cf58ad009128bac160748316ae55a0f26e`。实际核对 5521 个清单项及源 EXE、全部 program 依赖集合相符，包内进程健康检查退出 0；未重跑包内 install verification 或四报告导出。交接文档标签 `checkpoint/20261012-boss-income-package-handoff` 不改变运行源码。统一已验收入口与 Runtime 仍为 `_02` 完整目录及 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，不因模块候选改写统一交付结论。

源码回退固定起点另建工作树；模块候选运行回退 `_02` 整目录。下一步：用户从新候选按截图操作本页并记录验收；远端 PR head、附注标签和实际 checks 在每次交接／续做时重新核对。底部四篇正文恢复、后续获授权整合、干净 Windows／生产账号／全部报告等价和客户发行仍未完成；无合并或清理操作。
