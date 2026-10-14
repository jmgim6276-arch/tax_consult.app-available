# 开票缴税测算（Issue68）
任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/68
范围确认：https://github.com/jmgim6276-arch/caishui-suiyue/issues/68#issuecomment-6163182697
共享测试确认：https://github.com/jmgim6276-arch/caishui-suiyue/issues/68#issuecomment-6163685527

本阶段为内部源码候选，未用户验收。实际工作树 C:/Users/10255/.codex/worktrees/caishui-next-68-invoice-tax，分支 codex/next-68-invoice-tax，业务固定base 11d49319e2e39cd6be86ecff55def5d5366aa50e，源码阶段标签 checkpoint/20261014-invoice-tax-source，PR目标main。

## 需求及结果
用户提供“开票缴税测算.txt”，SHA256 331a1615e5462bf396d8d7d8c94fccee9b785674d2cc9e63f6e53093ac04f6af，明确请完成、直接继续、自测交试用与提交/推送/PR。参考图位于本机Screenshots/开票缴税测算子目录；图1 SHA256 a812e9a96bec05785762ff7eecae7ef0a48a2b016866f73f39b2ec4edd233229，图2 SHA256 ab50ae64cc511ce18800b6dbc2612b8073f33a6341806b07c05e2a5a3d914f07。图2只规定布局/控件/交互/文案，结果为空，不能作数值或全文oracle。

- INV-01：两类纳税人共享输入页，企业属性单选、纳税人单选、地区、金额与票种、计算/清结果及完整结果在同一页面；沿用既有蓝白、中文字体。
- INV-02：SmartTaxRequest/Result及引擎不改；原数值、单位、全部选项和边界保留。页面展示原结果文字并保留销项、进项和所得额等既有数字；保存完整原结构化结果、原说明、参数及注释，CSV继续用原ResultCsv。
- INV-03：“立即前往”复用OpenScenario(individual-fixed)，不修改公共导航算法或Issue65页面。corporate-income有独立可达链接，原实现不动。
- INV-04：原Calc展示语句和原tooltip全文来自hash锁定源；不读取旧账号/ini。不增加税率/政策；原文字包含历史口径及“综和税负”原字，未作现行法规核准。
- INV-05：1248×828及1360×860，无滚动/裁切，常规14px，结果最低12px。首轮有两处布局评审问题，已集中修改，最终复核待续。
- INV-06：清空保留输入；改参、类型切换、离页及权限变化使旧回复失效。Controller已有公共实现不改；公共primaryButton只在两invoice场景同步busy，防止旧消费者过早读在途结果。

## 模块边界
新私有invoicetaxpanel.h持有草稿/Controller和结果；invoicetaxdetail.h仅将原展示语句绑定原引擎冻结值，没有第二份计税模型。workspace只在两精确场景装配/退出/单位/计算/失效/保存委派。未修改MainWindow、引擎、AddDetails、公共Dialog外观、全局样式、资源及工具链配置。新头由qmake依赖扫描进入实际Makefile，最终重编显式-W该私有头，避免旧内联对象。

共享测试仅uiLifecycleAndCapture两invoice分支：旧smartTaxField和splitter宿主断言改为新共享面板的真实控件、完整结果/保存与零滚动判定。其他场景、原oracle和金额阈值不变。该slot显式SYY_SKIP_CAPTURE=1可无图；这不适用于其他混有无条件grab的slot。

