# 当前版本与下次续做

## 2026-11-10 工资条本机保护后台与配置入口就绪（真实邮箱待用户填写）

拟检查点 `checkpoint/20261110-payslip-local-18087`，base/源码回退 `81e0aadb7e008dcc1464eafb2dabb2056dc23bd4`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。仅私有验收/用户工具归档与说明，app仍f186/树e785860ad9fc23eb0e9c35a8df6be8d4afcec518，candidate02 0.4.3.1110/5793，manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19/EXEb14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c不变；旧统一5570与桌面入口保持。

用户已选本机内测，独立持久root AppData/Local/CaishuiLocalMail 已建立，Windows当前用户DPAPI/私有DACL保护，不复用run01或SYNTHETIC。后台local7a6/remote80a/tree2766、新[后台PR133](https://github.com/jmgim6276-arch/caishui-suiyue/pull/133)，owner58P/skip3、定向11P及新模块两轴0开放；另一Windows身份未实测。运行仅127.0.0.1:18087，启动PID38496/实际监听48608，双网络flagFalse。真实邮箱/授权码未录入；按用户用途保持运行，非生产部署。

根actual RunAccountApplication无图run02：6.265秒普通合成登录/内容/工资tab/3行导入/发送禁用及本地预览4P，严格同runId与本次UTC后status200/unconfigured/canSendFalse/双flagFalse P，batch前后0/prepost5793P。原测试P2在源码及实际证据后由原Standards关闭；run01缺Django在读凭据/启动前失败，保留并改已验证venv新目录，不补跑邮件。后台另核admin真实CSRF登录/配置表单200/密码空widget10P，DB发件配置/批/attempt/操作0。

桌面“工资条本机内测_20261110”已提供本人查看账号.cmd、打开邮箱配置.cmd、使用说明；不含秘密，agent只--check并未显示密码。详见[配置入口、固定身份与验收](payslip-v2-local-18087.md)。下一步用户本人填新163授权码保存，再单独连接验证/指定受控邮箱投递；当前不自动真实probe/send。新后台PR在caishui-suiyue仓库，修正早期文档误链。

三项视觉限定ship/fresh文档核对沿用，工资18/票据36不增，全局旧设计漂移保留。旧客户端Spec自动审核拒绝仍停止，新Windows审查不替代；普通Check清空、真实provider/生产EXE点击/OS150/干净Windows/用户本阶段验收等缺口继续。81e CI42762691940 failure/job129651889409无steps/logs，后台80a云端42771490302 failure原因未取得，本head另核。无新增流程规则或发布；本阶段为用户手动继续，goal随后由用户清除，当前无goal，不新建或标complete，整体未完成。

## 2026-11-10 工资条实际账户/Django/本地模拟SMTP联调通过（真实邮箱未验）

拟检查点 `checkpoint/20261110-payslip-http-run01`，base/源码回退 `ca331cf3ed272ea6a788bf7d41d3f9afe3ca4f1e`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。本阶段仅私有测试源/匿名表/recipe归档与文档，产品仍f186/1110、app tree e785860ad9fc23eb0e9c35a8df6be8d4afcec518；candidate02仍manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19、EXEb14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c、5793项，旧统一5570及候选01/桌面入口不变。

实际22.520秒：私有main复用164产品对象，调用actual RunAccountApplication普通合成登录/非空内容/Client/Service/MainWindow，包内worker导入匿名三人、preview3/send确认1、只failed重试确认1。真实Django491/f6df同tree807face及本地fakeTLS：1batch/start1/PUT3/commit1/retry1/Attempt4；首accepted1failed1unknown1，最终accepted2unknown1；probe1无DATA，发送4DATA、角色次数1/2/1，unknown不重发或关闭。三个实际存储XLSX姓名/原显示金额/字段逐项匹配，无其他人/邮箱列/公式，SHA与DB及SMTP MIME匹配。作者pre/post5793P，0新图（工资18/票据36）。详见[联调记录与原字节归档](payslip-v2-http-1110.md)。

后台owner与客户端独立核计数/附件/关闭：fixture STOP exit0，5child及worker/请求线程均停、18086/59866关闭、leaseidle/guard释放，匿名临时现场保留。首probe child34656 exit1、其余四child0；verify completed/rev3ready有证据，但原日志无法唯一归因该1，不能称所有child正常exit0，不为补解释重跑。原Standards静读wrapper无新确定项，不代业务Spec。

三项视觉限定ship及fresh documenter核对已完成，全局设计/资料旧漂移保留。ca331 CI42760113263 failure/job129643554821无steps/可用日志，本归档head另核；独立Spec自动安全审核拒绝仍停止。普通Check清空限制未改。真实163/服务商、受控收件箱、部署、生产EXE登录点击/OS150与用户本阶段验收尚未完成；已询问真实配置使用本机内测或已有测试服务器，未自动连接。旧聊天码不用，新的凭据只在受保护后台填写。无新增流程规则，手动go on与goal usageLimited分开，整体未完成。下一步核远端head/tag/PR和环境答复后给具体配置入口；旧统一包继续作为当前入口。

## 2026-11-10 工资条三项修复视觉复判完成（内部候选，联调继续）

拟检查点 `checkpoint/20261110-payslip-visual-verdict`，base/源码回退 `b480bb9d7640d52fa4992e41dbd22e800d1f0df0`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。本阶段只同步实际视觉复判/文档证据，产品仍f186/1110、app tree e785860ad9fc23eb0e9c35a8df6be8d4afcec518；candidate02仍manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19、EXEb14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c、5793项。旧统一5570入口及候选01保留不变。

协调批准精确2caba五帧一次采完，无重拍，作者/同reviewer逐张original；作者pre/post与协调采后均5793P。工资新增5/累计18，票据36另记。完成提示、宽区月/标题同排、三个相关中文按钮均resolved，reviewer disposition ship仅三项Verdict Pass及直接回归，不全表面批准。fresh documenter只读核图/源/批准设计完成；两通用角色未注入shipped角色、视觉首读先验限制披露。全局PRODUCT/DESIGN/sidecar/README旧漂移保留，不擅自改写。完整证据/范围见[视觉复判记录](payslip-v2-visual-verdict-20261110.md)，原候选02“尚未采”与原索引pending为历史，结论另存verdict-pass/documenter而不覆盖原证据。

b480 CI42754696895 failure/job129626235837无执行steps/可用日志，原因未取得；本纯文档head云端另核。独立Spec自动安全审核拒绝路径仍停止，不重试/替代；普通Check清空限制未改、DPR1未验OS150、真实邮箱/生产登录/SMTP/部署和用户本阶段验收未完成。三人匿名actual AccountSessionFlow/Django/fakeSMTP链路当前准备中尚未启动，无额外截图。无新增流程规则，go on手动继续与goal usageLimited分开。下一步核远端head/tag并与后台owner按固定fixture/三人输入执行联调；整体目标未完成。

## 2026-11-10 工资条1110候选02已核与五帧修复计划（尚未采图）

拟检查点 `checkpoint/20261110-payslip-candidate02`，base/源码回退 `f18697d2342fa2c6999ec6da59065a118f7c0f76`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。产品源码仍f186/树e785860ad9fc23eb0e9c35a8df6be8d4afcec518，本阶段仅完整候选身份、私有helper/执行器和文档；详见[候选02与五帧计划](payslip-v2-candidate02-20261110.md)。上一条“待重编”为历史，1110主程序/原生根launcher已实际重编。

独立内部包Caishui_20261110_payslip_v2_candidate_02，0.4.3.1110/5793项，manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19，主EXE b14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c，根launcher f3dba33cd9089311cb3f0e40dd852fed5b49d1cd7c12a59b485534c56a6e4e70。Qt5.9/MinGW5.3-i686 Release-O2 business/account/rehearsal，无版本覆盖或float-store；source/PE/recipe/manifest一致。精确recipe65f85185…归档，守卫7P仅限inside/check及AST同。

实际pre/post与协调独立均5793P；最小PATH根/direct health0、错版本21、包内worker13P及两人独立附件通过。最终未声明文件0，旧统一5570/所选依赖221/candidate01的5793原hash再核P。没有替换旧5570统一入口或桌面入口；整目录回退仍旧window_assets_01，候选01保留。

helper65ae81eb…复用f186实际164产品对象，私有入口/不限权UI授权/无网络mock不同。常窗1248×828与小客户端1024×650共24态无图P；常窗邮件区990px月份130/标题376同排，小窗766px换行。完成提示、三个中文按钮、字段操作和任务末行完整visibleRegion元数据P。绑定计划五态另无图P，pre/post5793P。新runner错误SHA提前拒绝、实际worker后错误几何保留原错与post5793P，均0图。

精确五帧提案SHA2caba062873ba9dd73b63577045b57f300fc6dca0078c1d7cc49a4ee4163756a，计划及输入见链接文档。loaded/task/preview/confirmation/sender，像素1248×828/1248×828/700×570/337×228/409×95，字体13/13/13/12/12px，继承1有效DPR1。当前新图0，工资累计13（旧6+原7），票据36；获准后只增5至18，不自动采/补拍。继承1.5也DPR1，未测OS150%，控件元数据不代像素复验。

f186源码全套34P/定向6P及原Standards无新确定项为上一源码阶段证据；f186云端42742863876 failure/job129587931536无steps/logs，本阶段云端另核。独立Spec自动安全审核拒绝路径仍停止，视觉/作者/Standards不代替。普通Check清空限制、真实SMTP/生产登录/部署未验继续；包地址18087未启动，匿名实际Django/fakeSMTP范围已准但尚未启动。用户go on手动继续与goal usageLimited分开，未改goal状态。无新增流程规则。

下一步固定远端head/tag、原Standards工具续审与精确云端状态，交协调核准此五帧；回同视觉reviewer只评分三项修复，最后fresh documenter保留既有设计取证，再执行已授权匿名实际链路。整体目标未完成。

## 2026-11-10 工资条三项局部修复源码（1110，完整包待重编）

拟检查点 `checkpoint/20261110-payslip-visual-fixes`，base/源码回退 `773bf037790de364dafbfc714fdb154c3bbe67c7`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。用户go on的手动继续指令内完成已协调的私有修复；goal usageLimited未自行改为active/complete，也未新建goal。仅payslippanel/payslipmaileditor、单一版本pri、定向测试和文档，无共享装配/全局翻译/QSS/后台改动。

新上下文视觉reviewer为fork-none通用角色，harness未实际注入shipped定义，初读索引见一条状态先验已披露，不能称完全盲审；其逐图像素复核给fix，除状态滞留外要求宽区同排及三个按钮中文。原规范reviewer逐图、该受限新上下文复核和未来documenter分别记录，均不替代停止的Spec。

当前源码修复：RunFrozen只有在当前授权/任务、job确认停止且worker成功后结束本地读取/生成提示，done回调前写准备完成；Load与Export回调的专属提示保留。邮件头按控件实际最小宽计算可同排阈值、限制月份控件宽度，990px同排/766px自然换行；依据已批设计正文“本次参考图”与第二章首段。预览关闭、确认展开/收起详情、发件设置确定只在三个私有dialog中文化，Qt原生展开/收起保留。

实测红例2P/4F（Preview状态、Task状态、990同排、Close英文）；首修定向4P/2F保留：原生控件顶边差1px不是行错位，改用行中心判定；Qt会在点击后重置details文本，改为带dialog context的零时回调。定向6P后全套34P/0F/0skip，含Load/Export专属提示、失败worker不得成功、隐藏终止/旧授权/恢复重试等原回归。均无新图/真实SMTP。外部证据visual-fixes-red-62e2ccd4、visual-fixes-targeted-60d9a4fa、visual-fixes-targeted-b944cd41、visual-fixes-full-a362d210，源hash执行前后冻结。

单一版本登记0.4.3.1110，协调已准独立candidate02；主程序及根launcher尚待从固定本源码重编，不能把旧1109二进制改名。现有candidate01仍source d48/manifest acbc/EXE4646/5793，统一旧5570入口也不变。七图/工资累计13/票据36保留；当前仅源码与控件测试通过，不称三个视觉finding已获修后像素验收。原7图预算已耗尽，delta5（loaded/task/preview/confirmation/sender）只是待固定计划提案，不能自动采图。

下一步固定远端head/tag和Standards源码续审，重编1110主程序与原生launcher，构造新完整02并同身份前后实核，再绑定helper/输入/尺寸/字体/delta计划交协调。documenter须在最后修复后用新上下文仅读证据核对既有设计，不擅改DESIGN或sidecar。真实Django/fakeSMTP范围已获准，尚未启动；Spec/CI失败及普通Check清空等限制继续，无新增流程规范。

## 2026-11-10 工资条七图已采与独立视觉复核

拟检查点 `checkpoint/20261110-payslip-visual-review`，base/源码回退 `d1898222de198f4d68b805cdc8885256087140b1`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。本阶段只记录实际采图和原独立规范reviewer逐图复核结果；新上下文视觉reviewer另进行中，documenter尚未完成；产品app仍d48/树3875377bd0cdad2cdd1e078aab366bdd2de0eaf0，候选01/source d48/manifest acbc/5793及旧统一入口均不变。d189失败后验P2已由原Standards定向静读关闭，当前新问题如下。

已按协调重绑批准的647e计划一次采完7帧，pre/post同固定d48/acbc/4646均5793P，未重拍。作者和独立Standards首次逐张original查看全部7图；新增7、工资累计13，票据历史36另记。完整[七图复核记录](payslip-v2-visual-review-20261110.md)，外部visual-plan-1109/visual-index.json SHA c69e8ff55c71d85087893127115ed056a8e37e8cc3770358d7942c9edf23e282，visualPass=false，P2开放。原79de计划未采，不重置预算。

唯一确定视觉P2：task图已显示失败/未知，仍残留“正在读取或生成工资条……”；需结束本地已完成的进度提示。其余六图无确定重叠/按钮裁切；底部滚动状态、正文自己的滚动区和标准按钮English限制如实保留。实际DPR均1，1与继承1.5两张loaded字节相同，不称系统150%；模拟服务状态不证明SMTP，独立视觉复核不代业务Spec。CI failure/无日志、Spec未取得、普通Check清空等限制继续。

协调已准私有RunFrozen成功后/done前完成提示修复，实际Preview/Task断言先红后绿，核Load/Export专属提示和失败/旧回调；允许独立candidate02版本0.4.3.1110，旧1109_01和7图保留。先固定本记录，再单独修复/重编完整候选前后实核。原7图预算耗尽，修后task1帧只是提议，须新固定计划另核，不自动采图。匿名实际Django/fakeSMTP联调已定范围，服务尚未启动；用户当前go on手动继续与本线程goal usageLimited分开记录，不新建goal或冒称完成。

## 2026-11-09 工资条采图执行器失败后验补齐（仍未采图）

拟检查点 `checkpoint/20261109-payslip-capture-postcheck`，base/源码回退 `ff029935f3fa69f67d235ed53cd20cb82f65868a`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。原Standards静读发现P2：执行器在helper异常/timeout/JSON或几何失败后跳过post-package；原成功七态的pre/post凭证仍有效。本阶段只修私有执行器finally、绑定计划与文档，不改产品app、helper二进制、候选包或统一入口。

任何helper启动尝试后均在finally按同一d48/acbc/4646固定身份留post-package凭证；原运行错误和post校验错误分别保留，后验失败不覆盖原错误，不自动重试或补拍。真实同一生产对象helper读取包内工资表后，故意计划宽1249而实际1248：ff旧执行器红例无post，新执行器保留原AssertionError且post5793P。该无图反例只证明此失败路径，不冒称穷尽所有异常。

新计划SHA `647e592ac7bd1aa082ee299cef88bf2218c1577ca1ed8fc3cf94b79cb87aa2a8` 替代原79de计划，仅更新runner hash、续点和后验说明；原7帧的输出、像素、字体、helper937f785c437510a378a48413a5e4d6493571e57414158d4cfb4c104dfca87a81、输入、包身份与预算不变。协调已批准原7帧一次采图；因固定执行器指纹变化，暂停采图等待新SHA重绑，当前新图0，不增加或重拍。原工资条6张和票据历史36张继续保留。

产品app tree仍3875377bd0cdad2cdd1e078aab366bdd2de0eaf0，产品source d48f8ea5b56a6fbeab68f22598da034de82bcc2f；candidate01/manifest acbc7e3d4a7b2a6699f80ba6272d8b19b7cbd37b704013f59cdd6d724f7f1d0b/5793不变。24态普通/小窗口的helper预检仍是相同helper证据；新runner绑定七态正例与pre/post留独立凭证。详见[无图预检记录](payslip-v2-visual-preflight-20261109.md)及外部visual-failure-postcheck、visual-plan-1109/postcheck-bound-preflight。

ff精确CI42645742665 failure/job129258389095无steps/logs，原因未取；本修复CI及原Standards P2续审另核。Spec路径仍停止，普通Check清空/真实SMTP未接/未验系统150%等边界不变。下一步固定修复head/tag与原Standards续审，再把新计划SHA交协调重绑原7帧；后台f6df固定源匿名联调范围已获协调同意，待与owner固定fixture/端口/计数/退出证据后执行，不改生产开关。整体任务继续。

## 2026-11-09 工资条界面无图预检与固定采图提案

拟检查点 `checkpoint/20261109-payslip-visual-preflight`，base/源码回退 `c44a418b2a85cc29b480cdc31c73e918f4eb55e2`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。仅私有helper/执行器/计划与文档；生产app仍d48f8ea5b56a6fbeab68f22598da034de82bcc2f，候选01/source d48/manifest acbc7e3d4a7b2a6699f80ba6272d8b19b7cbd37b704013f59cdd6d724f7f1d0b/5793项及旧统一入口均不变。c44的中文编码P2已由原Standards逐段独立续审关闭，不替代Spec；精确c44云端42639222282 failure/job129235515458无steps/logs，原因未取得。

完整[无图预检与待核计划](payslip-v2-visual-preflight-20261109.md)：helper复用d48实际产品164个对象、qrc/QSS/字体/worker与固定包环境，仅私有入口/不限权UI授权/无网络VisualMail不同，未运行真实登录或SMTP。helper EXE937f785c437510a378a48413a5e4d6493571e57414158d4cfb4c104dfca87a81；helper-only Qt5Test.dll8d4cd17720ef3daef222fce391c8556b90004b4cf9521f5abcbff02f34863354只在外部测试环境，不加入候选包。实际字体页面13px、消息框12px，密度策略将继承1/1.5都归一DPR1，不能称OS150%实测。

普通1248×828及较小1024×650客户端，各六态×继承1/1.5，共24态无图流程/实际visibleRegion通过。邮件字段/发送操作与任务表末行/查询/重试在正常内层滚动后完整可见，换标签保留同一私有模拟任务。首loader缺helper专用DLL、初次漏滚实际analysisScrollArea的两份红例、仅露15px的弱信号均保留；改正常祖先滚动并等队列布局后严格全表/末行通过，没有产品缺陷成立或生产修复。诊断probe已从最终helper移除，原证据在外部debug目录。

计划SHA79de0bcd15728aa14ae07783562cfac966233c450e898def134e4b715542f857，绑定helper源码/pro/EXE、164对象清单、匿名输入、包身份、QSS、字体、环境及原6图。新增预算提案7张（六态继承1，邮件编辑区另继承1.5），原工资条6保留、合计将13，历史票据36另记；当前新图0，须协调确认后单独显式capture，不自动重试/覆盖。错误plan SHA在创建凭证/图前拒绝已实测，非全执行器穷尽测试。外部证据paseo/artifacts/payslip-modern-assembly-20261109的visual-helper-1109-final、visual-preflight-1109-final/small及visual-plan-1109。与计划绑定的七态preflight及前后5793项文件核验另留实际凭证，不冒充采图或视觉验收。

后台owner已另固定factory Draft PR132：remote f6df4c0010e2bc17690e4def81da50fd11f0aa68/local491502391f31e23af55268f97d252f275480c11b同tree807face16d493df0df5583c61928de777ba9dd3b；作者payroll111P/skip3，两轴报0开放，完整171有旧accounts并发429之1F，CI42644941864三job无执行，Linux/后台视觉仍未闭。probe/send默认关，18086停，无生产/真实SMTP；这是owner回报，不冒称本客户端重跑。普通Check清空、独立Spec未取得、CI失败和未验系统150%继续保留。

下一步核本阶段PR/head/tag并向协调提交固定7图预算；获准后按固定计划采图并逐张看原图。然后提出最小实际Django/fakeSMTP新增联调范围，与原后台owner安排新匿名DB，不使用用户真实地址或旧授权码、不部署、不替换旧统一入口。整体目标继续，无新增流程规则。

## 2026-11-09 工资条第二版独立完整候选包

本修复阶段拟检查点 `checkpoint/20261109-payslip-package-docs-utf8`，base/源码回退 `e55e170bfa65a2a80628bfd7bd0dd040061e77e1`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)叠PR192。e55新增中文被PowerShell管道转码为问号，独立Standards报告P2；本阶段从可信d48文档恢复后，以UTF-8文件脚本写入并核实际字节，保留e55失败历史，不声称已关闭独立复核。产品app仍d48，候选包未受影响。

