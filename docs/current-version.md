# 当前版本与下次续做

## 2026-11-09 工资条原稿核对页面续点

同一私有分支/Issue126 / [Draft PR191](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/191)，base/源码回退 `7ff575d3754033a3009d0cd4d104f214a8d609cf`，检查点 `checkpoint/20261109-payslip-original-ui`。协调明确允许在191私有范围补原稿核对，不修改MainWindow/analysisworkspace或带入190；私有服务bind-draft依赖独立[PR192](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/192) / `4cb7a6eaf9c5c6a42168a887d8c6e6a121e0403b`（6d基线，服务18P，Standards静读通过；Spec限制保留，CI42611397017 failure原因待查）。

恢复后可点击核对原工资表，进入仅核原任务的编辑模式：重新导入、还原原批公司/月/模板/员工选择/附件列并逐人预览，原显示名称从原任务快照回填。核对并绑定原稿的确认页沿用所有冻结逐人详情，确认后仅调用bind-draft；新submit始终禁用。绑定成功再次锁定输入，选择明确failed/retryAllowed项仍有独立retry确认；unknown保持不可选。绑定返回替代id/key或不完整结果拒绝；缺原稿、匹配失败、迟到回复或权限变化保持原任务/清空本地私有内容，不认领新批。核对时暂停本地自动查询，避免worker与任务查询并行；导入文件夹对话框也冻结授权快照。

Qt5.9/MinGW5.3 Release实际28P/0F/0skip（原24+4），含身份不一致绑定拒绝、迟到绑定失效、真正Panel从原文件导入/预览/冻结确认/bind再独立retry且submit=0（即使canSend=false仍能只核对）、导入对话框授权变化不载入。证据外部 `paseo/artifacts/payslip-task-ui-20261109/panel-b65ca06569`；detector[]、diff-check通过。最初f5be34d10c三项失败确认空JSON的非const[]读取会插null，误判已有原稿，已改value读取与按messages实际内容判定；原失败保留。只读兼容代码没有放宽实际附件hash。

先实测未改的386 worker输出确定性：真实内置Python3.8/i686，两个独立进程间隔2.2秒，同输入两位员工附件SHA/ZIP条目顺序与日期/CRC/文档属性hash均一致；记录Python/xlsxwriter/openpyxl版本及source/fixture hash，worker相对386无差异。证据 `determinism-8c403ac4f3`。前helper遗漏产品依赖路径、Git文本CRLF比较假设错误的失败原证据保留；修验证helper后通过，未修改worker或历史digest。只保证该固定worker/依赖/输入可重建，不承诺其他依赖版本产生同字节；无法重建的历史附件保持只查询，不能重算原hash或改key重发。

本续点新独立Standards审查/CI待固定点。Spec审核路径按协调停止，不重试或换执行者；191/190/188未取得结论不倒填。尚未将本Panel与现代Service实际装配/HTTP联调，原生布局/高DPI视觉和新完整包仍待验；测试stub不当作真实后台/SMTP证明。Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，唯一5570项完整包及manifest/EXE仍下条，新截图/包/SMTP/部署0。无新增流程规则。下一步固定本续点/静审与依赖路由，准备最小现代装配白名单及同一固定包的视觉计划。

## 2026-11-09 工资条任务明确拒绝修正

续点 `checkpoint/20261109-payslip-task-refusal`，base/源码回退 `7a3304d249a18336827664ccc745cee557f39419`，同一Issue126 / [Draft PR191](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/191)。Standards静读发现P2：提交在创建任务前已明确拒绝时，页面仍保留临时key、无法结束或重新编辑。本次仅在submit响应三个标志均为显式bool且definitiveFailure=true/queryRequired=false/recoveryRequired=false时释放本次本地占位，工资表和邮件输入保持供修正；缺任一标志或未知结果仍保留任务，不按错误文案猜测能否重发。两处状态中文映射统一，uploaded在工资表和任务明细均显示附件已上传。

Qt5.9/MinGW5.3 Release实际24P/0F/0skip，新增明确拒绝三个标志的完整/逐一缺失场景；证据外部 `paseo/artifacts/payslip-task-ui-20261109/panel-cb7997049c`。文档门禁及diff-check通过。7a的Source checks42606339898 failure，原因尚未取得；新续点CI另核，未宣称通过。新UI-only Spec静态任务也在remote compact被自动安全审核拒绝，未取得结论，已停止该路径、不重试不换执行者；原文存外部review-limitation.json，前依赖188/190缺口继续保留。Standards修正续审待固定点。

Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，唯一5570项完整包/manifest/EXE身份仍下条；新包/截图/真实SMTP/部署均0。下一步固定本修正与Standards续审，再按协调允许的独立6d服务分支实现原稿纯绑定核对，随后私有Panel补入口；没有取得审查结论的阶段不冒称两轴闭环，现代共享装配仍另核。

## 2026-11-09 工资条私有任务页面阶段（整体目标继续）

