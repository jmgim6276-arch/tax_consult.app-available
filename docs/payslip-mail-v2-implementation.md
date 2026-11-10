# 工资条邮件 v2 装配记录

[本机保护后台与用户配置入口](payslip-v2-local-18087.md)已就绪：actual客户登录/本地预览及未配置禁止发送通过；用户需本人填新码，真实provider尚未连接或投递。以下阶段按各自原源保留。

当前1110独立候选及五帧计划历史见[候选02记录](payslip-v2-candidate02-20261110.md)。产品source f186，manifest a9644e27…/5793，运行前后及协调独立实核通过；旧1109与下列阶段为历史证据。[五帧复判](payslip-v2-visual-verdict-20261110.md)现已完成，工资累计18，原三项resolved，仅限修复清单；[实际账户与本地模拟SMTP联调](payslip-v2-http-1110.md)已通过，真实服务商未验。

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。用户批准的设计为[设计PR185](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/185)，DOCX SHA256为`293e5218f6e6878ee53af2a527e62dac3daf934771be7c0f7486cbe5583cf94e`。此记录描述内部候选，不代表完整产品已验收、已合并或已具备真实SMTP配置。

## 来源和边界

- 现代服务基线`4cb7a6eaf9c5c6a42168a887d8c6e6a121e0403b`（PR192，依赖PR188）。
- 私有页面/邮件编辑/worker来源`5c81fe06ffac4cfaffae01f3f4465c600cd3ea89`（PR191，依赖PR187）。只复制工资条白名单和独立输出完成提示工具，没有迁入旧票据、OFD或账户实现。
- 共享修改只含AnalysisWorkspace工资条tab/授权与service注入、MainWindow可选service参数、AccountSessionFlow局部service生命周期、qmake登记。传统电票占位移除，票据批量/进销项顺序及其他报告逻辑保持。
- 没有引入PR190保留输入候选，也没有修改WorkAuthorization、AccountClient或transport。当前仍按实际授权Revision失效，普通账号Check也会使本地工资表与旧确认失效；此行为是候选的已知限制，不能称为正常续期保留输入已完成。

## 本地与发送的分界

源工资总表留在本机。worker读取显示值，按所选员工/附件列生成只含本人的独立XLSX；不重算工资和税额。显示列与附件列分别选择，模板错误不阻止有效附件的本地导出。

邮件设置包含公司、工资月份、由使用者填写的发件显示名称、标题/正文的独立恢复与变量入口。模板和每人替换后的成文分别校验50/500个Unicode字符，正文统一LF；未知变量、标题换行、错误收件地址、显示名称和成文超限均在发送前阻断。最终确认从已冻结的worker结果显示逐人收件人、成文、文件名和附件字段。

普通AccountTransport继续只处理账户/资料协议。工资条由独立PayslipMailTransport通过普通已验证会话的受控工厂处理；客服会话不授予发送能力。只有用户确认的逐人附件和成文进入工资条接口，不上传工资总表或未选员工。SMTP凭据不进入客户端或公开源码。

Service在已验证登录的原origin/客户端作用域中创建，早于MainWindow、晚于外层AccountClient；析构顺序反向。私有状态根是既有账户目录下的`payroll-mail`，内部仍按origin和真实owner隔离；当前用户DPAPI记录仅含任务/操作标识、摘要、来源行和期限，不保存工资正文、收件人、附件或SMTP秘密。

## 任务交互

- 恢复只查原任务；自动查询最多20次/120秒，错误或预算到达后手动继续。暂停只停止后续查询，不等于撤回后台任务。
- 隐藏页面停止本地worker并关闭旧本地对话框，暂停后续轮询。在途查询可完成，但不能再启动自动轮询；已经明确提交的后台任务不因隐藏页面被自动取消。
- 取消经确认后传递expectedRevision，只停止尚未开始的项。已提交邮箱服务不表示员工已经收到或阅读。
- 仅选择后台明确failed/retryAllowed的项目重试，使用原批冻结详情再次确认；unknown不能选择重试，不能按普通完成清除。
- 重启后缺原稿只能查询。核对原工资表模式允许重新导入、恢复原参数并逐人预览，始终禁用新submit；原稿确认只调用bind-draft。Service重建规范摘要并逐个解码核对实际附件字节/SHA，再查询原批，匹配成功才恢复内存。绑定成功仍需单独确认重试。
- 同输入附件在固定内置Python/依赖下已验证跨进程字节一致；不同旧依赖无法重建的附件保持拒绝绑定，不改旧摘要或换key重发。

## 本次实际验证

Qt5.9/MinGW5.3 Release，未改变浮点参数：普通shell及business/account两种构建均退出0。本机证据在`paseo/artifacts/payslip-modern-assembly-20261109`，全部使用匿名数据。

| 验证 | 实际结果和范围 |
| --- | --- |
| 私有页面 | 31P/0F/0skip；包括隐藏worker停止、隐藏后不自动查询、迟到发件设置不弹窗 |
| 页面→真实Service→匿名HTTP mock | 6P/0F；实际XLSX、重启绑定/独立失败重试/unknown/取消、隐藏、真实AccountClient.Check与Logout期间的迟到query |
| 完整MainWindow装配 | 4P/0F；旧可选调用无service不可发、三tab真实页面、service实际注入、在途query关闭窗口后状态/附件归零且不取消或重发原批 |
| Service/传输模型 | 18P与11P，分别执行；模拟服务均停止 |
| 普通v2消费者 | 隔离02fd后台，89P/0F、外层白名单通过、2份资料下载、无财务marker/新图、服务停止 |
| 边界反例 | 6P；唯一新增status路径须GET/空body/空query，非GET、正文、query及其他工资条路径仍拒绝 |
| worker | 开发Python13P；真实内置Python3.8/i68613P |
| 旧功能 | 进销项workspace断言通过；匿名财报Calamine→财务/税务→原生HTML/PPTX冒烟通过，不代表全报告严格等价 |
| 文档/流程门禁 | 链接门禁及development_workflow 11P |

