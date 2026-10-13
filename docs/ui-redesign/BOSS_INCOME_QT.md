# 老板领收入：整页同屏完整结果

关联 [Issue #54](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54)，父任务 [#52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。用户于 2026-10-12 给出参考图，确认蓝白配色及底部四篇缺正文先禁用并说明；随后追加截图，明确整个页面不得有内外滚动／滑动效果，压紧排版同屏显示全文。新要求经 [slick-emu 确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54#issuecomment-6118629526)，覆盖首轮外层承载口径。共享路径经 [slick-emu 协调](https://github.com/jmgim6276-arch/caishui-suiyue/issues/54#issuecomment-6117352246)确认；不改其他并行模块的实现。

## 最终行为

公司与领工资人员两组单列输入，保留预计利润口径原说明；三类企业以互斥单选连接原枚举。六项默认值、计算、税率及原 worker 段落不变。实际后台测算耗时只在有效本次结果完成后显示；修改、清空或失败会清除旧耗时。

Qt 结果使用原 `detailHtml`，按既有年薪蓝白配色映射颜色、修正 Qt 行高单位，并按用户追加要求移除屏幕预览的“原版计算过程与说明”包装标题。保留全部原计算过程、说明和最终金额；不经过三行摘要、省略号或文字滑动。结果保留正文基准 15px、原说明行内字 14px，不再显示包装标题，压缩段落间距及输入区域留白；按当前宽度和真实全文高度显示。1248×828 与 1360×860 下，输入、结果末段、全部底部入口和缺件提示同屏，内外横／纵滚动范围皆为 0，没有以隐藏滚动条保留溢出。切到其他场景恢复高度、显隐、文档边距和原滚动策略，不扩大应用最小窗口。保存 HTML 仍由同一原结果生成，未改公共导出或原正文。

左侧五篇资料按原图顺序接真实文件：`article-1-32`、`article-1-37`、`article-1-9`、`article-1-5`、`article-1-6`。计算权限和文库权限分别按原授权边界检查。底部四条原说明保留名称并禁用，页面常驻说明缺少正文，tooltip 给出各自原因；没有替代文章或新编原文。

## 首轮验证（历史）

- 固定起点：`checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。本地和远端附注标签实际 commit 相符；模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖 PR103 OPEN/Draft、未合入。PR101 历史三个 FAILURE 保留，不能继承 PR103 的 SUCCESS 为本模块结论。
- 原基线 Qt 测试实际 56 Pass / 0 Fail / 1 Skip；最终 Qt 测试实际 **57 Pass / 0 Fail / 1 Skip**。唯一 Skip 为按需批量截图；模块专项及其两轮捕获均 3 Pass / 0 Fail / 0 Skip（含 init/cleanup）。全套保留 414 个原 worker 输出对照，其中 boss-income 54 例，未改 oracle 预期值。
- 专项验证同输入全文与原引擎 `detailHtml` 的纯文本逐项一致、保存 HTML 含未改全文，覆盖 1248×828 与 1360×860、真实五篇资料打开、三企业单选、人数 20 的元／万元同输入输出一致、零输入失败、计算中改参与切页拒绝旧回复、清空保留输入及 salary／annual／bonus／batch 返回与状态恢复。
- Qt 5.9 / MinGW 5.3 i686 `business_engine` Release 实际构建通过；全局 `-O2`，无 `-ffloat-store`，注销单文件 `-fno-float-store` 保留。全局构建、资源、样式、接口及计算文件没有修改。
- 自动视觉预算 **2/2**：第一轮帮助图标、正文边距、缺件原因三项需修；第二轮六张原生截图的独立 finish reviewer 为 ship，仅确认这些问题已解决及本页两种尺寸的可读性。不是逐像素原版对照、用户验收或全产品等价；机械 layout detector 的空列表只是静态结果。详见 [证据 JSON](evidence/boss-income-20261012.json)。

首次新增测试编译误用不存在的查询方法，后续两个断言分别误设数字字符串格式和文库授权，均修正后重跑。第一轮全套中旧通用测试要求 boss 外层零滚动而失败；只将该场景改为用户确认的“全文完整、无内部滚动”契约，加入完整高度及最末段断言，其他场景原判定保留。两轮截图和失败日志均保留本地，没有削弱原公式或 oracle 判定。

本地日志在 `build/boss-income-task0/`；第一轮图在其 `visual-round1/`，第二轮图在 `build/smart-tax-test/capture/boss-*.png`。参考图后移动到 `C:/Users/10255/Pictures/Screenshots/老板领收入/`，第二张 SHA256 仍为 `fe6bd9ae6bcbb7235779eadb192b4f8151900b9c0e31df039248a6e7765ec86e`；未自动上传原图。

## 首轮交付与续做（历史）

源码阶段检查点：`checkpoint/20261012-boss-income-ui`。已提交 [Draft PR106](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/106)，目标整合分支。独立内部试用入口 `C:/Users/10255/.paseo/worktrees/1j4cssp1/chatty-bumblebee/build/boss-income-preview-20261012_01/START.cmd`；运行源码 `fa0412eff37604d3c49e315cacee8837ea6fb1d8`，manifest `02897af97bfdfbea65481b53ecdf8a317bdb179cb65f817860618b3d0f19f514`，EXE `425240bb92dbcdf532afc7c79fa1e0cf58ad009128bac160748316ae55a0f26e`。实际核对 5521 个清单项及源 EXE、全部 program 依赖集合相符，包内进程健康检查退出 0；未重跑包内 install verification 或四报告导出。交接文档标签 `checkpoint/20261012-boss-income-package-handoff` 不改变运行源码。统一已验收入口与 Runtime 仍为 `_02` 完整目录及 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，不因模块候选改写统一交付结论。

源码回退固定起点另建工作树；模块候选运行回退 `_02` 整目录。下一步：用户从新候选按截图操作本页并记录验收；远端 PR head、附注标签和实际 checks 在每次交接／续做时重新核对。底部四篇正文恢复、后续获授权整合、干净 Windows／生产账号／全部报告等价和客户发行仍未完成；无合并或清理操作。

## 整页同屏修订：实际验证与交接

本轮在首轮交接提交 `efe0b813d997256a581fbbda5c1e70ef7b1a2c04` 上续做，固定统一祖先和 PR106 路由不变；源码检查点 `checkpoint/20261012-boss-income-single-screen`。新版图 SHA256 `d6bc4df0ab67b4935dcabe742aeb26b0fd27021a64862099cb643fe22ccff111`，参数利润 486512 元、25%、5 人、社保 1000 元、公积金 5004 元、专项扣除 2000 元，原到手仍 324403.52 元。

实际 Qt 专项 3 Pass／0 Fail／0 Skip，全套 57 Pass／0 Fail／1 按需批量截图 Skip。Qt 逻辑窗口 1248×828 和 1360×860、DPR 1，外层 viewport 1058×788 和 1170×820，结果文档高 231、viewport 高 233。原全文逐项一致、内外 maximum=0、全部底部入口及原因完整矩形落在可见区域；三企业较长正利润结果、500 万搜索上限／20 人、保存原 HTML、失败、失效回复、权限及切页恢复通过，其他场景原判定与 414 个 worker oracle 不变。

先收紧旧测试，旧版因外层零滚动断言失败；紧凑版新增测试曾切页后使用旧控件引用而退出，重新查询当前控件后修正。新增 2000 万样例超过原 worker 500 万搜索上限，改为其有效上限并打印引擎错误，不改变公式／原业务边界；最终重跑通过。所有失败与最终日志均保留在 `build/boss-income-task0/single-screen-*.log`。

完整 business_engine Release 实际编译成功（Qt 5.9／MinGW 5.3 i686、-O2、无全局 -ffloat-store、保留单文件规则）。新版自动视觉预算待用户批准额外一轮，当前没有新捕获；旧两轮仅属旧版。机械 detector 为 `[]`，只作静态结果。新候选另建 `_02` 待核对，实际统一 Runtime 和旧 `_01` 不变；后续包级交接记录独立源码 SHA／清单／EXE 哈希和实际 checks，不改写统一验收结论。

本轮完整候选现已核验：`build/boss-income-preview-20261012_02/START.cmd`，Runtime `e75b249ac377ab411ee779f3385330e68723c225`；manifest `6d0f41b53a4eeb8cade15c01cbceea0e08b47eb857d5840597e3a78d59f5291c`，EXE `f47ad4822892df1ad545e7a5d63f5bf437d8af0a53675705cb2300c5f93f4b41`。实际逐件验证 5521 项、依赖集合及与原始新 EXE 相符，包内实际健康进程退出 0；没有重跑 install verification 或四报告导出。交接标签 `checkpoint/20261012-boss-income-single-screen-handoff` 仅是文档，不改变实际 Runtime。旧 `_01` 和统一 `_02` 哈希未变。

下一步：用户用新完整候选验证整页同屏；新自动截图一轮仍待批准，未声称视觉通过。PR106 保持 Draft／OPEN，依赖 PR103 未合入，远端 head／交接标签和新 head checks 要在每次交接重新核对。回退和未验范围仍如上，不合并、客户发行、清理或覆盖旧包。

## 空态完整性和标题修复（当前）

用户最新图只认可 `_02` 的结果布局，指出起始页漏显示公积金／专项扣除，要求隐藏结果包装标题；不把该反馈扩张为整个模块验收。图 SHA256：结果 `3723c9f0c19956dadf2bcb0c64e9ae1a5d1d78b3338fac88b8852617d03758ef`，初始 `af228d17fc6e7fd931fde2f51e2d8c645444621d2233c6fd37ee741d81187b96`。参数3004000元／一般25%／9人／1000／500／2000，最后到手仍2735970.00元。

原因已用真实UI点击回归证实：新场景控件布局未完成时同步测量并锁定输入panel223px／form viewport180px，随后字段真实sizeHint264px却未重新测量；测算才触发重测。滚动范围0并不代表输入没有裁切。boss专属排队回调待布局完成后再次更新、并检查当前场景，相同十处原失败路径全部通过，输入panel307px／viewport264px。首次进入、四工资页签返回、首页返回、清空及快速切页均检查全部输入矩形完整落入form viewport，入口／缺件说明完整落入页面viewport，不靠隐藏滚动条通过；调试探针已移除，测量／失败日志保留。

仅移除用户指定Qt包装标题，正文段落／数字／颜色／段距和保存的原HTML未改；原worker oracle仍保留标题及原数值。当前两个专项4 Pass／0 Fail／0 Skip，全套58 Pass／0 Fail／1按需批量截图Skip，414个worker oracle通过。Qt5.9／MinGW5.3 i686 business_engine Release -O2实际编译通过；全局float-store和单文件规则不变。新结果文档高202、viewport204，仍全文完整且内外滚动范围0。

本轮源码标签 `checkpoint/20261012-boss-income-empty-state`，起点16a2701、固定统一祖先不变；新完整候选 `_03` 待装包核验，旧 `_01`／`_02`及统一包保留。未新增自动截图，额外一轮仍待原批准回复；用户对新空态及去标题结果的视觉验收待做，其他未验范围和回退保留。下一步核验完整新候选并记录包级head／标签／checks，不合并、发行或清理。

当前 `_03` 完整候选已核验，入口 `build/boss-income-preview-20261012_03/START.cmd`；Runtime `e3f75b6437121270b53fc3199df63eb17c008c92`，manifest `3eeefe4a9903d013488597e9363429751f61f88e101c2077a07c58b490a9e136`，EXE `a3b2cf3740e3d931413c2c9ab3c12e6c776deaadd0380fb9a15230d4a2214b76`。实际5521项长度／哈希／完整依赖集合相符、包内健康进程退出0，旧包清单及EXE均未变；新包install verification／四报告导出未重跑。包级标签 `checkpoint/20261012-boss-income-empty-state-handoff` 仅为文档交接，不重标Runtime。源码head三个Source checks实查SUCCESS，新交接head另核对。

请用新包核对初始页、切页返回和清空后全部输入，再核对去标题结果；用户对新画面验收待做，不继承旧截图。固定祖先、Draft PR106目标／PR103依赖、旧统一完整包入口、回退和未验范围不变，未合并／发布／清理。