## 本阶段实际验证
- invoice-tax-panel-test原数值/全文：4/0/0，exit0；2016原fixture的全部字段，每组元/万元误差<0.000001；2016原全文逐字一致。
- 共享无窗口计算：17/0/0，exit0；3564公共函数、8745原Dialog、1307完整Dialog、414优化器、924行业/表格、88工资、54场景契约及269股权/注销报告基准，另含边界/报告验证等。offscreen退休报告有Qt找不到字体目录警告，不能作原生画面证明。
- 原生首次无图：5/0/0，exit0；当时QTEST_MAIN默认样式，仅作机械/交互证据。
- 正式Fusion/微软雅黑UI10/原qss/图标/高DPI两属性无图：5/0/0，exit0；EXE 27676cf507c21d5fa8ac3270c0e5aa01ae4dfc0801f5eab778f50f7f1fa06101。
- 正式首轮：3/0/0，exit0，8张两尺寸/两模式空及成功图，目录screenshots/invoice-tax-20261014-round1。逐张读取后评审fix：属性标签与单选组间隔过大、顶部返回/单位控件拉宽。采用私有两列及原header stretch集中修正；第一轮原图和EXE指纹保留。
- 预算：同一新改版请求最多2轮，目前1/2；U3旧通用report采样和旧QKPJS独立窗口图证另保留，不重置同表面预算。独立Dialog原originalThreeCasesPerMode有无条件四图，本阶段不误跑。
- private/生产business_engine均已编译，配置Qt5.9/MinGW5.3 i686 Release -O2，全局无-ffloat-store。当前尚待修正后原生复核、54场景实际UI回归及包内证明；不以此前数值或机械结果替代。

定向命令由tests/invoice-tax-panel-test.pro构建；纯计算slots为originalNumbersAndUnits、originalFullText，原生无图slots为interactionAndLifecycle、validationHelpAndExpiry、layoutAndOptionalCapture（不设SYY_INVOICE_CAPTURE_DIR）。正式截图只设该专用目录，一次批次两窗口/两模式/两状态。共享54场景用smart-tax-test uiLifecycleAndCapture且SYY_SKIP_CAPTURE=1；原Dialog只跑entryKeyboardAndValidation无图消费者。

原文fixture为tests/invoice-tax/expected-original.qz，SHA256 807212a3e397f2f577ae9b0d7dc62e12a571cf46004fea81d18a6b445170f8e7。generate-original.py独立编译完整原Calc而不链接app引擎；原源SHA256 d147faed93d15ab521b28acbe127ebf6d508f926d1c1e1fde123bfaeddd6290a。printf字面百分号机械修正，不改显示内容。

## 候选、限制与回退
待验候选目录 C:/Users/10255/Documents/财税分析工具验收/财税工资_开票缴税_20261014_01。已从现役清单复制5530个声明文件，源码/EXE/最终manifest身份待冻结后单独记录；当前不是已交付统一包。统一运行入口和Runtime 218e、manifest c5ed…、EXE 3b1e…仍保留在current-version。

原“进项抵扣汇总”和“公司3大税种”配套讲解组件缺源，入口明确缺件；企业属性/纳税人区别及字段帮助为原文，销售合同使用真实资料。旧包两份费用报销模板哈希差异在新候选中按实际来源及旧expected/actual单列，不覆盖旧包或改旧清单。新整合包用户整体验收未记、39px奖金压力失败、干净Windows/生产账号/完整报告等价未验均保留。

源码回退另建worktree取11d；运行回退选财税工资_统一整合_20261010_02整目录（运行源码a69e2da8b21be0b051d036f2d3283ab1a45d2dbc），所有原现场保留。用户在本会话验收具体候选包、source SHA和PR head；验收后的合并由协调者核对执行，本执行者不合main。

## 保存显示修正阶段

fc67b0f阶段已完成正式原生全套7/0/0（7475ms）、第2/2轮8图3/0/0（2366ms）、共享54场景UI 3/0/0（23837ms）和独立Dialog入口3/0/0（1733ms）。第2轮逐张读取，首轮两项布局问题消除；两轮预算2/2用尽，不再自动截图。这些图绑定fc67b0f及私有测试EXE 0260b5a7924f63a8f472628ec520b60c32225cbdf2fcac725ab1caee3a1b1018，不冒充随后源码的截图。

最终保存内容核对发现原亮色说明文字需要既有深色块，现只在两个invoice场景的renderReport回调包装原detailHtml，数值、全文及原生预览布局不变。销售合同回调沿用原权限/真实资料/默认外部打开行为，将原隐藏公共status错误显式显示为弹窗，增加权限错误断言；真实外部Word打开失败还依赖本机文件关联，不推定全部验证。源码检查点checkpoint/20261014-invoice-tax-html，基点/回退fc67b0f，Runtime pending此标签。

下一步：串行无图最终私有测试与完整候选健康/安装导出/主窗口证明，补齐最终包身份、PR/head/真实检查和交接，再交用户试用。旧的阶段待办以本段及current-version模块条目为准。