独立内部候选 `Caishui_20261109_payslip_v2_candidate_01`：主程序及原生根启动器实际从 `d48f8ea5b56a6fbeab68f22598da034de82bcc2f` / `checkpoint/20261109-payslip-candidate-version` 重编，单一版本登记、两者PE、recipe、manifest和说明均 `0.4.3.1109`，未复用1107二进制或占0.4.4。构建为Qt5.9/MinGW5.3-i686/Release-O2 business_engine account_client account_local_rehearsal，服务地址明确为本机18087，外置后台未启动；不是生产账号包或SMTP就绪结论。

候选5793项：原统一父5570中5567未替换原字节、替换主EXE/根启动器/说明3项；只增工资条依赖221项及匿名工资表/recipe2项。基包manifest `446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9`，依赖只取02包manifest `7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d` 的program/payslip-deps/，没有旧票据/OFD链。候选manifest `acbc7e3d4a7b2a6699f80ba6272d8b19b7cbd37b704013f59cdd6d724f7f1d0b`；EXE `4646f09f98a39fb89b07872b5a72251db7a8a97d7907a58f3564f9812d3cf926`；launcher `9f540c24bc8e9e9aec82d98aa61e4979ebb7091b5d9207eb50b459c19aea41c2`。

原父5570和依赖221先核，目标创建前固定独立expected清单，复制后及封单前重核5793。运行前后同一source/manifest/exe各5793P，协调独立5793P；末次未声明文件0，原父5570和所选依赖221再核不变。最小PATH仅Windows：真实根health0、主程序health0、错误版本拒绝21；包内Python3.8/i686 worker13P，自带两人匿名表分别生成独立附件通过。account_client入口不支持verify-install，未运行或声称install通过；无实际登录、071Django重跑、全报告等价、干净Windows或视觉结论。

精确[历史recipe源码归档](../packaging/payslip-v2-candidate-1109.recipe.txt) SHA `7ae20a868ed0292854cb61800eb2eb5f7f25f101494658a9416b0a4b5f046711`，为固定本机位置的历史执行来源，非通用入口。原inside/check守卫6P覆盖归档身份、合法文件、同长漂移、缺件/长度/hash、大小写重复、目录越界，未验证prepare/stage完整分支。外部证据 `paseo/artifacts/payslip-modern-assembly-20261109` 的candidate-build-1109、candidate-package-1109-v2、candidate-runtime-1109及coordinator-candidate01-check.json。构建记录脚本误查Makefile、首recipe默认GBK读UTF8（目标未建）失败均保留；独立finalizer核生成头/PE/source通过，显式UTF8的v2 recipe在新证据目录重做，没有回填旧失败。

限制继续：普通Check严格Revision清空工资表；dca独立Standards无新确定项，e55新增文档P2本次修复待独立续审；Spec自动安全审核拒绝路径停止、不重试换人。d48云端42632861027 failure/job129213323633无steps/logs，e55云端42638503322 failure原因未取，本修复云端另核，均不称通过。后台owner正在修复factory回调超时并继续完整回归/审查，18086保持停；没有真实SMTP连接、认证、发信、部署或新图，100%/150%视觉计划尚待固定和协调。

旧统一完整入口仍 `Caishui_20261106_window_assets_01`，source f2f1714850ebefc38d116ca4663088e8a36e5c38/5570项，桌面入口未换。包回退用旧整目录。下一步核修复PR/head/tag与独立Standards，固定视觉helper、输入、状态和预算；实际Django联调等后台新固定head。整体目标继续，候选不代表用户验收、合并或客户发布，无新增流程规则。

## 2026-11-09 工资条独立内部候选版本登记

协调核准内部候选 `0.4.3.1109`，不占预留0.4.4、不复用1107。拟检查点 `checkpoint/20261109-payslip-candidate-version`，base/源码回退 `dca82025beabdf7c3d6e8a8bc0527b0961a962be`，同一[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)叠PR192。仅更新单一product-version.pri版本登记与本续做记录；下条dca二进制仍属于1107旧构建，本版本尚待从固定新源重编主程序和根启动器，两者PE版本、recipe、说明、manifest必须一致，不能临时覆盖版本而保留脚本1107。

dca的Standards静读无新增确定项（不代Spec）；远端head/peeledtag核同。精确CI42631113926 failure，job129207353959无steps/logs，未获原因，不称通过；更新PR说明时一次connector网络失败，正文需另核，不假称已更新。当前版本读取检查为1109，功能代码相对dca无差异；下条31/6/4/18/11/89等验证明确仍属dca功能源码阶段。

Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，旧5570项统一包不变。下一步在独立目录重编1109主程序/原生根启动器，按父manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9与工资条02 manifest7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d的221项payslip-deps固定来源生成recipe/独立依赖清单，复制后及封单前复核。无新图/候选包/真实SMTP/部署，不换旧入口；Spec/CI/严格Revision体验限制继续保留。

## 2026-11-09 工资条v2现代页面装配源码候选

