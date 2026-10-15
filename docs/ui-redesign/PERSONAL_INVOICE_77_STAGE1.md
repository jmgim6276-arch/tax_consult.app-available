# 个人代开发票：基础接入阶段

任务 [Issue77](https://github.com/jmgim6276-arch/caishui-suiyue/issues/77)，父协调 [Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。本阶段保存四区域基础接入，任务仍开发中，不是最终试用候选或用户验收通过。

## 范围和实现

用户提供《个人代开发票.txt》及正确四区域会话附件，授权完成、自测、内部新候选和PR。此前两张房租图不再作为本模块依据。正确附件标示的本机路径不可读，未取得图片文件哈希；有效材料与原文哈希在Issue记录。

协调回执 [6168329672](https://github.com/jmgim6276-arch/caishui-suiyue/issues/77#issuecomment-6168329672)允许私有面板和精确共享接入：仅 `personal-invoice` 的 `labor`、`labor-payments`、`labor-settlement`、`labor-net`、`personal-business`、`personal-business-net`。`internet-labor`未改。

`PersonalInvoicePanel`以顶部经营所得、左中劳务预缴、左下单次到手倒算、右侧原版汇算承接场景；页面固定元，隐藏本分类通用标题/问号/全部分类/单位切换/页签，离开恢复宿主控件。四区各用既有Controller形成不可变请求；地区改动失效所有旧回复，编辑及清除只失效对应区域。经营所得收入/净额分别保留草稿，复用既有社保/专项弹窗，金额回填仍为每月金额。所得税决策、税率、公共弹窗和资源/构建清单未修改。

保存通过宿主原 `RenderResult` 保留完整原HTML、参数、说明和原版口径提示。预览配色适配只改内存副本的颜色，保存字节不随预览改写。原版劳务汇算口径疑点仍保留，不能把本阶段视为法定汇算正确性认证。

## 本次实际验证

- Qt5.9 / MinGW5.3 i686 Release `-O2`，私有面板和workspace语法检查退出0；定向Qt测试工程实际编译/链接退出0。此不是完整 `business_engine` 主程序构建。
- 协调授权的 `77 OFFSCREEN-N1-20261014-2051`：显式 `QT_QPA_PLATFORM=offscreen`，Fusion、请求Microsoft YaHei UI 10与正式资源qss；0截图、0原生桌面窗口。实际6 Pass / 0 Fail / 0 Skip，包括4功能slots及初始化/清理，退出0。
- 9组原版劳务倒算/经营所得正倒算正文SHA256及保存字节比较；月金额请求不重复乘12；1/2/100筆请求以及0/负/非整数/超限拒绝；区域独立结果、编辑与地区旧回复失效；模式草稿及77→salary→individual-books→77、撤权状态。
- offscreen出现Qt字体目录警告；请求字体名称与原生字体实际可用性不是同一项验证，不据此证明原生字形、尺寸或视觉等价。
- 静态检查及远端checks以实际命令/PR为准，不把编译或此次定向测试代替全部共享回归。

身份与结果见 [N1证据](evidence/personal-invoice-n1-20261014.json)。原始编译/测试日志和identity留在本工作树 `build/personal-invoice-test`，不把EXE或build目录提交到源码。

## 未完成与续做

1. 用户Q3：长正文禁止框内滚动但允许整页滚动，还是整页也不得滚动。只暂停此选择相关几何/溢出验收。当前结果浏览器标记 `personalInvoiceOverflowPending`，不裁切或省略正文冒充通过。
2. 弹窗未选、确认、取消、关闭重开、手填覆盖和错误状态的实际GUI验收；当前只是已接入接口，不能宣称这些状态本轮均通过。
3. 原版资料/合同入口、复制和六场景更多边界，以及全部受影响共享回归需要按任务继续核对；本阶段不冒称完整图控件已恢复。
4. 1248×828与1360×860原生正式样式及两轮以内批量截图，仍需具体版本/窗口/张数及唯一GUI开始ID。当前本模块无截图消耗，历史预算不重置。
5. 完整 `business_engine` 主程序、新独立完整运行候选、包内实际资源/manifest/EXE校验、用户绑定具体候选的试用验收仍待完成。

当前唯一统一完整包与runtime218e保持未变。两份费用报销XLS漂移、整合包用户整体验收待记、奖金39px历史压力失败、干净Windows/生产账号/全部原报告等价未验保持可见。运行回退旧 `财税工资_统一整合_20261010_02` 整目录；本阶段源码回退另树固定11d，不覆盖原现场。

工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/breezy-wasp/build/personal-invoice-worktree`，分支 `codex/next-77-personal-invoice`，base `11d49319e2e39cd6be86ecff55def5d5366aa50e`；本阶段检查点 `checkpoint/20261014-personal-invoice-foundation`，Draft PR目标main。执行回邮thread `01a135a5-69ca-7200-9b1d-dcaf34c03efa`，协调thread `01a13595-be84-7423-8a84-0296b2ee751e`。下一次先读Issue77最新裁决和回执、current-version阶段信息、核真实HEAD/分支/未提交工作，再完成Q3及尚未验证的状态；执行者不自行合并。

## 2026-10-15 阶段测试包

N6原生Windows弹窗实际4Pass/0Fail/0Skip、exit0、0截图；证据见evidence/personal-invoice-n6-20261015.json。仅修正测试前提，公共Dialog及规则未改。N2–N5 offscreen崩溃及Windows B01默认选择导致的失败全部保留。

scripts/package-personal-invoice.py验证统一包声明文件；仅允许两份已知漂移费用模板从固定回退包匹配恢复到新目录，其他漂移失败，旧包不动。新阶段包尚未完成无滚动布局、资料链接/复制及完整共享回归，用户未验收。具体冻结包身份及启动结果记录Issue77。

阶段包已生成，5529声明文件匹配，health exit0。原生启动B01确认正式标题带v0.2.0.1015后缀、有响应，CloseMainWindow实际exit0；原严格标题断言失败、64位进程Modules未枚举出32位qwindows，清理后总时长52.9秒超30秒预算，因此自动启动门槛失败，不能称原生启动全通过。未重启，旧进程未碰，自有进程已释放，0截图。详见evidence/personal-invoice-package-20261015.json。
