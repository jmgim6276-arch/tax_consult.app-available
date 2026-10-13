# 补偿金测算用户反馈整改（2026-10-13）

[Issue #60](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60) 的同一模块续做，沿用独立 `shaggy-cheetah` 工作树／分支及 [Draft PR112](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/112)。本阶段起点 `7ce60187b332786b10f91c83b12e8da2bdca68ce`／`checkpoint/20261012-severance-handoff`；本批固定起点仍为其祖先 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`，不选 main 或新的交接提交。目标分支继续为 `codex/integrated-financial-payroll-20261010`，依赖 OPEN／Draft、未合并 PR103。

用户试用发现地区工资行需要填写、测算按钮文字被挤压，以及结果框右键提示和资料入口不符合预期。本阶段按用户三张截图修正：

- 删除“地区月平均工资”输入、取值说明和手工地区选项；32 地区按截图表自动取值，原 hidden `localAverage` 年值 API 仅转换一次，元／万元及地区草稿恢复保持一致。旧手工年值草稿不覆盖本轮自动地区值。查看工资弹窗仍保留 32 行，说明改为自动按地区取值。
- 测算／清空按钮由本页私有样式设置 36px 高、上下 padding 0，保留蓝白及原交互状态，解决继承 10px 上下 padding 与旧 30px 固定高度导致的文字内容区域不足。不改全局样式；离开本页恢复原借用控件属性。
- 结果框设置 `PreventContextMenu`、清空 Tooltip，并移除本页菜单连接。N+1 的员工上月工资输入、六个帮助入口及完整原结果保留。
- 两篇真实资料 `article-1-10`／`article-1-39` 放左侧导航下方，打开原 PDF。共享 `mainwindow.cpp` 仅在 `SidebarArticlesForScenario` 加四行 `severance` 映射，通用 sidebar／授权／其他映射均未变；第二个原题较长，在“能够”后显式换行，完整容纳已有行高和宽度。

共享协调与任务目标：[用户反馈任务记录](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137352560)、[slick-emu 最小 mainwindow 范围确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137369972)、[范围确认及截图授权判断更正](https://github.com/jmgim6276-arch/caishui-suiyue/issues/60#issuecomment-6137406182)。仅追加本模块 current-version；计算公式、税率、日期／12 年分支、原 oracle、构建／资源清单不变。地区工资仍为用户截图值，适用年份未核实记内部 provenance，不新增最新官方数据或现行法规认证声明。

## 本轮实际验证

Qt 5.9／MinGW 5.3 i686 测试程序及完整 `business_engine` Release 实际重新编译退出 0，`-O2`、无全局 `-ffloat-store`，原单文件规则保留。测试 `severance-feedback-20261013.txt` 为 **21 Pass／0 Fail／0 Skip**（含 init／cleanup）：

- 七离职方式×元／万元完整结果与原方法相等、140 边界组合、原 API 负数／非法小数校验，N+1 条件工资、清空、切页草稿及异步过期回复。
- 32 地区×两单位自动年值，用户不能编辑地区月值；两个窗口 1248×828／1360×860、七种方式的实际文档完整容纳、全部滚动最大值 0。
- 按 Qt 实际样式计算按钮内容 rect，宽高均足够容纳完整文字；按每行文字测量 sidebar 两标题，长题两行总高度也在内容 rect 内，位置在“我的”下方。
- 结果无菜单／Tooltip 的实际事件检查，离页后还原原策略；两资料启用、文件 URL 分发正确、PDF 真实存在；年度／多人／多形式等既有 sidebar 回归。
- 6297 个原函数／完整输出 oracle、54 场景合同、22 批量行，以及年度、批量、逐月、社保、草稿相邻消费者；六帮助的播放／暂停／重播／下一步／关闭及缺资源处理。

九项仓库静态检查另行通过：header syntax、Python reference、report period、report output path、report assets、UI shell、business Adapter、input pipeline、Excel build isolation，不作 Windows 运行证据。原测试不因新 UI 删除而放宽 oracle；旧手工月值测试改为所选地区自动年值，非法精度校验继续直接验证原 API。

**本轮没有新截图或视觉通过结论。** 前两轮预算保持 2／2；曾在阶段说明把本次整改等同于额外截图授权，已在上述更正凭证撤回判断，实际未执行第 3 轮。旧页签焦点边框对比、四个原 GIF 完整讲解帧视觉核验及额外轮待答保留。当前检查是实际行为／内容／字体区域／布局机械验证，用户外观验收仍待本候选试用；不新增财税报告视觉证据。

证据摘要：[severance-20261013.json](evidence/severance-20261013.json)。本地日志保留 `build/smart-tax-test/severance-feedback-20261013.txt`、`build/severance/*feedback-20261013.log`；本阶段源码标签 `checkpoint/20261013-severance-feedback-source`，后续包级交接标签 `checkpoint/20261013-severance-feedback-handoff`。

## 候选与续做

本源码阶段运行候选待装包：拟新建 `C:/Users/10255/Documents/财税分析工具验收/补偿金测算_内部候选_20261013_02/START.cmd`，从统一 `_02` 完整清单复制资料及依赖，再加入本模块原 GIF／provenance，替换新目录 EXE；不覆盖上一模块 `_20261012_01` 或统一 `_02`。实际 Runtime SHA、manifest／EXE 哈希与包内健康／安装检查在包级交接阶段记录，不把未装包状态写成通过。

用户操作：新候选中进入智能算税 → 工资个税规划 → 补偿金测算。选择地区后直接测算，无需填写地区工资；测算／清空文字完整，结果没有悬停提示或右键菜单，两资料位于左侧导航下方且能打开；七种方式和完整说明／结果仍同屏无滚动。

源码回退从本批固定 `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 另建 worktree；保留前一模块源码 `7ce60187b332786b10f91c83b12e8da2bdca68ce` 和其完整候选供对照。运行回退用已验收 `财税工资_统一整合_20261010_02` 整目录，不单换 EXE。下一步：新候选实际装包／全清单校验／health／install，保存源码与仅文档交接阶段，更新同 PR112 并核对远端 head／标签／实际 checks，再由用户试用。干净 Windows、生产账号、全部报告等价及系统默认 PDF 查看器未重验；未合并、未客户发行、未清理。
