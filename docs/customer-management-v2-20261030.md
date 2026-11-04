# 客户管理v2桌面与本机隔离验收

当前可供核定的内部候选为local03；下方“待组/待验”的local01/02叙述均为保留的阶段历史。用户试用/正式部署仍未发生。

## 最终本机候选回执

- 桌面入口：`C:/Users/22865/Desktop/客户管理本机验收_03_20261030/启动客户管理.cmd`；同目录提供校验、打开本机后台和仅本机查看初始管理员登录信息的入口。凭据留在ACL保护的LocalAppData状态中，不在包/源码/公开回执。
- 包：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261030_customer_v2_local_03`，source85df77c491edd07756d57fc9cf3ca5087e7a9793、executableSource85a828325767442c7d231565066b50e20b6f2ea8、servicee9096c61334915ad5bf082c4009741a53e9a8590；manifest b5222565e1bed966ff31d12401de11c06bcfe64afd6f2231a18bbf2089fd1125、EXE9d146b0993302a1f2122cbe2199ee7a08e21db4a0e1b1d72a4737b9dd6fb1773。
- 固定5608项校验 `local03-pre.json`、`local03-post-normal.json`、`local03-post-desktop.json` 均通过，清单未重写。实际程序不带测试入口；只有本机loopback例外，非正式客户分发。
- `normal-close-evidence-03/receipt.json`：两次识别精确真实主窗口及响应，WM_CLOSE后launcher exit0、后台登录/CSS200；原02 owner文件/密码hash及非空试用起止不变。先前smoke-evidence-03仅splash阶段/受控终止，不作真实主窗证据；旧记录保留。
- `desktop-entry-evidence-03/receipt.json`：从实际桌面CMD两次启动同一主窗口、正常关闭/exit0，首次初始化独立owner、第二次完整保留。没有新截图；辅助入口没有被用于输出凭据到工具日志。
- `backup-restore-receipt.json`：隔离数据库backup及restore19表，计数、权限/试用字段、owner密码hash、一致性与外键全部通过；不是现役生产库恢复。

上述证据相对根均为 `C:/Users/22865/Documents/paseo/artifacts/customer-management-implementation-20261030`。账号服务44P、Qt62P含匿名4报告导出、launcher6P、流程11P各有原日志。四图范围保持85a Qt helper，`capture-index.json`含精确尺寸/hash和实际查看记录，未扩展为实际EXE/后台/报告视觉。协调源码续审关闭所有本轮确定发现；最终包与用户验收分别记账。

两仓Draft PR均未合入；服务e909三个、桌面85df两个GitHub checks实际failure、原因未知，本次文档head另核。本地通过不替代CI。远端checkpoint按协调ACK固定SHA+分支，非tag，annotated tag仅本地待后补远端。当前内测尚未上云或给客户发行，旧04/年薪包保留。

协调最终独立核定：固定local03清单5608项bytes+SHA256全通过、0缺失差异，读19表恢复及桌面两次真实主窗正常关闭回执后，允许提供用户本机内部验收；不代表用户已验收或生产就绪。PRODUCT按协调限定只同步账号事实，旧版本/旧四设备压测数字保留历史属性，DESIGN和其他产品口径不改。

关联[Issue105](https://github.com/jmgim6276-arch/caishui-suiyue/issues/105)，用户已授权先同步GitHub后实施。新桌面树固定base/源码回退 `fde7e302526f496427ca3fc0a86ee4ca02c9d075`，分支 `codex/customer-management-report04-20261030`，Draft PR目标 `codex/report-center-customer-template-20261029`，报告04及其未合入PR链保持；不包含PR164年薪或后来报告方向修改。

## 服务与桌面合同

使用[服务Draft PR106](https://github.com/jmgim6276-arch/caishui-suiyue/pull/106)固定 `e9096c61334915ad5bf082c4009741a53e9a8590`，依赖服务PR41。不是本仓历史四设备backend；不修改该backend冒充线上变更。新协议POST `/api/v2/register`、login、refresh、logout，GET session；全部路径无末尾斜杠。登录使用phone，account_id仅作原样字符串，不转数值或要求UUID；device_id仍为UUID。

首次新手机号注册立即获得一次24小时试用，注册成功显示服务器到期时间并转登录。密码只要求非空和两次相同，不显示明文切换，不设置产品位数/组成规则。Qt输入框不在128位截断；序列化后的JSON请求统一64KiB预算，包含UTF8和转义开销，超限明确拒绝，不截密码。员工后台密码规则未改变。

固定登记两台设备可以同时使用；普通退出只结束本机会话，保留安装身份/登记名额。换机只能由后台释放指定设备，客户端没有释放/重置凭证入口。忘记密码按后台删除登录身份→同号重新注册→后台核实恢复剩余权益，不重送试用、不延长原期限或绕过停用。

五个moduleIds与WorkAuthorization/MainWindow/报告和年薪的保护接口保持。联网确认最多150秒单调有效期，并受服务器期限约束；请求失败或收到停用/撤销立即拒绝新工作。已有历史无起止日期授权按服务判定保留，但仍只给150秒在线新鲜度。15分钟访问令牌与30天刷新会话不能延长业务授权。

DPAPI保留原安装UUID和设备secret；升级到v2时清掉旧协议refresh，要求密码登录，不复制/伪造新设备。刷新发送前先持久移除旧凭据，single-flight；响应丢失不重放。重新登录只替换本设备会话，不依赖测试重置数据。密码不持久化，API不接财务数据。

## 实测与失败记录

Qt5.9/MinGW5.3 i686 Release-O2完整 `business_engine account_client account_verification account_local_rehearsal` 实编；独立实际主程序 `business_engine account_client account_local_rehearsal` 同样已编，无QtTest或report_test_entry、无ffloat-store。实际程序的内部地址为127.0.0.1:18787，目标HTTPS scm只记后续部署配置，不向该域名创建测试账号。

`tests/verify-customer-management-v2.py` 调用真实Qt/WinHTTP/DPAPI与隔离canonical service，58P/0F记录在 `build/customer-v2-verification/74d4e8632e53/receipt.json`，含双机/第三台/后台换A保B、到期续期、停用、重注册核实、长Unicode/空/确认密码、UTF8/JSON转义请求容量、历史无期限授权、旧DPAPI迁移、已消费refresh与丢回复、断网和实际完整主窗口权限保护。

最终增加无图几何后 `build/customer-v2-verification/0af593911606/receipt.json` 实际62P/0F（58功能+4几何），四态实际尺寸1248×828/1360×860、96DPI、DPR1、账号控件全部在窗内且高度至少30px，0图。

同次实际匿名Excel解析、财务/税务HTML和PPTX共四份导出通过，退出后文件保留；原有报告输出目录保持，本次生成合成报告记录在私有local-reports.json。只证明本次输入/格式与授权链路，不替代各报告oracle、完整报告中心或所有年薪回归。账号网络观察器白名单与财务路径标记检查通过，日志不保存密码/token或请求正文。

失败保留：首轮缺DLL exitC0000135、0检查；第二轮Qt平台插件启动阻塞、0HTTP，手工仅停止该自有helper；补固定Qt插件路径后功能通过。无图几何首轮误将全局workspaceSearch的26px高度纳入账号控件断言，be3c3fbfccca为58P/4F；修正只测账号控件，没有改全局样式/搜索高度，最终62P如上。

服务44P/0skip、协调受控交错4P续审关闭两处竞态；本仓开工/交接文档门禁与流程11P分别记账。服务e909 GitHub CI三个failure，原因未知；桌面本head提交后另核，不能用本机结果替代CI。

## 内部候选与视觉

`scripts/customer-v2-stage.py` 只从固定报告04清单校验继承program运行文件，换入本任务实际主程序，并带固定e909服务源码和专用启动器，不带数据库、凭据、旧种子或测试控制接口。独立目录，不覆盖04/年薪。`customer-v2-launch.py` 先核清单，仅绑定loopback独立端口，端口占用即失败；状态在包外受ACL保护，重复启动不清库、不重送试用、不重设密码。Windows Job只管理本次子进程，关闭客户端停止独立服务。启动、退出和前后校验记录需另核后才是完整候选通过。

local01已组source85a、5608项、manifest95d2357a14960ee774adf797c5e98b9c4a4c9cc20b8fab22e1fb78958ea81532；因启动器审查问题冻结不交付，local02及运行验收待完成，Runtime pending。旧已验收报告04 source1b4d793f62074ec3a10828c4424a9e61b065c17d保持，manifest810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0，EXE1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577。

视觉已按协调批准一次4PNG完成，私有目录9823b840e07d。Qt helper实际MainWindow注册/已登录两态×1248×828与1360×860、96DPI/DPR1；全部逐张查看，字段/主操作/设备/退出提示完整，无reset或释放按钮、无密码明文/token。仅此四态有限通过；helper不是实际交付EXE截图，未验生产后台浏览器或完整产品视觉。四图归属85a；后续只改脚本，无重拍。

协调审查启动器P2：预检端口释放后，foreign服务可能抢占且返回health200，本child尚未失败退出便误启client。真实隔离foreign HTTP200+延迟失败子进程红测1F（launcher-red.log）已保存；现改为成功bind之后原子写私有ready文件，本次随机nonce+PID+port证明，父进程持续确认自有server、失败只停自有client。旧ready启动前清除，当前nonce匹配才清理；不把任意HTTP200当就绪。launcher-final4.log为4P（ready缺件/旧件/错身份、运行期服务退出、过早正常退出）。后续实际包进程/持久状态验收单列，不将这些受控测试冒称已跑完整启动。

local02 source2bce，manifest8422cdee22c1db0c1250c3f74b23a98a2af58438a93a09f84f12a0035ae14698，5608项前验通过。真实启动两次均就绪超时、主EXE未启动，保留在私有smoke-evidence-02，冻结不交付。实测Windows venv redirector的Popen PID与实际Python PID不同，另原WSGI不提供admin CSS（真实HTTP404）；新增两项测试红2F后修复，launcher-runtime-green6.log为6P。现在直接运行实际base解释器，显式带同venv的Django依赖路径，保证PID/Job与bind证明一致；内部loopback才包装StaticFilesHandler，不改生产配置。组包从固定Git对象读取launcher，不依赖拷贝时可变工作区。local03仍待实际候选验证，不能把6P当成完整包通过。

## 后续与上云边界

服务已接入现有养老金草稿/发布模块并验证角色隔离，没有复制旧all-2025种子或修改客户端503数据。固定来源未找到独立社保app；社保现役数据、服务数据库/路径/commit仍待确认。scm现有路由不能直接覆盖。正式上云需确认部署身份、备份恢复演练、DNS/证书/代理与员工认证、升级过渡及真实服务器容量；本任务未部署、合并或客户发布。

检查点 `checkpoint/20261030-customer-desktop-v2-api`；Git非交互认证与连接器tag写入限制沿用协调ACK：本地annotated tag、远端同名checkpoint分支及固定完整SHA，远端分支不是tag，远端tag待补。下一步固定桌面源码续审，组独立内部候选/验证脚本与四态视觉，再提供用户试用；源码回退fde7、完整运行回退保持原04。