旧89功能先通过但外层白名单因新增status路径失败，原失败记录保留。协调后只扩精确只读路径并加反例，完整外层复跑通过；实际3次status均为GET、0字节正文、无query，未放宽其他工资条写入路径。完整窗口测试首轮继承qmake工程时图标路径错误，修测试工程绝对路径后通过，未修改产品图标。编译中历史财税代码warning保留，不用本轮成功掩盖旧警告。

## 尚未取得的结论

本轮组合HTTP使用匿名mock；不是实际Django071重跑或真实SMTP证明。071的历史三个Qt进程仍绑定b5服务阶段，不能改称本候选结果。真实邮箱配置、后台factory/生产开关、受控收件箱和真实投递尚待独立完成，默认无配置/无授权时canSend=false。

PR188追加Spec、PR190及PR191的独立Spec任务遭自动安全审核拒绝，未取得结论；已停止，不重试或换执行者。Standards和作者测试不代替这些缺口。dca装配独立Standards静读无新确定项；d48精确云端Source checks42632861027 failure，job129213323633无steps/logs，dca42631113926同样failure；e55的42638503322也failure。均未取得原因，不能称通过；本修复阶段云端另核。

已建下述独立完整候选；原生100%/150%视觉及用户验收仍未完成，不覆盖当前5570项统一包。下一步固定视觉helper计划，实际Django待后台新固定head；后台SMTP仍由独立owner推进。

## 0.4.3.1109独立包的固定身份

产品源码 `d48f8ea5b56a6fbeab68f22598da034de82bcc2f` / `checkpoint/20261109-payslip-candidate-version`。完整business_engine/account_client/account_local_rehearsal按Qt5.9、MinGW5.3/i686、Release-O2重编，未临时覆盖版本或使用float-store。实际PE版本、生成头、单一product-version.pri均1109；endpoint明确为本机18087，后台未随包启动。

| 身份 | SHA256 |
| --- | --- |
| 候选manifest（5793项） | acbc7e3d4a7b2a6699f80ba6272d8b19b7cbd37b704013f59cdd6d724f7f1d0b |
| 主EXE | 4646f09f98a39fb89b07872b5a72251db7a8a97d7907a58f3564f9812d3cf926 |
| 原生根启动器 | 9f540c24bc8e9e9aec82d98aa61e4979ebb7091b5d9207eb50b459c19aea41c2 |
| 基包manifest（5570项） | 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9 |
| 工资条deps父manifest（仅取221项） | 7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d |
| 精确历史recipe源码 | 7ae20a868ed0292854cb61800eb2eb5f7f25f101494658a9416b0a4b5f046711 |

目录 `Caishui_20261109_payslip_v2_candidate_01`；根原生“财税专家.exe”启动。旧统一包与桌面入口保留。基包5567项保留原字节、3项替换，新增只有工资条依赖221与匿名工资表/recipe2项。创建目标前固定独立expected清单，复制后及封单前核全部项，不从目标现值重算预期。[精确历史recipe归档](../packaging/payslip-v2-candidate-1109.recipe.txt)使用固定本机位置，不是通用脚本入口；[守卫反例](../tests/payslip-candidate-recipe-test.py)提取执行原inside/check纯函数，6P覆盖归档SHA、合法文件、同长内容漂移、缺件/错误长度/非法摘要、大小写重复、越界路径，不验证prepare/stage完整分支、PE或运行结果。

实际pre/post同一固定身份均5793P，协调独立5793P；末次未声明文件0，原父5570与selected deps221再核不变。最小PATH只含Windows，真实根health0、主程序health0、错版本返回21；包内Python3.8/i686重跑worker13P，自带两人员工表生成两个独立附件，各只含本人、无另一员工/公式/邮箱列。worker命令使用与构建hash相同的固定源码，未从EXE抽取资源；不是生产登录、真实Django或发信。account_client入口不支持verify-install，未运行或声称该检查通过。

失败记录保留：构建与launcher成功后，记录脚本误查Makefile中不存在的生成头内容；独立finalizer改核实际生成头/PE/source hash通过，未改产品。首recipe在目标创建前以默认GBK读UTF8中文路径失败，原plan/expected保留；v2显式UTF8，在新证据目录重新准备/复制/封单，没有回填旧失败。e55文档新增中文被PowerShell管道变成ASCII问号，经独立Standards报告P2；本修复从可信d48文档恢复、以UTF8文件脚本重新写入并核真实字节，产品app、候选包及recipe未受影响，独立P2续审另核。外部凭证均在paseo/artifacts/payslip-modern-assembly-20261109。

本包仅内部候选：后台未启动，无真实SMTP、生产授权、实际账号登录、100%/150%视觉或干净Windows结论。严格Check清空、CI failure与Spec未取得的限制保留；文件和健康检查不替代这些验收，无新增流程规则。
