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

后续进度以current-version顶部为准：170009a完成prepare22P复核与local02门禁；首6图已批准捕获并经fresh reviewer判fix（F1祖先裁切/F2提示色对比）。修复后新helper85P/0图，原6图保留，替换5图尚待新固定身份/预算核定，contact仅按来源与布局等价证据复用，不自动重拍。local02及旧失败01不覆盖，新的完整运行包/实际入口及原03隔离尚待完成；不得继续用最初“尚无截图”历史段落覆盖这些进度。
