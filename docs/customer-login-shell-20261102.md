# 启动登录与我的页面

[Issue109](https://github.com/jmgim6276-arch/caishui-suiyue/issues/109)、[反馈Issue110](https://github.com/jmgim6276-arch/caishui-suiyue/issues/110)，父105。用户11月2日要求整体页面打开前先显示独立登录/注册窗口，按现有蓝白风格重排参考图；“记住密码”保留名称且勾选后免重复输入，意见保存后台。原一次24小时试用、两台固定设备、后台开通/续期/换机/重注册核实规则继续适用。

固定base/源码回退44407af5052ccf56292f1d4b1a36eb52f8ed5440；新树customer-login-shell-20261102，分支codex/customer-login-shell-20261102，Draft叠codex/customer-management-report04-20261030/PR165及其报告04前序依赖。不包含后来的年薪或报告Word方向修改。服务固定345314934a243a266889b0eebf2c71e75c5444f4/[Draft PR111](https://github.com/jmgim6276-arch/caishui-suiyue/pull/111)，叠PR106/41；协调已完成该服务两轴审查，无确定P1/P2或规范硬违规，独立24P，开发者全68P。旧429并发异常原因未定，服务文档保留，不宣称已解决生产并发。

## 可观察行为

账号构建进入AccountSessionFlow，只有服务端验证后的正常身份才能创建MainWindow、UpdateClient、BusinessAnalysisController。失败/取消不闪出业务主窗；记住登录的启动先在登录窗口核验。主动退出有保存提示，可取消；确认后撤销会话，销毁整套旧controller/window/client，回到新的登录窗口。401也销毁旧工作区，上一账号未保存的输入与结果不进入下一次登录。关闭实际主窗结束本次流程，观察主窗Close事件，不依赖其他辅助窗口是否仍存在。普通非账号构建维持原启动路径。

“记住密码”只持久化当前用户DPAPI保护的可撤销refresh凭据和手机号，不保存明文密码/access/support token。取消勾选立即清除原落盘refresh和手机号，当前内存会话可继续用；下次启动需密码。重新勾选可保留当前有效refresh；退出移除refresh且保留installation/device身份。协议迁移及先消费后刷新规则保持。

首次到期/待核实/待开通的密码验证可取得独立15分钟support凭据，只有状态、反馈、客服二维码及返回登录，不构造业务主窗/登记设备/授业务。仍有效普通会话的期限过期也能求助；续期/停用/换机等撤销由后台校验，support不刷新、不落盘。密码只在正常登录转短凭据的当前请求链内临时保留，结束即清除。

我的页四项为账号、状态、到期时间、版本，下方意见区显示200 Unicode码点计数（emoji按一个计）。空白/超长不能提交，不截断；每次内容变化生成新submission UUID，失败保留同文本和UUID，服务确认201成功才清空。重复点击在请求期间禁用，网络丢回执重试回到同一后台记录。后台原文/归属只读，客服只处理状态与备注并追加审计。财务文件、报告、路径及设备主机名不会自动加入反馈。

页面保留售后图、设备名额说明、刷新状态/本地文件/退出，无旧直接改密或客户自助释放设备。登录前公共客服入口只有二维码与咨询说明，忘密/第三台换机能联系到客服，不展示账号资料或提交未认证反馈。私有account.qss/qrc只作用账号子树，没有改MainWindow/WorkAuthorization/moduleIds/全局样式或业务算法。

## 图片与本机副本

当前地球与客服二维码来自用户提供的两张原图，原像素不修改，仅嵌入来源元数据；运行时QPainter只显示固定source rect。原图含私人内容，留在ignored私有素材及本机内部包，不提交Git或公开截图。可用LocalAppData/CaishuiAnalysis/account-images/logo.png、support.png替换独立整图，无需改认证代码。既有字体图标仅作开发缺图fallback，交付候选须包含真实私有素材。

新包将继承固定报告04program资料/worker/PPT环境，另置新目录，服务及账号壳固定SHA。仅LOCAL_REHEARSAL main改用LocalAppData/CaishuiAnalysis/customer-login-rehearsal-20261102/desktop-account，生产仍用原per-origin路径。同用户首次准备从旧03只读SQLite backup（含WAL）+受保护owner凭据/DPAPI复制到独立临时目录，迁移仅在目标，经原19表计数/权益试用/密码hash保留布尔、schema/integrity/foreign key、源前后hash与ACL验证后seal并原子发布。已有完整目标只复用，缺件/失败保留隔离残留，不覆盖重导入或重置trial。

新旧服务库与桌面凭据独立，同origin不跨库共写refresh。18787已占用明确拒绝，不停止已有实例。迁移允许新增3条content type、12条默认模型permission、3条migration元数据，原元数据逐行不变，其余原表计数及权益/试用/密码hash保持；未将合法追加当成账号变化。源03主动运行验证时产生的正常变化另记，不能把它说成只读核对。此副本仅当前电脑/Windows用户，不是生产迁移或跨电脑迁移保证。

协调复审发现已有目标缺桌面DPAPI会静默作为新安装，原14项2F已保留。现发布前总有有效DPAPI，源不存在时只初始化未登记安装身份；seal绑定稳定origin/installation/secret摘要，后续缺件/损坏/身份变化拒绝复用，不从03自动重导入。不能锁死整个DPAPI文件hash：refresh、退出、remember变化必须允许。新增22P与真实Qt/Python DPAPI互通、Qt实际token/remember/logout写后seal继续有效证据见当前版本顶部；旧12P仅为前阶段，不能当作覆盖此P2。新local02需使用修复后的固定head，01保持失败证据，不改包内文件补漏。

## 实测与待验

Qt小helper69P/0F为中间证据；最终完整business_engine/account_client helper86P/0F，包括生产RunAccountApplication的失败登录、单主窗、取消/确认退出、销毁输入、重新登录、正常关闭、启动取消及后台401，以及登录前公共客服。真实WinHTTP/DPAPI、记住/取消/恢复勾选与重启、双设备保B/第三台限制、5000字符密码/64KiB预算、support/反馈丢回执重试均通过。合成Excel实际解析/分析、财务和税务HTML/PPTX四报告重新导出并确认退出后文件保留，收据build/customer-v2-verification/e414da8babad/receipt.json与local-reports.json；0图。单纯编译壳不替代完整业务构建，没有生产服务/云端容量结论。

prepare定向12P：真实WAL备份、19表/权益/hash保持、迁移与备份失败不发布、已有目标不覆盖、端口占用、源锁冲突、seal与实际schema不符、路径重叠拒绝；额外/错误codename即使数量相同、原元数据被修改也拒绝发布。新增自然键仅accounts的customerfeedback/customerfeedbackaction/supportsession及各add/change/delete/view权限、0004_customerfeedback_customerfeedbackaction_and_more、0005_alter_customerfeedback_device_supportsession_and_more、0006_supportsession_device_release_count，逐项写回执，不只核总数。实际旧03副本迁移尚未执行，当前旧实例占18787，不接管或终止它。

失败证据均保留在ignored build：首Qt缺DLL退出0xc0000135（补正确MinGW运行依赖后执行），两次68P/1F源于测试读取DPAPI后未关句柄阻止原子替换；关夹具句柄并仅手机号变化时保存后69P。完整流程旧测试modal.done未触发真实按钮、主窗关闭等待超时，改真实按钮驱动及独立Close观察后通过；help布局返回按钮曾超出760高，紧凑四列后几何通过。prepare首轮与外部18787冲突；测试改用隔离随机端口后，fixture未关SQLite连接又阻止rename，显式关闭后9P。未提高重试或降低旧断言。日志以首次/diagnostic/fixed命名区分，不覆盖失败。

Runtime pending:checkpoint/20261102-customer-login-shell-api。尚无本轮视觉截图、独立审美复核、新完整包/实际入口或旧03前后隔离验证；不得把上述86P称为这些已完成。下一步固定源码head送协调审查、明确六图计划后一次批量验证，完成skill要求的fresh finish reviewer/documenter，再新包固定身份前后校验和实际运行。服务345实际CI两项success/一项failure，失败job125092716938为旧并发注册429/429与201/409不符，原因仍未定；并非计费未启动。旧local03全目录回退不变；scm.uf-tree.com仅后续目标，未部署/DNS/生产迁移/合并/客户发行。远端checkpoint能力限制沿用已披露例外：本地annotated tag与远端同SHA checkpoint分支分别核实，分支不是远端tag。

以上是前阶段记录，后续进度由下节及current-version顶部取代，不把历史“尚无截图/实际副本迁移未执行”当作当前状态。

## local03最终视觉与实际运行证据

固定应用及包源码f254206a8715f423868695a5c6e7152e1561ca24，服务345314934a243a266889b0eebf2c71e75c5444f4；应用该head三项实际CI success。协调已独立核prepare22P、关闭身份保持P2；f254提示/页脚源码续审无确定新缺陷，85P为开发者实际运行，不冒充协调独立GUI/报告复跑。

首轮6图和fix报告保留。批准后的第二轮5图一次完成，索引`.impeccable/review/login-shell-20261102-round2/index.json` SHA2568c1180f31fc63d78132ded1ce62e43c0f782ab9df4970efb4f9a702787742ff0；helper07e237e1b991e6ea653ac2c196a715d64f99dabc3340f212ae27626a180befa5。公共联系图复用SHA92329b49ccc00f4d64f9aae89b74a7b59ca1539b7ac8be1fe11df2417d80625a，代码/布局等价证据不是新像素测量。总11图/最终6状态，预算结束；原reviewer第二轮ship仅F1/F2：返回按钮完全可见、提示色#596572对白5.95:1，五图无可见回归。新[表面说明](../.impeccable/surfaces/account-login-shell-20261102.md)记录局部实现与系统漂移，未改全局DESIGN/侧车/历史表面。

新包`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261102_customer_login_local_03`，manifest bfd10ce8db508c5eaa450708f6fa54cb77b62759baa7888f9ed1392f35c76207，EXE adce822fe99cd7cf725a432fa1a2c5c4f06bb7610a58d41db7285b43cb23ac20，5619项运行前及初次运行后均通过固定身份/bytes/hash检查。构建/资料/worker/PPT/503基线见当前版本。local01/02冻结保留，无覆盖或以改manifest抹去失败。

用户正常关闭旧03后，确认旧client及18787 listener消失，再建立原DB/WAL/owner文件/DPAPI基线。包内prepare实际复制旧03并仅迁移新state，19表保留、合法新增自然键、完整性/权益/密码/设备身份均P。包内START真实启动新client22280与owned service7096，OS标题“财税分析工具 · 登录”、Responding=True；实际后台login及CSS均HTTP200。当前登录窗口仍运行，桌面新入口已创建但尚未从它重开；没有用smoke/helper或splash替代真实窗口启动。

| 私有运行回执（build/runtime-03-evidence/） | 已取得结果与边界 |
| --- | --- |
| prepare-actual.log、actual-entry.log、actual-http.json | 真副本准备、包内START启动、后台login/CSS200；关闭/重开尚未完成。 |
| original-baseline.json、after-preparation.json、after-initial-start.json、after-real-api-admin.json、after-fixture-closed.json | 原19表计数、DB/WAL/owner凭据/DPAPI文件、权益试用及密码hash均保持；integrity/foreign key通过。 |
| bootstrap-remember.json、actual-admin.json | 自建合成QA的API注册201、密码登录200、反馈201；真实HTTP后台正常CSRF登录、列表查看、原文只读、状态/备注处理及actor/time和1条反馈审计均P，不是实际UI密码输入证据。 |
| api-fixture-finished.json | 仅该QA账号按正常操作停用，试用/密码未重置，已处理反馈与审计保留；暂存DPAPI fixture从未安装到live profile，执行脚本已禁用。 |

完整business/account helper最终85P/0F及prepare22P、Qt/Python DPAPI互通与上述真实包/API证据分别记账。85f/86P的四份合成财务/税务HTML/PPTX导出为沿用证据，F1/F2修复后没有重跑。当前包未验证真实UI密码输入、勾选“记住密码”后重启、GUI退出、正常关闭与桌面入口原样重开，也未重开旧03证明回退；不因此宣称全部验收通过。

界面工具初始化/重试后Computer Use native pipe仍不可用（os error2），CUA无可用app/browser；依照已读取的computer-use指导未混用PowerShell UI Automation/自制控制。已请用户正常关闭当前新登录窗，待确认后只核exit0/自有service停止，再原样从新桌面入口重开，保留实际用户选择，不注入测试会话。旧03本轮5608文件hash全一致，但缺sourceCheckpoint的旧manifest未通过当前通用门禁，旧包保持原样。scm.uf-tree.com、生产、DNS、合并和客户发行状态均未改变。
