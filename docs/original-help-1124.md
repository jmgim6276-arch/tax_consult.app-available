# 税参谋 2.0 原版 GIF 和合同资料

桌面模块 #154，接续合同下载与五项说明动画的[上一检查点](contract-previews-help-gifs-1123.md)。本机原件位于旧版安装目录的 seps 文件夹。媒体归档按原文件 ID 去重。

## 交互与验收

- 第一批 32 个现有入口复用 24 个 GIF 与 3 张 PNG。单独计税保留三处红框。两种解除劳动合同流程提供悬停注释和原模板下载。六张有标注的图共 51 处注释和 22 个保存模板链接，模板按文档内容和合同库 ID 匹配。
- 11 月 25 日在 43 个算税场景实点 125 处已标记的可见入口（66 种素材，含 3 张 PNG）。其中新增企业注销教程 1 处。数据由 Qt 测试 originalHelpScenarioLinks 从真实按钮采集。已撤下的五个白色说明按钮分别为「工资与劳务差异」「工资组成」「个体户成本说明」「减资流程动图」「混合持股分红汇总」。已有的专用算税播放器另列。
- “多地领收入 → 劳务报酬8项证据链”沿用原 dcsb 按钮指向 lwbczjl。查账征收保留已知文字和五档税率弹窗。智能排版依约跳过。
- 已知带重播图标的对话框播一次后停在末帧，按原图标重新播放。录屏可暂停或定位。其余未实证的通用动画按文件循环字段播放。逐帧时长源于原 GIF；实际绘制还受系统计时影响。
- 四个补偿金动画此前已由专用播放器加载。入职与工资合规等下载图已恢复原始悬停文字，当前选择另存为即可保留模板副本。
- 财务指标与报告按钮采用原 GIF，指标数值、说明、禁用态和生成动作沿用现有业务控件。已有配置优先于登录页的 kxcz 后备图。账号版没有已核实的独立加载窗口，其余品牌的启动条件待核对。

[上轮 28 个原版动图及本轮处理结果](original-help-missing-1125.md)

## 逐份媒体与入口

原版业务按钮名取自旧程序源码的点击处理函数。现有入口列列出实点场景；无独立控件时提供原 ID、目标场景、当前控件及缺口。循环值 0 表示文件可无限重复。

