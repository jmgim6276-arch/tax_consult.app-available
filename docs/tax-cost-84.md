# 税负率倒算成本 · Issue84

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/84 ，父协调Issue66。
用户在2026-10-14提供“税负率倒算成本.txt”，授权完成、独立内部候选、提交推送和Draft PR；执行者不合并、不发布、不委派、不清理。

## 范围与合同

固定业务基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；文档快照acb29仅用于规则读取。
本页vat-cost/income-cost改为同屏两场景，共享含税收入、销项/进项税率，固定元。保留Engine原数值和错误判定；取消通用问号、全部分类、单位选择和打开完整报告，结果栏直接显示原完整正文。
私有实现 `app/taxcostpanel.h` / `app/taxcostpresentation.h`。共享仅workspace两场景装卸/生命周期/结果委托、qrc两个私有GIF别名、相关测试UI期望和截图文件IO guard；无Engine/mainwindow/全局样式改动。

输入金额为元，百分比为百分数点。输出金额取原Engine行；公式仅呈现，不重新计算原金额。零收入保留原零结果，派生成本率明确无法计算，不输出NaN。
共享输入编辑使两组结果失效；各自税负/所得税企业类型仅使对应结果失效；清空只清对应结果。排队计算使用场景独立generation，离开/隐藏/编辑拒绝旧回复；完整HTML保存不受动画进度影响。
行业参考为用户原版截图表，VAT20项、所得税45项。无选中不可确认，确认才回填，取消/关闭不变，重开保留；手改税负解除行业选择。不是官方当前阈值，不改税务规则。

## 来源

- 用户需求SHA256：`5a4dc4e04872c9e4de435d04abf1166183d5ee46c514795795c2e9726523ee19`。
- `Pictures/Screenshots/屏幕截图 2026-10-14 210905.png`：布局/控件/交互/文案/图标位置，SHA256 `2bf49011827dd40ad2909823d269d9fc67b8d5ab9cde3e4739a43229410d28f4`。沿用当前蓝白与14px正文，不沿用深色背景。
- VAT表210914.png：`15dae44ba0a014371eadb37ac0fe92fcd50718d7aefae51e386a0be66d4f3263`。
- 所得税表210924.png：`eaeffdcf74aa0c8a6110d6a4215e02d7845eb8f017376e79af529da132d7087e`。
- 原正文qsfldsdlg.cpp：`a02c83f145edcff280988e9cda64f0d5c533a79c196db61a29216172b1f8498d`，活动calc1/2。VAT五段、所得税四段；不采用原文件停用的#if0段。
- 原seps/zzssfl：`0272bec802f4b021412abb12c2507a17d3853024c1e87546e18efff5407c00a0`；只在新副本把前6字节PPPPPP换成GIF89a，恢复文件 `e6750e89afa0128c3eb927889e5c499d12ae224de4e5ffdb970d46658a60f581`，577×346、112帧全部解码。
- 原seps/sdssfl：`a09836402a4ddba213d309b5809b05e934f5e5b55140ca25365c632021f5b28b`；同操作恢复 `3baa14db54eab78a06fde2548180d7483fdabed16312cea2500b1043b7f82cd3`，530×283、108帧全部解码。未改原归档或像素。

**待用户裁决**：原所得税动画分母为“当期应纳税所得额”，当前测算为“不含税销售收入”。已提出仅修订动画分母/标记本轮修订，或照录并明确历史差异的选择；未擅改计算。该说明尚不能作为最终验收结论。

## 验证与状态

- Qt5.9/MinGW5.3 i686 Release -O2，完整business_engine编译通过，无全局-ffloat-store。
- 私有测试离屏8Pass/0Fail/1按需视觉Skip：432原oracle×双单位、完整中文原文、零/负/等边界、状态隔离与过期回复、两参考弹窗、Qt全部动画帧及重开、保存HTML、1248×828/1360×860几何和tax-cost→salary→tax-cost→原tax-burden→tax-cost。
- 共享纯数值7Pass/0Fail/0Skip：54场景合同、8745原oracle、示例、边界、呈现。
- 修复前日志保留：离屏字体目录缺失、异步测试读到上组结果、21px外层滚动、错误预期工资页通用单位可见、固定550ms等待的调度抖动。修复布局/测试同步和核对基线后重验，不改Engine断言。
- 原生Windows字形/交互、集中截图与完整候选包实测：待协调唯一开始ID。本轮一轮最多4张的初始截图授权见父66评论6168430299及协调回执；新增0/1，旧同表面历史未知保留。
- 用户最终试用未验收；39px奖金压力历史失败、干净Windows/生产账号/全部原报告等价未验、统一包用户验收待记保持可见。

构建测试：从根目录qmake `tests/tax-cost-panel-test.pro CONFIG+=release CONFIG-=debug` 到独立build目录，再mingw32-make -j2。功能测试可逐槽选择；`visualEvidence`只有显式设置TAX_COST_CAPTURE_DIR时生成4PNG。共享测试SYY_SKIP_CAPTURE仅控制图像文件IO，不跳功能断言；仍存在5个原有内存grab，不能当零截图全套擅跑。

## 运行、回退与下一步

统一现役包仍为“财税工资_全模块整合_20261013_01/START.cmd”，源码218e2d329171f54a4b756b75c89b1cad48f9b402；manifest c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5，EXE3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f。
独立暂存候选入口 `C:/Users/10255/Documents/财税分析工具验收/税负率倒算成本_Issue84_20261014_01/START.cmd`，运行源码 `df64f18de38cf3c1e7e9b2ad990e6c7158279c5f`；EXE `a8dbf23f6f55f8b52453228388be25f8356fc1114dc7fade5bc0ce0392fd2f06`，manifest `74033e4074e58c601ec9cc1514dde80534186c51f20b2999694cfd5170f9f2e3`。5527运行+2辅助文件核对通过，健康退出0，安装验证结构化status=passed、实际四种财务/税务HTML/PPTX通过；首次GUI子系统调用未捕获install退出码，不写为0。PPTX全CRC/XML通过，实际播放17/21页，模板残留slide parts40/107不作播放页数。原生交互/视觉及最终用户试用仍待。

打包脚本 `scripts/package-tax-cost-84.py` 拒绝覆盖已有目录；核验原manifest、所有原资源和新副本。仅在新候选从旧回退包复制两份与原声明哈希吻合的报销XLS，原包漂移保留。START.cmd本就在runtime清单，修订脚本保留其原字节，不重复声明aux；不改变运行源码。
证据见 [本轮凭证目录](ui-redesign/evidence/tax-cost-84)。[Draft PR133](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/133) 源码阶段head=df64f18，远端peeled标签同值。远端Source checks三项FAILURE，annotation为账号付款/额度导致job未启动；本机9项静态检查全部通过，不能代替远端成功。文档/打包凭证检查点 `checkpoint/20261014-tax-cost-84-package-evidence`，运行源码仍df64f18，最终PR head以远端核对为准。
运行回退“财税工资_统一整合_20261010_02”整目录；源码另树取固定11d，保留当前现场。
下一步：取得原生串行开始ID、完成受影响回归和4图核验；动画口径等用户选择；冻结提交/标签、打新包验证、Draft PR及远端head/checks核对，用户本会话验收后协调者决定合并。
