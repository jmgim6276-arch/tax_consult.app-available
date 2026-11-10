# 工资条第二版本机内测后台已就绪

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)、客户端[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)、后台[Draft PR133](https://github.com/jmgim6276-arch/caishui-suiyue/pull/133)。用户选择本机内测后，本阶段完成独立持久后台、保护配置入口及实际客户端无图核验。客户端本检查点checkpoint/20261110-payslip-local-18087，base/源码回退81e0aadb7e008dcc1464eafb2dabb2056dc23bd4，仅私有验收归档/使用指引，不改产品app或旧统一入口。

## 用户现在怎样操作

桌面新目录“工资条本机内测_20261110”包含：

1. 查看本机账号.cmd：本人双击后，adminUser/adminPassword用于后台；customerPhone/customerPassword用于工资条软件。工具先核固定后台代码子树及无源修改，再用Windows当前用户解密内测账号。agent只执行过--check，不显示或记录密码。
2. 打开邮箱配置.cmd：打开 http://127.0.0.1:18087/admin/payrollmail/senderstate/，使用管理员账号登录。
3. 使用说明.txt：给出完整字段、软件入口及启动/停止命令。先在页面保存新配置，保存后尚未验证；本轮验证与发送关闭，下一步单独授权连接验证及指定受控收件人投递。

填写smtp.163.com、465；连接已使用SSL/TLS并校验证书。SMTP用户名和实际发件地址填写自己的完整163邮箱，新授权码直接填保护页面，聊天旧码不使用。发件显示名称仍由用户在工资条软件填写。参数沿用已批准v2方案，并核对[华为云官方配置文档](https://support.huaweicloud.com/faq-welink/faq-welink.pdf)与[授权码操作说明](https://consumer.huawei.com/cn/support/content/zh-cn15872099/)。不需要真实员工工资；后续匿名测试需受控收件箱及明确投递确认。

内测软件入口是Caishui_20261110_payslip_v2_candidate_02/财税专家.exe；当前可登录、导入和本地预览，未验证配置时不可发送。内测账号有效7天。旧软件和桌面入口不替换；新Desktop目录是本机设置辅助工具，不是统一外发版本。

## 固定身份与实际结果

- 产品source仍f18697d2342fa2c6999ec6da59065a118f7c0f76/app tree e785860ad9fc23eb0e9c35a8df6be8d4afcec518；候选02 0.4.3.1110/5793，manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19、EXEb14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c。后台外置、未回填旧包manifest或改字节；原统一5570及candidate01保留。
- 新后台local7a6c383b5706a2dfed9f50f6a40454f9a5238963/remote80a87fb080880d13018f038d2a19103de8a5a418，同tree2766eeb3d66ae0f7ed9d378593a642462e942e96；根独立GitHub核remote tree一致。账户服务子树f933710aa2c84e93a4e509f5c560da39dce0e697。后台PR属于caishui-suiyue仓库，原factory正确[PR132](https://github.com/jmgim6276-arch/caishui-suiyue/pull/132)，不是客户端snapshot仓库。
- 独立持久根C:/Users/22865/AppData/Local/CaishuiLocalMail，新DB/密钥/账号，与run01临时场景完全分开。Windows CurrentUser DPAPI封装key与账号、当前SID/SYSTEM私有DACL及reparse/多硬链接/宽权限拒绝；未使用SYNTHETIC绕过存真实凭据。真实另一Windows身份未实测，错误owner反例不能代替这一范围。
- owner最终相关58P/skip3（40.564秒）、新Windows/local定向11P（27.323秒），新保护模块两轴无开放项；这是owner证据，不是根重跑，也不替代旧客户端被拒绝的业务Spec。原bootstrap2F/清理1E与Windows控制文件原子替换竞态11项1F均保留；控制文件仅增加最多0.5秒有界等待，不放宽秘密文件共享或ACL。
- backend仅127.0.0.1:18087。Start-Process返回38496，实际监听/status PID48608，runId0a6f86ed8ed448c88895d38ef9a3852f；不能把venv启动PID当监听owner。按用户用途保持运行，probe/send均False，没有provider网络请求或真实邮箱配置。
- root私有helper3d24b9971fb63e1adcbe232adbda4fe4bc0939bd1cc21bfe59f8f3a2be6c56e3，复用f186实际164对象；独立temp客户端状态，仅读新匿名customer凭据在内存经stdin，不打印/CLI传密码，不调用human明文查看。actual RunAccountApplication普通登录1次、真实内容同步/MainWindow/工资tab、包内worker导入3行、填写有效公司与显示名称后发送禁用、本地逐人预览可用，6.265秒/4项UI断言P。
- 严格合并本次runId/本次开始后UTC、HTTP200/apiVersion1/availableFalse/canSendFalse/unconfigured/双flagFalse证据；DB batch前后0、输入冻结、pre/post同f186/a964/b14各5793P。原Standards指出“接口500也能禁用”P2，已补源码门禁并用3个纯逻辑测试核401/404/500与旧run/时间拒绝；实际run02正例齐后由原Standards静读关闭。纯门禁3P不是实际HTTP故障注入。
- 首run01主Python缺Django，在导入decorator时失败，尚未读取凭据/启动Qt或登录；旧目录与脚本保留。新run02使用已验证后台venv Python3.11.9/Django5.2.17，未重做SMTP场景。
- 后台owner独立核本次status200与DB batch/attempt/senderrevision/senderoperation全0、启动日志0字节。另实际admin GET登录200无HTTPS跳转→CSRF POST成功→配置页200/字段完整/密码widget空值/不回显，10项P；未POST发件配置/verify/send。根另实核IPv4监听仅127.0.0.1/48608。
- 查看账号.cmd --check真实exit0验证代码/venv依赖；该检查不解密或显示登录信息。工具改按代码子树核对，允许后续纯文档检查点。Desktop辅助目录3文件无秘密；[原字节归档](../tests/payslip-local-18087/README.md)与identity固定来源。无新图，工资18/票据36，全局PRODUCT/DESIGN/sidecar/README哈希保持。

外部证据根paseo/artifacts/payslip-modern-assembly-20261109的local-18087-prep、local-18087-run01-client（失败）、local-18087-run02-client；后台paseo/artifacts/payroll-local-windows-20261110的backend-readiness、backend-admin-smoke、RESULT（SHA0e59834fa915995b05ab2b622ecf9ca3f290dc85bc5731f396818afab7410ef3）及evidence-sha256。历史fakeSMTP试验的probe子进程exit1未知归因继续按原记录保留，不改写。

## 限制与继续

真实163连接/认证/受控投递及本阶段用户验收尚未完成；选择本机环境不是授权发送。需要用户在保护页面录入新授权码并保存，随后明确连接验证及指定受控收件箱，才进行下一步。当前本地profile保持两网络开关False，保存不联网。私有helper不是生产EXE/原生根启动器点击，未验干净Windows/OS150，普通Check清空工资表限制仍在。

客户端旧独立Spec被自动安全审核拒绝，仍停止不重试/替代；新后台Windows模块审查不能填补旧Spec。前客户端81e云端42762691940 failure/job129651889409无steps/可用日志，后台80a云端42771490302也failure，原因未取得；本检查点云端另核。无合并、生产部署或客户发行结论，无新增流程规则。本阶段为用户手动继续；goal随后由用户清除，当前无goal，agent未新建或标complete。

源码回退81e，运行整目录回退旧Caishui_20261106_window_assets_01/f2f1714/5570；后台数据独立，不随EXE回退重置。停止用Windows后台脚本-Action stop，保留所有数据，不删guard。下一步用户填写保护页新配置，单独验证连接及匿名受控投递。
