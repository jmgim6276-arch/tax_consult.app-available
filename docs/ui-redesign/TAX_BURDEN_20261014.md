# 税负率控制测算：双场景内联正文

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/79 。父任务Issue66。
固定基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e`；独立分支 `codex/next-79-tax-burden`，PR目标main。
执行工作树 `C:/Users/10255/.codex/worktrees/caishui-next-79-tax-burden`；原obscene-cobra工作树保留。

## 授权和共享边界

用户任务文件要求完成页面改版、自测、新完整运行入口和提交PR，已授权本范围实施。
协调回执：https://github.com/jmgim6276-arch/caishui-suiyue/issues/79#issuecomment-6168335927 。
协调者Codex/codex_tui `01a13595-be84-7423-8a84-0296b2ee751e`；执行回邮 `01a135a7-d4bd-75e0-ba34-f8a4b46e5d2b`。
共享修改仅工作区vat-sales/vat-credit入口、表单、草稿、固定元和结果显示；共享测试仅对应UI合同和截图IO guard。引擎、mainwindow、全局样式、公共接口保持原实现。

## 本次行为与原文来源

- 两种倒算同屏，固定元；移除本页问号、全部分类和单位选择。
- 可选进项不含税金额只记录草稿，不加入引擎请求。原 `qsflkzdlg.cpp` 第189行读取该值，但203行计算未使用。
- 结果栏显示原calc1四段、calc2两段完整计算正文，不使用省略摘要。数值取不可变的引擎结果；原完整HTML保存及输入信息保留。
- 79-R1用户裁决：原价税合计说明 `不含税金额 ÷ (1 + 税率)` 改为 `不含税金额 × (1 + 税率)`；原算法一直为乘法，数字不变。除这一公式符号外不改写原计算正文。
- 参数变更使两组结果失效，两个清空操作各自独立；主计算保持worker及过期结果保护，次计算保持同步引擎。
- 两个底部说明使用原seps/zzssfl、zzssflyc动画；准备脚本只在新目录将前六字节PPPPPP恢复GIF89a，其他字节不变。新资源provenance记原始与恢复后的SHA。
- **行业增值税税负率选择依赖尚未完成**：原页面引用QZZSSFLDlg，但现有源码归档缺实现；通用TaxParameterDialog无该数据，行业预警图片实际为企业所得税。已请求用户提供此前组件位置。当前入口禁用并提示来源待补，手填税负率可继续；不得称弹窗验收通过。

## 验证及视觉预算

79-R2用户批准本次额外最多两轮集中截图，当前新增0/2，历史消耗保留。原生GUI须独立串行开始ID；offscreen检查不代替原生字体、画面或用户验收。

- 私有测试首轮建模问题：HTML渲染会折叠段首空格；原对话框oracle未提供引擎附加VAT行。修正测试为实际渲染全文及逐一比较全部原oracle字段，并独立验证VAT。首次失败日志保留，不改原oracle。
- 私有测试5Pass/0Fail/0Skip（含init/cleanup，offscreen）；两场景各108组原数值、完整正文及页面生命周期。offscreen字体缺失警告保持可见，几何仍待原生确认。
- 共享定向回归9Pass/0Fail/0Skip（含init/cleanup，offscreen）：sourceOracle 3564、dialogOracle 8745、54场景合同、calculationExamples、boundaryAndValidation、presentationContracts、recordingTaxBurdenDual。后者SYY_SKIP_CAPTURE=1只关捕图IO，全部断言和完整保存仍执行。
- 九项仓库静态回归通过；git diff --check通过。Impeccable layout detector输出空数组，不能认定其覆盖Qt/C++布局。
- 原生许可 `GUI-79-N0-20261014-2058`：private pageLifecycle 3Pass/0Fail/0Skip（含init/cleanup），9027ms，0图。1248×828/1360×860×两入口，实际文档高度、全部可见滚动区、固定元、独立清空、错误、salary往返草稿通过。测试EXE SHA256 `f3b78b41a8f0ab50669a089aa616a9b5e3f8deecf45ed02926e8d8e1378bad89`，已自然退出并回执释放桌面。
- 完整business_engine Release编译通过，Qt5.9/MinGW5.3 i686、-O2、全局无-ffloat-store；EXE SHA256 `49f3a405a48b53a6dc1819b7d3b76feefc5ca57ebcaedf5776f58a35e3afdb3b`。不是仅UI壳构建。包级运行及视觉仍待验。
- 两个原帮助资源共112/124帧均逐帧解码成功；实际弹窗播放、原生共享生命周期和新包运行待补。

## 交付和恢复

现役统一包仍为 `财税工资_全模块整合_20261013_01/START.cmd`，runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`，manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。
新包另目录，冻结源码后再生成；不覆盖旧包。旧包两份费用报销XLS漂移保留记录，新候选可从回退包取得与原声明哈希一致的两份文件，仅在新目录恢复并记录来源。
源码回退另worktree使用11d；运行回退 `财税工资_统一整合_20261010_02` 整目录。
奖金额外39px历史压力失败、干净Windows/生产账号/全部原报告等价未验、新统一包用户整体验收待记均不变。
当前无用户验收结论，不自行合并、发布、部署、清理或委派。