| 原文件 | 原版界面或按钮（文件、槽名及行号） | 2.0 入口、状态或核对依据 | 帧数 / 帧延时（毫秒） / 文件循环 |
|---|---|---|---|
| `czzsss` · 查账征收个体户如何算税 | qgthdlg.cpp · 税率弹窗调用 (L1447)、qgthdlg.cpp · 文字说明调用 (L1566) | individual-books · 原文和税率弹窗已核，单独播放入口未证实。 | 147 / 30 / 0 |
| `gz_dj` · 1个人在多家公司上班的 4 点注意事项 | qgzchmultidlg.cpp · 原版按钮调用 (L569) | multi-source-income · 实际按钮播放 lwbczjl。 | 231 / 30 / 0 |
| `hbdy` · 智能排版指什么？ | 智能排版指什么？ | 按用户要求跳过。 | 331 / 30 / 0 |
| `login` · 登录标志（无前缀款） | 登录标志（无前缀款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 103 / 30 / 0 |
| `load` · 加载画面（无前缀款） | 加载画面（无前缀款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `kxczlogin` · 登录标志（kxcz款） | 登录标志（kxcz款） | 界面素材 · 登录标志（kxcz款） | 1 / 0 / 未设 |
| `kxczload` · 加载画面（kxcz款） | 加载画面（kxcz款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `bwlogin` · 登录标志（bw款） | 登录标志（bw款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 95 / 30 / 0 |
| `bwload` · 加载画面（bw款） | 加载画面（bw款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `tflogin` · 登录标志（tf款） | 登录标志（tf款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 1 / 0 / 未设 |
| `tfload` · 加载画面（tf款） | 加载画面（tf款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `xyylogin` · 登录标志（xyy款） | 登录标志（xyy款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 1 / 0 / 未设 |
| `xyyload` · 加载画面（xyy款） | 加载画面（xyy款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `zclogin` · 登录标志（zc款） | 登录标志（zc款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 1 / 0 / 未设 |
| `zcload` · 加载画面（zc款） | 加载画面（zc款） | 账号界面 · 已封装，当前版本启用此款的选择条件待核。 | 90 / 30 / 0 |
| `cwtj` · 财务指标 · 收入、成本、税金、费用四项金额 | 财务指标 · 收入、成本、税金、费用四项金额 | 界面素材 · 财务指标 · 收入、成本、税金、费用四项金额 | 50 / 40 / 0 |
| `lrje` · 财务指标 · 利润额 | 财务指标 · 利润额 | 界面素材 · 财务指标 · 利润额 | 60 / 30 / 0 |
| `bfbgreen` · 财务指标 · 利润率 | 财务指标 · 利润率 | 界面素材 · 财务指标 · 利润率 | 60 / 30 / 0 |
| `bfbyellow` · 财务指标 · 毛利率 | 财务指标 · 毛利率 | 界面素材 · 财务指标 · 毛利率 | 60 / 30 / 0 |
| `bfbblue` · 财务指标 · 净利率 | 财务指标 · 净利率 | 界面素材 · 财务指标 · 净利率 | 60 / 30 / 0 |
| `report` · 出具财税分析报告 | 出具财税分析报告 | 界面素材 · 出具财税分析报告 | 117 / 30 / 0 |
| `dccwtj` · 生成财务状况分析报告 | 生成财务状况分析报告 | 界面素材 · 生成财务状况分析报告 | 117 / 30 / 0 |
| `dcswtj` · 生成税务风险评估报告 | 生成税务风险评估报告 | 界面素材 · 生成税务风险评估报告 | 117 / 30 / 0 |
| `return` · 返回 | 返回 | 界面素材 · 返回 | 153 / 30 / 0 |
| `0yzg` · 可以0元转股的 7 种情况 | qgqdlg.cpp · 0yzg (L1454) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 150 / 30 / 0 |
| `bcjmgs` · 补偿金免个税？ | qlzbcjdlg.cpp · bcjmgs (L928) | 既有专用播放器 · severanceHelp_0 | 256 / 30 / 0 |
| `bfgzzjsb` · 可以给员工不发工资、只交社保吗？ | qyljdlg.cpp · bfgzzjsb (L1108) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 119 / 30 / 0 |
| `bnjz` · 不能减资的 6 种情况 | qjzdlg.cpp · bnjz (L1543) | capital-reduction → 不能减资的6种情况 | 49 / 30 / 0 |
| `bnzcgth` · 不能注册个体户的 50 大行业 | qgthdlg.cpp · bnzcgth (L1604) | individual-books → 哪些行业不能注册个体户；individual-fixed → 哪些行业不能注册个体户；individual-levy → 哪些行业不能注册个体户；individual-profit → 哪些行业不能注册个体户 | 44 / 30 / 0 |
| `bnzcgthdr` · 不能注册个体户的 8 类人 | qgthdlg.cpp · bnzcgthdr (L1609) | individual-books → 哪些人不能注册个体户；individual-fixed → 哪些人不能注册个体户；individual-levy → 哪些人不能注册个体户；individual-profit → 哪些人不能注册个体户 | 195 / 30 / 0 |
| `bsjhg` · 公司不按时完成实缴的后果是什么？ | qczdlg.cpp · bsjhg (L568) | capital-assessment · 出资测算现有一项综合资料“注册资金出资方式以及实缴、认缴的风险”。 此项无对应独立按钮。 | 106 / 30 / 0 |
| `chsx` · 企业注销债务偿还顺序 | qzxdlg.cpp · zxzwchsx (L1382)、qzxnewdlg.cpp · zxzwchsx (L739) | company-closure → 注销债务偿还顺序 | 153 / 30 / 0 |
| `cygthorgs` · 创业到底用个体户还是公司？ | qgthvsgsdlg.cpp · cygthgs (L1016) | individual-company · 页面显示区别、成本、四大优势、四大劣势和老板工资五个资料入口。 此项无对应独立按钮。 | 141 / 30 / 0 |
| `dejjf` · 超大额居间费如何处理？ | qjjfdlg.cpp · dejjf (L2131) | 既有专用播放器 · 超大居间费如何处理 | 262 / 30 / 0 |
| `fhzysx` · 分红的 12 个注意事项 | qgqdlg.cpp · fhzysx (L1464) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 74 / 30 / 0 |
| `gjjqzjn` · 公积金是强制缴纳的吗？ | qyljdlg.cpp · gjjqzjn (L1079) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 135 / 30 / 0 |
| `gqfhjs` · 混合持股 “分红” 缴税情况汇总 | qgqdlg.cpp · fhzrjs (L1409) | 11 月 25 日按用户要求撤下白色「混合持股分红汇总」按钮，原素材随包保留 | 100 / 30 / 0 |
| `gqgg` · 什么叫股权杠杆 | qgqsjdlg.cpp · gqgg (L704) | equity-structure → 股权杠杆指什么? | 311 / 30 / 0 |
| `gqsjywt` · 有问题的 6 类股权设计 | qgqsjdlg.cpp · 5wt (L709) | equity-structure → 存在问题的6种股权设计模式 | 121 / 30 / 0 |
| `gqsmx` · 股权的 9 条生命线 | qgqsjdlg.cpp · gqbl (L699) | equity-structure → 股权9条生命线 | 95 / 30 / 0 |
| `gqzrjs` · 混合持股 “股权转让” 缴税情况汇总 | qgqdlg.cpp · zr (L1459) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 126 / 30 / 0 |
| `grjkggs` · 个人借款给公司，年利率定多少合适？ | qjklxdlg.cpp · nll_gr (L498) | loan-corporate → 年利率定多少合适？；loan-personal → 年利率定多少合适？ | 117 / 30 / 0 |
| `grjzjs` · 个人股东减资要交哪些税 | qjzdlg.cpp · grjzjs (L1553) | capital-reduction → 个人股东减资要缴哪些税 | 128 / 30 / 0 |
| `grmcggs` · 个人卖车给公司的注意事项 | qmmcdlg.cpp · grmcggs (L1281) | vehicle-purchase → 个人将车辆卖给公司的注意事项；vehicle-sale → 个人将车辆卖给公司的注意事项 | 163 / 30 / 0 |
| `gsjkggs` · 公司借款给公司，年利率定多少合适？ | qjklxdlg.cpp · nll_qy (L503) | loan-corporate → 年利率定多少合适？；loan-personal → 年利率定多少合适？ | 50 / 30 / 0 |
| `gsjktolb` · 企业借款给老板的风险有哪些 | qjklxdlg.cpp · lbjkfromgs (L1012) | loan-corporate → 老板从公司借款出来的风险；loan-personal → 老板从公司借款出来的风险 | 83 / 30 / 0 |
| `gslrfp` · 公司赚的钱，如何进行分配？ | qlblgzdlg.cpp · gslrfp (L382) | boss-income → 公司利润如何分配? | 141 / 30 / 0 |
| `gth2dsz` · 个体户 2 大税种：增值税 + 经营所得个税 | qkgsdlg.cpp · gthsz (L1443) | business-entity → 个体户的2大税种 | 79 / 30 / 0 |
| `gthcb` · 个体户成本包含哪些？ | qgthvsgsdlg.cpp · gthcb (L1031) | individual-company → 个体户成本费用 | 112 / 30 / 0 |
| `gthgsjs` · 查账个体户 vs 小规模公司 缴税对比 | qgthvsgsdlg.cpp · gthjyfx (L1011) | individual-company · 页面显示区别、成本、四大优势、四大劣势和老板工资五个资料入口。 此项无对应独立按钮。 | 264 / 30 / 0 |
| `gthjscgs` · 个体户缴税比公司还多？ | qgthvsgsdlg.cpp · gthgsjsdb (L1026) | individual-company · 页面显示区别、成本、四大优势、四大劣势和老板工资五个资料入口。 此项无对应独立按钮。 | 209 / 30 / 0 |
| `gthjyfx` · 个体户交易 10 大风险 | qgthdlg.cpp · gthfx (L1629) | individual-books → 个体户经营风险；individual-fixed → 个体户经营风险；individual-levy → 个体户经营风险；individual-profit → 个体户经营风险 | 190 / 30 / 0 |
| `gthlbfgz` · 个体户能否给老板发工资 | qgthvsgsdlg.cpp · gthlbgz (L1021) | individual-company → 个体户给老板发工资 | 127 / 30 / 0 |
| `gthvsgs` · 个体户和公司的 6 大差异 | qgthvsgsdlg.cpp · gthvsgs (L1006) | individual-company → 个体户和公司的区别 | 168 / 30 / 0 |
| `gthyls` · 个体户优劣势汇总 | qgthdlg.cpp · gthyls (L1614) | individual-books → 个体户的优势；individual-fixed → 个体户的优势；individual-levy → 个体户的优势；individual-profit → 个体户的优势 | 46 / 30 / 0 |
| `gzandgth` · 个人既是个体户老板，又在其他单位上班领工资，个税如何缴？ | qgsdbcsdlg.cpp · gz_gth (L787) | income-forms → 个体户老板又在其他公司上班，个税如何缴? | 201 / 30 / 0 |
| `gzandlwbc` · 在同一家公司，同时领取“工资”+“劳务报酬”的风险 | qgzchmultidlg.cpp · gzandlwbc (L575) | multi-source-income → 一家公司能同时领工资+劳务报酬吗? | 271 / 30 / 0 |
| `gzbdd` · 工资发放波动过大有风险吗？ | qnzjchdlg.cpp · gzbdd (L612) | bonus-planning → 工资发放波动太大有问题吗？ | 65 / 30 / 0 |
| `gzff` · 工资必须通过对公发放吗？ | qgzchdlg.cpp · gzdg (L1113) | annual-planning → 工资只能通过对公发放吗? | 221 / 30 / 0 |
| `gzhg` · 合规发放工资的 5 大要点 | qgzchdlg.cpp · gzhg (L1095) | annual-planning → 如何合规发放工资 | 76 / 30 / 0 |
| `gzlwbcjsdb` · 领取工资和劳务报酬，到手金额对比图 | qgsdbcsdlg.cpp · gzlwbcjsdb (L802) | income-forms → 工资劳务报酬缴税对比 | 108 / 40 / 0 |
| `gzlwbclower` · 工资和劳务报酬，哪个更省个税？为什么说劳务报酬相当于打 8 折？ | qgsdbcsdlg.cpp · gzlwbclower (L775)、qlwbcdlg.cpp · gzlwbclower (L1313) | income-forms → 工资和劳务报酬哪个更省税?；labor → 工资和劳务报酬哪个更省税；labor-net → 工资和劳务报酬哪个更省税；labor-payments → 工资和劳务报酬哪个更省税；labor-settlement → 工资和劳务报酬哪个更省税；personal-business → 工资和劳务报酬哪个更省税；personal-business-net → 工资和劳务报酬哪个更省税 | 263 / 30 / 0 |
| `gzss` · 工资个税计算方式 | qgscsdlg.cpp · gzjs (L892)、qgzchdlg.cpp · gz (L1088) | annual-planning → 工资个税如何计算；salary → 工资个税如何计算 | 155 / 30 / 0 |
| `gzvslwbc` · “工资”对比“劳务报酬”的 6 大差异 | qgsdbcsdlg.cpp · gzvslwbc (L781)、qgzchmultidlg.cpp · gzvslwbc (L581)、qlwbcdlg.cpp · gzvslwbc (L1307) | income-forms → 工资和劳务报酬6大差异；labor → 工资和劳务报酬6大差异；labor-net → 工资和劳务报酬6大差异；labor-payments → 工资和劳务报酬6大差异；labor-settlement → 工资和劳务报酬6大差异；multi-source-income → 工资和劳务报酬6大差异；personal-business → 工资和劳务报酬6大差异；personal-business-net → 工资和劳务报酬6大差异 | 91 / 30 / 0 |
| `gzzc` · 工资收入的 6 个部分 | qgscsdlg.cpp · srzc (L944)、qgzchdlg.cpp · sr (L1107) | 11 月 25 日按用户要求撤下白色「工资组成」按钮，原素材随包保留 | 342 / 30 / 0 |
| `gzzjl` · 发工资的 8 个证据链 | qgzchdrdlg.cpp · gzzjl (L1176) | people-planning → 发工资的8个证据链 | 160 / 30 / 0 |
| `hdvscz` · 个体户 核定和查账的 4 大差异 | qgthdlg.cpp · hdvscz (L1619) | individual-books → 核定与查账差异；individual-fixed → 核定与查账差异；individual-levy → 核定与查账差异；individual-profit → 核定与查账差异 | 174 / 30 / 0 |
| `hdzcz` · 个体户核定转查账的 5 个坑 | qgthdlg.cpp · hdzcz (L1624) | individual-books → 核定转查账；individual-fixed → 核定转查账；individual-levy → 核定转查账；individual-profit → 核定转查账 | 97 / 30 / 0 |
| `hsqjbgs` · 个税汇算清缴，补个税的 4 种情况 | qgscsdlg.cpp · hsqjbgs (L964) | salary → 汇算清缴补个税？ | 136 / 30 / 0 |
| `hsqjtgs` · 个税汇算清缴，退个税的 4 种情况 | qgscsdlg.cpp · hsqjtgs (L959) | salary → 汇算清缴退个税？ | 133 / 30 / 0 |
| `jdsbjs` · 合规降低社保基数的方法 | qyljdlg.cpp · sbjs_jd (L1097) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 215 / 30 / 0 |
| `jjfbl` · 居间费有 5% 的比例限制吗？ | qjjfdlg.cpp · jjfbl (L5636) | 既有专用播放器 · 居间费与项目金额比例 | 120 / 30 / 0 |
| `jjfgsjs` · 公司接收居间费该如何分配？ | qjjfdlg.cpp · fp2 (L2277) | 既有专用播放器 · 公司接收居间费分配方式 | 140 / 30 / 0 |
| `jjfhf` · 居间费合法吗？ | qjjfdlg.cpp · jjfhf (L5630) | 既有专用播放器 · 居间费是否合法 | 193 / 30 / 0 |
| `jjfhg` · 居间费合规要点 | qjjfdlg.cpp · hg (L5624) | 既有专用播放器 · 居间费合规要点 | 45 / 30 / 0 |
| `jyztlx` · 经营主体类型有哪些？ | qkgsdlg.cpp · jyztlx (L1427) | business-entity → 经营主体类型有哪些？ | 206 / 30 / 0 |
| `jzlc` · 减资流程 | qjzdlg.cpp · jzlc (L1548) | capital-reduction → 查看减资流程 | 138 / 30 / 0 |
| `lbjkgqy` · 老板借款给企业的风险有哪些 | qjklxdlg.cpp · lbjktogs (L1007) | loan-corporate → 老板借钱给公司的风险；loan-personal → 老板借钱给公司的风险 | 136 / 30 / 0 |
| `lblgz` · 老板领工资的6个注意事项 | qlblgzdlg.cpp · lblgz (L397) | boss-income → 老板领工资的6个注意事项 | 109 / 30 / 0 |
| `lbwczf` · 老板无偿租房给企业使用的注意事项 | qzfdlg.cpp · lbwczf (L1274) | property-rental → 老板能无偿租房给企业吗 | 128 / 30 / 0 |
| `ldhtdq` · 劳动合同到期辞退要给补偿吗？ | qlzbcjdlg.cpp · htdq (L893) | 既有专用播放器 · severanceHelp_2 | 143 / 30 / 0 |
| `lwbchlw` · 哪些属于互联网从业人员从互联网平台取得的收入 | qlwbchlwdlg.cpp · srlx (L1145) | internet-labor · 月度页和年度页现有输入、应用、清空、计算及导出控件。 此项无对应独立按钮。 | 103 / 30 / 0 |
| `lwbchlwss` · 从互联网平台取得的收入如何预缴算税？ | qlwbchlwdlg.cpp · jsgc (L1156) | internet-labor · 月度页和年度页现有输入、应用、清空、计算及导出控件。 此项无对应独立按钮。 | 92 / 30 / 0 |
| `lwbckp` · 劳务报酬发票如何开具 | qgzchmultidlg.cpp · kp (L587)、qlwbcdlg.cpp · lwbckp (L1325) | labor → 劳务报酬如何开票；labor-net → 劳务报酬如何开票；labor-payments → 劳务报酬如何开票；labor-settlement → 劳务报酬如何开票；multi-source-income → 手机上代开劳务报酬发票；personal-business → 劳务报酬如何开票；personal-business-net → 劳务报酬如何开票 | 473 / 70 / 0 |
| `lwbcyjqt2` · 互联网从业人员取得劳务报酬计算个税的 2 个前提 | qlwbchlwdlg.cpp · qttj (L1140) | internet-labor · 月度页和年度页现有输入、应用、清空、计算及导出控件。 此项无对应独立按钮。 | 124 / 30 / 0 |
| `lwbczjl` · 发劳务报酬的 8 个证据链 | qgzchmultidlg.cpp · dcsb (L569)、qlwbcdlg.cpp · lwbczjl (L1301) | labor → 发放劳务报酬的8项证据链；labor-net → 发放劳务报酬的8项证据链；labor-payments → 发放劳务报酬的8项证据链；labor-settlement → 发放劳务报酬的8项证据链；multi-source-income → 劳务报酬8项证据链；personal-business → 发放劳务报酬的8项证据链；personal-business-net → 发放劳务报酬的8项证据链 | 117 / 30 / 0 |
| `mlljs` · 毛利率如何计算 | qkpjddlg.cpp · mll (L901) | invoice-uplift → 毛利率计算方法 | 117 / 30 / 0 |
| `nobc` · 要想辞退员工不给补偿，需遵循以下 7 步流程 | qlzbcjdlg.cpp · nobc (L872) | 既有专用播放器 · severanceHelp_3 | 213 / 30 / 0 |
| `norn1` · “N” 和 “N+1” 分别指什么？ | qlzbcjdlg.cpp · NorN1 (L866) | 既有专用播放器 · severanceHelp_1 | 69 / 30 / 0 |
| `nxgssj` · 哪些公司要完成实缴？ | qczdlg.cpp · nxgssj (L563) | capital-assessment · 出资测算现有一项综合资料“注册资金出资方式以及实缴、认缴的风险”。 此项无对应独立按钮。 | 203 / 30 / 0 |
| `nzjdlhbjs` · 年终奖的“单独计税”、“合并计税”分别指什么？ | qgscsdlg.cpp · whathbdljs (L923)、qnzjchdlg.cpp · nzjdlhbjs (L578) | bonus-planning → 年终奖合并与单独计税的区别；salary → 年终奖合并与单独计税的区别 | 177 / 30 / 0 |
| `nzjhbjs` · 年终奖什么情况下，应该“合并计税”？ | qgscsdlg.cpp · hbjs_2 (L915)、qnzjchdlg.cpp · nzjhbjs (L583) | bonus-planning → 年终奖何时应合并计税？；salary → 年终奖何时应“合并计税”？ | 331 / 30 / 0 |
| `nzjlq` · 年终奖的 6 大雷区 | qgscsdlg.cpp · nzjlq (L908) | salary → 年终奖“雷区”是什么 | 195 / 30 / 0 |
| `nzjss` · 年终奖个税计算方式 | qgscsdlg.cpp · nzjjs (L900)、qgzchdlg.cpp · nzj (L1080) | annual-planning → 年终奖个税如何计算；salary → 年终奖个税如何计算 | 109 / 30 / 0 |
| `nzjzysx` · 发放年终奖的 5 大注意事项 | qnzjchdlg.cpp · nzjzysx (L572) | bonus-planning → 年终奖发放5点注意事项 | 108 / 30 / 0 |
| `qy3dsz` · 公司 3 大税种：增值税 + 企业所得税 + 个税 | qkgsdlg.cpp · gs3dsz (L1433)、qkpjsdlg.cpp · qs3dsz (L781) | business-entity → 公司的3大税种；invoice-general → 公司3大税种；invoice-small → 公司3大税种 | 212 / 30 / 0 |
| `qyjzjs` · 法人股东(有限公司)减资要交哪些税 | qjzdlg.cpp · qyjzjs (L1558) | capital-reduction → 法人股东减资要缴哪些税 | 245 / 30 / 0 |
| `qysx` · 小微企业、高新企业、一般企业分别指什么？ | qgzchdlg.cpp · qysx (L1119)、qkpjddlg.cpp · qysx (L891)、qkpjsdlg.cpp · qysx (L771) | invoice-general → 3种企业属性的不同；invoice-small → 3种企业属性的不同；invoice-uplift → 3种企业属性的不同 | 181 / 30 / 0 |
| `rzlc` · 入职流程图，可查看各环节操作要点及风险，以及下载相应的模板资料 | qgzchdlg.cpp · rzlc (L1074) | annual-planning → 入职流程指引 | 127 / 30 / 0 |
| `sbbl` · 社保缴纳比例 | qyljdlg.cpp · sbbl (L1103) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 155 / 30 / 0 |
| `sbdj` · 社保断缴的影响有哪些 | qyljdlg.cpp · sbdj (L1073) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 242 / 30 / 0 |
| `sbjs` · 如何确定社保基数？社保基数一定要以实际工资为准吗？ | qyljdlg.cpp · sbjs (L1085) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 241 / 30 / 0 |
| `sbjshave` · 哪些收入要计入社保基数 | qyljdlg.cpp · sbjs_have (L1055) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 278 / 30 / 0 |
| `sbjsnothave` · 哪些收入不计入社保基数？ | qyljdlg.cpp · sbjs_nothave (L1091) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 265 / 30 / 0 |
| `sbqzjn` · 社保是强制缴纳的吗？ | qyljdlg.cpp · sbqzjn (L1061) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 143 / 30 / 0 |
| `scgyhz` · 私车公用的 4 种方法对比 | qzcdlg.cpp · scgy (L942) | vehicle-rental → 4种私车公用方式的对比 | 95 / 30 / 0 |
| `scjy5dsl` · 生产经营所得 5 档税率 | qgqdlg.cpp · scjy5dsl (L1414) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 46 / 30 / 0 |
| `sds3dsl` · 企业所得税 3 档税率 | qgqdlg.cpp · qysds3dsl (L1419) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 126 / 30 / 0 |
| `sdssfl` · 企业所得税税负率如何计算 | qsfldsdlg.cpp · sdssfljs (L602) | 既有专用播放器 · 所得税税负率说明 | 108 / 30 / 0 |
| `sjsj` · 公司注册多长时间内要完成实缴？ | qczdlg.cpp · sjsj (L558) | capital-assessment · 出资测算现有一项综合资料“注册资金出资方式以及实缴、认缴的风险”。 此项无对应独立按钮。 | 140 / 30 / 0 |
| `wsjjk` · 企业未实缴，对借款利息支出税前扣除的影响 | qjklxdlg.cpp · wsjyx (L1024) | loan-corporate → 企业未实缴对利息支出税前扣除的影响；loan-personal → 企业未实缴对利息支出税前扣除的影响 | 151 / 30 / 0 |
| `xwqyzqfp` · 小微企业（企业所得税税率5%）赚的钱，如何在老板收入和利润之间分配 | qlblgzdlg.cpp · xwqyzqfp (L387) | boss-income → 小微企业赚的钱如何分配? | 74 / 30 / 0 |
| `xzbb` · 如何在电子税局下载财务报表 | qzxnewdlg.cpp · down (L1114) | company-closure → 资产负债表导入提示下方「如何在电子税局下载财务报表」（11 月 25 日恢复）。 | 197 / 70 / 0 |
| `ybqyzqfp` · 一般企业（企业所得税税率25%）赚的钱，如何在老板收入和利润之间分配 | qlblgzdlg.cpp · ybqyzqfp (L392) | boss-income → 一般企业赚的钱如何分配? | 70 / 30 / 0 |
| `ybrvsxgm` · 一般纳税人(一般人) 和 小规模纳税人的 6 大区别 | qkpjddlg.cpp · ybrvsxgm (L886)、qkpjsdlg.cpp · ybrvsxgm (L776) | invoice-general → 一般纳税人和小规模的区别；invoice-small → 一般纳税人和小规模的区别；invoice-uplift → 一般纳税人和小规模的区别 | 70 / 30 / 0 |
| `ybrzzssl` · 一般纳税人增值税税率 | qkgsdlg.cpp · ybrzzssl (L1438) | business-entity → 一般纳税人增值税税率 | 461 / 30 / 0 |
| `zcbx` · 私车公用时，哪些费用能在公司报销 | qzcdlg.cpp · bx (L937) | vehicle-rental → 私车公用时哪些费用能在公司报销 | 101 / 30 / 0 |
| `zczbje` · 注册资本写多少合适？ | qczdlg.cpp · zczbje (L553) | capital-assessment · 出资测算现有一项综合资料“注册资金出资方式以及实缴、认缴的风险”。 此项无对应独立按钮。 | 133 / 30 / 0 |
| `zfgzbjsb` · 可以给员工只发工资、不交社保吗？ | qyljdlg.cpp · zfgzbjsb (L1113) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 123 / 30 / 0 |
| `zflc` · 租房流程 | qzfdlg.cpp · lc (L1257) | property-rental → 查看租房流程 | 80 / 30 / 0 |
| `zfnofp` · 租房拿不到发票的应对办法 | qzfdlg.cpp · zfnofp (L1269) | property-rental → 租房没有发票怎么办 | 209 / 30 / 0 |
| `zgsbvslhjysb` · 职工社保和灵活就业社保的区别有哪些 | qyljdlg.cpp · sbqb (L1067) | retirement-age、pension · 当前退休与养老金界面显示地区选择、测算和导出。 此项无对应独立按钮。 | 194 / 30 / 0 |
| `zrzysx` · 股权转让的 10 个注意事项 | qgqdlg.cpp · zrzysx (L1469) | equity-income · 股权所得当前页及独立股权计算表单只展示测算选项、结果与通用帮助。 此项无对应独立按钮。 | 60 / 30 / 0 |
| `zxlc` · 企业注销流程 | qzxdlg.cpp · zxlc (L1377)、qzxnewdlg.cpp · zxlc (L729) | company-closure → 企业注销流程 | 47 / 30 / 0 |
| `zxzb` · 企业注销时，需要关注的财务指标 | qzxdlg.cpp · zxcwzb (L1387)、qzxnewdlg.cpp · zxcwzb (L734) | company-closure → 注销要关注哪些财务指标？ | 88 / 30 / 0 |
| `zzssfl` · 增值税税负率如何计算 | qkpjddlg.cpp · zzssfl (L896)、qsfldsdlg.cpp · zzssfljs (L597)、qsflkzdlg.cpp · sfljs (L417) | invoice-uplift → 增值税税负率计算方法 | 112 / 30 / 0 |
| `zzssflyc` · 增值税税负率 2 大异常 | qsflkzdlg.cpp · sflyc (L422) | 既有专用播放器 · 增值税税负率异常 | 124 / 30 / 0 |