独立分支 `codex/payslip-modern-assembly-20261109`，base/源码回退 `4cb7a6eaf9c5c6a42168a887d8c6e6a121e0403b`，拟检查点 `checkpoint/20261109-payslip-modern-assembly`，Draft叠 `codex/payslip-draft-recovery-20261109` / PR192，关联[Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。私有UI来源5c81fe06ffac4cfaffae01f3f4465c600cd3ea89，仅工资条白名单及独立完成提示工具，无旧票据/OFD链。协调已核准6共享文件方法块与必要消费者测试guard。完整范围、接口、来源和限制见[装配记录](payslip-mail-v2-implementation.md)。

实际本机：Qt5.9/MinGW5.3 Release普通shell与business/account均build0；页面31P、页面到真实Service匿名HTTP6P、完整MainWindow注入/在途关闭4P、Service18P、wire/model11P、普通v2消费者89P且外层白名单通过、边界反例6P；worker开发Python13P/内置3.8-i68613P；进销项workspace及匿名财报原生HTML/PPTX冒烟通过，非全格式等价。标准文档门禁与流程11P通过。外部证据 `paseo/artifacts/payslip-modern-assembly-20261109`，各测试源hash/EXE/失败记录分开保存，模拟服务与隔离02fd服务均停止；无新产品截图/SMTP。

原89内层P但外层新增status路径失败，保留55fe6a0538eb原receipt。仅放行精确GET空body空query的payroll-mail/status并增反例后完整复跑，3次实测均符合，其他工资条路径仍拒绝。窗口测试图标路径问题修在测试工程，不改产品图标。历史编译warning保留。当前严格Revision失效，未引入190正常续期保留输入候选；实际Check导致本地工资表失效已如实验证，不能称此体验限制已解决。

独立Spec的自动审核拒绝限制继续保留，不重试或换人绕过，不用作者/Standards测试补写通过。装配阶段新Standards与精确CI待固定提交；下方4cb/5c等云端失败原因未取得，不称通过。后台SMTP/config/factory由独立owner推进，当前没有真实邮箱连接/认证/发信或部署，也未重开071实际HTTP。无新增流程规范，仅按新增精确只读接口同步消费者防护与反例。

Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，协调唯一完整包 `Caishui_20261106_window_assets_01` / 5570项，manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9，EXEb47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b。本阶段尚未新交付完整包/用户验收/视觉验收；独立测试EXE不是交付。下一步先固定源和PR状态，独立完整候选另目录，核源/包/helper/输入后再申请视觉状态与100/150计划，不自动截图或替换统一入口。整体goal继续。

## 2026-11-09 工资条原稿恢复纯绑定阶段（整体目标继续）

独立分支 `codex/payslip-draft-recovery-20261109`，base/源码回退 `6d3173aadf843abfba61517555c01ed0c7ebcef5`，检查点 `checkpoint/20261109-payslip-draft-recovery`；Draft叠 `codex/payslip-account-integration-20261109` / PR188，关联同一[Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。协调允许仅私有Service纯bind-draft/model验证/tests/docs；实际仅service.cpp/.h、tests/docs，没有带入190会话观察候选或修改共享装配/授权/传输/后台接口。

新增本地私有action bind-draft：先按既有origin与真实owner隔离打开受保护原记录，再读取当前status/限额；重建规范化manifest，实际逐个Decode附件核对bytes与SHA256，将规范化batchKey、payloadSha256、itemCount与受保护原记录匹配，并检查当前发件地址/revision与原任务快照revision/显示名称。Query完整原批后才恢复内存manifest，既不新建任务也不恢复上传/提交；匹配失败保留原任务。不保存原稿、收件人或附件明文。绑定成功之后的retry仍需原确认参数、expectedRevision及后台明确failed/retryAllowed，unknown不能重试。

Qt5.9/MinGW5.3 Release实际18P/0F/0skip，含原14项及4项恢复场景：重启后正确原稿仅查询再显式retry、10种成文/身份字段/实际附件bytes改动拒绝且原key保留、未知操作绑定不重放、其他owner无原记录拒绝。测试前后核源hash不变；模拟HTTP服务已停止。证据外部 `paseo/artifacts/payslip-draft-recovery-20261109/service-445feccf0d`。本阶段未重跑实际071 Django HTTP或普通账号89项，不用旧证据冒充本轮；新UI/包/SMTP均0。

失败原证据保留：service-0ca4817418中Qt5 JSON引用比较链接失败；service-d68b2af253及service-3010c6a9fe中测试保存revision引用失效、与前用例相同canonical key复用了已重试状态。修为值类型，并在每个独立匿名用例首次提交前冻结不同测试成文，未改变已未知批次或重发；日志按原字节保存，辅助打印编码错误也保留。生产service逻辑未因这些fixture失败放宽。文档门禁、diff-check通过；本阶段Standards独立静审/CI待固定点，Spec审核路径已有自动拒绝并按协调停止，不由其他阶段/作者测试补写通过；PR188/190/191相关缺口保留。

Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，唯一完整包 `Caishui_20261106_window_assets_01` / 5570项，manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9、EXEb47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b。无部署/真实凭据/连接或发信，无新增流程规范。下一步固定检查点/PR及Standards复核，私有Panel接原稿核对与逐人预览，现代装配及同包视觉验收仍另核。

## 2026-11-09 工资条上传关闭顺序补充验证

测试续点 `checkpoint/20261109-payslip-account-teardown`，base/源码回退 `1da050b8f229b161547ef9b81c09a132095c427c`；产品app源未改。补齐hold-upload过程中AccountClient先销毁、Service先销毁两种顺序，验证已确实持有附件内存及在途controller，再关闭，检查callback次数、250ms内关闭、LiveStates=0及AttachmentBytesInFlight=0；全服务mock14P/0F，无skip，模拟服务已停止。外部证据 `paseo/artifacts/payslip-account-integration-20261109/service-3b03e96979`；1da的wire11P/普通消费者89P仍是同一产品源码证据，不冒称为本次重跑。

Standards对1da提前disconnect的静读续审通过；b5业务Spec独立11P通过。追加Spec续审工具未完成执行，未称已取得该追加独立结论；由协调继续正常源码复核。最小拓扑曾确定复现异常，固定3a完整组件探针本轮exit0，两类证据分别保留，不宣称实际组件每次发生异常。Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，唯一5570项完整包不变；无新UI截图、包、SMTP或部署。下一步协调闭环后，从独立阶段核定的最小/session授权更新候选与可信观察事件开始，覆盖正常续期及中途失效反例，再实现私有panel恢复/重试；不直接改全局授权类或共享装配。

## 2026-11-09 工资条服务在途销毁顺序修复

本续点 `checkpoint/20261109-payslip-account-destruction`，base/源码回退 `3aebcc4c9c5a0448a1481710a4e627f14488f254`，同一Issue126/PR188。Standards已关闭前条退避P2；Spec续审进一步验证Qt5.9最小同拓扑：QObject发出destroyed时派生AccountClient的请求QSet已析构，service删除在途controller仍会回调其destroyed→AccountClient lambda，导致访问已销毁容器（独立探针0xC0000005）。现在在AccountClient派生析构体内先断开每个工资条controller到本对象的回调，再Cancel/clear；保留异步状态直到HANDLE_CLOSING，不延长析构等待。

Qt5.9/MinGW5.3 Release全部实际通过：服务mock13P/0F（新增完整AccountClient+Service在途start销毁，且含无transport长退避销毁两窗）、受控工厂/传输/摘要11P/0F、普通v2消费者89P/0F（02fd隔离后台，资料下载2份，进程停止）。外部证据 `paseo/artifacts/payslip-account-integration-20261109/service-9989b79554`、`lifetime-wire-qt.txt`、`service-inflight-consumer-run.stdout.txt`；服务测试EXE SHA256 `1c200f6ccd83263e4d155989ab936007fcae7cb0ee3702ed93ff8c66b482d392`。原3a最小拓扑复现与b5失败记录保留；新源独立续审/CI另核。

下方Qt→071三个实HTTP进程继续明确属于b5阶段的历史证据，本补丁未重开该服务，也未做SMTP。Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，唯一5570项完整包不变；无新截图/包/部署。下一步闭环销毁顺序续审，再按已准备的私有context字段/事件表协调可信授权观察来源并实现panel恢复/重试/停止本地查询，现代装配与后台SMTP配置继续独立阶段。

## 2026-11-09 工资条服务退避生命周期修复

本续点 `checkpoint/20261109-payslip-account-lifetime`，base/源码回退 `b5eb536e59355e3920be90e74473ec8740451438`，关联同一Issue126/PR188。独立Spec对b5静读及匿名mock11P通过；Standards另独立复现P2：服务已进入Retry-After3600退避、无在途transport时销毁AccountClient，不发Changed，Busy/回调会保留至计时器到期。现在监听destroyed并立即Invalidate，终结本地回调并使旧退避回调失效，不取消或重发后台邮件。新增用例先确认transport controller已销毁且服务仍Busy，才销毁账号，断言1秒内完成回调、释放Busy且没有新增start。

Qt5.9/MinGW5.3 Release构建及服务mock12P/0F，证据外部 `paseo/artifacts/payslip-account-integration-20261109/service-fba776a47c`，服务进程已停止；原独立复现保留在 `standards-destruction-repro`。下方三个Qt→Django实HTTP进程及普通消费者89P明确绑定b5阶段，不改称本次重跑；本次改动只新增销毁观察与用例，未重开后台/SMTP连接。b5 Source checks42576814523已success；本续点CI及独立续审另核。Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，完整包仍下方5570项原目录，无新包/截图。下一步先闭环本P2，再按协调范围实现私有panel恢复/重试/有界查询交互和现代装配，SMTP配置实现另由后台续做；整体目标继续。

## 2026-11-09 工资条 v2 私有服务与任务恢复阶段

关联 [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126) / [PR188](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/188)。本阶段检查点 `checkpoint/20261109-payslip-account-service`，base/源码回退 `3cc48642fad01538bfd13ed451a8acd9ece836c9`。新增私有 PayslipAccountService，将普通 v2 会话受控工厂接入 status/start/逐项 binary upload/commit/全页 query/cancel/显式 retry。沿用旧私有客户端的同一13行 PayslipService 边界，blob `e53b0ab558107b5c63094b3e4f36a732a8b98227` 与原文件相同；未迁移整个票据链或覆盖 mainwindow/analysisworkspace。

批次内容和摘要冻结；仅逐项解码附件，先全部上传再提交。服务 origin 与真实 owner 各自散列隔离的当前用户 DPAPI 恢复记录只保存任务/操作标识、摘要、来源行及期限，不保存工资正文、收件人、文件名、附件或SMTP秘密。恢复只查询；显式副作用使用原批次/操作，不跨会话自动重放。最多三次退避恢复；全页 revision/counts 不一致时有界重查，不把首50项当全批。只有服务端明确 failed/retryAllowed 且原冻结草稿重新确认后才重试；unknown 不可重试或清除为普通完成。可显式关闭无unknown的终态记录后处理下一批。

本机 Qt5.9/MinGW5.3 Release：专用服务 mock11P/0F，含 start/upload/commit 丢响应、60项分页revision变更、明确失败重试/unknown拒绝、达到恢复预算、仅有key未保存batchId时重启按key查询、DPAPI过期/损坏拒绝、跨owner与未配置拒发、logout停止退避并完成回调。实际 Qt→Django HTTP 绑定后台远端 `07103f4e10802ae35b4a3f7c80af3818d90741fc` / tree `01fc6915f4fba25f0068ade7d58080268e908d29`，运行实现 `deffc847dad790d0b413c2c15f3fc9cab40fa34f`，只用本机匿名DB与mock adapter。三个独立Qt进程各3P/0F、退出0：前两进程证明真实xlsx上传/同批提交重放，以及关闭后DPAPI自动续登录同owner、只查询原批再取消；第三进程由后台正常mock worker产生一项明确failed/一项unknown后，证明仅失败项显式retry、混入unknown拒绝、取消仅停止未开始项。60项分页和响应丢失仍仅mock验证，不称Django故障注入或真实SMTP证明。

外部证据 `paseo/artifacts/payslip-account-integration-20261109`：`service-309f66457b`（11P）、`service-http-7e9c966cc1`（最终双进程）、`service-http-retry-59b496edc3`（retry实HTTP）。三个实HTTP使用同一测试EXE SHA256 `60399b2dfca3852db422395a43959cc36dd2b7d7ce4251ea30d87bfa7676353b`；最终服务CPP SHA256 `906312afd4f60d93e9e6b70248e4dd9794cb5f6e6441fbb15069f92b5c5682ab`。失败保留：首次Qt测试比较JSON引用的链接错误、测试引用跨结果更新失效、真实登录helper漏applicationVersion（未绕过鉴权）、严格journal校验发现可选字段[]意外插null；修为value只读后新匿名case验证，旧失败记录及unknown项不重发。原消费者89P的隔离02fd后台证据另存，不与新工资条HTTP或后台自身35/128P合并统计。

Runtime unchanged: `f2f1714850ebefc38d116ca4663088e8a36e5c38`。唯一完整包仍 `Caishui_20261106_window_assets_01` / 5570项，manifest `446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9`，EXE `b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b`；无新包/截图/实际SMTP连接认证发信/部署。下一步先固定本阶段并独立两轴审查，再协调现代UI装配、失败/恢复/重试交互、独立包和视觉验收；后台SMTP adapter、管理员安全配置/连接验证由协调另立后续阶段，不能将mock/locmem实现当成第二版整体完成。新凭据、受控收件人及生产权限/额度策略仍待落实，不影响继续已授权实现。

## 2026-11-09 工资条 v2 账户接入：受控工厂、传输与摘要模型阶段

审查修复续点 `checkpoint/20261109-payslip-account-boundaries`，base/源码回退 `cd2c37d0fb872e8f696c7d9d3317fff85a55915a`。独立 Standards 无确定硬问题；Spec 三项P2已修：较大服务端限额先按安全整数解析再取本地较小值（避免Qt5.9 qFloor返回int的溢出）、点原子/域名标签邮箱边界、附件名C1控制字符拒绝。新增真实Qt边界用例；首次新用例暴露qFloor溢出，失败凭证保留，修复后传输/模型11P/0F。普通v2消费者89P仍绑定cd2阶段，修复只影响私有manifest，不重称新消费者执行。后续服务状态机与新后台联调仍待完成；完整包与运行source不变。

关联 [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。用户已批准第二版设计并明确实施；本条仅记录账户接入基础阶段，不代表工资条第二版已完成。基线/源码回退 `ef561eb3199b870ccf4cfa840bd31b738367db06`，目标分支 `codex/desktop-window-assets-20261106`，独立分支 `codex/payslip-account-integration-20261109`，本阶段检查点 `checkpoint/20261109-payslip-account-wire`。旧私有编辑器/确认阶段 PR187 固定 `12841cd3a3d0490f047b46e148895f560455a790`，尚未把旧 mainwindow/analysisworkspace 或整个票据模块复制到本基线。

本阶段增加普通 v2 AccountClient 内部的工资条请求工厂、会话代次失效处理、异步 WinHTTP 二进制 multipart 传输和合同长度前缀摘要模型；不暴露 token getter，工作线程不持有 AccountClient/UI 原始指针。请求/响应控制 JSON 16KB，附件单个解码并持有不可变内存快照，分块上传，全局最多四个传输状态、100MB 附件内存；取消/退出/刷新及迟到回复均检查原上下文。接口依据后台合同 PR127 的固定 `e6bbe05705a315324e3880e1d2659c07d311e0cc` / blob `3a89a9edfd30f654634f5d595957e0177d9ae0fb`，合同 SHA256 `00b500c967c235177abc3331f95ae62246281bca2392557ee0eefda0370b22a1`，不将旧账户后台当作工资条后台实现。

本机 Qt5.9/MinGW5.3 Release 构建通过；匿名 loopback 传输/模型测试 10P/0F，覆盖实际二进制/借用缓冲区冻结、16KB 边界、重定向拒绝、受阻请求销毁释放、会话变更/过期/支持凭证拒绝和 golden vector。实际普通 v2 消费者回归 89P/0F，隔离后台源码 `02fd18be86993cce1e6e7f706ddf45f1f0cb5ca2`，下载两份资料且服务停止；这只证明账户/客服/资料兼容，不证明新工资条后端联调。证据在外部 `paseo/artifacts/payslip-account-integration-20261109`：`wire-checks.json`、`wire-qt.txt`、`consumer-checks.json`、`consumer3-run.stdout.txt`；首次测试环境缺 Git PATH、首次编译 Qt5.9 集合构造不兼容的失败凭证保留，修复后重跑通过。前后台独立摘要均为 `b6cda5802172aff17a746c0cdb4e5d282d054d5b3c7f0a97f4f031494f7dad41`。无新产品截图，无实际 SMTP 连接/认证/发信，无部署。

Runtime unchanged: `f2f1714850ebefc38d116ca4663088e8a36e5c38`。唯一完整包仍 `Caishui_20261106_window_assets_01` / 5570项，manifest `446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9`，EXE `b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b`；本阶段测试 EXE 不是产品交付。下一步先独立两轴审查本检查点，再实现工资条服务提交/恢复/分页查询/重试/取消，绑定后台固定实现做真实 HTTP 隔离联调；之后才整合 UI、独立打包和视觉验收。凭证安全配置及受控收件测试待用户提供相应输入，聊天中曾出现的旧授权码不使用。

## 2026-11-08 窗口显示优化0.4.3.1107用户核验通过

用户在本会话回复“核验通过”，登记0.4.3.1107的本轮窗口显示需求通过：最大化时智能算税24卡保持原100%大小/四列、不拉长；合同下载可见封面随窗口等比放大。凭证见[用户核验记录](evidence/window-assets-20261106/user-acceptance.json)。本次仅记录该使用范围的用户确认，Setup实际安装/卸载仍BLOCKED / NOT RUN（0项），真实混合DPI跨屏、Office/WPS及全业务不由简短答复推定通过；合并/发行/其他独立候选或统一包整合另按已核定范围处理。

验收文档检查点checkpoint/20261108-window-assets-accepted，base/文档回退8e9f78c9ffec4f89673a1fd515e3f2ac13f74999/checkpoint/20261106-window-assets-delivery；产品源码仍f2f1714850ebefc38d116ca4663088e8a36e5c38，Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38。关联Issue123/PR184，目标仍codex/desktop-density-20261106（PR180）。完整包Caishui_20261106_window_assets_01/5570项，manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9，程序b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b，根d9a755320183a473bc27f628e64867b0fd3c4c06c4d977d5bd1edeb567c6d383，ZIP6b887344b8babe71984bb00f049ab03e2341dbc4ff495b1b1f397c538693b0ea和Setupf18977a32a2df8063ccc449fa268e5e1bdacee49817a71f1502ae57d2b5d1c7f均未重建/修改；本轮仅复核上述固定身份，未新增运行测试或UI图。既有累计9图和所有失败证据保留。

本条覆盖下方1107“用户待验”状态；下条保留交付时快照。源f2f CI42200538485、交付文档8e9 CI42203247433 success均属历史固定head，新核验文档head/remote tag/PR/CI在本阶段交接核对。下一步由协调将该已验UI来源登记到后续明确范围的整合记录；独立1107与旧统一业务包继续保留，不自动纳入新票据/工资条/报告候选或发布更新频道。

## 2026-11-06 最大化图标/合同封面独立候选0.4.3.1107（完整包与限定视觉验证通过，用户待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/[Draft PR184](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/184)，依赖PR180/codex/desktop-density-20261106。交付文档checkpoint/20261106-window-assets-delivery，base源码f2f1714850ebefc38d116ca4663088e8a36e5c38/checkpoint/20261106-window-assets-source；Runtime verified:f2f1714850ebefc38d116ca4663088e8a36e5c38，限完整包/根EXE健康/本轮Qt fixture。文档不重建产品。此次只固定24算税卡200×76（198×74原画+边框）四列居中，以及合同可见列表封面等比放大、保留标题与小窗滚动/页码选择；沿用已验1106固定100%初始化，不混入其他模块。

包Caishui_20261106_window_assets_01，5570项，manifest 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9，程序b47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b，根入口d9a755320183a473bc27f628e64867b0fd3c4c06c4d977d5bd1edeb567c6d383。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client/既有生产HTTPS；library/workers/PPT继承固定1106资源基线ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa。包前/health0后/采图后5570P，协调独立前后5570P。原生3组/模拟18组/资料16P0图/九静态11流程通过；源两轴无确定finding，源CI42200538485 success。

固定计划aa66d4e13bd5af9ec2c629f99932ace58736c768dd0799fbcd396355a713cffd经协调核准；新包真实library四态各一图4/4完成、实施方original逐张查看，新helper02单列身份，fresh视觉ship/四帧无material finding；fresh documenter判定为既有界面的局部扩展，不改全局设计，已完成采前pending状态归档。累计旧误采5（保留未查看/不当验收）+核准4=9，无重拍；私有runner证明16P/0新增图，不改历史/全局规则。桌面财税专家测试版_0.4.3.1107_窗口显示优化含ZIP/Setup/说明/版本记录；ZIP325066803字节/SHA6b887344b8babe71984bb00f049ab03e2341dbc4ff495b1b1f397c538693b0ea，5571条目CRC/全SHA通过；Setup255288741字节/SHAf18977a32a2df8063ccc449fa268e5e1bdacee49817a71f1502ae57d2b5d1c7f，构建与负载校验通过、复制同hash。

**本轮Setup实际安装/卸载BLOCKED / NOT RUN（0项）**，已有D盘1105登记且无可用隔离环境；只读核对，未执行安装/卸载或更改用户环境。NotSigned；用户新需求验收、真实Windows缩放/混合DPI、Office/WPS未进行。下一步核对最终远端tag/head/CI，用户用免安装包复测；不合main或发布更新频道。回退源4a6cb4c603862fdee7a377a5aff421419443aca2/完整已验1106包ba8c9a5f…0beaa，保留所有旧产物与安装。详见[任务记录](window-assets-20261106.md)和[固定交付凭证](evidence/window-assets-20261106/final-delivery.json)。

## 2026-11-06 固定100%显示0.4.3.1106用户验收通过

用户在本会话回复“ok，验收通过”，确认本轮固定100%文字/图标大小、智能算税四列的150%使用场景通过。凭证见[用户验收记录](evidence/desktop-density-20261106/user-acceptance.json)。本次只记录此显示验收，不将简短确认扩大为新Setup安装/卸载、实际混合DPI拖动、Office/WPS、全部业务、合并或发行授权。

检查点checkpoint/20261106-desktop-density-accepted，base/文档回退53d225a61d7a63fa34f462a8148015a9b830bdd3；关联PR180/Issue123，产品源仍a6749656d5935a85cc26c578090e84744f718417，0.4.3.1106，Runtime unchanged:a6749656d5935a85cc26c578090e84744f718417。完整包manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa/5570项、程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd、根入口eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884、ZIP674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063及Setup fcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa均未重建/修改；本轮未新增捕获或运行测试。

实际Setup11项仍BLOCKED / NOT RUN（0项），其他未验范围和旧版保留同下条。PR180仍按其依赖链交协调处理，无main合并或更新渠道发布。本条覆盖下方“用户原150%待复测/待反馈”状态；下条为交付时验证快照。下一步由协调将此显示已验版本纳入后续统一测试包的固定来源，具体整合范围另登记；当前53d225a的CI42185523829 success仅属于该head，新验收文档head及远端tag/PR/CI交接另核。

## 2026-11-06 固定100%显示候选0.4.3.1106交付

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/[Draft PR180](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/180)叠PR176并依赖PR174。用户明确选择整个程序文字/图标保持100%大小、智能算税固定四列，Windows150%/200%设置不变。交付文档检查点checkpoint/20261106-desktop-density-delivery，base/文档回退656b0d55114490855e96afd722a4aaf18fa21bab；产品/fixture/packager源均a6749656d5935a85cc26c578090e84744f718417，验证工具656b0d5；后续提交不重建产品。

Runtime verified:a6749656d5935a85cc26c578090e84744f718417（限定免安装包完整性、根EXE健康和本轮Qt fixture/可达验证；新Setup实际安装未验）。包Caishui_20261106_desktop_density_01，5570项，manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa，程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd，根入口eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，既有生产HTTPS配置；资料/library/workers/PPT运行时继承0.4.3.1105并逐项匹配固定基线。完整包前、健康/ZIP后及采图后5570项通过，协调方独立前后亦5570通过；旧0.4.3.1105源包5570后验通过。

桌面C:/Users/22865/Desktop/财税专家测试版_0.4.3.1106_固定100显示提供完整ZIP、Setup、测试说明、SHA256和版本记录。ZIP325333545字节/SHA674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063，5571条目CRC/全SHA通过，建议先免安装在原150%电脑对比。Setup255285707字节/SHAfcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa已构建并校验；**本轮新Setup实际安装/卸载11项BLOCKED / NOT RUN（0项）**：本机已有用户旧版且未发现可用隔离设施。真实guard在安装前拒绝，稳定/目标键、四个快捷方式及旧D盘两EXE哈希前后相同；未切换安装、恢复用户登记、关进程或启用系统功能。旧版历史Setup11项不能代本轮，安装器NotSigned。

生产编译exit0；生产对象密度18项、综合可达18组（登录/报告/工资/过大弹窗/小工作区）通过，9静态/11流程/5拒绝guard测试通过。六图按计划5c8119444f64e224a9fec3b871dbc8ab639f4fb35754a7d604e9a15da97dc988一次完成6/6、无重拍；实施方和fresh视觉终审逐图查看，ship，无本轮material finding。三个1248×828智能算税fixture在继承因子1/1.5/2、生效DPR1时输出同SHA794f874d39012c0b55130814abecadec62910ef65adbd6907b9133b4a129dcf0，四列/24类及文字图标一致；不是用户真实Windows150%或登录/跨屏实测。详见[最终记录](desktop-density-20261106.md)与[固定凭证](evidence/desktop-density-20261106/final-delivery.json)。

产品两轴无确定finding；5c9未运行的旧安装恢复模式因并发交错被否决，已删除路径，656拒绝已有键模式两轴通过，不宣称CAS被修好。a674 CI42175974587、656 CI42183593557 success各自归属明确，最终文档head/远端tag/PR及其CI另在交接核对。用户原150%电脑、真实混合DPI拖动和Office/WPS仍待实测；未改业务算法/鉴权/报告内容/OFD，不含其他独立模块候选，无main合并或正式更新渠道发布。下一步按测试说明用免安装包复测100%大小与四列，再在隔离环境补Setup测试。整体源码回退040e791，完整运行回退保留0.4.3.1105/cb3/e8e754；旧D安装、原包与所有失败证据保留，下方阶段状态均由本条覆盖。

## 2026-11-06 安装验证收窄为拒绝已有安装（产品源未变）

检查点checkpoint/20261106-installer-isolation-guard，base/文档回退5c9ee8403254a0cf1fac00364e28e74926521a0e；产品运行源仍a6749656d5935a85cc26c578090e84744f718417，app/EXE/5570项完整候选身份不变。两轴发现5c9旧版保留模式不能保护所有并发交错：卸载可能先删外部额外值，再将空键误当己方删除；读快照后Delete/Create或快捷方式恢复也非原子，12项受控测试未覆盖该交错。该模式从未实际执行，现已移除，不再尝试恢复用户稳定安装键。5c9与其测试结果留作历史失败设计，不宣称旧版恢复已实测通过。

实际Setup执行器恢复refusal-only，且任何已存在稳定键或目标版本键（含空键/未知值）均在安装和证据目录创建前拒绝，5项guard正反例通过。只读探查未发现可用WindowsSandbox、Get-VM、VMware/VirtualBox命令；未创建系统用户、启用功能或关闭其他进程。新Setup实际11项受已有安装/缺少可用隔离设施限制，记为未运行，旧版历史11项不能代本轮。保留源包5570前后、实际根EXE健康0及ZIP5571 CRC/全哈希证据。

下一步定向复核本安全收窄工具，六图按本机Qt fixture固定密度范围单独核准并复核，交用户用原150%电脑复测；Setup本机实装缺口明确披露。当前0新图，原计划5c8119及所有固定输入不变；旧D盘安装、旧包及其他进程未被改动。Runtime pending:checkpoint/20261106-desktop-density-source，无main合并或渠道发布。下条为已撤销、未执行的旧版恢复工具阶段。

## 2026-11-06 安装验证的旧版恢复工具（产品源未变）

检查点checkpoint/20261106-installer-preserve-verifier，base/文档回退a6749656d5935a85cc26c578090e84744f718417，PR180叠PR176。产品源仍a674965，0.4.3.1106；完整5570项候选manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa，程序8bf6d7afb76921b4e5714c68500bc6270adc9ce0e89944b54b53d834dbb68efd，根启动器eea1316a89252a5bb8054fc9e9c1c8db1503d0dc5db5a415b491c668e09a6884。5570项前验、真实根入口精简环境health0及ZIP/health后5570后验通过；Setup fcd56153420d0f333bfc212e62c6eee850c60c7929cf9f6a7e0543881310cefa/255285707字节，ZIP674ca0e2fb0d3cf06b3991cc80da10266a7b4015bc55bd57ed6eb46402af3063/325333545字节，5571条目CRC及哈希通过。

真实Setup验证默认guard发现用户已有D:/Drivers/应用下载/0.4.3.1105而在变更前停止，未安装或修改现有文件/登记。另有独立票据候选进程在运行，不关闭也不操作。协调允许测试工具扩展显式旧版保留模式，先固定送审再执行：新版本登记必须不存在、固定旧路径/版本/EXE/根入口哈希；测试前保存全部原类型注册值、目录元数据及快捷方式字节/目标/存在性；仅在新测试根安装。finally恢复必须符合本测试写入状态或已确认由本测试卸载删除的状态，遇并发变化保留并报错，不强制覆盖，也不宣称抵御进程被杀。12项恢复正反例通过；实际保留模式尚待独立复核后执行，不能记作新Setup11项已通过。

当前0新图；六态无图预检通过，固定计划SHA5c8119444f64e224a9fec3b871dbc8ab639f4fb35754a7d604e9a15da97dc988含194项输入与12项固定文件，继承因子和生效DPR1分列，尚未批准捕获。产品a674两轴协调复核无确定finding（仅会话回执，无独立报告文件），精确CI42175974587 success；不借作本工具检查点CI。下一步工具复审、真实新Setup与恢复边界、六图核准/复核及用户150%复测。旧包保留，无main合并或渠道发布，Runtime pending:checkpoint/20261106-desktop-density-source。

## 2026-11-06 固定100%显示密度源码阶段（新候选待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)外测反馈0.4.3.1105在150%智能算税两列/大图标，用户随后明确选择整个程序保持100%的文字图标大小与四列。独立desktop-density-20261106/base040e79124a27a64ab02caebb3a18b0e06be383cc，拟Draft叠PR176，仍依赖PR174。源码检查点checkpoint/20261106-desktop-density-source，Runtime pending此候选；候选版本0.4.3.1106，尚无新完整包交付。现有0.4.3.1105完整02包、旧0.4.2.1104及六图均保留不变。

集中pre-QApplication固定Windows本进程100%坐标/96DPI字体，仍使用原生DPI-aware窗口；智能算税仅移除列数断点固定四列，保留小屏滚动，不改全局QSS、业务算法、鉴权或报告内容。实际Qt Windows显式DPR2复现两列3/3；共享初始化修复后18例密度检查通过，字体13px、卡片76逻辑=76物理px、四列、DPR1，Windows awareness2。用户设备自动取整根因仍为有Qt5.9源码依据的推断，未取得其完整显示信息；旧76→114只证明缩放发生，不倒写为此前已确认缺陷。

范围、来源、失败与验证边界见[本轮记录](desktop-density-20261106.md)及[源码摘要](evidence/desktop-density-20261106/source-summary.json)。当前0新图；生产账号构建exit0、生产对象重新链接的密度18例与综合显示18组通过（含登录/报告/典型弹窗/小窗滚动），9项静态门禁与11项流程测试通过；新完整候选与视觉验证待闭环，新图另按固定计划申请。源码回退040e791，完整运行回退下条0.4.3.1105/cb3/e8e754；下一步固定源码审查和完整候选后，请用户在原150%电脑复测。没有main合并或渠道发布。

## 2026-11-05 桌面测试候选0.4.3.1105验收交付

关联[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)和[Draft PR176](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/176)，依赖未合PR174。最终文档检查点checkpoint/20261105-desktop-delivery-verified，base/文档回退3b376aed3ee379af923baecca2c61c46971a05fa。产品运行源cb3cbaac1901463ffe39b80e63569bbde9465236，打包recipe dd66a22e2cda07626772a5a011cdae27a306d04b，renderer fixture b0b168d04ebea8e902cafac0756c68c1898c931f，验证工具3b376aed3ee379af923baecca2c61c46971a05fa；文档提交不代表重新编译业务。Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，生产账号HTTPS配置沿用原包，未操作真实登录。

Runtime verified:cb3cbaac1901463ffe39b80e63569bbde9465236（仅[本轮桌面交付验证范围](desktop-delivery-20261105.md)）。完整候选Caishui_20261105_desktop_delivery_02，5570项；manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5，程序b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73，根启动器88070ab7e56552278d234e5cc14f8e5420cafd871f966c60cf3bb9df949f9346。资源、library、workers及PPT运行时继承旧统一包并逐项匹配固定清单，未带真实财务/账号数据。安装/采图后的同身份5570项复核均通过，旧0.4.2.1104亦5569项后验通过。

桌面目录C:/Users/22865/Desktop/财税专家测试版_0.4.3.1105包含Setup、完整ZIP、测试说明、SHA256和版本记录；复制后按独立预期哈希复核。Setup 255279460字节/SHA fe02089e8de9eb27b6977f10d7ee05fa4de4074f76a8069c46821190ec453602，实际安装/卸载11项通过；ZIP 325333512字节/SHA 4ad7f2f857e34aeab8590f2ae8f753d684a2c28a0d5542ee7ace1255a586a49c，5571条目CRC及文件哈希通过。详见[最终凭证](evidence/desktop-delivery-20261105/final-delivery.json)。旧桌面发行和所有旧包保留。

18组100%–500%工作区模拟、32项更新协议/取消、8项真实NSIS合成升级场景、3项打包漂移、9项静态门禁及11项流程测试通过。固定计划仅采6图且无重拍；独立视觉终审ship，无material finding，限Windows Qt QWidget fixture/DPR模拟，未作产品EXE登录自动化。文档复核保留既有设计，历史context/platform/sidecar漂移只披露，不宣称修复。3b的CI42009931380 success仅属3b；最终文档head、远端tag及其实际CI在PR176交接核对，不借用前序CI。

当前为本轮测试验收候选，用户验收、PR合并、其他电脑及Office/WPS实测未完成；不将有限样本称所有屏幕均已实测。正式程序更新清单/下载渠道未发布，空配置如实提示；无现役后台部署或main合并，不含OFD新修改。下一步按测试说明验收，之后另行确定更新清单与下载托管、代码签名和混合DPI实机验证。源码整体回退1fe1562，运行包回退保留的0.4.2.1104/source9bd/manifest4dfde380。下方均为历史阶段记录，以本条替代其中0图/待安装等旧状态。

## 2026-11-05 完整02候选与验证工具固定（待最终六图）

检查点checkpoint/20261105-desktop-verification-tools，base/文档回退dd66a22e2cda07626772a5a011cdae27a306d04b；仅测试/文档，产品运行源仍cb3、打包recipe dd66、renderer fixture b0，app树7db8a6b3944211d65cc0ee71b38a2817b9cf44ee未变。修复后完整02候选在新目录重现相同5570项manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5，程序b663、根启动器880身份不变。

实际Setup02 SHA256 fe02089e8de9eb27b6977f10d7ee05fa4de4074f76a8069c46821190ec453602，255279460字节；本机完整安装/占用拒卸载/普通卸载等11项通过，安装后5570项前后及拒卸载后均匹配，根EXE精简环境health0，两份模拟用户报告保留，原快捷方式快照已恢复。ZIP SHA256 4ad7f2f857e34aeab8590f2ae8f753d684a2c28a0d5542ee7ace1255a586a49c，5571条目CRC与逐文件哈希均匹配。候选/产物仍在packages与本树build中，尚未作为最终桌面入口交付。

完整六图计划与绑定见[固定计划凭证](evidence/desktop-delivery-20261105/capture-binding-final.json)：明确Qt DPR模拟、产品/根启动器/probe、QSS、环境和178项输入哈希。六态Windows无图预检通过，当前0图，尚待协调核准。下一步只按此固定计划采集并逐图复核，然后同身份后验和桌面交付。dd66的远端CI42006220264 success仅属于dd66，不代本检查点CI；用户试用、其他电脑/Office及真实渠道发布未完成。

## 2026-11-05 打包复制完整性修复（业务运行源未变）

检查点checkpoint/20261105-launcher-package-integrity，base/源码回退b0b168d04ebea8e902cafac0756c68c1898c931f。两轴审查唯一P2为启动器复制后/封清单前未按独立expected复核；两个注入漂移红测后新增两处目标hash校验，3项定向测试转绿（含固定输入正例）。不符保留失败候选且不写manifest，旧失败证据保留。

产品app树、EXE与根启动器未变：source cb3、EXE b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73、launcher 88070ab7e56552278d234e5cc14f8e5420cafd871f966c60cf3bb9df949f9346；无需为打包脚本修复重建业务。下一步用本修复recipe生成完整02候选，核前后固定清单及实际Setup，再按更新的完整绑定申请最多6图；当前0图。当前对外0.4.2.1104和旧候选均保留，未合main或发布更新渠道。

## 2026-11-05 视觉fixture固定（产品源码未变）

测试检查点checkpoint/20261105-desktop-visual-fixture，base/文档回退cb3cbaac1901463ffe39b80e63569bbde9465236。仅补充显式单图捕获/无图预检fixture及输入绑定；产品app树未改变，运行源仍cb3，候选仍Caishui_20261105_desktop_delivery_01/manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5、EXE b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73。5570前验及根入口精简环境health0；完整安装仍待最终闭环。

fixture与计划指纹见[捕获绑定](evidence/desktop-delivery-20261105/capture-binding.json)。真实计划路径在artifacts/desktop-delivery-20261105/visual/capture-plan.json，178项链接/Qt运行时/相关字体/fixture输入已另存哈希清单。Windows平台六态无图预检通过，产品exe与helper身份分列；当前0图，尚未获得捕获批准。下一步等待固定源码审查齐套，批量修复打包P2并续审，然后按核定计划采图；保留全部失败证据与原0.4.2.1104。

## 2026-11-05 原生启动与版本管理源码阶段（完整候选待验）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)/Draft PR176叠PR174。检查点拟checkpoint/20261105-desktop-launch-version，base/源码回退c759c0ade65873a349b139874f79a7e38bc2c156。0.4.3.1105集中版本、无控制台根EXE、完成页运行、按版本安装及旧卸载入口保护、用户手动更新提示和复制版本/显示信息已实现。详见[阶段与UX发现](desktop-delivery-20261105.md)和[版本发布流程](desktop-release-process.md)。

Runtime pending:checkpoint/20261105-desktop-launch-version。生产账号编译exit0；18组100%–500%模拟几何/可达检查、32更新协议/取消断言、真实NSIS夹具8场景及9静态门禁通过。新完整Setup/ZIP、固定源码视觉图、实际新包前后校验待闭环；0图。正式程序更新源尚未核实/发布，空配置不会冒报最新版。现役0.4.2.1104仍为下方9bd/4dfde380，旧包保留。下一步固定本源码、封装独立候选并做实际启动/安装与视觉验证；未合main或部署真实更新渠道。

## 2026-11-05 桌面显示适配源码阶段（候选待验证）

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)；独立desktop-delivery-20261105，base/源码回退1fe15628be37961c6b8407a38ac8395e14285dbd，依赖PR174。检查点拟checkpoint/20261105-desktop-display-adaptation。修复主窗固定最小尺寸导致高DPI下超出工作区，增加按当前页画布、按需滚动、登录及过大弹窗适配；业务和账号授权逻辑保持原接口。详见[阶段记录](desktop-delivery-20261105.md)。

Runtime pending:checkpoint/20261105-desktop-display-adaptation；新生产账号构建参数0.4.3.1105，未交付新完整包。已交付统一版仍9bd/0.4.2.1104及下方4dfde380清单，原Setup/ZIP和所有旧包保留。首轮10组模拟工作区几何与按钮可达检查通过；新增弹窗/跨屏检查与生产账号构建exit0，0新图，不称全屏幕或其他电脑均已验证。下一步完成源码提交/PR，再做原生入口、版本与手动检查更新；未合并main、部署或发布更新渠道。

## 2026-11-04 统一测试版0.4.2.1104已交付

用户授权向他人测试分发，关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)和[安装/验证记录](unified-tester-package-20261104.md)。固定业务源码9bd2876d1a47378ca1816c61d9fc931765371662/checkpoint/20261104-accepted-three-main-final；生产HTTPS https://scm.uf-tree.com，Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client，无测试入口或本机服务。打包/文档head与产品源码分开；本交付检查点checkpoint/20261104-unified-tester-delivery，base/文档回退44bf4e93c9a28002353762fddfd88ca2526805cb。

Runtime verified:9bd2876d1a47378ca1816c61d9fc931765371662；完整包C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261104_unified_tester_01，5569项，manifest4dfde380e18da767cc55525697cb90bb5fc679c5a96f4d002c786f9324f27433，EXE9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365。运行前/业务测试后/最终全项均P；实际EXE健康exit0、版本窗口响应；受控终止仅自有测试进程，未称正常退出。隔离同源helper使用本包runtime93P/0F（含四报告、资料与账号），PDF worker11P；主线年薪12P/Word23P1skip按原源适用范围继承，未冒称本轮重跑Office全稿。

桌面交付C:/Users/22865/Desktop/财税专家统一测试版_20261104：Setup.exe254911755字节/SHA c62c86c2e874ff50da7f13b30bae5eced4dc65db23d95ca0cc0e9c6b446f8649；免安装ZIP322707862字节/SHA40a3caf534832352692a46a97c0dbea2599e1b847002da61d1dcffdb17984438，5570条目CRC通过，附测试说明和SHA256。Setup中文空格目录实装5569项hash一致、精简环境健康0、非空目录/超长目录/已安装版本拒绝、运行中及占用时卸载拒绝14、关闭后卸载成功且两份模拟用户报告保留。旧安装失败及日志保留，不覆盖或清理原包。安装器未签名，干净Windows及真实其他电脑验收待测试者反馈。

现役后台仍30f8，部署公钥和原云02/报告/年薪包保留；不含票据PR169/171/OFD或本机账号DPAPI/库。新打包源码PR174，提交/CI另核，不把文档head当新EXE。下一步把Setup.exe发测试人员，按测试说明反馈；业务修改从9bd实际运行源码和本包清单识别，票据阶段另等用户安排。以下pending均保留为当时证据，由本条替代当前状态。

## 2026-11-04 统一安装器路径与卸载保护复核中

关联Issue121，检查点checkpoint/20261104-unified-installer-path-guard，base/局部回退1ad03592bc2286b8607a0217d6af0ca42f94bcb0。产品仍9bd/EXE924252...af365，统一包5569项/manifest4dfde380e18da767cc55525697cb90bb5fc679c5a96f4d002c786f9324f27433前验通过，实际健康exit0/窗口响应；隔离同源helper使用新包资料完成93P（含四报告导出），不当真实EXE点击验收。

安装候选02在过长中文自定义目录安装后缺少一个长路径XSL，实测失败保留，不能交付。已补按最长相对路径限制安装根目录、逐文件解压失败中止且不登记成功；卸载跳过已缺失文件，实际删除失败保留卸载入口。失败测试自身注册项经InstallLocation及专用测试根核对后移除以便复测，旧产品未操作，失败目录和日志保留。新候选03继续安装/卸载验证，当前不算通过。下一步固定修复复审后完成短中文空格目录、文件占用拒卸载及正常卸载报告保留验证，再交用户Setup.exe。

## 2026-11-04 统一测试运行包与安装器制作中

用户明确授权生成可发给别人测试的统一运行包和EXE安装版，OFD阶段暂不处理。关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)和[制作记录](unified-tester-package-20261104.md)。固定产品源码9bd2876d1a47378ca1816c61d9fc931765371662/检查点checkpoint/20261104-accepted-three-main-final；独立分支codex/unified-tester-package-20261104，本阶段checkpoint/20261104-unified-tester-packaging，base/源码回退9bd。生产HTTPS新EXE0.4.2.1104已编译，SHA9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365，业务源不变。

