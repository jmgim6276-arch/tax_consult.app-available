# 2026-10-13 九模块统一整合

关联 [父Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)及子53–61。用户确认九个模块验收通过并允许合并；按约定先验证整合分支、完整内部包再通过PR103合main。客户发行、部署、清理另属范围。当前执行状态见 [当前版本](../current-version.md)。

## 固定来源

| PR | 冻结交接SHA |
| --- | --- |
| 103整合起点（非最终head） | `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` |
| 104 | `a02d26d60346596fbd14ed463392dbf7fd38a7b9` |
| 105 | `3c92852e8154714cda523127b60d4b950f0abd2b` |
| 106 | `e727c6f43c9309ce570dfa360e7803d1632abc22` |
| 107 | `5cc9831b37bdb66f5c37dcbc37c3f9c84966e674` |
| 108 | `ce6d3cbb5e0b79b2af2ef26ad1002cbe0a990ff1` |
| 109 | `7ff8c36279a195b3e166a8a865a34ae05276b68d` |
| 110 | `414c1c1fc9a979ed1e1a6ac8e6ecfdb03bf99f8a` |
| 111 | `86b51349235c2805214982530feca38f9a18be2d` |
| 112 | `5a04d86a0135b200ead7a61b8f9ad47b507ad787` |
| 113 | `4ad0d53fa2f938cdc86dc99ea3c6250c4bcbad44` |

PR104–113各用真实no-ff merge保留历史，标签 `checkpoint/20261013-integrate-prNNN`。冲突按场景保留双方输入、单位切换、异步失效、页签导航、借用控件退出恢复与结果显示。PR112最新交接包含鼠标切换tab的串页修复；原9504交接、旧运行包及最新模块候选全部保留。未改税率／引擎公式、财税解析、依赖版本和全局格式。

## 整合后修正

生产修正仅老板页显式恢复纵向splitter、退出老板页恢复横向滚动策略，以及年薪输入区上下限246→248（消除底部2px滚动）。共用测试按已验收的新私有工资、奖金、逐月面板和隐藏多处完整报告入口访问活跃控件；保留原数值、单位、异步过期回复、保存HTML原文及零外部滚动断言。多处专属测试退出到工资／老板／加薪时采用这些页面各自已验收的入口与滚动合同，仍验证原草稿、单位与借用控件恢复；它抓到的老板页横向策略泄漏已修复，没有修改批量／通用场景原恢复预期。

空公积金与显式零HTML对照存在生成时间跨秒的偶发失败。刻意等待1100ms的实际probe确认唯一差异为“测算时间”的秒数；正式断言验证唯一字段、日期格式及实际运行时间范围，只对齐该时间字段，其他HTML全部逐字比较。原失败、probe原文及修复后日志均保留在build。

## 本次实际验证

Qt5.9／MinGW5.3 Release实际完整业务与各测试编译退出0；全局-O2且无-ffloat-store，原单文件例外保留。GUI测试串行，捕图关闭，不重置任何模块视觉预算。

| 测试 | Pass / Fail / Skip或退出码 |
| --- | --- |
| smart-tax-test | 77 / 0 / 2 |
| salary-measurement-test | 51 / 0 / 0 |
| salary-raise-test | 12 / 0 / 1 |
| multi-source-income-test | 22 / 0 / 1 |
| bonus-planning-test | 13 / 0 / 1 |
| monthly-employee-test | 8 / 0 / 0 |
| monthly-payroll-panel-test | 6 / 0 / 0 |
| financial-controller-flow-test | 退出0 |
| analysis-workspace-state-test | 退出0 |
| reading-view-test | 退出0 |
| analysis-result-flow-test | 退出0 |
| u4-invoice-integration | 退出0 |

完整共享原oracle（包括3564源码样本、8745原弹窗样本、1307恢复弹窗样本、414 worker样本、924表格样本、88工资样本、269报告模板对照）保留；54场景、年度／批量、老板、人数、收入形式、补偿金页签和逐月共同运行。九项静态检查与git diff --check通过。细节与日志SHA见 [源码证据](evidence/module-integration-source-20261013.json)。奖金常规全例及真实最小窗口通过；历史extra-height-loss39压力用例仍失败。本次整合原全套12Pass/2Fail/1Skip还抓到新工资页采用私有面板的旧测试断言，已修正并在常规全例重新验证；压力用例源码及失败日志原样保留，不把筛选后的成功声称为原完整套件成功。

双轴只读评审：Standards发现的splitter问题已修正，无剩余发现；Spec提出的老板／年薪几何问题已修正，数值与保存原文断言未弱化。评审不代替实际本机执行。

## 包、回退与未验

完整包已按下节Runtime218e重编并验证，PR103和文档PR114已合main；“Runtime pending”是装包前的历史状态，原文可在 [阶段快照](https://github.com/jmgim6276-arch/tax_consult.app-available/blob/764d69d07298fcded0d714b75b8a4ddd5ad47f15/docs/ui-redesign/MODULE_INTEGRATION_20261013.md)检索。旧统一 `_02` 整目录、7ed与合前main fdef全部保留。整合包用户验收、干净Windows、生产账号与全部报告等价仍待独立记录，不发布客户版本。


## 完整包实际结果

运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；内部入口 `C:\Users\10255\Documents\财税分析工具验收\财税工资_全模块整合_20261013_01\START.cmd`。manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。5527运行项／3辅助项全部长度／SHA256通过，旧统一_02清单身份仍不变。健康、安装实际退出0，真实四类财务／税务HTML/PPTX及五模板循环全部核验通过。详细PPT页数／报告哈希见 [包级证据](evidence/module-integration-package-20261013.json)。

交接检查点 `checkpoint/20261013-module-integration-handoff` 只记录包证据，不把文档提交冒充运行源码。模块用户验收已获确认，新整合包本机验证通过，整合包用户验收独立待记。PR103已按授权合main；该句装包前的未推送／未合入状态已由下节实际记录更新，全部旧包、工作树和输出保留。


## 主线合并后的实际验证

PR104–113已合入约定整合分支，PR103精确head6813的三个checks最终SUCCESS后由Draft转为可评审并按授权MERGED。主线提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`；合并消息保留Checkpoint/Base/Runtime/Rollback/Next-Step，远端主线标签单独核对。

合main后重新qmake/make完整业务与共享测试均退出0；应用源码树与运行源码218e完全一致，EXE SHA256仍 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。完整共享回归实际再次77Pass/0Fail/2按需截图Skip，见 [主线验证](evidence/module-integration-main-verification-20261013.json)。固定收尾检查点 `checkpoint/20261013-module-integration-closeout` → `11d49319e2e39cd6be86ecff55def5d5366aa50e`供下一轮复用；链接修正head `ec74943edd7211c751d3be25b3997e9e71ba60b8`经PR114合main，当前主线 `a2dc605d79697dafbbfc7f84bc75ce638ddb7157`，运行包身份不变。后续准备报告／知识收尾文档的Draft状态以 [当前版本](../current-version.md)及各自PR为准。
