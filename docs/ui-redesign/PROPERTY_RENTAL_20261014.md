# 房屋出租算税：页面与原正文恢复

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/76 。父协调任务 #66。
固定起点 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，分支 `codex/next-76-property-rental`，工作树 `C:/Users/10255/.codex/worktrees/caishui-next-76-property-rental`。

## 范围、联系人与授权

用户提供房屋出租算税.txt明确要求完成；需求SHA256 `a76dee9f244e7d5e61b127730f0d555c114cd588e1afc14f912adbeb47e116a8`。
图2参考布局、控件、交互及文案，保留当前蓝白配色、字体、计算数字；固定元，移除本页帮助问号、全部分类和单位选择，完整原正文直接显示，不滚动、不裁切。

执行 Codex / codex_tui / `01a135a3-7837-74a2-b165-1280f71bfa1d`；协调 alert-bedbug / codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e`。
共享块回执：[SCOPE-76](https://github.com/jmgim6276-arch/caishui-suiyue/issues/76#issuecomment-6166165090)。仅本场景输入/草稿/进出/正文接线、真实文库映射、私有测试及本模块阶段，不修改公共数值公式。
用户裁决：[R8/R9](https://github.com/jmgim6276-arch/caishui-suiyue/issues/76#issuecomment-6166179031)：先页面与正文，缺源弹窗单列；允许1248×828及1360×860最多两轮集中原生截图。当前原生截图0轮，GUI等待协调唯一编号；不启动其他Agent。

## 来源与实现边界

原版qzfdlg.cpp SHA256 `b64e1e20b909a0b27eb5b5a74368025c007d9b67248816ba816ca08080eaadec`，来自私有原代码归档；不提交整归档及票据账号示例。
`propertyrentalreport.h`只适配原渲染块，税额取现有SmartTaxResult；原数值引擎未改。正文包含普通/核定征收、双方承担、住宅/非住宅、收据分支；原百分号的格式串转义适配不改变显示。
租赁时长是合同输入，支付频率是现有计税周期，二者不混用。缺源合同自动填写、完税证明、代开发票/收据、租房流程及无偿租房动画单列，入口禁用并说明；不以伪造票据代替。
文库文章使用现役包真实article-1-24-1及article-3-2至3-6。所有页面改动限property-rental，车辆出租和卖房不接管。

## 本轮已运行与待验证

- Qt5.9/MinGW5.3 i686 Release -O2：私有正文及共享测试实际编译成功。
- 原dialogOracle 8745组（房屋出租3168）、54场景输入/单位契约、boundaryAndValidation：5Pass/0Fail/0Skip，含init/cleanup。
- 私有正文：4Pass/0Fail/0Skip；3168组正文数值与既有原始fixture一致，配色适配前后全文一致；启用私有原源oracle后，3168组全文与直接编译的原版渲染块逐字一致。
- 私有初版offscreen lifecycle/viewport：5Pass/0Fail/0Skip，但缺字体且初版测试未对齐正式启动样式，不能作为原生视觉证据；已补正式样式，后续重新核验。
- 完整business_engine构建进行中；原生两尺寸、控件/错误/切页/过期回复、完整候选健康检查和四报告、用户试用仍待验证。测试通过不得写成用户验收。

复现正文：先运行 `python tests/property-rental-source-oracle.py <已核验qzfdlg.cpp>`，qmake `tests/property-rental-report-test.pro CONFIG+=release CONFIG+=rental_source_oracle`，make后执行测试。原源只写入忽略目录build。正常CI不依赖私有归档。
共享回归入口：tests/smart-tax-test.pro；本页测试入口：tests/property-rental-ui-test.pro。捕图只在显式 `SYY_PROPERTY_RENTAL_CAPTURE=1` 时执行，须沿用总预算及GUI排程。

## 运行、回退与保留项

现役统一包仍为 `财税工资_全模块整合_20261013_01/START.cmd`，运行源码218e2d329171f54a4b756b75c89b1cad48f9b402；manifest c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5；EXE 3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f。本模块候选尚未交付。
两份费用报销模板与该旧清单哈希不符，旧包/旧清单保持原状；新候选如恢复只从已验回退包取原声明哈希，另记来源。
运行回退 `财税工资_统一整合_20261010_02` 整目录；源码回退在11d另建worktree，保留现场。
保留：整合包用户整体验收待记，奖金压缩39px历史压力失败，干净Windows/生产账号/全部原报告等价未验。
下一步：同源正式样式原生机械检查及预算内截图，完成候选验证、阶段提交/标签/Draft PR，交本会话用户试用。执行者不自行合并。

## 阶段提交后的实际进展与恢复点

Draft [PR127](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/127) 已提交，远端head及标签peeled均 `c08edd0a7e0f6d831bfb5c473a5197e84d906afc`，标签 `checkpoint/20261014-property-rental-page-source`。Git连接重置两次后通过Git Data API传输相同对象，tree/commit/annotated tag SHA均匹配。远端三项FAILURE的实际注释均为GitHub计费/额度导致job未启动；九项本地静态退出0。

候选 `C:/Users/10255/Documents/财税分析工具验收/房屋出租算税_内部候选_20261014_01/START.cmd` 已创建，源码c08edd0，EXE `08e43755bd5b53318e729f48d125fda052d261e998cc1a5420f0d62c0f0d8849`，manifest `5cb29c155a869b6feba8a72d41bc254ed8e2dcc641e68294a9e2f6fdaa030775`。5529声明文件核对通过；隔离开发PATH的offscreen健康0、匿名财务/税务HTML/PPTX安装验证0。不是原生窗口通过或用户验收；当前尚不作为完成的试用交付。

最终私有测试输入冻结在build/property-rental-report-test/gui-source-identity-03.json；正式样式测试EXE `fbd5a507f8f4da3626d954899a1bad47b92a9272eda857349a6f60415dec6101`。offscreen5/0/0（包括核定草稿恢复和输入边界）仅机械证据。扩展共享offscreen的monthly表格最大滚动1而期望0失败，在app/tests与11d相同的原整合binary同环境复现；未改断言。完整记录见[evidence](evidence/property-rental-stage-20261014.json)。

R10待用户裁决：[零月租金差异](https://github.com/jmgim6276-arch/caishui-suiyue/issues/76#issuecomment-6166984640)。现有引擎允许0元，原版UI则提示“请输入月租金”；原版正文不定义0/0综合税率。用户会话已问恢复原版提示或保留0计算且税率显示“—”，未收到答案前不擅改零值合同，现有候选不宣称该边界完成。

私有测试EXE的原生GUI槽 GUI-76-R1-20261014-2019 已完成并释放：同源EXE `fbd5a507…`，正式Fusion/微软雅黑UI/QSS/DPI/图标；预检和视觉各5通过/0失败/0跳过、exit0，1248×828与1360×860各一张原生截图，完整正文178px且无裁切。首次仅因子进程PATH缺Qt退出-1073741515，未进入测试；设置项目Qt5.9/MinGW5.3路径后同EXE通过。累计截图轮次1/2，PNG与SHA、槽记录见同目录证据。候选包自身PID窗口及正常WM_CLOSE仍未运行；没有共享GUI测试或用户试用验收。R10零租金口径待用户裁决。


## R10裁决及验证（2026-10-16）

用户明确零租金需要输入月租金。本页空值和数值零提示“请输入月租金”，不启动计算并清除旧结果。公共引擎不改。此前待裁决为历史状态。Release私有测试重编成功，offscreen requiredMonthlyRent/lifecycle 共4通过、0失败、0跳过，exit0。旧候选未重建，不含本次校验；完整包与原生验收尚未完成。