独立分支 `codex/payslip-task-ui-20261109`，base/源码回退 `386ef1e9cf03721f5f5e0b8eb8524c59deabf56f`，检查点 `checkpoint/20261109-payslip-task-ui`，Draft叠 `codex/payslip-mail-v2-20261109` / PR187，关联同一[Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。协调允许仅Panel/私有Service必要兼容/worker冻结字段/tests/docs，本阶段实际只改Panel、新私有任务视图与构建登记/tests/docs；没有带入PR190会话观察候选，没有修改AccountClient、WorkAuthorization、MainWindow或analysisworkspace。严格沿用实际Revision变化即清空输入与私有任务视图。

新增PayslipTaskView承接恢复查询、完整批次计数/逐项结果、最多20次且120秒的自动查询预算、手动继续查询、停止本地查询、显式确认取消、选择明确失败项重试、显式结束已核对终态记录。停止查询不发cancel；恢复只发recover/query，不提交或重发。取消携带confirmed/expectedRevision；重试携带所选来源行、confirmed/expectedRevision，使用原批冻结的收件人/成文/附件名与字段详情确认；unknown不能选择重试，也不能作为普通完成清除。所有终态须显式结束，无unknown且无待核对操作才允许关闭；计数来自服务完整结果，不从当前工资表可见行累加。网络查询失败即暂停自动查询，保留原标识手动核对；提交未知先查询原任务。

Qt5.9/MinGW5.3 Release编译及私有页面测试实际23P/0F/0skip，含原14项与9项任务场景：无需工资表恢复60项、查询预算/手动继续、暂停不取消、仅失败项冻结详情重试、unknown保留、确认取消revision、确认期间撤权/迟到查询、网络错误暂停、权限变化后立即手动查询不能认领旧内容。首次22P后补最后一项并重跑23P。证据外部 `paseo/artifacts/payslip-task-ui-20261109/panel-dc0bc08a95`；机械detector输出[]。未改worker，13P仍属386历史证据，不冒称本次重跑。

未验与待办：独立两轴新阶段审查、原生新布局视觉验收、现代Service实际UI联调/装配与新完整包。重启恢复没有原冻结草稿时禁止重试；原稿重新导入及纯核对绑定入口仍待下一阶段，不能视为已完成。PR188/190未取得的独立Spec结论保持原限制，不由本UI阶段倒填。SMTP/安全配置由后台独立续做，无真实凭据、连接/认证/发信、部署或新增截图；工资条历史6图/票据36图预算不重置。无新增流程规范。

本树继承旧独立工资条UI，仅用02历史包作为测试runtime；当前协调唯一完整包仍 `Caishui_20261106_window_assets_01` / 5570项，Runtime unchanged:f2f1714850ebefc38d116ca4663088e8a36e5c38，manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9、EXEb47c6ec6c45d5d276e06fb1bd8bae1a92383ff81c63d7a485680de2070cc573b。该包未修改，尚无新产品交付。下一步固定本UI检查点/PR并独立复核，再补原稿核对恢复能力及协调最小现代装配；不复制整套旧workspace。

## 2026-11-09 工资条邮件 v2 合同边界对齐阶段

关联 [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126) / [PR187](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/187)。本续点 `checkpoint/20261109-payslip-mail-boundaries`，base/源码回退 `12841cd3a3d0490f047b46e148895f560455a790`。保持同一私有编辑/worker范围：最终完整附件名同时满足160字符/240 UTF8字节，长公司/姓名均保留部分并保留唯一来源行后缀；预览、导出及发信草稿用同一文件名。文件名控制字符替换，模板/成文控制字符校验与合同一致，正文换行统一LF；邮件点原子及域名标签边界提前校验。错误邮件仍不阻止本地附件导出。

Qt5.9/MinGW5.3 Release构建通过，私有panel/编辑逻辑14P/0F；worker13P/0F，真实嵌入Python3.8/i686同样13P。新增长中文文件名、同名行唯一后缀、三种用途文件名一致、控制字符及替换值测试。外部证据 `paseo/artifacts/payslip-mail-v2-20261109/boundary-qt.txt`、`boundary2-worker.stderr.txt`、`boundary2-python32.stderr.txt`；一次PowerShell传递嵌套引号的测试启动语法错误改为独立脚本重跑，原错误未算通过。无新产品截图、SMTP操作或新完整包。

Runtime unchanged: `131d333f4cb1ca747dc6ec71d7508192326e34ed`（旧独立工资条本地包02历史产品）；本私有树未覆盖协调的唯一现代窗口包。下一步将本续点与现代账户服务适配共同核验，完整交付仍待后台联调、UI装配、独立包和受控真实测试。现代接入独立 PR188 / cd2c37d，二者没有通过复制旧workspace整合。

## 2026-11-09 工资条v2客户端复核修正（整体目标继续）

Issue126 / Draft PR187，拟checkpoint/20261109-payslip-mail-confirmation，base/rollback2a5e9fe761cd6edefdaf152c2ce1287874838d06。2a5两轴Standards无硬违规，仅P3单行规则不宜绑定文案；Spec发现P2最终确认缺逐人冻结详情。现从已冻结worker messages/previews生成每人来源行、姓名、收件人、成文标题/正文、附件文件名/字段值与排除原因，确认框提供可滚动详情入口，不重读原始工资表；确认后仍复核快照。单行规则改为显式bool，不受本地化文案改变影响。

Qtbuild0/13P含init/cleanup无skip，实际确认详情断言含两位收件人、成文、附件与00007/1,234.50，原ABA/Job不退化；worker11P和32bit11P。中间测试tuple替换误加参数导致1项测试错误，已修复并保留诊断；初次push TLS失败后重试成功，首次PR connector失败先查未创建再重试得PR187。新增精确续审待本检查点固定，不将作者测试当独立关闭。新图0，未交付新包，产品runtime仍131/02。下一步定向续审后继续已验v2账号及后台真实接入，整体goal active；未认证发信或部署。


## 2026-11-09 工资条邮件设置v2客户端阶段（整体目标实施中）

用户目标明确“实施代码……版本二……就按这个改”，设计293e5218已获准实施。Issue126；独立树codex/payslip-mail-v2-20261109，base/rollback a86d536c28852f6fe49b135b3e5aafe9e1f9fc64，拟checkpoint/20261109-payslip-mail-client，PR叠设计PR185。当前仅认领私有panel/worker/editor/tests与payslip.pri；新增PayslipMailEditor承接参考布局、中文说明、默认保密模板、分别恢复、三变量插入、模板实时Unicode计数、用户填写显示名、窄宽自适应及六行正文/可调区域。

worker按preview/export/send分离：export不依赖邮件字段，preview带mailErrors仍可核附件，send校验所有选中行成文。模板与成文50/500；三括号单遍替换，不递归解析员工姓名；未知/残缺变量、显示名/替换后标题CRLF均阻断。预览展示实际发件地址/显示名称/成文计数；批次确认列排除原因，冻结显示名和服务配置revision，内容摘要参与稳定key。服务接收不称已送达。显示名换表清空；恢复默认仅修改目标字段并默认保留原稿。

本阶段Qt5.9/MinGW5.3 Release编译0，Qt13P含init/cleanup无skip；包含真实坏模板导出、后续员工成文超限、恢复取消/覆盖、变量插入、Unicode/换行、原授权ABA（增强确认框确实出现）、未知提交查询和Job回收。worker11P；Python3.8/i68611P。impeccable detector []；本轮新UI捕获0，原工资条6/票据36不变。私有证据C:/Users/22865/Documents/paseo/artifacts/payslip-mail-v2-20261109；未构建或交付新完整包。新header保持UTF8/LF。独立两轴复核待固定本检查点。

整体任务仍需已验v2账号适配、实际后台/队列/SMTP、恢复/重试、受控联调、完整包和精确视觉验证。本树继承旧/api/v1账号；协调已核已验统一源ef561eb3199b870ccf4cfa840bd31b738367db06有/api/v2，但该源无票据批量/工资条，不得整文件覆盖、旧client补token getter冒充集成。已提交只读依赖清单（login/sessionflow/widget/qrc、support/feedback/content消费者及测试），共享AccountClient/Transport/MainWindow暂不编辑，待合同及最小迁移范围固定；后台负责人另定owner/active/发送权限，不能将票据权限自动视为SMTP授权。

当前运行保持131/02包manifest7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d，EXEdde3dca875b98e27f6dfe1bb8f930cad28df6ef155335f8914d873bd6dff9ace，旧入口保留。未配置凭据、未连接/认证/发信，未纳统一包/部署/发布。下一步私有客户端两轴复核，再在协调认领的v2基线完成后台及adapter；新凭据走安全配置并指定受控收件人后才联调。整体goal保持active，本提交不是完整工资条交付。


## 2026-11-09 工资条邮件设置整改设计待核验

Issue126，本阶段独立文档分支 codex/payslip-mail-design-20261109，base/rollback c79c69131c6cf63fc7d3a46486dd8259885e0171；拟checkpoint/20261109-payslip-mail-design，文档PR叠PR183。用户11-09给出邮件设置截图，要求先设计；确认自有163完整发件地址及邮箱端已开POP3/SMTP，发件显示名称由普通用户在程序填写。地址按秘密边界留在用户会话，源码/方案使用系统发件地址代称；凭据不写文档、Git、日志，不做SMTP连接/认证或发信。已建议用户撤销聊天中出现的授权码并重新生成，尚无撤销完成证据。

交付正文 docs/payslip-mail-design-20261109.txt；桌面 Word `C:/Users/22865/Desktop/工资条邮件设置整改方案_v2_待核验.docx`，SHA256 293e5218f6e6878ee53af2a527e62dac3daf934771be7c0f7486cbe5583cf94e，6页逐页original检查。包括现状差异、参考布局、独立标题/正文恢复、默认保密通知、三变量括号兼容、模板/成文50与500字符、用户填写1-40字符显示名称与固定系统From分离、163服务端配置与验证、排队/结果未知防重、实施与7组验收。规则是设计建议，尚待用户核验，不能视为当前产品能力。

文档渲染首次因无LibreOffice失败；改用Word16隐藏只读导出，再使用原render_docx栅格器。初稿8页有空白页与末尾孤页，改分页方式及资料脚注后6页无截断或空白页；首轮helper参数/Poppler路径错误保留，未掩作首次成功。私有证据 `C:/Users/22865/Documents/paseo/artifacts/payslip-mail-design-20261109`，无新增产品UI捕获。设计资料沿用现有Qt风格，不改全局设计文档或既有漂移。

产品代码、后台、AccountClient/MainWindow与运行包不变：source131d333f4cb1ca747dc6ec71d7508192326e34ed，02包manifest7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d，EXEdde3dca875b98e27f6dfe1bb8f930cad28df6ef155335f8914d873bd6dff9ace。工资条6张/旧票据36张产品证据不重置；文档QA图不计产品捕获。邮箱端开通不等于软件服务端已配/已验证，实际邮件后台仍未实现。未纳统一包、未合并部署或客户发布。

下一步：用户核验方案，再协调客户端/后台文件范围实施；新授权凭据由安全配置填写，并另指定受控测试收件地址。文档门禁/远端精确CI以本阶段回执记录；本轮无新增流程规则。旧本地功能验收仍待反馈，原入口与整包保留。


## 2026-11-06 工资条本地阶段独立验收交付（邮件功能未完成）

Issue126 / Draft PR183，拟 checkpoint/20261106-payslip-local-delivery。文档 base/rollback 986b5a08bd89adcb177bd5e4feb5112d9ae087e9；产品 runtime 固定 131d333f4cb1ca747dc6ec71d7508192326e34ed，不重建。独立桌面入口 `C:/Users/22865/Desktop/工资条本地验收_20261106/开始验收.cmd`，含匿名工资表与验收说明；只供本地导入、选列、预览、导出验收，用户尚未验收。未并入统一测试包，未部署或客户发布。

完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_payslip_local_02`，0.2.0.918，Qt5.9/MinGW5.3 business_engine Release O2；manifest 7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d；EXE dde3dca875b98e27f6dfe1bb8f930cad28df6ef155335f8914d873bd6dff9ace；6412 文件。资料/worker 基线及运行历史沿用下条，包未变。

独立两轴续审关闭原 ABA、公式缓存错误、预览差异及打包独立 expected 问题，无新增确定 finding；独立 Qt ABA/换表5P（含init/cleanup）、worker8P、recipe3P。作者实际包 health/install0、UI9P/reader8P及fixture Qt10P沿用131。当前六态首次捕获且仅六张，逐张 original；fresh视觉 ship 限六态生产面板helper，fresh文档 ordinary extension 无全局修改。saved实际280×169而计划308×169，由输出路径自适应，已披露且审定有效；初次尺寸断言失败保留，无重拍。英文标准按钮、helper字体与完整app差异、旧sidecar漂移不升级为全局规范或完整产品视觉结论。工资条累计6图、原票据历史36图另计。

私有证据 `C:/Users/22865/Documents/paseo/artifacts/payslip-implementation-20261106`：visual02-index.json SHA018203392a7b0c15167cef6d2c8e9599874ce1fa5bd6eeb8a0d8b53608a89bf8；visual02-plan.json SHA46740c3325cde8b4e3fe81d91ca1e01dfa77ae28835e4099482f9a0de5fe3667；payslip-visual-review-01.md SHAb31ec3d1d01572787a2ae60b73c40e5a8dfec2f1e16640a9f546493607682629；payslip-documentation-01.md SHAab2a0dc2bda9cd6435df3948b13b705051c338835d10f77b895db42e33bbc5a7。作者和协调采后均6412P，协调凭证coordinator-after-capture02.json。门禁及本次远端检查状态另记交付回执，无新增流程规则。

用户明确系统统一邮箱尚未配置；后台/AccountClient/MainWindow未扩改，无真实发送/发送联调。用户提及原程序邮箱并询问费用，仅公开DNS知网易托管，账号归属与套餐未知，不将其配置为可用发件人。下一步先用户验收本地功能，再确认可管理的发件邮箱与后台实施边界，安全配置后开展受控发送联调。源回退986；运行回退旧invoice_portrait_wrap_02整包及原桌面入口，不覆盖旧包。


## 2026-11-06 工资条本地候选运行与票据测试契约更新（待独立续审）

Issue126/PR183，拟checkpoint/20261106-payslip-workspace-tests；文档及测试base/rollback131d333f4cb1ca747dc6ec71d7508192326e34ed。产品源码固定131，未变；只更新两处旧票据viewport断言及测试资源/既有reportword链接依赖（均获协调认领），对应3页签、实际批量表与工资条控件。进销项旧FileSlotWidgets本来已隐藏，改验现役两个导入按钮可见且完整落在workspace内，不降低原裁切/滚动要求；其它slot不改。

workspace状态测试build/run0，smarttax仅secondaryModuleViewport 3P含init/cleanup，无截图。旧smarttax缺IntegratedWordRenderer链接失败、补依赖后旧FileSlot可见断言失败均保留；新v3通过。门禁161链接10锚点P。产品131 Source checks42191517126 success；本次测试文档检查另核。

内部候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_payslip_local_02`：runtime source131，0.2.0.918 business_engine Release O2，manifest7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d、EXEdde3dca875b98e27f6dfe1bb8f930cad28df6ef155335f8914d873bd6dff9ace、6412项，worker658未变。独立组件manifest114187e72c88f6e808ef5826f6ca10bba7351a5b139de5a95d3d9420ad25fdfc/221项，父e3/87c0/6190。前/后6412P，实际health/install0（无开发QtPATH）、包内UI9P（Job回收另fixture验证，不在包里替换parser）、包内reader8P；fixture Qt10P及XLS格式/隐藏表P。01 sourcea72/manifest702e80e2仅诊断保留。

续审与视觉待协调，probe六态dry3P但0捕获，旧36图保持。尚未创建本阶段桌面交付入口，候选不称完整邮件功能。系统邮箱用户确认未配置，后台和AccountClient/mainwindow未改，无真实邮件；后续需统一发件地址/显示名/服务商安全配置与受控收件箱。下一步产品131及配方修复定向续审通过后再核精确六图及本地交付，发送服务另协调实现；不纳本轮统一测试包、不部署发布。

## 2026-11-06 工资条换表草稿隔离

Issue126/PR183，拟checkpoint/20261106-payslip-batch-draft；base/rollbacka72b676fdaa20a22181bc39f25aa85f9d1264e26。按已核验设计避免上一企业内容带入，成功重新导入及清空本批时重置公司、月份与邮件模板；取消或导入失败保留原批次。新增真实Qt换表测试通过，当前全套Qt10P无skip。其余固定修复证据沿用下条，worker8P/包3P，当前a72候选01仅诊断不交付。下一步以本检查点续审并重编新本地候选，统一发件邮箱仍未配置，后台未扩改，UI新图0。

## 2026-11-06 工资条修复源文件行尾校正

Issue126 / PR183，拟checkpoint/20261106-payslip-boundaries-lf；base/rollback1d8977c4272ca0df228d334681c76bd4be3e90ce。上个修复提交命令未在diff-check非零处停止，新增私有.h/.cpp被Python Windows文本写入转为CRLF，出现trailing-whitespace报告；本次恢复原UTF8/LF字节，不改逻辑。1d首次远端推送TLS EOF失败保留，本次推两检查点；源修复/测试证据沿用下条，运行候选仍pending。下一步固定最新LF检查点续审及重编。

## 2026-11-06 工资条授权和输出边界修复（候选pending）

Issue126 / PR183，拟checkpoint/20261106-payslip-boundaries；base/rollback283353b5a7095f50689ce84594e8ac6e655d0fe9。8fa两轴发现目录/发送确认授权ABA（Standards P2、Spec P1），公式缓存错误漏阻断、修改邮箱后附件预览不一致；283配方发现封清单前只自校验不能拒绝扫描间漂移。均保留旧代码/定向红测，再批量修复。

现在模态之前冻结auth对象、revision、数据epoch，启动/完成/发布再次核；缓存cell错误也阻断；预览与附件共用worker字段而非旧grid。Windows Job覆盖Python及XLS parser子进程，撤权测试实测PID消失；缺邮件服务时设置弹窗明确未配置；姓名邮箱核对列不重复展示原列。Qt9P无skip（含2 modal ABA红→绿、ordinary revision0、真实文件夹导出、未知提交mock、XLS子进程回收）；Python3.8/i686 worker8P、XLS格式/隐藏表P；封清单阶段以独立父/组件/EXE expected复核，扫描间漂移红→绿，包3P。初期fixture SaveAs斜杠路径失败及子进程test DWORD overload编译失败均已修正并保留诊断。UI新捕获仍0，旧36图不变。

用户明确统一发件邮箱“尚未配置”；当前不接后台/accountclient/mainwindow，发送禁用，本地预览导出可继续。协调另推进统一包且不纳本工资条分支。下一步固定修复head两轴续审、重新构建0.2.0.918完整本地候选和精确6态计划。运行入口仍旧已验e3/02；本阶段不称工资条完整发送完成，未发邮件、未部署或发布。

## 2026-11-06 工资条本地完整候选准备（pending）

Issue126 / Draft PR183，拟checkpoint/20261106-payslip-package；base/rollback8fa4422c63d3c4941c4f83133390af9cad7461df。本地产品逻辑固定8fa，两轴review中；0.2.0.918 business_engine Release构建0，继承旧全量财税代码unused变量警告，非零告警不改为失败或无警告。仅新增私有payslip-package.py与定向组件校验测试，固定已验父02 sourcee3/manifest87c0/6190、旧worker658不变；新EXE及独立221组件按expected SHA复制后和封清单前核验，新目录及NOTICE/README，不改invoicebatch旧基线。

完整包pending，编译后需增量确认最终qrc嵌入8fa脚本。真实邮件服务仍未接入，不把本地包当全工资条交付；backend/accountclient/mainwindow保持未改，等协调回执。拟六态视觉只获范围建议，尚未批准捕获，新0/旧36图保持。下一步固定包身份、前后运行校验、两轴修复与精确视觉计划；旧e3/02入口保留。

## 2026-11-06 工资条本地实施与服务合同（实施中）

Issue126，用户回复“好的，可以进行”，设计稿61d791/PR181据此通过并获准实施。独立树codex/payslip-implementation-20261106，base/rollback17b92387e075d5ae624e5d8b9e88229427cc6031；拟checkpoint/20261106-payslip-local，PR叠181。本阶段接入私有工资条panel/worker/service seam，删除传统电票生成占位入口，不改批量29字段/工资算法。

已实现：XLS/XLSX可见Sheet与非隐藏行导入；列映射、独立显示/附件列勾选和顺序、姓名邮箱本批修正、逐人附件/预览与本地导出保存后询问；系统邮箱缺配置时明确不可发送。来源SHA变化/合并数据/无缓存公式/错误单元格/不支持数字格式拒绝，不能靠静默降级。输出值化，无源公式/隐藏表或其他员工内容。姓名邮箱和附件绑定；未知提交mock先query同key，无盲重发。账号修订后清除旧数据，普通构建revision0亦可使用。

新私有依赖openpyxl3.1.5/xlrd2.0.2/et_xmlfile2.0.0，官方PyPI JSON与wheel SHA逐项核对、Python3.8兼容、MIT/BSD许可证随包；闭包221文件/payslip-deps独立清单，未改旧02包或共享parser。32位真实runtime worker6P、匿名Excel16生成XLS格式/隐藏表检查P；Qt3业务slots+init/cleanup共5P无skip，覆盖实际导入→预览→选目录→导出→询问、模拟未知提交查询及授权ABA。旧Qt launcher未带完整包DLL时超时，之后固定包DLL；首次cold6.7s超过默认5s断言，定向等待改15s，原诊断保留。UI捕获0，旧票据36图不变。

系统邮件接口草案docs/payslip-service-contract-20261106.txt；现无可用工资条线上服务，后台/AccountClient/mainwindow扩展仍等协调认领。未改后台、未发邮件；mock不是已完成真实发送。business_engine0.2.0.918构建中，完整候选pending。当前运行仍已验e3/02。下一步固定本地head两轴、完整业务编译和独立组件包；后台回执后接真实会话服务并做受控联调，不部署或客户发布。

## 2026-11-06 发放工资条设计说明待用户核验

新Issue126，独立设计分支codex/payslip-design-20261106，base/rollback bfdbca0e6febf43309b662ab138e798495f284af；拟checkpoint/20261106-payslip-design，文档PR叠PR178。用户要求删除传统电票生成占位页签、补齐发放工资条，先说明文档核验再代码。已确认系统统一发件邮箱、列可选择；后台发送/独立显示与附件列/保留时长等为设计建议，不冒称现有能力或已批准部署。

设计正文docs/payslip-design-20261106.txt；桌面交付 `C:/Users/22865/Desktop/发放工资条设计说明_v1_待核验.docx`，SHA256 61d79110107f6069871ec68359e02cb0d4f04dc5d08108cf5e0cc840479cc9b8。8页覆盖范围/页面/导入与选列/逐人附件/统一邮箱/状态与防重发/12验收/所需材料，Word与文本同正文。仅删占位入口、不删批量传统电票29字段；本页不重新算工资税额。现状依据analysisworkspace.cpp454–457，不把其它工资算法视作发送接口。

documents渲染器首次失败：本机未装LibreOffice；改用本机Word16只读导出PDF，再由原render_docx栅格器渲染。初稿9页参考图孤页和标题线已修正，最终8页逐页检查，无遮挡或溢出。私有证据paseo/artifacts/payslip-design-20261106；没有产品截图或生产代码变更，旧票据36图计数不变。文档门禁按本阶段执行；不声称任何邮件功能运行通过。

Runtime unchanged e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31/已验02包。未构建新软件、未配置凭证、未发送邮件、未合并发布。PR180密度修复仅待审实施依赖，不接入。下一步用户核验设计后再决定实现基线与范围；当前不需要真实工资数据或密码。

## 2026-11-06 纵向报销阶段用户验收通过／下一阶段准备

用户明确反馈：“好。目前这个阶段验收通过，准备下一阶段”。验收对应上一条交付bc234fec6341491998968adf8aa7a7b4e8bbcd69、独立02包运行e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31（0.2.0.917）；仅记录本阶段通过，不推断用户逐项操作细节。完整包、桌面入口及36图证据沿用下条，未重编、未替换统一版。

Issue124 / PR178，拟检查点checkpoint/20261106-invoice-portrait-accepted；本次文档base/rollback bc234fec6341491998968adf8aa7a7b4e8bbcd69，运行source及身份未变。下一阶段先由协调agent确认统一整合基线、依赖PR顺序与剩余票据任务；准备范围为已验票据模块整合与回归清单，不重复实现已完成四组功能/OFD。用户暂不需补充文件；若后续确定新的业务或真实OFD兼容性样本需求再列清单。此阶段不等于main合并或客户发布授权。

## 2026-11-06 纵向 Excel 报销修复独立验收交付（当前模块入口）

Issue124 / Draft PR178，目标codex/invoice-batch-feedback3-20261105，依赖PR177/175/171/169。拟文档检查点checkpoint/20261106-invoice-portrait-delivery；文档base/rollback及固定运行source e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31（checkpoint/20261106-invoice-error-lifetime），整阶段回退733ae06c22d17a6dd90a4077002fce7d35ea2544及旧04包。用户反馈旧纵向默认概要无法生成，本条取代11月5日当前入口；旧入口保留。

新完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_invoice_portrait_wrap_02`：manifest87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76、EXEd288b21338e15906f059afcf0d104d0a08f9b5b91cc49ded821854280acf74d5、worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee未变、6190项。固定父包旧feedback3_04 source75/manifestdf2f（完整身份见下文）；Qt5.9/MinGW5.3 business_engine Release O2，界面0.2.0.917。UI及嵌入Python重新构建，模型/worker未改；01诊断包不交付。

修复原因：旧纵向固定10票位已占787pt，默认概要换行即超800pt预算；现在按占用票行实际高度分页，仅隐藏必要空票位，保留完整概要、票号、金额与审批。原四票保持默认概要新成功51.50；单项超过整页明确拒绝并弹纯文本提示。错误提示显示前后都检查任务/授权/可见状态；成功文件发布后询问打开沿用。企业候选/重复全部计入/可选修正及其它已验功能不变。

验证：portrait3P/data13P，普通/账号Qt各22P无skip；实际文件夹→发布→询问、极长失败无最终/临时输出；显示前取消/换源/撤权/隐藏，显示后撤权/自然到期/换源/隐藏P。两轴首次发现显示后撤权不关闭P2，真实红测后修复，固定e3续审已关闭；Standards无新增。完整包health/install0（无开发QtPATH）、两Qt各22P、独立reader18P；前/后/采后6190P，协调独立6190P。Source checks42159588353 success（e3），文档远端检查另记交付回执。

Excel16实际打印原四票一页、短11两页、长11三页、单长一页；长11每页5/5/1、页合计12/12/2.4=26.4，完整三行概要/票号顺序/审批/页边界P。批准计划0fae2413e6969f6606b547d4f870e4886e6934cacdf96ddb22b4e891f87a4177一次5图，索引ef5957d7155e8b1d46551dd50d5eaa635386b4102f03f4b9abf33e221d39d94a，旧31+新5=36，无补拍。原四票、长首尾PDF120dpi整页993×1404；真实Qt生产类helper成功313×184、失败500×102，96dpi/DPR1。中页仅文字/边界验证；不声称同参数像素复刻、全部页视觉、高DPI或实际EXE全点击。fresh视觉portrait-visual-review-01.md SHA3430fb3e802fb5c4f7e7c4db6d1d6199d9f62199f055396f250d7f63d2dc0329 disposition ship仅五图范围，无material fixes。

新桌面入口 `C:/Users/22865/Desktop/纵向报销修复验收_20261106/开始验收.cmd`，附身份/完整校验与合成长11/短11/单长XLSX和打印PDF；无真实票据样本。实际CMD拉起固定02 PID42164，标题0.2.0.917、主窗响应、CloseMainWindow正常退出，ExitCode null；首次探针/路径斜杠比较失配，归一化后找到同一已启动进程，未重启或触碰原统一桌面进程。Qt首次目录driver断言、helper两次native目录驱动失败（均0图）、P2红测均保留。产品目录行为未变，helper才禁native便于驱动。

私有证据paseo/artifacts/invoice-portrait-wrap-20261106，交付receipt02；开工/收口门禁161链接10锚点P，UI detector[]。fresh文档portrait-documentation-01.md SHAa8fbc9f14d02e47bec3ada909a51e10a83e8653540307104036f3949fe723321确认ordinary extension，无需新增设计规则；协调采后独立6190P。下一步用户由新入口验收；不替换统一0.4.3.1105或安装器，不合main/客户发布。全局设计侧车/Platform/P0历史漂移不扩改。

## 2026-11-06 报销失败提示显示期失效关闭（候选 pending）

Issue124 / Draft PR178，拟 checkpoint/20261106-invoice-error-lifetime；base/rollback 19ac46c34a569db124554fb93960f55f7ceca5f9。baa两轴Standards无确定违规，Spec独立portrait3P但发现P2：错误弹窗出现后撤权不自动关闭。新增显示后撤权反例真实红；现在box所属100ms timer沿用成功询问的当前任务/授权检查，并检查页面可见性。普通/账号Qt各22P无skip，覆盖显示前取消/换源/撤权/隐藏，显示后撤权/自然到期/换源/隐藏；无最终或临时输出残留。仅panel提示生命周期及测试改变，分页/模型/worker不变；UI detector空结果。

诊断候选01保留不交付：source19ac46c34a569db124554fb93960f55f7ceca5f9，manifest40a2a391fd2aaa41b76df78760622a25983982dafe6dc24151d7edfa5693008a，EXEc6e45880e38ab035cd9254b12f62b71eace6b398db4b00eb0b216af74b822d76；6190前校验P、health/install0，后续runtime为修复主动停止，不能称完整通过。helper两次目录驱动失败0捕获，补原测试DontUseNativeDialogs属性后dry run通过；仅测试驱动，产品仍原生选目录。旧04/累计31图保留，新捕获0。

下一步固定P2续审、新候选02前后校验和精确5图计划。0.2.0.917重编中；运行用户入口仍旧04，不合main/客户发布。

## 2026-11-06 纵向报销修复完整包准备（pending）

Issue124 / Draft PR178，拟 checkpoint/20261106-invoice-portrait-runtime；base/rollback baa48017d7ecc06683a4438945eb7a8b47c00baf。产品逻辑固定baa，Qt22P各/portrait3P/data13P；0.2.0.917 business_engine Release O2构建0。仅新增固定feedback3_04父包基线（75e309908232571e712746cbba38edde7ce6cd98/manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b/6190），禁止添加组件，显式传入未变worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee；旧基线含义不变。README说明概要换行分页与极长提示。

新完整包pending，旧04保留；下一步固定身份封包、运行前后6190校验、独立review及绑定候选的5图计划。当前新图0/累计31，不合main/客户发布；整阶段回退733及旧04。

## 2026-11-06 纵向 Excel 概要换行生成修复（候选 pending）

Issue124，拟 checkpoint/20261106-invoice-portrait-wrap；base/rollback 733ae06c22d17a6dd90a4077002fce7d35ea2544，目标 codex/invoice-batch-feedback3-20261105，依赖 PR177/175/171/169。旧04完整包与入口保留，运行 source75e309908232571e712746cbba38edde7ce6cd98/manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b 未变。新0.2.0.917候选 pending，不含统一桌面版本更新。

原问题：10个固定票位占满787pt，默认概要换行超过800pt即拒绝，错误只在状态栏；原四票旧纵向失败、横向成功。现在 occupied rows 按实际概要高度分页，仅隐藏多余空票位；短10票位结构、金额/票号/审批不变。单项超过一整页仍明确拒绝，未截断概要或静默关闭选项。报销失败仅当前授权/当前任务/可见页面弹纯文本提示，四组成功询问沿用。

先红后绿：portrait3P、真实parser data13P，原四票默认概要纵向新成功51.50；Excel16实际打印短11两页、长11三页、单长一页，每页合计及审批完整。普通/账号Qt各22P无skip，含真实选文件夹→发布→成功询问、极长失败无输出、取消/换源/撤权/隐藏无过期提示。第一次Qt目录驱动选择不正确导致断言失败，保留日志并修正fileNameEdit后通过；产品无对应失败。UI detector空结果。私有证据paseo/artifacts/invoice-portrait-wrap-20261106，不提交原票/输出。

下一步固定head提交Draft PR及两轴review、固定04父包新完整候选校验、精确5图计划审批。累计31图不变，新捕获0；当前仅范围确认，尚未捕获。用户验收pending，不合main/客户发布。

## 2026-11-05 票据第三轮独立内部验收交付（当前模块入口）

Issue124 / Draft PR177，目标codex/invoice-batch-feedback-20261105，依赖PR175/171/169；拟文档检查点checkpoint/20261105-invoice-feedback3-delivery。文档base/rollback及固定运行source均75e309908232571e712746cbba38edde7ce6cd98（checkpoint/20261105-invoice-fourup-direction）；整阶段回退936d7501ec1cacef772d762e6289119715b2371a及原a87/feedback_02。旧统一桌面与安装器不替换，不合main/客户发布。

当前完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_feedback3_04`：manifest df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b，EXE b04c9ee024403e6228ac90296f91fde41bdd48844c5f107ef14f0d9e1d9bfa23，worker658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee，6190项。Qt5.9/MinGW5.3 business_engine Release O2，界面0.2.0.916。仅worker在75重编；UI/probe复用ef60111同字节构建，模型/纵向报销模板未变。父包固定a87/manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef及607组件来源；新worker复制后/封清单前独立SHA核验。03及更早诊断包均保留不交付。

用户本轮四项：纵向四合一按4.pdf逆时针90度旋转有效横页并2×2排版，既有Rotate/CropBox和其他布局保留；纵向XLSX按用户XLS单栏10票位、两行四审批，横向双栏保留；企业候选NFKC/空白归一化，同名同税号合并、异税号显示区分，原记录/金额/审计不变；补齐分字表头商品列、备注和收款/复核，拆字正负号与小数留数值列。正常操作直接生成，修正识别信息可选；不把未知字段猜成数据，不承诺OCR或官方验真。重复票及购方异常仍提示且默认全部计入；四组成功保存后询问打开。

匿名模型5P（含独立-1/+1/.5续审）、真实parser数据13P、portrait结构1P、两消费者方向/Rotate/CropBox混合几何1P、原worker17P、merge11断言P、固定父包测试1P；普通/账号Qt各21P无skip。04实际health/install0（无开发QtPATH），独立reader18P；运行前/后/最终6190P，协调亦独立6190P。首次两轴发现近距跨列/备注同字、续审负号P2，分别先红后绿固定6d/ef；75方向修复定向两轴无新增确定缺陷。Source checks42020734497 success。原票四记录商品2/0/0/1→2/1/1/1，原软件额外商品块未照抄；私有原票/导出不提交。

实际Excel16纵向4票1页、11票2页，逐页标题/合计/审批完整；原参考90%与新fitWide1、配色/留白不同，按结构适配，不称同参数逐像素复刻。原六图计划3859ea5d96ce5de1136f82586c6e760dda32362224db12c094dfed379d89a83b，索引c34eb98988222e8f87989c417ead97cadd1f39cc2699f94e49ec09aabc696f89；方向增量计划28ad5ec1c8404e8d666762b983cbd1806b6f247d46bfa54de0ef74ee5cee30bc，索引7cf1d79508ea475a55913963ee5ce7505337c07b1344be4e829e6b606a7608a1，新四拼PNG5cf9941ef510b0e56d6412e7720a7b6b65d76f8e18b68a642863958d57cfafa8。旧23+本轮参考2+产品6=累计31，最终态参考2/产品5；旧方向图保留被替代。Qt真实类probe620×360/96dpi/DPR1、PDF120dpi整页，不称实际EXE全点击或高DPI全覆盖。首次捕获计数断言在渲染前失败0图，重准后6图一次完成，再获准方向1图；不隐瞒失败。视觉review01整体ship已被review02方向fix撤回；同reviewer最终review03确认F1 resolved并ship（SHA d5a0bdec8c31bc598cf1d638ea893e0a82cb1f385e4e4c73e37b5728fc87d68b），其余视觉结论沿用原范围，三份报告依序保留。

最终桌面入口 `C:/Users/22865/Desktop/票据批处理最终验收_20261105/开始验收.cmd`，附独立身份/完整校验与合成4票/11票XLSX及打印PDF。已从实际CMD拉起固定04 PID48076、主窗响应、CloseMainWindow正常退出，ExitCode null；保留03启动期首次Close未退出的诊断回执。旧入口保留。私有证据paseo/artifacts/invoice-feedback3-20261105。fresh文档feedback3-documentation-01.md（SHA1787fbec6d7403f12b85c485bab5f9d4ffb9a53833aaded2a799aa35d2fba2f3）确认ordinary extension及证据边界，未改全局设计规则；本条已更新review03限定ship。开工/收口门禁161链接10锚点P。下一步用户从最终入口验收；本次文档远端head/tag/CI另记交付回执，用户验收待反馈。项目历史设计侧车/Platform/P0漂移未扩改。


## 2026-11-05 票据第三轮：参考旋转方向修正（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fourup-direction，base/rollback ef60111d04d86d9fc1679a1d61601223eb4d38e3。获准六图已实际捕获并逐张查看：reference1/product5，累计24→30，索引c34eb98988222e8f87989c417ead97cadd1f39cc2699f94e49ec09aabc696f89。对4.pdf复查发现原候选为顺时针、参考为逆时针；worker仅将纵向4-up有效横页追加旋转由+1改+3。矩阵方向断言旧红新绿，直接合并/PDF附票均检查，混合Rotate/CropBox及原17worker回归P。UI/模型/模板字节未变，复用ef编译UI及原打印输出，不新增无关捕获。

03包保留诊断不交付：ef/manifest3456118fe744206c5c19c7bc250810162b7650d45b9d9df94067393164a38f34/EXEb04c9ee024403e6228ac90296f91fde41bdd48844c5f107ef14f0d9e1d9bfa23；前后6190P、health/install0、Qt21P各/reader18P。03桌面入口已实测PID32500响应，启动期首次Close未退出，稳定主窗Close后退出，ExitCode null；不称全点击验收。旧六图、首次计数断言失败脚本均保留。

下一步固定新worker04包，定向复核及唯一四合一增量图计划；其余五图同hash复用。当前累计30，尚未增量捕获。不合main/客户发布。


## 2026-11-05 票据第三轮：拆字负号边界（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-sign-boundary，base/rollback 6d69524debfa1ae52a2adeb6353eac2a49c5d6f6。6d续审确认备注P2关闭、归列仍有name尾负号被误吃的P2；新增拆字负数量反例先红后绿。名称跨界例外现仅下划线，不含正负号/小数标点，数量-1保留负号。匿名5P、数据13P、原四票worker→XLSX独立readerP，普通/账号Qt21P各，三构建0。worker和纵向模板未改。

6d诊断feedback3_02保留不交付：manifest291efb525d72766e067eb31027a03adb4951b53d4e0b12b1f359bd7c668c9482，EXE332a94f724971dfa2ceabae15dcff328878cb256d58601b0a34c9d1092090505，6190；运行前后6190P、health/install0、Qt21P各/reader18P。下一步固定负号修复复核、新feedback3_03包和更新视觉身份。旧计划保留，原参考路径已UTF8复核存在；当前仍累计24/产品0，六图未捕获。用户现行仍a87入口，不合main或发布。


## 2026-11-05 票据第三轮：独立复核边界修复（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fragment-boundaries，base/rollback 14da6f6184a068e7ed7f4bed3726221638457bf5。固定14da两轴：Standards无确定违规，Spec发现两P2，已用匿名反例先红后绿：相邻数量/单价不能跨列拼接；备注正文“注”不属于左侧标签。现在仅同列紧邻片段合并，名称尾部独立标点有限例外；备注标签限最左对齐列且须完整“备注”或成对“备/注”。匿名4P、原数据13P、原四票worker→XLSX独立readerP；普通/账号Qt各21P，三构建0。

14da诊断包feedback3_01保留不交付：manifest439cddcc29e9c6700689ce1daf9e2ea18284e6e1f3502ac1c98c8bd2189e2d7b，EXE06a8c64ca1cb3632db9f379c1c9dd6e98382521134cd4a205efa353c95c47c49，6190项；worker4d3d6d9139f72de94913eaaaf0dbc7ceb014136a82ef3289127dd5531f905d3a。本次worker和模板未变，沿用几何/打印证据。运行当前仍用户旧a87包；新feedback3_02候选pending，待固定修复复核/完整包运行/视觉核准。新产品捕获0，累计24，不合main或发布。


## 2026-11-05 票据第三轮：受控完整包准备（候选pending）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-feedback3-runtime，base/rollback 35259ce923626f0efd3f806cfe8953f7730f5b38；整阶段rollback936d7501ec1cacef772d762e6289119715b2371a。新增固定feedback02父包（a87、manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef、6190项），旧p0/complete02不改。新worker路径与独立expected SHA必须同时提供；复制后和封清单前分别核验；清单replacements记录worker。普通/账号Qt21P各、model2P/data13P、portrait1P、geometry两消费者1P、merge11断言/worker17P、package固定身份1P。门禁161链接10锚点通过，界面detector空结果。

新业务EXE0.2.0.916构建中，运行候选pending，包身份和新视觉证据待回填。旧a87包入口保留。下一步完整父包→新UI/worker候选、运行前后6190核验、精确视觉计划和独立复核。不合main或客户发布。


## 2026-11-05 票据第三轮：纵向四合一（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-fourup，base/rollback 86b7b14575ac5398ae171401ae5f4f18f9df23c7。仅perPage=4且纵向时按有效CropBox/Rotate后的宽高对横页追加90度旋转，保留纵页/原页/两拼/横向；原文件不写回。新worker定向几何先红后绿，独立pdfplumber验证混合尺寸、旋转、裁框、文字边界与方向；PDF报销附票smartCrop消费者通过。原合并11断言、批处理17测试通过，含批注/AP/表单多拼拒绝、裁切和哈希边界。API依据PDFium public/fpdf_edit.h。

运行包仍a87；下一步受控替换新worker及UI构建、固定候选/视觉计划/独立复核。已有包入口和24次捕获保留，新产品捕获0，视觉pending。


## 2026-11-05 票据第三轮：纵向单栏报销（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-portrait，base/rollback da72a6f0becde395c79a5b650ae4e6d4501c5c00。纵向XLSX独立23行单栏10票位、四行基本信息、两行审批，按用户XLS列宽/行高/合并区域实现；横向原模板保留。超长内容按高度分页/明确拒绝，金额与票号类型不变。独立reader回归1P覆盖11条含负值、页合计、文本票号、审批和来源批注；Excel16真实打印4票1页、11票2页，尚未新产品栅格捕获，视觉核验pending。私有证据invoice-feedback3-20261105/portrait-{4,11}.{xlsx,pdf}。

运行仍a87旧包；下一步worker纵向4-up旋转及两消费者回归、新worker受控打包和固定视觉计划。累计24捕获不变；不合并/发布。


## 2026-11-05 票据第三轮：企业候选去重（实施中）

Issue124 / Draft PR177，拟checkpoint/20261105-invoice-company，base/rollback e2c7bc5a0548587168f5dfa41ef960fb538abb53。仅候选使用NFKC及空白归一化；同名同税号合并，异税号保留并显示税号区分，返回首个原始名称。原records/审计/金额不变，不合并票据。普通/账号真实Qt各21P无skip，含归一化、不变性、取消、授权ABA和四操作成功询问。私有构建辅助脚本首BOM读取失败保留，修正后构建/运行0。

运行包仍a87/feedback_02未改；新包pending。下一步单栏纵向报销和纵向四合一、固定新worker包及视觉核验。独立内部用途，旧入口保留；不合main、不发布。


## 2026-11-05 票据第三轮：识别分片修复（实施中）

Issue124；新分支 codex/invoice-batch-feedback3-20261105，base/rollback 936d7501ec1cacef772d762e6289119715b2371a，拟检查点 checkpoint/20261105-invoice-fragments。依赖PR175/171/169，PR目标codex/invoice-batch-feedback-20261105。运行仍为上一条已钉a87/feedback_02，尚无新包。

原票分字表头导致商品遗漏；私有模型拼接完整表头并保留几何位置，连续文字片段先复原，备注区域与复核人别名补齐。匿名分字/续行及备注两测试先红后绿；现有真实parser/worker数据回归13P；私有四原票实际worker→XLSX独立reader通过，商品数从2/0/0/1变2/1/1/1，折扣空数量保留。原软件额外商品列不作为原票事实，不猜补不存在字段。真实公司票据未提交。

下一步企业候选归一化（不去重票、不改金额）、单栏纵向报销、纵向四合一worker定向修复；协调已批准局部worker和受控打包替换，须覆盖直接合并/PDF附票与Rotate/CropBox/混合页。默认直接生成、修正可选。旧23捕获加本轮参考1=24，产品新捕获0；新包与视觉验收pending，不合main、不替换旧入口。


## 2026-11-05 票据反馈第二轮独立内部验收交付（当前模块入口）

Issue122 / Draft PR175，依赖PR169/171，目标codex/invoice-batch-completion-20261104，不合main、不替换统一外测/Setup。拟交付文档检查点 checkpoint/20261105-invoice-feedback-delivery；本次文档base/rollback a87ecec0e3d2e56b42987d2836ddea3e71604e87，运行源码不变。整阶段回退为6a4bf11d38f22bb3f56ca0e15781524204360628及原complete_02完整包。

当前运行source a87ecec0e3d2e56b42987d2836ddea3e71604e87 / checkpoint/20261105-invoice-feedback-auth；完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_feedback_02`。manifest d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef，EXE6c0876dfa4268c050100180c8a6d79c3c73e2c8a473bb0d199f3e59655f4f7d1，6190项。Qt5.9/MinGW5.3 business_engine Release O2，界面版本0.2.0.915不是唯一身份；继承已钉complete_02全部依赖和607组件来源，父manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，原包保持。feedback_01是发现授权P2前的诊断包，不交付。

四组操作独立：首列勾选仅影响合并；报销、Excel、图片处理全部导入文件。报销默认真实XLSX双栏/合计/审批区，可选PDF附票；多个购方选择只决定抬头，金额仍全量。传统29/数电19/自定义列分别设置。报销和Excel无强制核对，修正识别信息为可选；缺失金额指出具体文件，重复票及购方异常默认计入并在列表提示。底部常驻结果区删除，成功保存询问打开；合并勾选不丢财务修正，取消/失败/授权变更不发布旧结果。

实际新包health/install均exit0（无开发Qt路径），普通/账号Qt各20P无skip，包内parser/Python/Java及依赖独立reader18P。固定包运行前、桌面启动后及最终6190项均P，协调独立6190P。固定授权ABA反例原红测误弹成功，a87修复后绿测通过并经独立Spec复测；Standards无确定硬违规，Source checks41993559481 success。旧money测试默认PDF断言已显式区分格式，首失败保留。测试首Qt平台路径、首PowerShell构建包装返回1、本地probe BOM及桌面直接PS1策略拒绝均保留说明；后续正确环境/启动方式通过，未改系统执行策略。

plan-auth SHA8edb90c8aa77069935ad14b5bb0a0842ebd2c4f754130d494c12feda93a1b546一次捕获9图并逐张查看；新索引471e67f7f604f644d82abfd4ecc21aa6e90c9bfc0ecb87918052fbb96d3f48c3。5张Qt实际类probe（1240×720/960×640、企业选择、报销设置、长路径成功提示），3张真实Excel16输出打印页，1张私有原xls参考；Qt96dpi/DPR1、PDF120dpi。旧14捕获/13最终态保留，累计23捕获；本轮原参考不是产品输出。原xls90%与新fitWide1的参数差异已记录，结构参考不等于同输入逐像素还原。11票及长概要10票横纵均经Excel实际打印成2页，每页表头/合计/审批完整；Python输出在374→a87未变，沿用固定文件哈希。fresh视觉报告feedback-visual-review-01.md正式disposition ship，逐张original查看3用户参考和9图、核hash/尺寸，无material visual finding；英文原生按钮、竖向更紧凑等适配如实记录，不扩为实际EXE全点击/高DPI/所有打印通过。

桌面入口 `C:/Users/22865/Desktop/票据批处理改进验收_20261105/开始验收.cmd`，附固定身份/完整6190校验和合成PDF/OFD/横纵XLSX样例。实际CMD拉起精确02自有PID41800且窗口响应，随后CloseMainWindow正常退出；退出码未取得记null。UIA无子控件，不称实际EXE全点击已验。旧桌面入口保留。私有证据 `paseo/artifacts/invoice-feedback-20261105`，包含前后校验、runtime-feedback02、ABA红绿、Excel打印与9图索引及verification-notes。真实公司/发票样例未提交或公开。

fresh文档报告feedback-documentation-01.md（SHA a51da3b0cedd5eb74a2ce9eb62026209902d97fd590ba953e18379d4571c07e6）确认ordinary extension及证据边界一致，只读且未改系统文件；开工/交接门禁161链接/10锚点均通过。下一步用户从新独立入口验收；本次文档远端head/tag/CI在最终交付回执核对。用户本轮尚未验收；不能扩展为全部Office/打印机/供应商OFD兼容、OCR或官方验真，也不自动合并/发布。旧P0 surface、设计侧车/Platform历史漂移保持原状，未扩改全局UI。

## 2026-11-05 票据反馈第二轮实施中

授权边界修复检查点拟 checkpoint/20261105-invoice-feedback-auth，局部base/rollback 37458974e2d5d098f339f447a9affa977b5018ab。固定374两轴复核：规范无确定硬违规；需求轴发现保存目录对话框期间同授权对象Deny→Grant可发布旧records的P2。已用真实Qt测试复现成功弹窗误出现（aba-red），修复返回后RecordsCurrent检查及DataTask固定batch授权身份/revision，aba-green通过；普通/账号全回归各20P、三构建exit0。分页疑虑经Excel16实际11票及长概要10票横纵各2页、逐页完整表头/合计/审批证据撤回，未据文档猜测改分页。

374诊断候选feedback_01保留（manifest f80f7dcc6ee63b63e6231018d93bb92cdd9b0ca4b2be3778d267c84484f2ee82，EXE07d988213954b79e1d25b63f7e0b4fe7a5a90873a1a9007e87035ca210015ee9，6190项运行前通过、health/install0、Qt19P各），不得交付。完整reader18项首轮17P/1旧测试缺PDF显式格式，补默认Excel数值和显式PDF后money3P；失败日志保留。新运行候选pending，下一步新固定包、精准修复复核和更新9图身份计划；新捕获仍0，旧14保留。本次不改报销Python输出及打印样例，沿用相同哈希证据。

更新检查点拟 checkpoint/20261105-invoice-feedback-direct，局部base/rollback 12ce3c24207f154716b35a28248be39e0e374af0；Draft PR175已建立，整阶段base6a4不变。四组控件独立、默认Excel/可选PDF、无强制核对、多企业抬头选择、底部结果区移除已实现。合并勾选不会清除财务修正；异常在列表提示，缺金额明确指出文件；企业选择取消或授权revision变化不继续保存。模块打包脚本获协调扩围，仅新增固定complete02父包选择，旧P0固定身份保留，无增量模式保留原607组件来源。

本次实际Qt5.9/MinGW5.3 business_engine Release O2编译成功，普通/账号定向测试各19P无skip，独立reader13P，固定父包身份单测1P，手动设计检测[]。首Qt启动缺平台插件路径，修正测试环境后通过；首PowerShell构建包装返回1但EXE产生，随后用subprocess记录实际三构建exit0，不据旧包装结果冒称通过。本机Excel16只读导出初版横/纵样例各2页、原参考1页，文字和金额检查通过；新增长概要分页后最终样例及视觉待核。未捕获新图，已核定9图预算（5Qt/3输出/1私有参考），待固定身份批准一次执行。Runtime仍02，未制作/交付新包。下一步固定源码双轴评审、完整新包身份校验及9图验收；不替换统一版本。

Issue122：用户要求四组操作独立、报销默认 Excel、取消强制核对和底部冗余结果区。新树 invoice-batch-feedback-20261105，base/rollback 6a4bf11d38f22bb3f56ca0e15781524204360628，拟检查点 checkpoint/20261105-invoice-reimbursement-xlsx。依赖 PR169/171，新 Draft PR 目标 codex/invoice-batch-completion-20261104；不合 main、不替换统一外测包。

本阶段完成默认 Excel 报销后端：按用户私有参考结构生成双栏、每页十条明细、汇总和审批区，号码/账号保留文本，金额为数值；可显式选择 PDF 附票。真实样本仅本地只读分析，提交均为合成数据。实际包02的 Python/parser/dependencies 运行源码定向测试12项通过；首次测试发现新增测试文本通过 PowerShell 管道编码损坏及旧测试未指定 PDF，已修正后重跑。尚未新编译、视觉验收或交付，不能把数据测试当界面通过。

Runtime unchanged:516c6882e841e8c1ff126007cca07d2f5eb06a2a；包02及 manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda 保留。下一步实现独立控件、直接生成及企业抬头选择，随后编译、评审和新包验收。新阶段截图0张，旧14捕获/13最终态保留。

## 2026-11-05 票据完整功能02内部验收交付（当前模块入口）

Issue118 / Draft PR171，依赖PR169，拟文档检查点`checkpoint/20261105-invoice-batch-complete-delivery`，base/文档回退67d0dd89217683f75f8b398953a6bacdf4571ce9。当前仅票据独立内部验收，未合main或外发；统一外测0.4.2.1104及Setup入口不变，本包不含main9bd的新年薪/客户整合。用户本阶段验收待反馈，不能把原进销项验收扩大到本阶段。

Runtime verified且本次文档不改变：source516c6882e841e8c1ff126007cca07d2f5eb06a2a / checkpoint/20261105-invoice-batch-pixel-budget，完整包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261105_invoice_batch_complete_02`；manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，EXE1a69596b66bada164baad383f435ddbc1ad26c9ad0f2bcefed9ac22dfac5b70d。新增组件607项清单23ad5176ec1b93b3f64a58e7c82e5ef977e64d036e491bd0269d694d38b56293，37JAR与Python锁/原许可证保留，原JDK release副本随组件附带。Qt5.9/MinGW5.3 business_engine Release-O2，无ffloat-store。旧父04缓存漂移首证据及原清单精确恢复快照保留，未写旧04；01仅诊断候选不得交付。

实际EXE无开发Qt路径health/install exit0，普通/账号同源Qt测试链接实际包运行组件各17P；包内parser/Python/Java/依赖的独立reader16P。源码像素低预算红绿及OFD字符位置2P另列，后者是测试fixture显式字距修正，运行代码未变。包运行前、运行后、桌面入口启动后均6190项P，协调另独立6190项P。Qt测试第一次缺Qt5Test.dll启动失败后补测试工具路径、桌面检测首次路径分隔符比较误判，均保留失败，不冒称首次全通过；实际桌面CMD拉起精确02自有PID46664且窗口响应，随后CloseMainWindow正常关闭，退出码未取得记null，不声称进程exit0。

视觉plan-v3首13图一次捕获并逐张查看，原index31fbfda9164441a170f22f4d3c142c28882fd96688125de1dc124c3519791622。OFD原合成样本未给DeltaX，原点无位移导致叠字；按官方表46语义修正合成字距并独立核72字形坐标，保留原图。获批仅替换1页，PNGd1a16b13cbfa0f6518112c170eee4743095c2cd7fb4309b7fc2bf6485f4f4770；累计14捕获/13最终态，fresh reviewer F1 resolved、disposition ship且无本范围material回归。只覆盖指定synthetic/Qt probe状态，不宣称转换器缺省字距bug修复、真实复杂OFD全面兼容、实际EXE全点击或Office/打印机验收。fresh documenter只读完成finish-documentation-independent-01.md，确认沿用既有原生Operate系统；旧P0 surface、根DESIGN/侧车及Platform枚举历史漂移保留披露，未旁修，仅同步本scope版本说明。

桌面独立入口`C:/Users/22865/Desktop/票据批处理完整验收_20261105/开始验收.cmd`，含固定身份快速校验、完整6190项校验、使用说明及合成PDF/OFD/Excel样例；实际完整校验已P。进入票据处理→票据批量处理：四组成功保存后询问打开，取消/失败/撤权不弹成功；报销/Excel/图片与OFD功能均可试用。扫描票未知字段需人工核对；重复票/购方异常默认计入；报销状态仅人工本批登记，生成不是审批或报销；OFD副本不保留原签名验证效力。

私有证据在paseo/artifacts/invoice-batch-finish-20261104（before/after、desktop02-start、原/补索引、fresh review及delivery-receipt02），未把真实票据写入GitHub。运行516c Source checks41960060691 success；本次文档head/远端tag/PR及CI在最终回执另核，不能据源码本地结果替代CI。下一步用户从独立入口验收，再按新授权协调与当前main整合；不自动合并、替换统一包、客户分发或清理旧包。

## 2026-11-05 独立票据02运行通过、OFD合成字距验收修正

当前模块交付仍待最后视觉复核；拟检查点`checkpoint/20261105-invoice-batch-ofd-fixture`，base/局部回退516c6882e841e8c1ff126007cca07d2f5eb06a2a。本次仅测试与记录，Runtime unchanged:516c6882e841e8c1ff126007cca07d2f5eb06a2a。02完整包Caishui_20261105_invoice_batch_complete_02，manifest d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda，EXE1a69596b66bada164baad383f435ddbc1ad26c9ad0f2bcefed9ac22dfac5b70d；运行前/后6190项均通过。实际EXE health/install均exit0，无开发Qt路径；两Qt测试exe首次缺Qt5Test.dll不能启动，保留runtime02失败记录，补仅测试工具依赖后普通/账号各17P。独立reader使用实际包parser/Python/Java/依赖目录16P（源码脚本与QRC同源），与实际EXE运行区分。像素P2及Standards已获协调独立续审关闭，516c Source checks41960060691 success。

批准plan-v3的13张均一次捕获并逐张查看，index SHA31fbfda9164441a170f22f4d3c142c28882fd96688125de1dc124c3519791622。发现OFD样本叠字，旧文字提取/页数通过不能作为版式通过。固定2.5.1官方源包ofdrw-core TextCode.java说明DeltaX缺省为X方向无偏移，converter TextLayoutEngine亦按delta推进；独立pdfplumber测原PDF文字x0均42.519pt，与原样本未声明DeltaX相符。问题是合成输入未表达预期字距，本次未修改产品或猜测缺省字宽，也不称转换器修复。

合成样本补显式Latin2.4mm/中文行4mm步进，新增独立PDF字符原点断言；旧样本真实红测第二字42.519 vs49.3228，修正后OFD2P通过。旧OFD/PDF/13图及红测均保留。实际02运行组件生成的新两页PDF每页36字形坐标逐个与独立预期相符，最小1页替换计划位于原artifact/ofd-spacing-fix/replacement-plan.json，尚未捕获，待协调核定；不能把样本修正扩大为真实供应商所有OFD兼容认证。

下一步执行获批单页替换、fresh视觉复核、独立桌面入口与最终包复核，文档交付检查点继续保持运行source516c。统一0.4.2.1104/原Setup不变，01保留诊断，父04缓存漂移首证据与精确恢复快照继续保留。

## 2026-11-05 票据后续恢复与图片预算修复（当前模块入口）

用户已恢复OFD后续验收与票据打包；本分支Issue118 / Draft PR171仍独立于main，依赖PR169，未合并或外发。协调核main为9bd2876d1a47378ca1816c61d9fc931765371662，当前统一外测版0.4.2.1104不变；本候选不含该main的新年薪/客户整合，不替换统一Setup或入口。以下为本模块当前权威状态；历史pending条目保留其当时证据。

拟检查点`checkpoint/20261105-invoice-batch-pixel-budget`，base/局部源码回退226e306da99586b63bf1ec3e252af21a9b43c005。Spec独立发现裁后放大漏计整批像素P2：2页1000×100pt细线页各输出1191×4610，而旧版仅累计裁前142920像素。最小真实PDFium红测复现后，整批512M计裁前渲染与裁后输出分配，在create/resize之前检查；每次分配16M上限保持，未通过运行参数放宽生产阈值。隔离测试仅替换模块常量，覆盖两页合计恰好、少1像素及首渲染前拒绝，并记录第二次resize未调用；未跑200页压力样本。红/绿为build/images-budget-red.txt、images-budget-green.txt。

普通/账号Qt本轮各17P、0skip；完整business_engine Release及探针重新链接成功。Python数据首次漏Qt运行目录导致parser不可启动，保留build/data-budget.txt，补实际依赖路径后结果另记，不覆盖失败。原OFD2P与金额3P在226的适用证据保留。NOTICE纠正jlink release不含vendor/+9完整身份，组件新增原JDK release副本；37JAR未变。打包脚本按最终program路径去重，独立模块范围与像素口径写入README。

Runtime pending: 新02。已生成的01仅诊断候选：source226e306da99586b63bf1ec3e252af21a9b43c005，manifest3d34e9ea01618f1918c35fbf58f204055fd3b6ad5dbf5923b134a4e0334f4652，EXEf17b631749c4552e66d3ed4b24388061c9f53046cc532f27e62bc072ca1286fa；运行前6189项通过，但尚未运行且有上述像素缺陷，不交付。父P0-04原manifest10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc未变，恢复时只有sitecustomize.pyc漂移，5582/5583一致，不能称全通过。已按协调许可在新parent-exact-recovery目录逐项恢复原5583精确快照，唯一缓存取旧P0-03同原hash5ed0bda1cff461bc6e80d3fffd97cefde27a7b317db53cc118b15cbece9013c0；旧04未写。失败/来源/恢复收据保留在paseo/artifacts/invoice-batch-finish-20261104，不改旧清单掩盖漂移。

新截图仍0，13图计划需更新修复源码/EXE/helper/组件身份并由协调核定后捕获。下一步固定本修复续审，另组02完整包，包前后核验、真实runtime和预算视觉后准备独立内部入口；不得借用统一包外测授权。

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

## 票据批量处理 P0 源码候选 · 2026-11-03

用户已批准[Issue113方案](https://github.com/jmgim6276-arch/caishui-suiyue/issues/113)，实现跟踪[Issue115](https://github.com/jmgim6276-arch/caishui-suiyue/issues/115)。本模块分支 `codex/invoice-batch-p0-20261103`，开发 base/源码回退 `67d231b0dda8832ed355904dede0a733c74b10b6`，检查点 `checkpoint/20261103-invoice-batch-p0-source`。按协调 ACK，Draft PR 叠向 `codex/report-word-portrait-20261102`、依赖 PR167 及其未合入链；不是 main 合入或客户发布。仅改私有 PDF panel/worker、定向测试、专用打包脚本及本节/PRODUCT 票据段落。

本次实现队列多选/拖入/移除/单项排序、逐项错误和重复内容提示、默认保留重复、源文件 SHA256 凭证、授权指针与 Revision 检查、真实文件进度/取消、打开结果、原页方向禁用；原有 A4 2/4 页拼版保留。智能裁剪默认关闭；开启时取全部页面对象边界并保留 12pt 留白，旋转、批注、边界不明或无明显空白明确回退原页。未按文字识别猜测发票区域，未修改输入。报销、Excel 明细、OFD 转换及票号/购方识别仍是后续阶段。

实测：新增 worker 10P（含印章/二维码形状/多票边界及旋转回退）、原 PDF 11P；普通/账号 panel 各 7P（包含 Qt init/cleanup，实际功能槽各5项），覆盖坏文件恢复、排序、重复保留、撤权再授权和替换对象、文件检查后变更及旧生命周期。Qt offscreen 字体目录警告属于非视觉 helper，不能作为界面视觉通过。首 helper 缺平台插件路径导致启动阻塞，仅终止自有进程并显式设置插件路径后复测通过。新脚本 PowerShell UTF-8 BOM 修复后语法检查通过；尚未实际打包。

完整 business_engine Release -O2 / Qt5.9 MinGW5.3 i686 编译 exit0，无全局 -ffloat-store。本轮 EXE SHA256 `b39c1489b215a39bae90c4b7a7b39e350bbb61f3499510a9aae756e8a309bdb2`，PDF batch worker `451fd7b45d05c89e8625fc0ab09d7ab3889bdbbd4aa91911e3a77582a158299e`。运行状态 `pending:checkpoint/20261103-invoice-batch-p0-source`；拟新独立包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_01`，没有预填新清单身份。构建证据在 worktree `build/invoice-batch-product/build-exit.txt`、panel/account results、worker `legacy-regression-02/results.json`；新增10P为本轮真实运行输出。

父包/完整运行回退固定 `Caishui_20261102_report_word_portrait_01`，Runtime source `a85c157685cb8303b810cbc50bbc651ee923af57`（不同于67d文档head），manifest `ee04c03d6d248c94cc505496c6ce67fc94cc011d879effd6b6614bb0237f0a54`，EXE `e4f9279ff4aa6761d1d36653699610220bf0d0faf0931bdf7b8edf7e885be9fa`。父包5581项已通过本轮 before，凭证 `C:/Users/22865/Documents/paseo/artifacts/invoice-batch-p0-20261103/parent-before.json`。专用脚本仅替换本模块主EXE/worker，其他父清单项逐一核同；保留父包数据503/PR156与外部Edge依赖。

下一步：固定远端 Draft/head/tag，协调两轴审查；再核定1248×828、1360×860及合成PDF精确页单的视觉预算，完成实际界面/输出内容核对、完整包前后固定身份和启动验证，再交内部试用。当前未截图、未完成视觉、未交付、未获本模块用户验收；不借用原模块的视觉或全产品验证结论。协调thread `01a157d5-3dae-77d0-a7fa-9a2c58db1c86`，模块thread `01a162ad-1517-7df3-bf4f-2f8cf51aa973`。

### P0 审查修复候选

本节更新上一候选状态。首候选 `1127848d6e702d334e2c06fb5f155d07f1b567b5` 已提交 [Draft PR169](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/169)，Source checks 实际 success（run41615992793）。两轴审查发现批注印章在 N-up 中丢失、坏文件阻断有效项与打包复制后未核固定身份三项。新检查点 `checkpoint/20261103-invoice-batch-p0-review-fixes`，base/局部源码回退1127848；该回退含已知问题，不能作为修复完成版。原开发base、PR167依赖和完整运行回退不变。

修复：N-up 在最终输出前逐页检查批注，对任何批注/印章/表单明确拒绝，提示使用原页；Stamp/Widget/FreeText 原页外观流保留，Widget 直接字段值及对应文字外观定向核同（不声称完整交互式表单树/编辑兼容）。坏文件保留错误行，默认所有有效项勾选、所有重复有效项保留，参与数量/页数和不参与数量明确显示；只有用户勾选才排除有效项，追加、重排、移除保留同条目选择，参与0拒绝生成，选择变化取消任务并使旧结果入口失效。纠正首候选“先删除坏文件”的契约，PRODUCT与试用说明同步。打包复制后及写清单前将两目标EXE与Expected固定hash对照，任何漂移保留失败目录并拒写manifest。

红绿证据：`build/invoice-batch-worker/annotation-before.txt` 真worker印章反例首败；`build/queue-review-red/results.txt` 用112旧header+新增契约测试复现坏行阻有效项；`build/package-race-before.log` 用112打包逻辑、控制Copy-Item后篡改目标worker复现仍写manifest，修复 `build/package-race-after.log` 明确拒绝且无manifest。测试目录是隔离故障证据，不是运行包。

修复实测新增worker13P（含加密/OFD隔离、50MiB/100MiB/101文件边界）、旧PDF11P；普通/账号panel各8P（含init/cleanup，功能槽各6），`results-review.txt` 记录。完整业务版重编exit0，EXE `4b31a5e68219effba841b5820545bb00b895da5f1481b0ec2902e03ac0ebfb22`、worker `7def8409ca018acfcf64e4d1983f972a7db8a1b10856ba7692627cc99f13250f`；文档门禁161链接/10锚点通过。Runtime仍pending，新独立候选拟`Caishui_20261103_invoice_batch_p0_02`，未预填清单hash。

旧01已生成但未运行/未交付，绑定112、manifest `8629844dc80344b1a600ffff47d495e0aba11d3d6f062e66b6df16ed54719176`、5583项，只保留诊断。首视觉计划2主窗+7PDF共9图因审查阻断未获放行，实际0捕获；包外helper只做无截图几何验证（外层滚动0/操作按钮均可见），不能冒称视觉通过。下一步复审固定修复SHA，更新同预算身份、获核定后检查视觉，再02包前后清单/启动/输出验证并交内部试用。未合并、未发布、未用户验收，干净Windows/全产品未验。

### P0 错误定位修复

协调两轴已关闭 d28569f5a3584f00ab64ccb17f2f93e3b706731c 的上述三项，Spec独立复跑worker13P和两panel各8P；Standards检查受控打包证据但未独立重跑。另发现参与列表过滤后错误序号未回映：原列表[坏文件、正常、批注]会错误指向第2项。本检查点 `checkpoint/20261103-invoice-batch-p0-error-location`（base/局部回退d285）修复所有逐文件失败为结构化fileIndex/page，UI经jobRows显示原行号、文件名、页码；覆盖取消勾选、重排和相同路径重复项。

新增测试在原d285真worker上失败（`build/invoice-batch-panel/results-index-red2.txt`）；第一版测试误选隐藏组合框导致测到原页模式，已保留首失败记录并修正为点击真实2页单选按钮，该首失败不算产品反例。修复后普通/账号panel各9P（功能槽各7），worker13P，通过并重编完整业务版exit0。EXE `cdb8b45a6fe3b10f18d7dd182d0f21e9d34a366387e01fadacea7cd858507ceb`，worker `77533ed76e33e64f590070f9e2d92f21abd3ce4d3d255b187bdf5f611721086e`。

Runtime pending本检查点；拟03独立包。02绑定d285/manifest `bff9388447723218e1d43124952d022b97745538dd445f7c6689359b14ed699a`，5583项before通过，未运行验收/未交付，仅保留。d285远端Source checks run41623380711实际success。累计仍0截图，9图预算未放行；下一步固定本修复审查、同预算更新身份，完成03前后核验及视觉/实际启动后交试用。完整回退仍已验父包a85/ee04，不能把局部回退d285称最终合格包。

### P0 可见内容裁剪修订

当前检查点 `checkpoint/20261103-invoice-batch-p0-visible-crop`，base/局部源码回退 `c2be69934ddb95031665457620d3fce3e6841845`。实际样本暴露整页白色背景和已有紧CropBox使旧对象并集裁剪全部回退；新增144 DPI非纯白像素检测，交叉核对对象与文字范围，向外取整留12pt，保留内容流。已有紧CropBox但大MediaBox时规范到原可见区域。旋转/批注仍回退；单边2048pt、单页8M像素、整批512M像素上限明确回退，取消/撤权可终止子进程。

实测worker17P，普通/账号panel各10P（含init/cleanup，功能槽各8），新增200页裁剪中取消/撤权；完整business_engine Release -O2构建exit0。EXE `8152c5d4835e2c79d3358883a17057f4f4bff0dad8b6a419de80cb7a35c20407`，worker `73198a358dad675d059a2002e3f337e6acc6af6bdc546067bda99175d48973ad`。白色背景反例在旧worker失败后修复；覆盖浅灰细线、小字、透明图像、非零裁切框及超大页回退。4份私有原样本中2份页面面积约减少51%，另2份已紧保留；Poppler独立144/216 DPI共8次原CropBox可见区与输出像素完全相同，字符和原文件hash保持。只在内存比较，未保存/查看新页图；证据包外 `user-samples-private-03`，不提交客户信息。

Runtime pending新检查点，拟独立04包；03绑定c2，manifest `5b86ee46eb8644724a10bf344c1ea0ba836cb623bc41d4f608064e14c9d53fbd`，仅保留未交付。c2远端Source checks run41625580648 success，协调已关闭原定位问题；本裁剪修订仍需固定head审查。累计0捕获，原9图预算更新身份后核定。下一步审查新head、完成04完整包前后固定身份校验、预算内视觉及实际启动后交内部试用；父包完整回退a85/ee04保持。未合并、未客户发布、未用户验收。
### P0 独立04试用交付记录

文档检查点 `checkpoint/20261103-invoice-batch-p0-trial-delivery`，base/文档回退 `c42c2425ec5dc594df049740e9db620edfd0066b`。本次仅记录交付与局部surface契约，修正上一段worker hash誊写多一个d；业务/Runtime仍c42。原父包及统一入口不替换，PR169仍Draft叠PR167，未合并或客户发布。

内部试用入口：`C:/Users/22865/Desktop/票据批量处理验收_20261103/开始测试.cmd`；附试用说明、合成PDF与只读完整校验。完整包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_04`，manifest `10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc`，EXE `8152c5d4835e2c79d3358883a17057f4f4bff0dad8b6a419de80cb7a35c20407`，worker `73198a358dad675d059a2002e3f337e6acc6af6bdc546067bda99175d48973ad`；配置、资料503/PR156、外部Edge依赖与父包固定来源保持。

本轮04 before/after各5583项、父包before/after各5581项全通过；桌面完整检查5583项通过。实际包仅带包内DLL的清环境health及install exit0，worker17P；149文章/1506合同可读，合成财报完成财务/税务HTML和PPT四导出。桌面入口实际启动04精确EXE，PID39824主窗有响应；测试后仅对自有PID执行Stop-Process受控终止，不宣称正常用户退出。首次精简PATH找不到powershell，已改桌面cmd为系统绝对路径并复验通过。桌面原生自动化两入口均native pipe unavailable(os error2)，真实点击流程没有自动复核，交人工试用；不以probe冒称实际EXE操作。

c42本轮worker17P、两panel各10P、旧PDF11P；完整构建exit0、Source checks run41632271169 success。旧PDF首次parser路径误写失败，修正实际pdf-parser.exe后11P；初打包65位誊写hash在建目录前被校验拒绝，正确hash后04成功。首失败均保留。前序测试/审查只适用各自历史提交。

协调两轴c42无确定新增缺陷，独立Spec worker17P及15组合成浅色细线检查通过。plan04 SHA256 `8e441667f4375cb385e2a50883095883b1283071fe8aef72f18093fdd8f8a9bb`批准2主窗+7PDF，实际9/9无重试；独立fresh视觉review disposition ship，无P0 material finding。范围限96DPI/DPR1 probe主窗和合成页；Poppler Symbol/ArialUnicode警告已披露，样张文字可读；不认证真实扫码/高DPI/全状态。固定原plan保留捕获前0状态，最终index和receipt明确9/9消耗。局部契约见 `.impeccable/surfaces/app-invoiceprocessingpdfpanel-h.md`，历史DESIGN/侧车漂移未修。

证据根 `C:/Users/22865/Documents/paseo/artifacts/invoice-batch-p0-20261103`：`delivery-receipt-04.json` SHA256 `222c263a47e3cbcf1b87ec231f28b7fd6f56c2389d9980188fbf3a3621533096`绑定桌面全文件/运行/测试/9图证据；`candidate04-before.json`/`candidate04-after.json`、`parent-before.json`/`parent-after.json`、`runtime04/`、`visual-capture-04/finish-review-independent.md`。私有票据只留本地。01/02/03候选仅留追溯，不交付。

完整回退父包 `Caishui_20261102_report_word_portrait_01`（Runtime a85、manifest ee04，完整值见上）；源码回退按原67d开发基线或c42文档回退分别标明。协调最终独立复核04全部5583项bytes/hash无差异、桌面5文件和证据共43项hash全通过，核定固定c42包可供内部试用。下一步核对本次文档远端head/tag与实际CI后交用户P0试用；用户尚未验收。P1识别/Excel、P2报销、P3格式转换继续待办，重复/购方异常提示但默认全计入规则留给相应阶段。新包未验证干净Windows及全产品回归。
## 票据批处理后续 · 2026-11-04 完成后查看弹窗

用户明确四组生成完成均询问是否打开，并要求继续报销单、Excel明细及OFD转换。关联Issue118（续113/115），新独立树/分支invoice-batch-completion-20261104 / codex/invoice-batch-completion-20261104，base/源码回退5ac2767cecc55350d6e98cdd810b781b17f36272；拟checkpoint/20261104-invoice-batch-completion-prompt，Draft叠PR169未合链。协调认领私有invoicebatch*、panel/worker/测试/打包，以及必要.pro票据注册块，不混账号或全局样式。

新增四组共用私有完成对话框，当前PDF合并在原子发布成功并刷新状态后接入；一次询问打开查看/暂不查看，拒绝仍保留结果；失败/取消不弹，撤权或旧代次关闭且不执行打开。其余三组随下一阶段实际输出接入，不以共有函数称三组已经完成。进销项直接HTML范围不变。

Windows原生普通/账号panel各12P（含init/cleanup），实测拒绝、接受、过时、失败、取消和真实发布。新增弹窗在Qt5.9 offscreen字体缺失环境show阶段崩溃，gdb/分段定位记录在build/panel及debug-panel；同二进制Windows平台12P通过，移除诊断代码。没有把offscreen失败称产品已修，也未用它证明视觉；本阶段新增截图0，待固定身份最小弹窗计划。

Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，父P0完整04/source/manifest/入口保持上一节已验身份，新功能尚未重建完整包。下一步固定首阶段head/tag/PR，继续文本票据识别/核对和Excel导出，再报销和OFD；最终统一完整新包验证交付。旧04不覆盖；本轮继续实施不是P0用户验收或合并授权。

### P1 识别核对与 Excel 源码阶段

Issue118 / Draft PR171，检查点 `checkpoint/20261104-invoice-batch-data`；base/源码回退 f4a02dd8be733cead47738fc51b19f70eb9bf3c2。新增私有文本PDF位置识别、可编辑票头/商品/参与选择，原文和字段位置保留；未知为空，重复票/购方异常默认计入。当前识别针对数字票常见文本布局，传统票及扫描票未宣称完整自动识别，未识别可手动补全；同文件多票号要求拆分。

真实XLSX按导入记录一行，29/19字段独立设置，首商品/全部商品横向展开，最多5自定义列；长号文本、金额数字、固定值防公式解释。核对修改保留，来源变化拒绝输出。私有Python任务由Windows Job限制子进程生命周期，取消/撤权/旧代次无发布，验证后同卷目录原子发布并接入共用完成弹窗。

实测普通及账号原生Qt panel各14P（含init/cleanup），新增实际parser→脚本→XLSX发布、篡改来源拒绝和人工核对；Python6P覆盖合成PDF字段、折扣空列、长号/动态列/固定值、限额与一分钱差异。开发流程161链接/10锚点通过。截图0；不是视觉或完整包验收。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，04与父包身份不变。下一步提交远端检查点并继续报销PDF/Excel及图片/OFD转换，再构建独立完整包。

### P2 报销源码与 P1 验证补充

检查点 `checkpoint/20261104-invoice-batch-reimbursement`；base/局部回退196f2b7626f763c6ad8cde5871e825df69d52444，Issue118 / Draft PR171。报销按同一参与快照生成PDF封面、明细、页合计、四审批区及原PDF worker四合一附票，可选真实Excel封面。重复记录各计一次、多商品不重复累计，购方异常提示；缺失价税合计拒绝生成金额不明报销单，用户可核对补全。报销状态仅手动本批登记，更改队列清除。设置支持方向、概要、公司/人/部门/日期/事由/银行/账号/核定额，申请金额与附件页数按参与记录计算。

P1新增原始字段/商品快照和导出单元格来源、初始值、采用值注释，以及自定义列右键删除。独立openpyxl逐格对照合成预期、长号文本/数值类型、负折扣和固定内容。Python共10P，新增报销重复/取消参与、缺金额拒绝、11记录分页/负数；普通及账号原生panel各14P，均本树重编运行。首次独立reader测试把空字符串预期写为None，保留失败并改为真实空字符串语义后通过。此为程序/内容检查，视觉仍待预算固定，0截图，不称版式完全验收。

纠正P1时间顺序：196文档提前记账号14P；首次运行误用普通exe名，第二次漏MinGW运行路径无输出，最终精确account-test.exe及Qt/MinGW PATH复跑14P exit0，证据build/account/results-p1-runtime.txt。196 Source checks run41770406200 success。不改历史提交，不把先前环境失败当通过。

新增依赖锁app/invoicebatch-dependencies.json：reportlab4.0.9/pypdf4.3.1及chardet5.2.0，以本地独立目录加载，保留许可证和可替换源码；Pillow/typing_extensions/XlsxWriter复用原包。尚未写入旧04。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b；下一步图片/OFD真实转换与边界测试，最后完整新包及视觉验证。

### 千分位金额与商品追溯修复

检查点 `checkpoint/20261104-invoice-batch-money-audit`，base/源码回退737b228e9d5d30a1e6bd614cbe1fe5b2accf6aef。协调Spec在196发现真实PDF的12,000.00被截为12；737仍受影响，两个源码阶段均不得交付。当前真实PDF链红测复现后改为完整金额token解析，合法三位千分组、负数、括号、人民币前缀/元后缀支持；非法分组、非人民币符号、额外单位/后缀不猜。未知金额保留空与核对提示。

商品使用稳定标识，人工编辑保留原来源页/y，新增获得独立id；XLSX新增商品修改追溯表，按id记录逐字段初始/采用值及新增/删除状态，重排不串来源。独立测试3P：真实PDF→12000→openpyxl数值12000→报销PDF12000.00，金额token正反例及商品增删重排追溯对账。证据build/money-red.txt与money-green-final.txt；原测试没有覆盖千分位，不能称旧阶段无缺陷。

本检查点只修上述模型/导出/核对与测试；图片工作区尚未提交，未将其作为本检查点证据。Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，旧04不改，截图0。下一步固定修复复核，继续图片/OFD及完整包验证。

### PDF 图片源码阶段

检查点 `checkpoint/20261104-invoice-batch-images`，base/局部回退6b8b6b95c87cdb1b0299b43b22463f76fe396c62。复用原包PDFium在私有Python进程逐页渲染，PNG/JPEG、宽2382/1191、可选外围留白裁剪，文件名含导入序号/原名/页码，重复不覆盖；200页及单页16M/全批512M像素边界。共用暂存校验/目录原子发布和完成询问，打开为输出文件夹。授权切换清本次核对缓存并停止私有任务，启动合并检查全部任务忙状态。

实际Python数据11P（含图片尺寸、裁边、两格式与重复命名），另金额追溯3P；两原生panel各15P，新增真实商品编辑模态操作验证id/来源页未丢。构建与测试在build/panel、build/account、build/data-tests-images-final.txt。仍0新截图，未将尺寸/容器检查当视觉保真。协调已按固定6b8独立13P关闭千分位P1与商品追溯P2，旧196/737不倒写通过。

OFD仍下一阶段；独立Java/Maven工具下载遇HTTP/TLS/中断，保留日志并按官方摘要核验后才使用。Runtime unchanged:c42c2425ec5dc594df049740e9db620edfd0066b；旧04不改。下一步OFD真实离线转换与独立内容核对，再最终完整包和预算视觉。

### OFD 转换与四组流程源码阶段

检查点 `checkpoint/20261104-invoice-batch-ofd`，base/局部回退0b98abb9865b6090e49561157bdfc8d936c8b47b。OFD按钮另选文件及输出目录，经压缩包/路径/XML/资源边界检查后调用固定ofdrw2.5.1 + PDFBox3.0.8，生成独立PDF目录并询问打开。拒绝越界、外部资源、缺失资源、脚本/SVG、加密及超限；不上传本地票据。转换副本不保留原OFD签名验证效力，真实供应商复杂字体/签章兼容性未全面验证。

离线37个runtime JAR的版本/SHA256/许可证记录在app/invoicebatch-ofd/dependencies.lock.json；Maven原树及各原pom/notice留完整组件目录，JSON旧20141113由20240303 Public Domain替换并实测。UJMP LGPL3独立可替换jar及源码jar/许可证保留；Python的reportlab/pypdf/chardet与原包Pillow等依赖按前锁。Temurin17.0.21+9 x64官方ZIP SHA256 98518ecf554465057ee5509462631deeee374bc368c12a411d225cd29381f84b，jlink生成私有JRE，保留GPL/Classpath/assembly及来源；Maven3.10.0工具ZIP官方SHA512核验。首次网络403/TLS/断流和Maven插件解析失败均保留，续传校验与镜像解析成功后才使用。仅内部候选，非客户分发批准。

实际Python数据11P、金额追溯3P、OFD2P：手写合成OFD经独立ofdrw/PDFBox转换，再以pypdf核中文、金额、两页及物理尺寸，以PDFium/Pillow核红色印章图像；拒绝坏包/外部引用/缺资源/脚本/超页。首提取测试因固定字距产生空格失败，改为忽略提取空格后对照完整字符，非删除文字或改预期金额。私有原4份PDF本地货币基准、重复/购方提示、openpyxl、报销及源hash均通过，私有值/文件不入GitHub。

普通与账号原生Qt各17P，包括识别核对→Excel、报销、图片、OFD四种实际生成后各一次弹窗/拒绝保留，以及80份OFD处理中取消/撤权无发布且暂存清空。文件选择器由测试程序设定返回值，不冒称真实Windows选择器点击；早期helper误判Qt5.9 DirectoryOnly导致等待/一次错误目录，已纠正，首失败日志保留。并行账号首测暴露Windows退出后的短时文件句柄，任务Job退出后只对本次临时目录有界重试清理，普通/账号再测17P。授权修订变化不复用旧核对缓存。完整business_engine Release构建已exit0；最后SVG拒绝规则有独立2P，资源打包重编随后完成，最终EXE/完整包身份待下一阶段固定。

新增独立完整打包脚本scripts/invoicebatch-package.py，固定父04 source/manifest/5583项，验证源与复制后各文件、组件清单与新EXE，拒绝覆盖旧目录。当前Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，旧统一入口不变；此轮用户三项main整合明确排除票据169/171，本树未合新main。Impeccable机械检测[]，原设计侧车漂移未扩修；新增截图0，拟固定13图计划待核。下一步固定源码/两轴复核、重编最后资源，完整新候选前后核验、13图预算验收后交用户独立试用。

### 最终任务退出确认

检查点 `checkpoint/20261104-invoice-batch-termination`，base/局部回退6bc79faeeb86e93a8aac6c794153bfbe698fe3d0。Windows Job结束必须实际查询ActiveProcesses为0后才允许发布；查询失败或1秒等待超时明确失败并保留诊断暂存目录，取消同样不伪称清空。已停止进程后的短时文件句柄仅对本任务目录有界重试，仍不能清理时记录并保留诊断。未人为注入操作系统Job查询失败，异常分支为静态检查；实际取消/撤权回归普通与账号各17P、0skip。

最后QRC资源及business_engine完整Release重编exit0，EXE SHA256 f17b631749c4552e66d3ed4b24388061c9f53046cc532f27e62bc072ca1286fa。实际同源MainWindow对象探针在1248×828和1360×860、96DPI/DPR1均无外层滚动且全部动作在视口内，尚0截图；不是打包EXE自动点击。Runtime仍unchanged:c42c2425ec5dc594df049740e9db620edfd0066b，最终独立包待本提交后生成。下一步固定本head、组件清单和13图计划，完成新包前后核验与有限视觉，旧入口保持。