Runtime pending:新统一候选，父包cloud02清单6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282只读继承。新包与Setup.exe尚待生成/完整性/安装卸载/实际运行核验，不以原组合回归当新包通过。现役服务30f8及旧包不变，账号缓存不分发，票据169/171/OFD不纳本轮。下一步核打包源码并生成独立候选，测试后回填清单与桌面交付路径。

## 2026-11-04 三项授权源码已合入主线

本条为当前协调入口，关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)及[整合记录](integration-accepted-three-20261104.md)。用户《合并.txt》授权年薪PR164/e885、报告PR167/67d、客户客户端PR170/35b及后台PR117/02fd；本轮排除票据PR169/171。桌面base/整体回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943；检查点checkpoint/20261104-accepted-three-verified，局部base d2a5f03e0de96286f13768853509f6c235452e77。业务代码无冲突，产品和历史文档双方保留；仅补年薪测试目标缺少既有Word renderer链接。

本树组合构建通过：账号/资料89P、年薪12P、Word23P/1既有明确skip、流程11P；后台独立93P。两轴整合审查无确定缺陷。后台PR117已合main=1b8ed0a74a2eb0b2fe49fa0620c56fabb6dcd7c3，远端checkpoint为分支而非tag，CLI凭据限制例外保留。桌面整合PR172已合入main=b7b71a1e2dc03a25dd4d8d748f3d142b6084da59；PR164/167/170均已显示merged。整合head3e18af5 Source checks run41791097260 success，不改写历史年薪CI失败。

Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af；服务仍30f8b056a95cc033254ba83db13b8333996e1917，云02 manifest6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282。没有新统一完整包，旧报告/年薪/云端包各自保持；资料页视觉待验收，部署公钥保留。合并检查点checkpoint/20261104-accepted-three-main已推送。后台文档PR120也已合main=07a78470990077649e66c76f33019d6f0c26eea5。本收尾文档检查点checkpoint/20261104-accepted-three-closeout，base/文档回退b7b71a1；下一步如需统一运行包，从合后主线新建并验证，票据后续工作继续独立。以下日期段为历史证据，不以其中旧pending或未授权状态覆盖本条。

## 2026-11-04 三项桌面源码已整合，组合验证待完成

关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)。用户《合并.txt》授权PR164/e885、PR167/67d与PR170/35b；当前已接入三者与必要祖先，排除票据169/171。检查点checkpoint/20261104-accepted-customer-integration，base/局部回退768c4bdf26002888b4088c7f8e2b0fdb064d16a1，整轮回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943。代码无冲突；PRODUCT同段保留全竖版与账号v2，current-version历史阶段双方保留。Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af；现役云02与报告/年薪旧包仍按各自身份，尚无新统一包，不称组合运行通过。下一步受影响模块组合编译/回归与独立整合审查，通过后按授权合入main。客户资料页面视觉仍待用户验收。


## 2026-11-04 三项整合：年薪已接入

Issue119，检查点checkpoint/20261104-accepted-annual-integration，base/局部回退c0a3fbec6ec75d5d9b20c02d5f325ef057b4cc49；固定e885fc50039c018193b75ee6851a05358cb9ec01与报告67d同时保留，仅current-version历史段冲突按双方保留。Runtime unchanged:f6d95c1aee8672870d994c4b5539037fc5a61ceb（原年薪包），新统一运行包未构建；源码受影响模块回归待客户接入后运行。下一步整合客户35b，旧包/部署不变。


## 2026-11-04 三项整合：报告依赖已接入

关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)，用户《合并.txt》授权年薪PR164、报告PR167、客户PR170/服务PR117整合；票据PR169/171留后续。检查点checkpoint/20261104-accepted-report-integration，base/源码回退a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943。报告固定67d231b及其必要祖先接入，年薪和客户随后整合。Runtime unchanged:a85c157685cb8303b810cbc50bbc651ee923af57；旧完整包与部署未改变，新统一运行包尚未构建。启动文档门禁124links/8anchors通过；组合回归待三项合齐后运行。下一步整合年薪e885与客户35b、后台02fd并验证。

## 2026-11-02 竖版候选03修复待复核

[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108) / [PR167](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/167) Draft叠166；拟检查点 `checkpoint/20261102-report-word-portrait-fix`，base/源码回退a3b4dcc31ced8824b5d4794a17c740f32b1605ae。候选03修复余额表前两元信息竖排，实际native适配保留空公式保护，专用列宽拒绝不等长行签名。23P/1明确skip、真实render→Writer20场景、投影7P；9章/49表/9158格/42图有序通过；WPS120页/286种金额单行、几何无越界。最终重生DOCX各解压部件等同候选03，ZIP时间戳单列。

初轮16图review为fix，仅余额元信息F1；页脚疑似finding撤回。新替换计划/Word03/完整包待验，不称已交付。详见[实施记录](report-word-portrait-20261102.md)。Runtime pending：全竖版独立候选；已验收04 source1b4d793f62074ec3a10828c4424a9e61b065c17d及原入口不变，本轮5581文件只读核验P。下一步固定修复head供源码续审，核定F1替换图与包前后验证。

## 2026-11-02 综合Word全A4竖版实施中

用户已明确全部转换竖版；[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108)，独立树/分支 `report-word-portrait-20261102` / `codex/report-word-portrait-20261102`。base/源码回退cd31b67ef9835d2eeb74fab7b51e488387a46752，拟检查点 `checkpoint/20261102-report-word-portrait-source`，Draft叠PR166，旧依赖未合入。此前“待选择方向”是历史状态，本次已进入实施。

封面至交流统一A4竖版；全列纵向分页、样稿列宽、金额列最小宽度及安全元数据跨空格展示。候选02同冻结真实快照9章/49表/9158格/42图精确对账，全分节竖版；候选01实际Word/WPS保存重开通过。候选02实际Office、金额预检、有限视觉及完整包仍待完成，详见[实施记录](report-word-portrait-20261102.md)。启动门禁通过；初轮21P/1明确skip及新增金额测试3P。私有证据不进Git。

Runtime pending：全竖版新独立候选；当前已验收04仍source1b4d793f62074ec3a10828c4424a9e61b065c17d，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577，旧入口不变。下一步先核对候选02Office/金额及固定视觉计划，再新包前后核验。无合并/发布/清理授权。

## 2026-10-30 Word竖版宽表离线样稿

用户同意先看发票表、科目余额表竖版样稿，再选整份方向，未改产品。任务[Issue107](https://github.com/jmgim6276-arch/caishui-suiyue/issues/107)，独立`portrait-table-sample-20261030`树与`codex/portrait-table-sample-20261030`分支，base/源码回退ec9d87cef0391f703d1fdaf470d23d027f4783c1；拟检查点`checkpoint/20261030-portrait-table-sample`，Draft PR叠PR162分支，未合入链保持。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d，04完整包及原入口不变；manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0 / EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577本轮只读核对，无重建或运行产品，不做新完整包回归声明。03/05/annual/客户管理不变。

两份匿名原生Word表，A4竖版、20mm边距、9.5pt；发票109×11含表头，余额328×10含表头。金融数值/全部行列/空格保留。余额仅前三个单值元数据行跨已证空格展示，物理格3280→3256，虚拟展开精确还原，其他325行10列不变，3个非空/公式/行号反例拒绝。实际Word/WPS编辑及保存重开通过，最终7/19页；4479虚拟格逐格对账，WPS26页文字几何及293不同金额单行预检通过。Word PDF仍受既有Office许可限制未验，不称普通打印通过。

原4图fresh review为fix，仅余额元数据竖排F1；协调批准2张余额替换，发票两图保留，共6捕获/4最终状态，不扩为全26页。同reviewer复评F1 resolved、disposition ship仅覆盖修复项，无该批可见回归；fresh documenter完成，DESIGN/sidecar不变，既有视频课程叙述漂移披露未修。[样稿实施记录](portrait-table-sample-20261030.md)含私有证据与脚本范围。桌面独立样稿目录`C:/Users/22865/Desktop/报告中心Word竖版样稿_20261030`已准备，待远程身份/协调交付核验及用户看样，不是整份报告全竖批准。

下一步核定远程head/tag/PR、实际CI及样稿清单后给用户看样；确认长编号换行、字号和页数取舍后，再明确全稿方向方案，不自动实施生产导出或合并发布。

## 2026-10-30 用户确认04本阶段验收通过

用户原话：“好的本阶段验收通过。准备下一阶段的修改”。本轮仅登记报告中心04（含核对流程修复）的用户验收，不扩为全产品验收、合并、部署或客户发行授权。拟检查点`checkpoint/20261030-report-center-review-accepted`，base/文档回退fde7e302526f496427ca3fc0a86ee4ca02c9d075；PR162继续Draft，状态为用户已验收、待具体整合授权。

Runtime unchanged：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`，完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。本轮只读核对这两项hash与交付tag，无重建、运行测试、新截图或旧证据改写。交付回执c570276919960a198ac599128a68ca4ac370b2302611a15c4bc76962d020ba07及原5581/原格/4态证据按原范围保留；桌面04、旧03/05和年薪入口均不变。

新阶段用户提出Word报告希望全横或全竖，不再混排。当前仅确认方向选择需求，用户询问竖版是否需重排，尚未选定方向/生成前可选方式。静态已定位reportwordwriter.cpp的分节、图形尺寸和表宽逻辑；现有A4、20mm边距下横版表宽约257mm、竖版约170mm，全竖须适配宽表/宽图及分页，不能仅替换方向值或缩小字号。下一步先确定统一方向及方案，再新Issue/隔离分支推进，不在本验收登记中改产品，不改客户管理基于fde7的新树。

原CI fde7 run41016550136为failure（job无steps、日志404，原因未知），本次文档head另查；用户验收不改写CI结果或原未验边界。04作为新报告修改的已验收运行基线保留；文档回退fde7，03/05归档保留，不自动合并/发布/清理。

## 2026-11-04 资料管理简化云端02

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)/[PR170](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/170)。本条仅部署文档；base/文档回退cf7b4aacc220a8c8eab8ae358f53961b4602b9af，检查点checkpoint/20261104-content-simple-client-deployed-api。Runtime unchanged:cf7b4aacc220a8c8eab8ae358f53961b4602b9af，实际服务30f8b056a95cc033254ba83db13b8333996e1917已上线。完整包Caishui_20261104_content_cloud_02，桌面入口“客户管理云端版_20261104_简化版/启动云端版.cmd”。上一完整包cloud01及候选simple_candidate_01保持，后者manifest9edbd3f7bfbf616e2b80b041829a3b47944b163105f4fc0d4017ec08091bd4cb，EXEd8d10ad98407e6b2b51b5e271c67cf072f754d4268df065088811e2eaa531303。

客户端隔离89P，服务器Linux93P，真实HTTPS后台登录、资料列表/静态样式、数值编辑入口、历史与差异、权限隔离通过；44项原发布版本不变。用户要求部署公钥保留，后续不得自动删除。PR未合并。视觉仍recapture，不宣称用户已验收这轮页面或新桌面入口。下一步用户核对真实界面；需修复时以此运行来源和完整包为基线，不覆盖旧包。

## 2026-11-04 资料升级提示简化候选（上线前记录）

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)，见[实现与验证记录](content-upgrade-20261104.md)。base/源码回退86af68fca553bddddcaa2aa7d16934b23154976a，检查点checkpoint/20261104-content-upgrade-quiet-api。Runtime pending:checkpoint/20261104-content-upgrade-quiet-api；线上及回退完整包Caishui_20261104_content_cloud_01仍为客户端86af68f、服务5c2ec46，manifest875e7d25c32a5a8794065dd420f94d1344817b5c86e59e5ef674a18efafb7325。此前44项已于11月4日上线，下方旧阶段“未部署”描述仅指当时。

去除日常同步弹窗；实际下载/修复才显示“正在升级”原生不定进度，公开检查静默。生产配置实际编译通过，Qt隔离89P/0F与外发边界通过，收据81d8daafe1d5；服务93P与44项1200模板响应通过。没有本轮视觉截图，独立reviewer为recapture，不算视觉验收通过。本轮未重跑四报告、未更新生产。下一步补齐视觉验证，待恢复已撤销的部署连接后更新后台/collectstatic，再验收候选；已验收云端包保持。

## 2026-11-03 弹窗资料后台客户端候选

关联 [Issue116](https://github.com/jmgim6276-arch/caishui-suiyue/issues/116)，详情见[接入记录](content-admin-client-20261103.md)。base/源码回退61f76a588378a3bc5e849ec32642d86c235bb088，检查点checkpoint/20261103-content-admin-client-api。Runtime pending:checkpoint/20261103-content-admin-client-api；已编译候选不替换已验收云端包f254206。内容清单、固定会话版本、各参数/帮助/动画/客服/DOCX接入已实现；配套服务必须先升级。

实际Qt内容测试4P，隔离发布44项/四类既有参数读取器/9模板填充通过，配套服务88P；完整业务/account helper85P/0F，真实公开/私有内容下载和数据外发边界通过，收据563fa8280b32，0截图。本轮未重跑四报告导出。浏览器/native控制不可用，新增后台视觉与人工验收待补齐，独立复核recapture；不能使用旧登录截图证明本轮。旧 `Caishui_20261103_customer_cloud_01` 继续作为现行及回退包，无生产数据改动。下一步核对源码PR，再补齐视觉验收和授权服务器连接，部署后才发行客户端。

## 2026-11-02 登录local03运行证据与待手工验收

关联[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[反馈110](https://github.com/jmgim6276-arch/caishui-suiyue/issues/110)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)。本次仅收录证据与[表面说明](../.impeccable/surfaces/account-login-shell-20261102.md)，base/文档回退f254206a8715f423868695a5c6e7152e1561ca24，检查点checkpoint/20261102-customer-login-runtime-evidence-api；不重编程序。Runtime unchanged:f254206a8715f423868695a5c6e7152e1561ca24，完整包仍为待完成手工验收的候选，不能因文档提交改为整体verified。

固定包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261102_customer_login_local_03`，source/executableSource f254206a8715f423868695a5c6e7152e1561ca24、service345314934a243a266889b0eebf2c71e75c5444f4；manifest bfd10ce8db508c5eaa450708f6fa54cb77b62759baa7888f9ed1392f35c76207，EXE adce822fe99cd7cf725a432fa1a2c5c4f06bb7610a58d41db7285b43cb23ac20。Qt5.9/MinGW5.3 i686 Release-O2 business_engine/account_client/account_local_rehearsal，无test入口；继承固定报告04资料/worker/PPT/503资源，baseManifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0。5619项运行前及初次运行后bytes/hash/固定checkpoint全P，收据build/login-package-03-before.json及after-initial-runtime.json；后者不是正常退出后的回执。

用户已手动正常关闭旧03，确认原client/listener消失后建立原DB/WAL/owner凭据/DPAPI基线。实际prepare只读复制原19表并在新state迁移，完整性/自然键/权益试用/密码hash/同用户安装身份保持；旧源在prepare、初次启动、API/后台处理及测试收尾后均全项不变。包内START已实际启动新client22280/owned service7096，OS标题“财税分析工具 · 登录”、响应正常，后台login/CSS均200。当前新窗口仍运行，未强行结束。新桌面入口`C:/Users/22865/Desktop/客户管理登录界面验收_20261102/启动客户管理.cmd`已建，尚未实际从该入口重启。

实际新副本中仅自建合成QA账号走register201/login200/feedback201；真实HTTP后台CSRF登录、反馈列表、原文只读、状态/备注保存及actor/time+1条审计通过。QA账号现已正常停用，试用和密码未重置，已处理反馈及审计保留。暂存DPAPI测试fixture未写入live profile，执行脚本已禁用，不把API登录称为界面密码登录。私有回执build/runtime-03-evidence/，不提交账号、令牌、库或含电话二维码截图。

F1/F2的第二轮5图已获批准并一次完成，原reviewer结论ship仅覆盖返回按钮裁切与提示色，5图无可见回归；contact按来源/布局等价复用。两轮共11图/最终6状态，截图预算结束。最终索引SHA8c1180f31fc63d78132ded1ce62e43c0f782ab9df4970efb4f9a702787742ff0，helper07e237e1b991e6ea653ac2c196a715d64f99dabc3340f212ae27626a180befa5；完整business/account helper85P/0F，prepare22P及实际Qt/Python DPAPI互通独立记账。本轮未重跑四报告，其实际导出仍属于85f/86P。f254实际三项CI success；服务345仍两success/一旧并发429 failure，原因未定。

下一步：用户正常关闭当前新登录窗后，核launcher client exit0/自有服务停止/端口释放，再从桌面入口原样重开，不注入凭据或改记住选择；真实UI输入/勾选记住后的重启、GUI退出和旧03重开仍需实际操作。Computer Use native pipe不可用（os error2），CUA亦无可用app/browser，未改用自制UI控制。实现已提交，完整手工验收未完成。旧03/local01/02保留；原03此次5608文件hash一致，但旧manifest缺sourceCheckpoint使当前通用门禁失败，不能写全门禁通过。完整回退仍下方旧03及其原外部state；scm.uf-tree.com仅后续目标，未部署/DNS/生产迁移/合并/客户发行。本地annotated tag与远端checkpoint分支分别核验，远端分支不是tag，接口限制沿用已披露例外。

## 2026-11-02 登录界面F1/F2修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退170009a5c0e1c07a47435de72bdc05339fb8df64，拟检查点checkpoint/20261102-customer-login-visual-api。协调已独立关闭原prepare P2并实跑22P，170009a三项CI实际success。按固定plan-v2获批首轮6PNG，helper82P/0F（省略此前已验4报告），输出build/customer-v2-verification/bd38ab298250；全部逐张查看，索引.impeccable/review/login-shell-20261102-round1/index.json SHA2f8eeeb8fd8c61cd01158f3231f7134d36f7b3a7a70640391b496e7b4fbc5c2a，helper/EXE/app来源与下方记录不变，非实际EXE/后台/报告截图。

fresh impeccable_finish_reviewer独立结论fix，仅F1客服返回按钮被祖先viewport裁9px、F2原生提示色#8e949d对白3.06:1。已保留原6图与报告build/impeccable-finish-review-round1.md，不自行追加截图。先补祖先可见区域检查，原UI真实helper81P/1F红测在ed9112d00c82/receipt.json；现将客服返回移到滚动外footer、该页反馈116高，保207px二维码；Qt5.9私有原生编辑子类仅空且无IME预编辑时绘制不透明#596572提示（对白计算5.95:1），保正文/选择/密码遮罩/焦点/只读禁用及无障碍描述。

新完整business/account helper85P/0F、0图，收据build/customer-v2-verification/5041d5f72a47，含新增手机/反馈IME提交、选择、只读/禁用与祖先几何；本轮未重跑4报告，原86P/实际四报告仍属于85f。新实际Release EXE adce822fe99cd7cf725a432fa1a2c5c4f06bb7610a58d41db7285b43cb23ac20、helper07e237e1b991e6ea653ac2c196a715d64f99dabc3340f212ae27626a180befa5；编译无QtTest生产入口。仅私有UI及定向测试改变，授权/业务算法/服务345和prepare身份修复不变。

local02已组且当前门禁5619项全P，source170009a/app85f/service345，manifest d73bbe7166b1a2232b081db2d9fba0776fba167aeaad3355c668673b9f6d0451、EXEd1f064…；因UI修复后续另组local03，02保留不覆盖。实际包prepare对占用18787明确拒绝，未创建新state，旧listener4360保留；原03当前只读5608文件hash全匹配，但旧manifest缺sourceCheckpoint使当前门禁失败，不能称此次通用全P、不改原包。Runtime pending:checkpoint/20261102-customer-login-visual-api；下一步固定新head/替换5图计划与contact复用证据交协调，获准后一次替换并交原reviewer评分，再documenter/新包实际启动和旧03隔离。原03/生产/DNS/合并/客户发行不变。

## 2026-11-02 登录副本桌面身份保持修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退0739ff917495ab28a39f13478273f2e5e11e4e89，拟检查点checkpoint/20261102-customer-desktop-identity-api。协调Spec实证P2：已有目标DPAPI缺失后prepare仍复用，AccountClient会当新安装。原14项中的缺失/损坏2F保留build/login-test/prepare-identity-red.log。

首次目标发布前始终有可由当前Windows用户读取的DPAPI：有源则核origin/protocol/UUID/secret保留原installation，无源仅初始化未登记安装身份、不含账号或token。seal记录稳定origin+installation+device_secret摘要；复用必须有有效文件且身份匹配，缺失/损坏/跨origin/换identity/旧seal缺件明确拒绝并保留，不自动重导入03。正常refresh轮换、记住勾选变化或退出只改变凭据，不改变身份，不能以整文件hash拦截。

prepare现22P/0F，含首次无源、复制后/初次初始化后丢文件、损坏源/目标、不同origin/身份/缺seal、正常token/退出/不记住与元数据自然键/失败隔离。真实合成e90919表/当前用户DPAPI经固定345 Django迁移再P，收据build/login-prepare-integration/5d63dba3a6ce；额外实际Qt5.9/32位AccountStore读取Python DPAPI、写refresh、退出/取消记住后Python继续核seal三项通过，证据build/identity-interop，非跨机器承诺。

app/相对85f910b520d3f275fbc150d5604e886172734768仍零差异，实际EXEd1f06441b7cff78c14513d37e83c4874d80bd9714c28c98b4326db235666d5c2、helper88b804f31d7f9e940b94c5a6d5405801f673be124edde4274a7431a2c415ed95及原86P/四报告证据保持，不重编/重拍。Runtime pending:checkpoint/20261102-customer-desktop-identity-api；local01失败冻结，local02待以新固定源码/检查点另组和前后校验。现0图，下一步送协调固定head复审P2和核六图计划；原03/生产/域名/合并/客户发行不变。

## 2026-11-02 登录包源码清单修复候选

同[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[Draft PR168](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/168)，base/源码回退85f910b520d3f275fbc150d5604e886172734768，拟检查点checkpoint/20261102-customer-login-package-api。仅私有stage脚本与阶段文档；app/相对85f无变化，实际EXE仍85f/d1f06441b7cff78c14513d37e83c4874d80bd9714c28c98b4326db235666d5c2，helper88b804f31d7f9e940b94c5a6d5405801f673be124edde4274a7431a2c415ed95，原86P/四报告及源码审查对象不变。源码85f三项CI实际success。

local01在新目录组出5619项，manifest c46e12fe77e4d658e4992fd83433e9676e04928b21a6f46305478b7e38077cd7，通用前验文件hash均匹配但因missing-runtime-checkpoint失败，证据build/login-package-01-before.json保留，01冻结不交付。原因是清单漏sourceCheckpoint字段，并非缺少实际运行验收标签；stage新增必填checkpoint、验证标签解引用与source一致后写入清单。Runtime pending:checkpoint/20261102-customer-login-package-api，新local02另组/前后验证，不能改01清单掩盖失败。

真实合成e909 19表+同用户DPAPI，经01内固定345 Django迁移到独立目标、精确自然键/旧行/权益/密码hash/完整性/重复复用均通过，收据build/login-prepare-integration/2a9d9e42731c/receipt.json；不涉及原03。当前原03仍占18787，未动其进程/数据。截图0张，等待协调85f源码结果和六图计划核定；生产/合并/用户验收/新包真实启动均未完成。旧03完整回退保持。

## 2026-11-02 启动登录与我的页面候选

关联[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)/[反馈110](https://github.com/jmgim6276-arch/caishui-suiyue/issues/110)，固定base/源码回退44407af5052ccf56292f1d4b1a36eb52f8ed5440，新树/分支customer-login-shell-20261102/codex/customer-login-shell-20261102，Draft叠PR165及报告04前序依赖，不含后来的年薪/报告Word修改。检查点checkpoint/20261102-customer-login-shell-api，Runtime pending；旧03仍为下方已核完整回退，未改旧包/库/DPAPI。服务345314934a243a266889b0eebf2c71e75c5444f4/Draft PR111已获协调固定head审查及隔离Qt联调许可。

新增独立启动登录/注册、保留名称的记住密码、四项账号信息/200码点反馈/客服图/退出；只有验证成功才创建业务主窗，退出和401销毁旧输入后返回登录，support无业务授权/设备名额，登录前公共客服仅二维码。小Qt69P为中间证据，最终全business Qt86P含四份合成财税HTML/PPTX实际导出，prepare故障/保留12P含精确元数据自然键校验；失败日志保留。图片只在私有本机包，原像素与真实二维码保留。接口、生命周期、图片及新state副本方案见[实施记录](customer-login-shell-20261102.md)。当前旧03仍占18787，不接管现有进程；新副本/新包/视觉/实际入口尚未完成。下一步固定源码送审与六图预算核定，再完成独立新包运行及原03隔离证明。服务345真实CI两success/一failure（旧并发注册429/429），原因未定；生产目标scm.uf-tree.com未部署，Draft未合/未客户发布；远端checkpoint分支非tag的接口限制如旧记录。

## 2026-10-30 客户管理v2本机验收03收尾

关联[Issue105](https://github.com/jmgim6276-arch/caishui-suiyue/issues/105)/[Draft PR165](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/165)，文档检查点checkpoint/20261030-customer-local-delivery-api，base/文档源码回退85df77c491edd07756d57fc9cf3ca5087e7a9793。Runtime verified且不随文档head改变：完整包source85df77c491edd07756d57fc9cf3ca5087e7a9793，实际EXE source85a828325767442c7d231565066b50e20b6f2ea8，服务e9096c61334915ad5bf082c4009741a53e9a8590。独立包C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_customer_v2_local_03，manifest b5222565e1bed966ff31d12401de11c06bcfe64afd6f2231a18bbf2089fd1125，EXE9d146b0993302a1f2122cbe2199ee7a08e21db4a0e1b1d72a4737b9dd6fb1773。Qt5.9/MinGW5.3 i686 Release-O2，actual business_engine/account_client/account_local_rehearsal；EXE无QtTest/report_test_entry，无ffloat-store。继承报告04清单program资料/worker/PPT/503资源，未混未整合年薪/Word方向修改。

固定5608项前验、正常运行后、桌面实际入口后均通过。实际主窗口两次启动/响应/WM_CLOSE→launcher exit0、后台login/CSS200；复用失败02状态的owner凭据文件/密码hash及非空试用期限不变，非splash冒充主窗。桌面新入口C:/Users/22865/Desktop/客户管理本机验收_03_20261030/启动客户管理.cmd，亦实际两次开启精确主窗并正常关闭；首次创建独立owner后重复启动保持，不在日志/GitHub输出凭据。退出后本次服务停止、18787不留监听。隔离SQLite backup→restore19表，计数、授权/试用、owner hash、integrity及foreign_key均通过，非生产恢复。

账号服务44P、Qt全链62P含4报告导出、启动器6P、流程11P分别记账；85a helper仅注册/已登录×1248×828/1360×860四图一次完成并全看，脚本更新不重拍，无实际EXE/后台/报告新增截图。协调固定head源码续审关闭发现；最终包协调独立核验与用户试用结论另记。所有私有证据在artifacts/customer-management-implementation-20261030，具体凭据及已保留失败见[实施记录](customer-management-v2-20261030.md)。local01/02保留不交付，原04/年薪入口与完整回退保持。

本包仅当前电脑的loopback隔离验收，不能复制为跨电脑客户包。scm.uf-tree.com仅后续目标，未部署/改生产库或DNS，社保独立后台来源及现役部署身份仍未知。PR165/106 Draft未合；85df真实CI两项failure原因未知，本次文档head另核。GCM受限的远端checkpoint均为分支非tag、本地annotated tag保留，远端tag待补。协调已独立逐项核5608文件bytes/hash零差异、读恢复与桌面两次正常关闭回执，核定固定local03可供用户本机内部验收；用户尚未试用。实际上云另核服务器身份/备份/升级/容量，不因本机通过自动合并或发布。

## 2026-10-30 客户管理Windows本机启动适配

同Issue105/Draft PR165，base/源码回退2bce172beb630c3fb36b759a824efff37afa3e3a，检查点checkpoint/20261030-customer-local-runtime-api。local02完整前验5608通过，但真实启动两次均因PID就绪超时、未起主EXE，smoke-evidence-02保留；失败期间owner与凭据持久保留，未改旧包。新真实子进程测试证实venv redirector PID与Python进程不同，另真实HTTP检查admin CSS404。先保2红失败再改用真实解释器+同venv依赖路径，PID/Job归属与bind记录一致；仅loopback启动器提供StaticFilesHandler。组包从固定Git对象取启动器，并核EXE复制前后不变。

启动器定向6P/0F，包含真实进程PID和真实HTTP静态资源；app与85a仍无差异，原62P、EXE9d146b及helper77988e2b/85a四图证据保持，未重编/重拍。Runtime pending:checkpoint/20261030-customer-local-runtime-api，新local03待组及实际启动/关闭/重复持久状态/前后全项验证。local01/02冻结不交付，完整回退仍原报告04。下一步固定head续审并完成local03证据；无生产/合并/客户发行。

## 2026-10-30 客户管理启动器身份修复与有限视觉

同Issue105/Draft PR165，base/源码回退85a828325767442c7d231565066b50e20b6f2ea8，检查点checkpoint/20261030-customer-launcher-identity-api。协调Spec指出预检端口释放后可能被foreign服务抢占，单health200不足以证明本child就绪；真实隔离foreign HTTP200红测1F已保留。现child真实bind后在ACL状态路径原子写本次随机nonce/PID/port，父进程核对且检查存活，启动前清旧ready、启动后持续监控，仅终止自有client/server。4项启动器定向测试通过，缺/旧/错ready、服务退出、过早正常退出不可冒充startup通过。

产品代码未变，实际EXE仍源于85a，SHA9d146b0993302a1f2122cbe2199ee7a08e21db4a0e1b1d72a4737b9dd6fb1773；helper77988e2b0d36d4924154878bdeb3befd7cf93488cd3c67cb99dd20a451356819。已按协调批准一次4PNG全部捕获并逐张实际查看：9823b840e07d，注册/已登录×1248×828与1360×860、96DPI/DPR1；无裁切或泄密。只属85a的Qt helper四态，不是实际EXE截图或全产品视觉；脚本变更不重拍。该轮58P/0F只省略已跑的4报告导出，前次全62P/4实际报告证据保持。

local01 source85a已组清单5608项、manifest95d2357a14960ee774adf797c5e98b9c4a4c9cc20b8fab22e1fb78958ea81532；因启动器问题冻结保留不交付。Runtime pending:checkpoint/20261030-customer-launcher-identity-api，新local02待组/前后验证。PR165原85a GitHub两个regression-checks failure、原因未知，本head另核。下一步固定修复head续审并验证local02启动/退出/重复启动持久状态和完整包身份；不部署/合并/客户发行。

## 2026-10-30 客户管理v2私有桌面候选

关联[Issue105](https://github.com/jmgim6276-arch/caishui-suiyue/issues/105)，新树分支codex/customer-management-report04-20261030、固定base/源码回退fde7e302526f496427ca3fc0a86ee4ca02c9d075，PR目标codex/report-center-customer-template-20261029及报告04前序未合依赖保持，不含PR164年薪或后来报告方向修改。拟检查点checkpoint/20261030-customer-desktop-v2-api。仅账号私有Client/Widget、定向tests/docs、新增customer-v2-*隔离脚本；无WorkAuthorization/MainWindow/moduleIds/.pro/全局样式改变。

固定服务e9096c61334915ad5bf082c4009741a53e9a8590/[Draft PR106](https://github.com/jmgim6276-arch/caishui-suiyue/pull/106)，不是本仓历史四设备backend。实现v2手机号/一次24小时试用提示、两设备、后台换机/重注册、非空密码且无128位截断、64KiB JSON预算和旧DPAPI迁移。[本阶段记录](customer-management-v2-20261030.md)说明接口、真实测试和边界。

完整账号业务helper与实际本机主程序Qt5.9/MinGW5.3 Release-O2已编，最终62P/0F（58功能+4无图几何）含4份匿名HTML/PPTX导出和无财务标记上传，几何为1248×828/1360×860、96DPI/DPR1；0图。内部组包/脚本/视觉尚待核定，Runtime pending:checkpoint/20261030-customer-desktop-v2-api。未连接生产scm、未迁移真实库或发布；旧报告04/年薪包不变，04 source1b4d793f62074ec3a10828c4424a9e61b065c17d及其清单保持，仍为完整运行回退。

服务e909 GitHub checks三个failure原因未知；本桌面head CI另核。GCM无非交互凭据，连接器无tag写接口，协调ACK以固定SHA+远端checkpoint分支记录，annotated tag仅本地且远端tag待补，不把分支冒称tag。下一步固定新head审查与独立候选前后校验，通过无图几何后提交精确四图计划核定；不合并/部署/客户发行。

## 2026-10-30 核对流程修复04内部验收收尾

拟文档交付检查点`checkpoint/20261030-report-center-review-delivery`，base/源码回退1b4d793f62074ec3a10828c4424a9e61b065c17d。Runtime verified且不随文档head改变：source1b4d793f62074ec3a10828c4424a9e61b065c17d / `checkpoint/20261030-report-center-review-empty-company`。独立完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_04`，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577；Qt5.9/MinGW5.3 i686 Release-O2，无ffloat-store，worker/library/PPT及资料基线沿用已验收05。

用户03反馈的邻格表号污染、空编制单位元数据、空关联来源已修复；严格完整覆盖的发票Sheet自动采用，真正差异仍待选。默认仅待处理项，可展开全部，一次综合财报选择带出另一类未选表，应用后重算；权限/身份/来源冻结不绕过。模型25P、生产reader21P、UI20P；ffede的综合48P/1专用oracle skip按原提交继承，未冒称本次重跑。协调源审P2续审关闭。[反馈实施记录](report-center-review-feedback-20261030.md)包含各红绿与真实路径。

04自身5581项运行前/后/桌面启动后均通过，实际CHECK_COPY及桌面校验exit0，实际EXE health/install exit0。用户原7文件同源MainWindow路径HTML+Word3P（49表42图），匿名四表另3P（37表34图）；不是打包EXE报告操作自动化。实际Word/冻结参考XML相同、有序块/格/图对账通过，原随机图差异单列；Excel6868原格、PDF1334格/190数值、实际首HTML及DOCX8357展示格通过。PDF独立原reader模型为历史复用，仅在3原PDF SHA逐一不变后比较新04输出，不称本次新reader模型生成。

新4态均实际查看，capture-index SHAe50aed500d668bc2440c188822d71b29b56ae98737fd0a49dfb1d6ff88f5d5d7；fresh reviewer同时打开用户失败图，五段完整、disposition ship、无material fixes，仅新4个Qt态。documenter完成，仅同步PRODUCT本scope，DESIGN/sidecar不变，旧叙述漂移披露未修。4/4图一次完成，无追加，无新HTML/Word像素、非全文审查；旧03图只作不变样式证据。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate04`。

新桌面入口已备`C:/Users/22865/Desktop/报告中心核对修复验收_04_20261030/启动报告中心04.cmd`，含说明、校验、匿名资料及2份本次实际生成的匿名HTML/Word样例。原客户报告仅私有QA，不复制入匿名样例。实际桌面CMD拉起精确04自有进程36812、窗口响应，随后只结束该测试进程；旧03/05和annual未改。本包不含PR164年薪改动，保留原年薪入口。最终交付回执待协调核定后提供用户试用，Issue103仍待本阶段反馈。

PR162 Draft未合并、固定base54670d9及前序依赖保持。source1b4 CI41005191367实际failure，原因未知；本次文档head另核，不以本机结果替代CI。另一电脑/Chrome、正常打印、新全文Word/WPS排版仍未扩大验证，旧图裁切/拥挤保持。源码文档回退1b4，内部03冻结保留，完整已验收回退05。下一步协调核对最终head/tag/CI/桌面回执后，用户从独立04入口用原资料验收；不合并、客户发行或清理。

## 2026-10-30 空企业名元数据边界续修

拟检查点`checkpoint/20261030-report-center-review-empty-company`，base/源码回退ffede909e0f397554de1263d61cf3826a7281ab3。协调Spec续审复现P2：编制单位为空时取右侧独立表号仍伪混企。新增匿名红测覆盖独立表号/日期/期间/单位/币种9值，修复仅在标签值边界将明确元数据保持为未知，不继续抓其他列，不全局删合法名称子串。模型25P、生产reader21P、UI20P；综合48P/1专用oracle skip沿用ffede适用范围，不冒称本次重跑。

业务及验收helper重新编译，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。Runtime仍pending:独立04；03/05/annual不改，04尚未组、新图0。[反馈记录](report-center-review-feedback-20261030.md)补P2红绿。下一步固定新head续审，闭环后组04并提交实际身份/4态计划，不能将等待视为已通过源码审核。

## 2026-10-30 用户03反馈：自动采用与待选流程修复

用户反馈核对反复无法通过，03不视为用户验收。拟检查点`checkpoint/20261030-report-center-review-simplify`，base/源码回退5598ccf0770d6d3634f268130c7222dd49fc0ad1，同Issue103/PR162。真实本机复现：仅保留综合XLS仍混企，原因是编制单位邻格表号拼进企业名；冲突来源为空。现按单元格/明确边界识别；完整/基础发票Sheet仅在严格逐行全字段覆盖证明时自动采用完整表，原附件全保留，真金额/日期/ID/行数/方向等差异仍待选。

UI默认仅待处理项目，可展开全部；选择同一综合财报带出另一类未选表，应用后重算剩余项。发票人工选择按文件/方向绑定，冲突精确关联文件/Sheet，权限/身份/冻结/取消不绕过。[本次反馈记录](report-center-review-feedback-20261030.md)含红绿、范围与边界。模型24P、生产reader20P、UI20P、综合48P/0F/1原专用oracle skip；本机7份原输入选择综合财报后ready、全部7附件保留，源数据只本机。新截图0，尚未视觉通过或用户验收。

Release business EXE c6e2ab8892038c481f078571d34a1b080b1ebe057fd6f1b4e8bd7f547dbf2de9已编译；Runtime pending:candidate04，不能当新完整包。现行03 source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75/manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc/EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5冻结保留，旧05/annual不动。下一步固定head协调复核，再独立04及核对态精确截图计划；无新增截图许可、无合并/客户发行/清理。

## 2026-10-30 客户模板03内部验收收尾

拟交付文档检查点`checkpoint/20261030-report-center-template-delivery`，base7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75。Runtime verified且不随文档head改变：source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75 / `checkpoint/20261030-report-center-toolbar-navigation`，完整独立包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_report_center_template_03`；manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc，EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5。Qt5.9/MinGW5.3 i686 Release-O2无ffloat-store；资料/worker/library/PPT与已验收05清单继承，新增明确合成匿名示例，未集成并行annual。

03自身5581项前后校验、实际CHECK_COPY、实际EXE health/install均通过。四表/PDF/同簿进销/多版本分别同源MainWindow生成HTML+Word各3P；9个RCC资源与EXE静态精确匹配。每个Word按本次冻结HTML做有序块/格/图对账，实际与参考XML相同，图差异仅单列既有随机词云/液体等；原税务随机布局让不同生成表数/图数可不同，未拿02固定数冒充03。实际Microsoft Word87→93页，WPS91→93页，37表34图、目录第2页、9一级编号、保存重开和90段跨页通过。

HTML98391291dc5ca9f5930a9b695d860cd95817550047a8072910e5b9fa3f66a414；实际按钮下载并隔离重开048d51672098724e676239204557aea1d383c244b28c43f1465e0459f7a5dc6b，两个填写值保留、初始无未存提醒，原页发起下载仍dirty。另两次重开另存共三轮9章/29画布/41目录稳定，无外部script/link/img依赖；原件hash不变。成品原生HTML导航及下载副本125%长状态导航均通过。

有限视觉7态全部实际查看：3个原生1366×768状态、2个HTML交流状态、WPS Word格式91/93页。首次两张CLI全灰作废保留；协调只批准2次替换，CDP先无图预检后每态1图，累计9次捕获/7有效态，不扩大成全文。私有证据`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate03`。独立finish-review五段完整，disposition ship且仅这7态、无material fixes；documenter完成对应比对，DESIGN/sidecar不变，仅PRODUCT本scope描述同步。既有设计文档旧布局/视频叙述漂移保留披露，不借机修复。

独立桌面内部验收入口已备：`C:/Users/22865/Desktop/报告中心客户模板验收_03_20261030/启动报告中心.cmd`，同目录含说明、校验入口、三个匿名示例文件夹及4个实际HTML/Word样例。样例复制hash一致；真实桌面CMD启动精确03自有进程，窗口响应，通过后只结束该测试进程，不动旧/annual。桌面校验exit0，启动后5581项再次通过；协调独立5581项亦通过。最终回执随文档head/tag/PR/CI核定，不把此阶段待用户试用记为已验收。

Draft PR162仍未合并，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。7cf8 Source checks40970506266实际failure，原因未确认；文档head检查另查。非另一电脑/Chrome实测，非Microsoft Word像素、全文视觉或正常打印验收，旧图裁切/拥挤保留。01/02均保留不交付，完整运行回退为已验收05（manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc）；旧桌面及annual入口不变。下一步协调核对最终回执后供用户从独立03入口试用并反馈；本包不含PR164年薪修改，两入口可同时保留，勿合并或客户发行。

## 2026-10-30 目录固定栏偏移收尾，准备独立03

拟检查点`checkpoint/20261030-report-center-toolbar-navigation`，base/源码回退8c372b773a15be0125c4878810e030c50272c915。协调复核已关闭全Sheet身份与选择P1/P2。完整02已固定并完成5581项前验、实际EXE health/install、四表/PDF/同簿进销/多版本各3P及静态9资源匹配；但目录跳转标题被新固定保存栏遮住，02保留不交付，03须独立组包。02 manifest3208c180b3796368613b0c277a4dcf9f94313617d9db4d90e655e794fe37b355，EXE4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d。

本次仅报告CSS/outline按实际保存栏高度计算一级/二级跳转偏移，监听栏高与窗口变化，打印CSS清零scroll-padding。DOM红证据标题47.5/13.5低于栏底71.25；修复默认119.5/85.5，窄窗换行、125%缩放、去栏、隐藏栏均通过。模拟隐藏不等同真实打印。完整成品嵌入资源与保存重开仍须03复核，7张视觉尚未捕获。

02实际Microsoft Word正文/表格可编辑、空白/90段填写保存重开通过，86→92页；WPS另存重开通过，PDF90→92页，90段逐项唯一且跨90—92页，COM末页范围不可靠故独立以PDF文字流验证。非另一电脑/Chrome实测，非全文视觉/原生打印通过。附件原格、参考快照及实际Word有序结构对账见[实施记录](report-center-customer-template-implementation-20261030.md)。Runtime pending:candidate03，完整回退已验收05及annual入口不变。下一步重建独立03、复核保存与导航、提交固定身份后按7张预算完成有限视觉及内部桌面入口；PR162依赖链和CI失败边界保留。

## 2026-10-30 全集合身份作用域及追加导入修复

拟检查点`checkpoint/20261030-report-center-identity-scope`，base/源码回退a8cce83bf6714ad7387925c2ffe7c4aa83acff38。继续P1剩余同名/空名不同税号：完整scan在worker内建立一次性匿名等价组，出进程仅scope/组/冲突/未知状态，无税号或税号哈希。新追加会重读完整集合建立新scope，不混用旧组；只按文件指纹重映射人工方向、Sheet、排除选择。同批唯一已确认主体且只匹配一方时可自动采用新文件，两方都匹配仍核对。select再次检查保留原件及冻结副本hash，纯附件也执行。

RequestToken绑定sourceIdentities，生成器在全不选及多组选择均拒绝已知冲突/跨scope，未知税号仅“未完全核验”确认，不能覆盖已知冲突或异名。追加失败保留旧选择，失败结果不自动重规划为成功。普通综合48P/0F/1专用oracle skip、UI18P（追加/人工方向/排除重入换向）、Python18P/生产reader19P；新增生成器多组合定向3P。去重别名也逐个绑定原件hash，第二来源改动使旧核验和发布失效，附件仍1份。具体红绿及当前oracle见[实施记录](report-center-customer-template-implementation-20261030.md)。

Release business EXE 4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d，batch源a21deb5e8151e57b66fdfd66b12aab94be5e47dd1fd7e4145d6f241dd9d009d8；尚未组新完整包。Runtime pending:candidate02，01继续停止交付；已验收05不变。下一步固定head给协调者P1续审，未核定关闭前不组02/不捕7张视觉。PR162及依赖链、CI失败/Office未验边界保持。

## 2026-10-30 HTML下载状态独立修复，P1仍待补齐

拟检查点`checkpoint/20261030-report-center-save-state`，base/源码回退df23c0b5b36b2f2eeb32be0fa3cbf977e79fa37e；仅exchange.js与阶段文档。下载发起不再清除原页dirty，副本中的提示按已包含的交流内容初始化。旧完整HTML仅替换本次JS的实际按钮路径：模拟阻止下载红→绿；真实Edge下载落盘39312251字节/hash1e421c267e02a18a7f77470b6b0a8e2661aaac919d565e4b610ad0659da2fffa，重开九章/31画布/41目录及填写文字保留，未修改时无关闭提醒。最终EXE嵌入资源验证仍待，不把注入测试等同最终包。

协调续审P2已关闭，P1仍有“同名或空名但税号不同”反例；原名称冲突修复不足，接下来在worker原始身份仍在内存时补全冻结集合的匿名等价组/冲突状态，不输出原税号/hash，并覆盖跨批追加、换方向/排除/缺ID。02与视觉仍等待；01保持修复前证据，已验收05不变。Runtime pending:candidate02，PR162/依赖链与CI失败边界保留。

## 2026-10-30 全Sheet冲突修复及工作表级选择

协调复核568e355发现全Sheet身份遗漏及同簿同类冲突漏提示，候选01停止交付/视觉并保留：manifest8dc5eea58ddb6dcc61ebdbfdabea80f7f7fffc6ba57156c0bf1d5486db5366a2、EXEcde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb。拟新检查点`checkpoint/20261030-report-center-sheet-selection`，base/源码回退568e355，Runtime pending:独立candidate02，已验收05与annual不变。

已补财报具体Sheet选择、每张发票Sheet方向与分析版本，支持同簿进销分别取分析副本；整簿附件仍1份，全部Sheet本方企业核验独立于正文勾选。XLSX仅过滤workbook表引用，选中Sheet/样式/共享字符串/公式缓存等part原字节保留；XLS副本只采用生产reader标量缓存值，不计算公式或替代原表附件。原件hash/Sheet索引名/角色/副本hash冻结到请求，分析前双hash核验与发布前fingerprint保留。均为报告私有改动，无公共reader/算法修改。

实际结果分别为Python17P、生产reader11P、UI17P；普通综合46P/0F/1skip（仅新增严格随机输入对照case须oracle）。既有oracle生成私有随机固定副本，新增Sheet→独立工作簿完整financial/tax/closure HTML对照3P/0skip；旧原报告独立对照另3P/0skip。脚本/原源/生成源hash见build/oracle/oracle-src/manifest.json。未删图表或排序放宽；产品随机行为不改。原两次随机对照失败、重用目录导致Publish保护失败与修正后新目录结果均保留。[实施记录](report-center-customer-template-implementation-20261030.md)有证据路径。

下一步固定提交供协调者P1/P2续审，复核后才准备02与7张预算的视觉；实际Word/WPS、完整包前后核验仍未完成，01不得作为可验收交付。

## 2026-10-30 客户模板核心实施，运行包仍待验证

用户已明确“确认进入实施”，授权[第二版及全Sheet补充](report-center-customer-template-plan-v2-20261029.md)。实施起点dd28ffa0de4246526c6a1eb4cf5dd7c31c9c71f8，拟检查点`checkpoint/20261030-report-center-template-core`，仍Issue103/Draft PR162，固定PR base54670d9及162→161→160→159→158→157→155依赖保持。产品修改局限报告私有页、batch、生成/文档、Word桥/写入器和qrc私有资源；无公共授权/MainWindow/工资改动。

已实现六行统一全Sheet导入、五组正文选择且全部附件保留、横排参数/股权局部滚动、末尾两空白交流区、原生Word写入、完整HTML另存。分suite证据：综合44P；Word21P无跳过；界面16P含七个菜单真实Qt文件选择框导入四Sheet（未称系统原生选择器）；Python批量15P、生产reader6P。32空来源组合检查筛选及旧请求拒绝；另补实际数据选择及附件格对账，详见[实施记录](report-center-customer-template-implementation-20261030.md)。首轮失败及夹具超时不改写为通过。

完整HTML实际Edge九章/31画布/41二级目录，填写特殊文字后连续另存重开两轮通过，文件39322053字节；隔离配置/域名解析阻断不等同另一电脑或Chrome实际验证。实际Word/WPS、有限视觉、完整包前后固定检查仍待完成。私有Release business EXE已编译，SHA256 cde074c50d3a44be3a35142540e60e119fd334f933f8c0c73186e8c9679831eb；此处尚无新包验收声明。

Runtime pending:客户模板candidate01。已验收05保持92cd5d289793cf71f933fad25a60fa8de04891bb，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc；未覆盖旧目录/桌面入口。源码回退dd28，完整运行回退05。下一步固定核心提交后完成native Word/WPS及候选包核验，并按协调者7张预算审查新增视觉；旧图表裁切/拥挤边界保持。

## 2026-10-29 第二版补充：任一入口逐Sheet识别，仍仅方案

用户明确为减少操作，从资产负债表行或任意行上传综合工作簿，也应识别全部Sheet并自动填到对应资料行。[现行第二版](report-center-customer-template-plan-v2-20261029.md)已补“工作簿→Sheet→资料类别”统一路由：入口不做类别过滤，正常识别不逐表确认，冲突才核对，文件只冻结一次、附件不重复，不自动改变正文勾选。现有分类器有逐sheets遍历基础，本轮仅运行旧合成三Sheet定向回归1P；四Sheet真实文件/所有入口及新UI仍待方案验收后实施验证。

检查点 `checkpoint/20261029-report-center-plan-all-sheets`，增量base/文档回退1aed90d25c3f79a45edae217d46466654b5420dc；PR162固定base仍54670d9，依赖161及前序不变。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，仅两份文档修改，未编译或改产品。桌面现行入口及“第二版”副本同步；下一步用户验收补充后的方案再实施。此前CI失败及未验范围保留，当前head检查另查。

## 2026-10-29 客户模板第二版：先核共用资料，方案仍待验收

用户最新修订覆盖第一版附件排除规则：[现行第二版方案](report-center-customer-template-plan-v2-20261029.md)明确五组勾选只控制正文，全部保留且可读取的上传表格进附件；现金流量表与科目余额表均有独立资料行且仅附件；参数横排于股权上方（建议位置）。源码只读核查：资产负债/利润共同进入CWBB，供财务与税务；资产负债期末另供现有科目建议；进销项单独InvoiceAnalysisResult，股权手填；税务当前无额外发票/现金流输入依赖。此为实际消费者清单，不是已实现的新布局。

检查点 `checkpoint/20261029-report-center-customer-template-plan-v2`，base/文档回退9cc013598d187d793335203fe61dd8a83aa19659；仍同分支Draft PR162/Issue103，目标批量报告分支及161→160→159→158→157→155未合依赖保持。Runtime unchanged92cd5d289793cf71f933fad25a60fa8de04891bb/已验收05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7，EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc。仅文档更新，未修改/编译/运行产品，无新功能或新视觉验证。第一版及其CI40850447716 failure原因未知保持历史；当前检查点CI另查。

桌面现行入口“报告中心客户模板_分析及实施方案_20261029.txt”同步第二版，另提供“报告中心客户模板_分析及实施方案_第二版_20261029.txt”；旧版保存为“报告中心客户模板_分析及实施方案_第一版_历史_20261029.txt”。下一步先核对共用关系及第二版方案，用户验收通过后再实施，不把方案修订当开工批准。

## 2026-10-29 客户模板第一版历史（已由第二版替代）

用户已明确上一阶段batch_05验收通过，记录于[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102#issuecomment-6491605309)。新的[Issue103](https://github.com/jmgim6276-arch/caishui-suiyue/issues/103)按用户要求先提交[分析及实施方案](report-center-customer-template-plan-20261029.md)，方案通过后才修改产品。已确认按财务/税务/进销项/科目建议/股权五组选择，未选正文及专属附件排除、共用资料保留，HTML交流可填写并另存完整文件；本期先离线文件分享。方案包含全宽资料区、下方参数与可局部滚动股权、统一导入菜单、末尾两空白交流子节及32种组合的验收范围。全不选生成交流空白模板等建议随本方案待整体验收，不视为已实施。

本分析检查点 `checkpoint/20261029-report-center-customer-template-plan`，base/源码回退54670d95572a04465e9d71b7b4b8e3e9ae59990f；独立分支codex/report-center-customer-template-20261029，文档PR目标codex/report-center-batch-import-20261028，161→160→159→158→157→155未合入依赖保持。Runtime unchanged：92cd5d289793cf71f933fad25a60fa8de04891bb / 已验收batch_05，manifest c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7、EXE63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc，本次两项哈希已只读核对。完整运行回退仍已验收05，旧Word反馈03继续保留。

本次只有文档和静态核查：已有真实HTML约37.9MiB，8内嵌章节、50处内嵌加载依赖，未发现外部script/link/img等加载地址；源码已有EmbedAssets，但Word桥/写入器等仍有八章假设。此为方案证据，不等同新增功能、另存持久化、跨电脑兼容或新UI视觉通过。此前CI失败和交互/打印未验等原边界保留；本检查点CI另查。本轮无编译、运行包修改、产品实现或部署。下一步用户验收桌面“报告中心客户模板_分析及实施方案_20261029.txt”；确认后再认领实施及安排原生布局/新报告验证。

## 2026-10-30 年薪两项修复：用户已验收，待具体整合授权

用户在本任务会话明确反馈“验收通过”，范围为年薪规划每月社保/公积金即时回显和顶部11页签文字裁切修复，见[Issue104验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/104#issuecomment-6513482010)。协调已登记同一结论。报告客户模板新需求独立待反馈；PR163/164仍未合并，下一步等待具体整合授权。

本次仅文档登记，检查点 `checkpoint/20261030-annual-report05-acceptance`，base/文档回退 `b8dc5eeb662f72ecf596bd236e9f1ce5f125921b`，Runtime unchanged:`f6d95c1aee8672870d994c4b5539037fc5a61ceb`。验收包仍为 `Caishui_20261029_annual_report05_01`，manifest `6d42d5e0d277d0c97a81af8d611955131f6cd8dc61c7e69ac2673f9f20749208`，EXE `7ea921f0ea64cb097ae046fff0773a8f387da1256d37a08ce74527a3c4c8c59c`；包、清单和旧交付凭证均保持原身份。详见[模块记录](annual-report05-trial-20261029.md)。

本轮验证文档与流程门禁，不重跑或重记旧业务测试。旧交付b8的CI三项failure、无steps且日志404、原因未明仍保留；本文档检查点实际CI另在PR164交接回执登记。用户验收不扩展为干净Windows验证、CI通过、主线整合或客户发布。

## 2026-10-29 报告05 + 年薪修复内部试用包

本模块交付检查点 `checkpoint/20261029-annual-report05-trial-delivery`，base/源码回退 `f6d95c1aee8672870d994c4b5539037fc5a61ceb`，Runtime unchanged:f6d95c1。此阶段仅文档及证据，实际组合 EXE 来源为 `checkpoint/20261029-annual-report05-trial-source` / f6d95c1；不要用文档 head 冒充。Draft PR164 目标报告批量分支，依赖 PR161 与 PR163，未合并。

独立完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261029_annual_report05_01`，manifest `6d42d5e0d277d0c97a81af8d611955131f6cd8dc61c7e69ac2673f9f20749208`，EXE `7ea921f0ea64cb097ae046fff0773a8f387da1256d37a08ce74527a3c4c8c59c`。固定 report05(54670d9/实际92cd5d2)+年薪f83组合，147依赖对象复用、3对象重编完整链接，5571资源保持05原字节；worker与养老金503保留。

新包与原05均前后5572/5572通过。年薪15P含88原始算例对照、报告16P含真实点击往返、匿名HTML/Word3P、实际EXE health与CHECK_COPY exit0，workflow11P及两项静态检查通过。实际新包PID26120出现响应主窗口后已结束；此前隐藏测试PID472已结束，原05 PID25332及旧入口未动。sky/cua native pipe不可用，未完成实际EXE交互或视觉验收，不把同源helper混称为实际UI通过。失败回执均保留。

独立桌面目录 `C:/Users/22865/Desktop/报告05+年薪内部试用_20261029` 已备，协调独立核验前不给用户新入口。源码f6的CI三次failure，无steps且日志404，原因未知；交付head即时CI另见PR164回执。尚未用户验收、干净Windows验证、合并或客户发布。详情见[组合记录](annual-report05-trial-20261029.md)；下方统一及报告05身份继续有效。

## 2026-10-29 年薪修复叠加报告中心 05：独立试用源码

本模块源码检查点 `checkpoint/20261029-annual-report05-trial-source`；base/回退 `54670d95572a04465e9d71b7b4b8e3e9ae59990f`。协调授权从报告中心05交付源码叠加 PR163 固定 `f83e1b9373f8739ad03f7f5877e8f375d9fbe114` 的三个文件；目标 `codex/report-center-batch-import-20261028`，依赖 PR161 与 PR163，均不合并。

源码阶段为 Runtime pending:`checkpoint/20261029-annual-report05-trial-source`，仅固定组合，尚未构建新包。原报告05已验收身份和入口继续保留，见下节。后续构建、运行和交付详见[组合记录](annual-report05-trial-20261029.md)。源码阶段新增说明因 PowerShell 管道默认编码产生问号，交付阶段已用 UTF-8 修正，不重写源码检查点或 runtime 身份。


## 2026-10-29 报告中心批量资料内部验收交付

交付检查点 `checkpoint/20261029-report-center-batch-delivery`，base/源码回退 `92cd5d289793cf71f933fad25a60fa8de04891bb`。本次仅测试及文档变更，Runtime unchanged：`92cd5d289793cf71f933fad25a60fa8de04891bb` / `checkpoint/20261029-report-center-period-pagination`；不以测试/文档head冒充EXE来源。[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)仍叠加160→159→158→157→155，未合并。Issue102保持待用户验收反馈，不代表客户发行。

唯一该模块交付候选：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261028_report_center_batch_05`，manifest `c2dbd353533f91087f43638c1a186d7be25c893c66bacdaaa00184ba944961e7`，EXE `63da675d59f73924d6ec05b62993850d6a89028e6a67afba9c2454eb5757b2cc`。Qt5.9/MinGW5.3 i686 Release -O2无ffloat-store，worker和养老金503资源基线沿用已验收03。运行前、后、桌面实际启动后及协调独立5572项均通过；实际health/CHECK_COPY exit0。完整回退仍Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e，manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5，本轮后验5572项通过；旧候选与失败不删除。

桌面入口：`C:/Users/22865/Desktop/报告中心批量资料验收_20261029/启动报告中心.cmd`；同目录含校验入口、验收说明、匿名资料和真实/匿名HTML+Word样例。实际启动精确05 EXE并出现响应窗口，样例复制哈希核对通过。私有完整证据根 `C:/Users/22865/Documents/paseo/artifacts/report-center-batch-20261028/candidate05`。

最终：实际full/xlsx/pdf各3P；Excel6868原格、PDF1334原格190数字、HTML/Word8357展示格一致；参考快照9149格42图精确对账。首次Word与参考XML相同，完整资料39/42图字节一致，另3图为词云/液体/DOM复采差异另核语义。实际Word raw151页/WPS155页47表42图，目录2及保存重开；交付WPS副本再由Word保存重开155页，匿名交付副本88页，两软件结构保持。

WPS有限ship：73变化图全部实际读，82页追溯（22来自04、60来自01），155页页脚核验通过；标题首数据、空尾独立续页及发票期间修复已评分resolved。HTML实际Edge打印124页41横向，6517非空值找到；8页打印视觉有限ship。不是全155张新读或全124页视觉，也不是浏览器互动/Word原生打印验收。正文既有图内裁切/拥挤、孤立编号和原空网格空间占用保留为范围外限制，未改分析内容。

日期12P、Word20P0F0skip含实际取消；最终UI15P含1366×768/100%、十股东、授权变化和Qt默认打开失败保留文件/路径提示。UI首轮裸字符串章节计数被CSS误命中，改为真实section匹配后15P，旧失败保留。批量13P、投影7P、reader4P、03业务32P及ZIP真实等价按原来源记账；32P非独立oracle。92cd CI Source checks 40816699398两次failure，jobs123259339519/123273988905无steps，首日志404，原因未知；当前交付检查点CI须另查，不能沿用cc81成功。

实现与内部验收材料已备。下一步用户从上述桌面入口试用并反馈；不自动合并、客户发布、清理或扩改正文图表。逐项范围证据见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-29 最终验收期间与附件分页收尾

检查点 `checkpoint/20261029-report-center-period-pagination`，base/局部回退 `cc81c037c87bfea52b3d3739d01b6ea0fff98f15`，Draft PR161及未合入依赖不变。完整04已生成，Word150页/WPS152页，48表42图、目录2、保存重开；实际HTML/Word附件8357展示格对账通过，04及已验收回退03前后5572项通过。cc81 Source checks run40753938244成功，历史失败保留。

04视觉仍FIX：90变化页实际读、62按旧图映射复用；PDF附件标题只带元数据及空尾续页需收尾。HTML8页定向读取证明所选宽表/续页可读，但封面发票时间戳未识别期间。现仅私有元数据支持严格日期+有效时分秒，不截垃圾、不转换时区；十组真实reader→Build正反例12P，未知部分仍触发确认。Word源表将前置元数据/业务头与首行绑定，少量空尾与最后非空行绑定，保留所有源格；Word20P0F0skip，实际取消已跑。完整程序和原生生成helper重新编译通过；05实际生成/有限视觉和桌面入口尚待完成。

Runtime pending:`checkpoint/20261029-report-center-period-pagination`；04保留不交付，manifest `5948d812067bb6d6f4276b1fa0a0f012e5ea297a57ef7f3238eaae3bcd413ba1`，EXE `b430456f07d3ed67848fa6094ddc37b8242a70c26b9f3eff4fb6b81b513a790a`。下一候选独立batch_05，不复用04截图预算；完整回退仍已验收Word反馈03。正文旧图内裁切/重叠等范围外观察保留，不改财税计算或源文案；无合并、客户发布或清理。

## 2026-10-29 多层表头逐级证据修正

检查点 `checkpoint/20261029-report-center-header-ancestors`，base/局部回退f563528a5c81f60f65727d27950262503fd90d11，Draft PR161和依赖不变。协调P2续审指出三层表头仅顶层合并时仍可能丢中间层；现在每一上级关系均须有本列证据，任一级未知即重复原业务多行。Python/C++保持一致；投影7P新增完整/仅顶层/无合并对照，真实327原行不变；Word回归记录在ancestor-header-results.txt。03固定f563528的业务全套32P，默认模式非独立oracle。

Runtime pending:`checkpoint/20261029-report-center-header-ancestors`，下个候选04须等该P2固定复核再组装。03保留不交付：manifest f804b8e3a89521f29e19580fc839bf53adccb0cb7fc060f8a2def8c83b93318b、EXEc8edaf03e90f5d1014bf028ab507e5e49b9d9d57df5771fb7e91653c6923b1be；5572前验、health/full3P，WPS152页47表42图目录2及重开。新旧映射89变化/63匹配，未捕新图；Excel6868格、PDF1334格及9152格参考快照通过仍只属03。下一步P2复核、最终完整包/样例/变化页、实际Word/HTML、前后校验与桌面交付；完整回退仍已验收Word反馈03。

## 2026-10-29 续页父表头关系修正

检查点 `checkpoint/20261029-report-center-header-parent`，base/局部回退132456b3eb20ffba784421ec710ee0f150b7d854，继续Draft PR161。协调Spec P2发现合成贷方列缺上级期间，故候选02不交付、93张变化页未捕获。现仅依据XLSX明确合并范围传播显示父标题，原格不填；证据不足时Excel/PDF重复原业务多行表头，不猜填父子关系，原数据行不变。派生表头也应用公司掩码。

投影7P，Word19P0F0skip；真实余额表三组合并父标题核对通过，327原始行/3270含行号单元格与旧呈现器一致。Runtime pending:`checkpoint/20261029-report-center-header-parent`，下一候选独立batch_03。02保留：source132456b、manifest b1db690493562c23cb13adc340a2829743e334303d021dbcc7d8ceac52f8f16e、EXE3130795a575f4ad1cf7aa6d6163cdd714e5e0336affc6d5e8fb8149ee6373472；5572前验、实际health/CHECK_COPY、full/xlsx/pdf各3P，WPS155页46表42图目录2。旧170→02的93变化/62匹配仅供预算，不是视觉通过。CI132456b的Source checks40745451459 failure，job无steps、日志404，原因未确认，不沿用付款原因。下一步重建03并固定成品/页数/映射，再核有限捕获；完整回退仍已验收Word反馈03，无合并、客户发布或清理。

## 2026-10-29 附件表头与打印修正进行中

本模块检查点 `checkpoint/20261029-report-center-appendix-layout`，base/局部回退 `9a51b3dddf68bee2ac671c00086fce767c39801d`，仍Draft PR161叠加PR160及原依赖。附件合成业务列标用于续页，原始表头、元数据、空格及数据行原序保留；PDF数字采用最短往返表示，非发票列宽兼顾正文与表头，标题链绑定；HTML打印附件转外层横向表格。财税计算、正文及已确认删除范围不变。

Runtime pending:`checkpoint/20261029-report-center-appendix-layout`，下一完整候选独立batch_02。已有batch_01仍固定9a51b3d，manifest 44e9f2a2435d9f3fa9aafbbcfe52e7d1ae0687868528480807364cb2dd1da08d、EXE 831889200f24e19bd691a9335a5244ef992885dbdf0f635f3ce9e62438ea4702，不覆盖。完整回退仍已验收Word反馈03/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节身份。

新投影4P，Word完整19P后表头补充断言4P；原生完整资料生成3P。诊断03 WPS155页47表42图、目录2、保存重开；Excel6868格及PDF1334格/190数字与原模型、实际Word、冻结HTML一致，Word参考快照全部9152格/42图逐块通过。前版170页fix和171页六图fix保留；155页未视觉验收，不能宣称ship。下一步最终源码重建并固定新完整包，复跑Word/WPS/HTML和有限变化页复核、前后清单及桌面入口；不合并、客户发布或清理旧证据。详见[阶段记录](report-center-batch-import-20261028.md)。

## 2026-10-28 报告资料核对窗口修正

本模块检查点 `checkpoint/20261028-report-center-batch-review-ui`，base/局部回退 `546253449064a33645b600e5a860b4e0ed1a5c91`，仍Draft PR161叠加PR160及原依赖。核对窗口直接显示原因、对应文件和处理方式，支持说明区局部滚动，按钮改为“确认核对／取消”。同源MainWindow在1366×768/100%默认、十股东和核对框三张已复核；FIX后仅核对框补1张，默认/十股东沿用旧图及几何回归。独立reviewer对F1/F2评分resolved，有限ship不等于报告或完整EXE验收。

Runtime pending:`checkpoint/20261028-report-center-batch-review-ui`，拟独立候选Caishui_20261028_report_center_batch_01；回退03包/source f72945657a1a06806c8544af1fc1767641cd3e6e及下节固定manifest/EXE不变。旧03包曾仅sitecustomize.pyc缓存漂移；失败凭证/文件保留，从02取与原清单精确匹配字节恢复，清单未改，5572项复验通过，未查明写入源。下一步新包前后固定校验与真实Word/WPS/HTML长表排版、逐格和图形语义验证，再给桌面入口。无合并、客户发布或旧包清理。

## 2026-10-28 报告批量导入边界修正

本模块检查点 `checkpoint/20261028-report-center-batch-guards`，base/局部源码回退 `3fa75545ff0e1406275b00bcc013aa86161cdf3d`，继续[Draft PR161](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/161)，目标PR160及未合并依赖不变。混合主体、逐表附件投影和导入权限三项协调评审问题已修正，新增冲突/缓存/冻结副本检查；详见[阶段记录](report-center-batch-import-20261028.md)。

本机批量13P、投影3P、生产reader4P、原生UI/权限14P、冻结/原表定向4P、实际发票reader与旧adapter exit0；Word取消定向3P。最终完整EXE、HTML/Word/WPS排版及桌面交付仍未完成，不能当作验收通过。Runtime pending:`checkpoint/20261028-report-center-batch-guards`；当前完整运行回退仍已验收03包/source f72945657a1a06806c8544af1fc1767641cd3e6e、manifest 55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0、EXE 9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5。Qt5.9/MinGW5.3 Release -O2、worker和养老金503资源不变。

下一步同源MainWindow三张定额Qt窗口截图（默认/十股东/核对框，1366×768/100%，不替代完整EXE验证），再完成实际报告和独立完整包；不合并、不客户发布、不清理旧包。

## 2026-10-28 报告中心批量导入进行中

检查点 `checkpoint/20261028-report-center-batch-foundation`，base/源码回退 `ad3461f1854e9e38ff54b3c37c1f65dcf32904cb`；分支 `codex/report-center-batch-import-20261028`，目标 PR160 分支，160→159→158→157→155依赖不变。关联[Issue102](https://github.com/jmgim6276-arch/caishui-suiyue/issues/102)和[实施证据及待办](report-center-batch-import-20261028.md)。用户已授权实施，尚未本阶段验收。

批量导入12P、投影2P、附件14P、原生界面10P、同源页面XLSX/PDF双格式各3P；Word17P/0F/1skip（实际取消待复跑）。完整business编译通过，最终新包未构建/交付；不把页面helper等同实际交付EXE。记录保留启动DLL失败、828高度两红、原税务随机图数导致的固定断言失败。

Runtime pending:`checkpoint/20261028-report-center-batch-foundation`。仍回退已验收03包/source `f72945657a1a06806c8544af1fc1767641cd3e6e`、manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`；Qt5.9/MinGW5.3 Release -O2及养老金503资源沿用。下一步完成导入边界/完整原表对账、实际Word/WPS和页面3张视觉，再准备新完整测试包与桌面入口；不合并、客户发布或清理旧包。

## 2026-10-28 Word 反馈修复内部验收入口

当前本模块交付记录检查点 `checkpoint/20261028-report-center-word-feedback-delivery`，base／实际Runtime均 `f72945657a1a06806c8544af1fc1767641cd3e6e`（`checkpoint/20261028-report-center-word-binding`）。本检查点仅收尾文档，不冒称用文档head重建EXE；Draft PR160目标及159→158→157→155依赖不变，均未合并。

独立完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_feedback_03`；manifest `55e599f8df15dabab8d365a82c5dd4d3a4fad2591f8f109fc43a59dec288efc0`、EXE `9171548713db36e49a6d4d3dd1f0fdbde6eaca50e4840e0f24a2b7f463de7ca5`。5572项前后校验、实际EXE健康／CHECK_COPY、同源原生页面xlsx/pdf各3P通过；页面helper不称实际EXE UI自动化。worker、养老金503资源及Qt5.9/MinGW5.3 Release -O2基线沿用旧Word_01，旧01/02/统一包均保留。

桌面 `C:/Users/22865/Desktop/报告中心Word修复验收_20261028/开始报告中心验收.cmd`，同目录Word示例为已复核WPS保存副本，SHA `ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4`。原始UI导出另留，打开／编辑后更新整个目录；示例不是原始导出字节。WPS91页34表35图／目录第2页，Word原始88页、WPS副本转Word91页，均保存重开通过，Word普通打印未验。

最终有限 `ship`：F1/F2/F3评分resolved，45变化页新看，46页按有序文字／0.01pt几何／对象／原图流匹配旧已读页，逐页核新页脚；不是全91页重新阅读，也不是新旧同页号复用。完整旧93页fix、恢复评审事实及前期失败均保留。初报46变化/45复用已纠正；原表数据267坐标／350含表头、4表→6物理分列表，早期440误报不沿用。证据见[反馈交付](evidence/report-center-word-feedback-delivery-20261028.json)及[阶段记录](report-center-word-feedback-20261027.md)。

本机Word17P、流程11P通过；业务31P／附件14P／删文3P为此前1cfc验证，未改其算法与解析。Runtime源码三项云端failure均已核为付款／额度导致未启动，文档head另查。不将云端失败报通过。源码局部回退f729456，完整运行回退旧Word_01/source f902d8d及既定三hash；下一步用户验收本桌面版本，未授权合并／客户发布，干净Windows、全主题／全产品与Word普通打印仍未验。


## 2026-10-28 Word 语义分页修正

检查点 `checkpoint/20261028-report-center-word-binding`，base／局部源码回退 `1cfc974f71bc6eccf8d641b313e03e8ddcd3b9a5`，继续 Draft PR160 及原未合并依赖。反馈02已通过5572项完整清单前后、实际EXE健康和CHECK_COPY、同源原生页面Excel/PDF各3P；WPS固定93页复核为fix，不交付。旧reviewer未落盘的结论不追认，新reviewer只读已有93张完成正式复核，要求健康标签、税务指标单元及核查列表编号的三项绑定修正。

私有Word层完成集中修正，真实采集到原生OOXML回归先复现缺绑定，修正后Word17P／0F（包含三次实际取消）；三项Release构建通过。相同冻结诊断HTML的文字、表格、图形语义及图表数据／配置守恒，33图字节相同，两幅再次采集PNG不同，不称全图字节等价。原业务31P、附件14P、删文3P沿用1cfc阶段，本次不改计算／解析／删除边界。

Runtime pending:`checkpoint/20261028-report-center-word-binding`，独立候选 `Caishui_20261027_report_center_word_feedback_03`。02保留：manifest `825e30307c975f8d762fbc019b4d89f9fc2dde8ebb9e2a1fa385ae8dd2c1f7ff`、EXE `70b4d426decfcbccc525dd8d8633b38c83ec697fa8ba89b8e60c8caf7d614b8c`。完整运行回退仍旧Word_01及下节身份。下一步固定03运行与新页数／变化范围，协调核定有限补图后交同一reviewer评分，再准备桌面内部验收入口；尚无最终ship或用户验收，Word普通打印仍未验，不合并或客户发布。

## 2026-10-27 Word 原表合并范围复核修正

本节更新下节反馈阶段：源码检查点 `checkpoint/20261027-report-center-word-merge-notes`，base／局部源码回退0c821ed7296fc20f725e6619272bc11e0c804502，仍为[Draft PR160](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/160)，目标与未合并依赖不变。协调P2发现直写附件漏合并范围说明；现保留原合并范围、起始值／空格坐标及元数据未取得说明，不仿造物理合并。2项新增测试先3F，修正后附件14P、完整业务31P；图文采集代码未变，docer复核，未扩大局部ship。

Runtime pending:`checkpoint/20261027-report-center-word-merge-notes`，最终候选改独立 `Caishui_20261027_report_center_word_feedback_02`。01保留且不交付（0c821ed、manifest8eaf7b9d7752a49157b61020df0d2f9e2d7c5353041389eb1a5eaadeafb8e22f、EXEb1148042dbcb9c11f0eb3844fc306c18436630f3fed2cc73ff490a61ac70ced6）；其完整清单／实际EXE健康／CHECK_COPY通过，页面helper因缺测试Qt5Test DLL启动失败留档，已仅在helper旁补同工具链DLL，未修改01。完整运行回退仍旧Word_01及下节固定身份。下一步02原生Excel/PDF样例与整本有限视觉、前后校验。0c821ed三项云端failure的实际annotations均为付款／消费额度未启动，非源测试执行；新head另核。

## 2026-10-27 Word 用户反馈修复进行中

本模块本轮检查点 `checkpoint/20261027-report-center-word-feedback`，base／源码回退 `90cede0ee2655374fc55b6dec54d4abe26095102`。独立分支 `codex/report-center-word-feedback-20261027` 叠加 PR159，目标 `codex/report-center-word-20261026`，依赖159→158→157→155均不合并。修复圆环中心、六评分条图片和财务指标行；综合 HTML／Word 仅删指定两块，附件从冻结原表模型直写 Word，HTML 隐藏格式码。算法、公共 reader 和独立报告不变。详见[本轮记录](report-center-word-feedback-20261027.md)。

业务31P、Word16P、附件12P、删文3P及最小采集七信号通过；真实取消三次保留15秒门槛，原约63秒失败留档。三组同源 HTML／WPS 六图经 fresh review 仅局部 `ship`；整本分页和附件视觉待核定，不复用旧93页结论。

Runtime pending:`checkpoint/20261027-report-center-word-feedback`，新完整候选拟 `Caishui_20261027_report_center_word_feedback_01`，尚未固定清单和运行验收。旧 Word_01 回退 source f902d8d26faf234b36322cd6a3a2935a54b8e090、manifest0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3、EXEa60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b不变；两 worker／养老金503数据沿用。下一步固定源码交协调复核 Job 生命周期，完成有限整本视觉及新旧完整包前后校验，再交内部试用。Word普通打印仍未验，无合并、客户发布或旧证据清理授权。

本页维护统一源码、实际运行入口和协调地址。合并授权与来源见[Issue99](https://github.com/jmgim6276-arch/caishui-suiyue/issues/99)；此前各模块阶段保留在[整合前版本记录](current-version-pre-integration-20261023.md)，不据其历史状态选择当前源码。

## 唯一现役检查点与运行包

- 三模块整合工作区：`C:/Users/22865/Documents/CaishuiDev/worktrees/integration-three-modules-20261023`；分支`integration/three-modules-20261023`。待交付检查点`checkpoint/20261023-three-modules-evidence`，起点/整体源码回退`2030657e91e297396b04c0c3f53bd312278d2128`。是否已进入main以Issue99的远端合并回执为准；不得从源码分支名推定已交付。
- 固定来源：PR151 `f68f9d5af89f2fe0ee2e71dbf57cd8f1c37726ac`；PR152 `cc855d5bf77065f8933ffeeddff8ea55912608a6`及PR148依赖`557b82c865912b23e65a427836936c885bec2cf6`；PR153 `784d93b299376321faae870a3e24fc32a0f587af`。保留全部原提交，不squash或改写已验收历史。
- 本轮源码与旧统一Runtime已不同。尚未交付三模块整合运行包，现役完整包仍`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`；Runtime `33b6de3b8532541433c8d59cef46ad1b3ce77f72` / `checkpoint/20261018-report-center-cache-fix`。
- 旧统一包manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。5564项资料资源来源清单`124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。源码合并不改变该包身份。
- 构建配置仍Qt5.9/MinGW5.3 i686、business_engine Release -O2，无全局-ffloat-store。报告reader需要与PR148的PDF worker配套，未来整合包不能仅替换EXE；模块包身份见各自说明。

## 当前功能与验证边界

本轮整合报告导入/内容修复、进销项生成后直接打开HTML，以及注销财报自动回填、行号排除、大额/舍入、紧凑布局和直接HTML。授权仅内部源码整合，未授权客户发布、生产部署或清理。

合并前审阅补齐两处边界：注销明确单位的短表头/长表不能默认成元；读取期间撤权后重新授权的旧结果仍须拒绝。规则审阅发现的旧版本入口已在本页纠正；金额上限重复定义为非阻断维护事项，未扩大重构。实际组合验证和遗留失败见[整合验证](integration-three-modules-20261023.md)。

模块原验收结论不自动成为整合验收。云端CI实际failure，不记通过；新整合运行包、干净Windows、全部格式与原报告严格等价仍待验。

## 新 Agent 恢复入口

1. 读取本页、[模块工作流](module-development-workflow.md)及Issue99最新回执，核对远端main、整合PR与检查点。新任务以合后已核验main固定SHA为起点；尚未取得合后回执时保留2030657历史基线，不猜测新SHA。
2. 源码与运行包分别核对。报告、票据、注销独立模块包仍保留作证据/回退，不当作三模块组合包。
3. 开工/交接执行文档门禁和流程测试；完整包首次/最后运行用独立固定source/manifest/EXE校验，不改清单消除漂移。

## 直接协调与本轮队列核对

当前协调真实threadId：`01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，已由环境及read_thread核实，登记于Issue95/PR150。旧协调`01a14461-d238-7520-8213-166ec1adb15f`仅追溯。本次整合同时把已验证新地址纳入版本入口，不再标接管待登记。

任务Issue96（注销）、97（进销项）、98（报告）与99（整合）保存最新状态。共享修改先按模块工作流协调；已确认范围连续执行，不重复索批。通知用真实会话ID，GitHub评论本身不保证唤醒。

## 回退与现场

源码回退2030657时另建工作区；运行回退整个旧统一02或各模块已记录候选。原分支、工作区、旧包、失败记录和私有样本全部保留。下一步完成整合PR合入及合后核对，再按实际整合提交准备配套候选运行验证；未验证前不得更新统一包身份。

本次交付文档/凭证base与局部回退5373bf935c44b0ec4bf671ed5f97142141a2bd86，业务源码同该提交；整体回退仍2030657e。测试生成的report-oracle-output、sample-contracts.json及scenario-registry.json留在本地，不提交为产品源码。

## 报告中心模块阶段 · 2026-10-25

本节仅登记 [Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100) 的独立源码阶段，不更新上方唯一完整运行包。协调已核验 PR154 合入后的固定起点 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`；本分支 `codex/report-center-20261024`，首阶段检查点 `checkpoint/20261025-report-center-integrated-html`，目标 `main`，整体源码回退同起点。当前审查修复阶段见下节。

六个跳转入口替换为统一导入／手工股权和单文件六章 HTML；缺资料按章标注，跨期间确认，各章列企业／期间。Qt5.9/MinGW5.3 business_engine 构建通过；生产引擎回归14P、独立进程固定随机整文对照14P、两种原生构建各7P、商品汇总8P；本机 PowerShell7 九项静态检查与工作流11项通过。证据、首轮失败和视觉四图额度见[本阶段记录](report-center-integrated-html-20261025.md)。

Runtime 仍为旧统一02的 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，manifest／EXE及完整入口沿用上方固定值；未替换旧包、未新建完整组合包、未合并／发布。新源码 PDF 测试使用报告模块配套 worker；未来整合包须带配套 worker，不能仅换 EXE。历史组合67P/14F/4skip及main云端两项失败保留，不能由本轮定向成功覆盖。

下一步核对本检查点远端 tag 和 Draft PR head、实际 CI，再交协调方按用户授权准备配套完整包和用户试用；干净 Windows、全部主题／XLS模板／扫描 PDF、PPTX 与全产品回归不属于本轮已验范围。协调thread `01a157d5-3dae-77d0-a7fa-9a2c58db1c86`；本模块thread `01a157d6-93df-7132-a8fa-1f20d20dda6f`。

## 报告中心审查修复阶段 · 2026-10-25

[Draft PR155](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/155) 保持未合并。修复base/局部回退 `afba7c875c7a38056ea97fa84a87fdbcbac2c758`，新检查点 `checkpoint/20261025-report-center-review-fixes`；首head及四图/首败记录保留。私有层纠正注销身份不应依赖财税Review、初始不可读资料不应阻止有效章节；生成中或发布前快照变化仍整份作废。原七源、公共接口、金额算法、页面布局未改。

生产与两新进程冻结全文回归各28P/0F（各含init/cleanup2项及26个函数/数据行）；壳／业务原生各7P/0F，最新六章HTML离线功能复测0脚本／资源错误、0新图。六行首红2P/6F→8P/0F、额外选表红灯及新边界日志见[审查修复记录](report-center-integrated-html-20261025.md#审查修复--2026-10-25)。旧四图只证明afba阶段布局；注销期间/初始失败章文案显示改变，本轮无追加视觉捕获。

Runtime仍旧02及上方固定三hash，无新完整包。首head三项云端检查因GitHub账号付款/消费额度未启动而failure，不算源码测试执行；修复head的实际CI在PR/Issue回填。下一步核对新标签与PR head后交协调方复核P1/P2，按具体授权再准备配套worker完整包。回退afba仅用于定位/比较，已知P1/P2不可当作修复完成版。


## 报告中心二阶段 · 2026-10-26

用户已通过一阶段独立包验收，并批准二阶段方案实施。本模块新分支 `codex/report-center-phase2-20261026`，base/源码回退 `b5885bc3a0640c3617dcf6807c2c1fc39706f34a`；检查点 `checkpoint/20261026-report-center-phase2`。按协调路由新建叠加 Draft PR，目标 `codex/report-center-20261024`、依赖 PR155，保留一阶段head，不据此声称main已合入。阶段说明见[二阶段记录](report-center-phase2-20261026.md)。

封面和二级可续页目录后，八章顺序为经营优势与亮点、税务健康度得分、财务、税务、进销项、企业科目建议、股权结构、上传数据附件。原总结/评分整块移动、其余分析内容保留；商品周转退出综合报告。原引擎标记默认关闭，Excel显示元数据可选，旧消费者协议保持。源码验证生产29P、独立oracle29P、六主题30份默认/标记全文对照、simple5份旧二进制对照、原生各7P、附件8P；详细边界/首败见阶段记录。

本次Runtime `pending:checkpoint/20261026-report-center-phase2`；候选目录 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_01`。固定身份与运行前后回执发布在 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026` 并回填Issue100/PR，以回执判断候选是否已验证。提交时不预填未知manifest/EXE，不变更上方统一02身份。

资源与完整运行回退为一阶段已验收包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261025_report_center_acceptance_01/开始报告中心验收.cmd`，source b5885bc3a0640c3617dcf6807c2c1fc39706f34a，manifest e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8，EXE fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11，PDF worker 369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。保留原资源基线和Qt5.9/MinGW5.3 business_engine -O2配置；新包须配新Excel worker，不只换EXE。

下一步核对远端检查点、叠加PR head/实际CI及独立候选固定身份回执，交用户二阶段验收。未授权合并/客户发布/清理；Word转换、干净Windows、全部模板和全产品回归仍未验。协调与模块thread沿用上节真实地址。

### 二阶段审查修复及候选03

当前模块检查点 `checkpoint/20261026-report-center-phase2-review-fixes`，base/局部回退 `787c7002066177f92e083d5f48e202e279be2c97`，仍为[Draft PR157](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/157)，目标/PR155依赖不变。修正附件空字符串公式缓存与午夜纯时间显示，两真实样例2F→附件10P；生产/独立oracle各29P、Rust3P复测通过。默认worker消费者不变；原图/ship只绑定787c700，本轮0新图，新边界视觉未验。

Runtime `pending:checkpoint/20261026-report-center-phase2-review-fixes`，候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03`，最终外部回执目录 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026/candidate03`。01/02未交付且保留，不当作修复版。协调核定资源底座为已验养老金完整包 `Caishui_20261026_pension_wage_01`，manifest3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44；程序source/新EXE与dataSourceCommit503f25f7db1cec531a21635e8a652fc7c699325b/PR156分别记录。两数据hash及完整边界见[二阶段记录](report-center-phase2-20261026.md#审查修复与数据组合)。不合PR156源码，不更新统一02。

下一步核对修复tag/PR head、协调复核与新03运行前后固定凭证，再交用户验收；首head云端三failure为额度未启动，新head实际CI另核对。完整运行回退仍一阶段验收包；787c700只用于定位比较，含已知P2不得作为修复完成版。

### 二阶段独立测试包交付回执

本节取代上节pending状态。文档交付检查点 `checkpoint/20261026-report-center-phase2-delivery`，base `a9efceeb6354f0b46ce3138bbe76157959e393b6`；本提交只登记验证，不重建程序。Runtime verified业务源码仍a9ef / `checkpoint/20261026-report-center-phase2-review-fixes`，不能把文档head称作重新构建的EXE。PR157仍Draft未合并。

独立候选03入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_03/开始报告中心验收.cmd`；桌面 `C:/Users/22865/Desktop/报告中心二阶段验收_20261026/开始测试.cmd`，同目录有实际生成的匿名HTML预览和测试资料。manifest `3ce94092ec6a5d164eb3a90f901a843fd6d1195e87a6934a758b68724bc966ff`；EXE `01170d8264bd70daed1ffd0dd6cc6f3bfee8ba2e97098d94ea41ead16cf73171`；Excel worker `5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b`，PDF worker保持369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d。养老金数据503/PR156、父包380037与两数据hash沿用上节显式组合，非源码合并。

新包与养老金父包前后5572项固定清单通过，一阶段旧包5571项前后通过；实际03 CHECK_COPY脚本exit0，绑定当前目录/固定manifest，脚本hash和输出在包外。实际EXE健康exit0；同源原生helper八章3P、PDF3P，养老金只读helper3P/74请求（河北6678），实际新HTML1280宽功能检查0脚本错误/0截图。首UI helper缺测试专用Qt5Test DLL未启动，仅在测试build目录补齐后复测；生产包未改。凭证见[交付证据](evidence/report-center-phase2-delivery-20261026.json)及外部candidate03/delivery.json。

协调已关闭a9ef两项P2，无新增阻断。a9ef三项云端failure仍由annotations确认付款/消费额度导致未启动；本次文档head状态在PR/Issue另核对。下一步用户二阶段试用与反馈；用户尚未验收本成品，未授权合并/客户发布。统一02不变，01/02失败或未交付候选原样保留。回退源码a9ef（文档回退）或完整一阶段包；干净Windows/全部模板/Word/全产品组合仍未验。

## 二阶段已验收与 Word 实施前分析

用户于本轮明确“当前验收已过”，二阶段03用户验收通过；[验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6415052948)绑定上节03及固定身份，不推断用户逐项测试覆盖。上节“尚未验收／下一步试用”为当时交付状态，现由本节更新；验收不构成合并或客户发布授权。

新任务仅准备[Word版实施分析报告](report-center-word-plan-20261026.md)，整案批准前不开发。用户已确认正文／标题／表格可编辑、图表图片、Microsoft Word与WPS均兼容。目录字段与更新、宽表、中文字体、渲染依赖、同快照内容对照和双软件验证均列入方案；本轮没有DOCX小样、Word／WPS运行测试或新产品截图，不能把HTML历史页数当Word页码。

文档分支 `codex/report-center-word-plan-20261026`，base/源码回退 `b3b1057fbfa9b3d65e9878743f5730fda187e14b`，检查点 `checkpoint/20261026-report-center-word-plan`。按协调核定，独立文档Draft PR目标 `codex/report-center-phase2-20261026`，依赖PR157→PR155，均不合并。本次只改方案与验收记录，Runtime unchanged仍 `a9efceeb6354f0b46ce3138bbe76157959e393b6` / `checkpoint/20261026-report-center-phase2-review-fixes`，03 manifest、EXE、Excel／PDF worker及养老金503数据身份全部沿用上节，未运行或替换程序包。

用户审阅入口 `C:/Users/22865/Desktop/报告中心Word实施分析_20261026/实施分析报告.html`；证据见[方案索引](evidence/report-center-word-plan-20261026.json)。这是HTML形式的开发前分析报告，不是产品Word样例。当时下一步为等待整案批准；后续实施由下节更新。当前统一02入口和已验03整包均保留。

## Word 推荐路线实施 · 2026-10-27

用户已明确批准整案并要求按推荐路线修改。分支 `codex/report-center-word-20261026`，base／源码回退 c0edc67ae4fd3cf7507d280e7bc06fd6f518fa2b，检查点 `checkpoint/20261027-report-center-word-export`；新叠加 Draft 目标 `codex/report-center-word-plan-20261026`，依赖PR158→157→155。范围和实测见[Word记录](report-center-word-20261027.md)。

原生DOCX、同冻结HTML采集、可编辑正文／表格、多级编号／二级目录、嵌入图片和格式UI已实现。业务30P、Word包与取消12P、业务UI9P、页面完整导出3P；同快照513段／284标题／34源表→36表／875格／29PNG对账通过。真实Word/WPS编辑、编号、TOC、保存互通已测。Word打印因本机未经授权仍阻塞，不能写双软件整体PASS。UI两尺寸＋WPS小样三页限定ship；样式修复后小样、完整84页视觉批次另列，不借图；全本初查发现转换编号与分页问题，修正及复核完成前不宣称全本通过。

Runtime pending:`checkpoint/20261027-report-center-word-export`；独立候选拟 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`，未建立固定清单前不填未知hash。运行完整回退仍03及上节3ce940/01170身份，Excel/PDF worker与养老金503数据不变；统一02和旧候选保留。下一步完成有限排版修复、逐页核对、独立包前后固定校验，再交内部试用；Word许可由用户处理后补打印核对。未授权合并／客户发布／清理。

### Word 有限修复与待交付状态

当前检查点 `checkpoint/20261027-report-center-word-layout`，base／局部源码回退3d29b9ebd304fc253d95b87dfc4d59b77586660f；仍为Draft PR159、目标Word方案分支，依赖158→157→155。补齐外层参数、每章状态／notice和免责声明，集中修正装饰编号、业务LI绑定及短标记分页；财税算法／reader／HTML默认未变。原HTML同级标题按协调明确ACK保留。完整源文本映射、源DOM数字清点、875格和29原PNG守恒及三case通过；最新Word封装13P，实际Word NoPdf88页、WPS PDF93页、均8章36表29图TOC2保存重开。首84页fix、第二93页fix均保留；最后35页有限补图已生成，视觉结论待回填，未预称全本通过。详见[实施记录](report-center-word-20261027.md)和[修复证据](evidence/report-center-word-layout-20261027.json)。

Runtime `pending:checkpoint/20261027-report-center-word-layout`，拟独立包word_01与包外证据位置沿用上一节；最新Release EXE SHA256 a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b，尚不视作已验证完整包。基线03固定清单5572项before已通过，接下来核对35页结论、固定提交及协调两P2，再建完整包，做前后固定身份与真实包内两种输入核验。完整运行回退仍已验二阶段03，保持3ce940/01170及两worker／养老金503身份；不会用已知有F1问题的3d29冒充修复完成运行包。

Word普通打印仍因本机环境阻塞，NoPdf不代打印通过。3d29三项云端failure经实际annotations确认均为付款／消费额度导致未启动；新head实际CI另核对。下一步固定修复提交并请求协调闭环，然后独立内部试用；Word许可就绪后补打印，干净Windows／所有主题及全产品组合仍未验。无合并、客户发布、旧包清理授权。

### Word 独立内部试用交付回执

本节取代上节pending状态。文档检查点`checkpoint/20261027-report-center-word-delivery`，base／文档回退f902d8d26faf234b36322cd6a3a2935a54b8e090；文档提交不重建程序，Runtime verified固定为f902／`checkpoint/20261027-report-center-word-layout`。PR159仍Draft，目标`codex/report-center-word-plan-20261026`，依赖158→157→155均未合并。协调两项内容P2已闭环，并通过最后35页有限ship及完整候选复核，允许内部试用；用户Word成品尚未验收。

完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261027_report_center_word_01`；manifest `0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3`，EXE `a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b`。Qt5.9／MinGW5.3 business_engine Release -O2、无-ffloat-store；资源底座为已验03的3ce940，程序和dataSourceCommit503分别记录，不合并PR156源码。Excel worker5dcf15103b54ca1c0f74bea090e33ea928bc650006c3956ab708da25af7e9f3b、PDF worker369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d及养老金两数据hash继承上节03。Edge为本机外部依赖（已测156、最低120），不随包分发、不自动安装。

新候选和原03的before／after各5572项通过，真实CHECK_COPY exit0，实际EXE health exit0。同源码原生页面helper使用精确包runtime／匿名资料，xlsx、pdf各3P／0F，分别36／38表，均8章29图；helper不冒称实际EXE UI自动化。最新参考Word NoPdf88页、WPS PDF93页均TOC物理2，保存重开通过；最后35新页逐张读完并有限ship，58等价复用旧已读页，源图／HTML同级层级继承限制不变，Word打印仍未验。证据见[Word交付索引](evidence/report-center-word-delivery-20261027.json)和包外`C:/Users/22865/Documents/paseo/artifacts/report-center-word-20261027/candidate01/delivery.json`。

桌面`C:/Users/22865/Desktop/报告中心Word验收_20261027/开始测试.cmd`，同目录有实际匿名Excel生成的Word样例和9个资料文件；12文件拷贝均核hash。没有客户发布或合并授权。完整运行回退仍已验二阶段03：a9ef、3ce940、01170及原worker／503组合；统一02和所有旧包保留。下一步用户试用Word并反馈，许可就绪后补Word普通打印；干净Windows／所有主题和全产品组合未验。f902三项实际CI failure均账单／消费额度未启动，最终文档head状态在PR/Issue回填，不能当作源测试已执行。
# 2026-11-02 Word 全竖版内部验收收口

用户现已回复“好的，验收通过”。验收登记检查点 `checkpoint/20261102-report-word-portrait-accepted`，base/文档回退 `73a39b96cda1ed78452b7455ec54a04a14434d8a`，Runtime unchanged `a85c157685cb8303b810cbc50bbc651ee923af57`。已验收包及manifest身份沿用下述交付记录，不重编、不改包。下一步接收新阶段需求；既有未验证范围保留，PR167仍Draft，验收不代表合并、发布或清理授权。

本阶段文档检查点 `checkpoint/20261102-report-word-portrait-delivery`，base/文档回退 `a85c157685cb8303b810cbc50bbc651ee923af57`；Runtime verified 同一 a85，运行检查点 `checkpoint/20261102-report-word-portrait-fix`。文档提交不重建程序。PR167 Draft，叠PR166/162，未合并。完整证据及明确边界见[全竖版实施](report-word-portrait-20261102.md)。新独立包 Caishui_20261102_report_word_portrait_01 前后5581文件及桌面启动核验通过；旧04及入口保留。下一步用户验收，Word打印/干净Windows仍未验。无发布/合并/清理授权。
