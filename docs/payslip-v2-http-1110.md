# 工资条第二版：实际账户与本地模拟SMTP联调

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)、[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)、后台[Draft PR132](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/132)。本阶段base/源码回退ca331cf3ed272ea6a788bf7d41d3f9afe3ca4f1e，拟检查点checkpoint/20261110-payslip-http-run01。仅私有验收归档与文档，不改产品或后台源码，不部署或更换统一入口。

## 实测结论

22.520秒的实际RunAccountApplication生命周期通过：普通合成账号登录1次、非空公开/已授权内容同步、实际Client/Service注入MainWindow及工资条tab；内置worker读取3人XLSX，分别预览3次，真实冻结发送确认1次。首轮客户端与后台均为accepted1/failed1/unknown1；仅明确failed一项经独立重试确认1次，最终accepted2/unknown1。unknown保留且不可选择重试或结束本批，没有二次提交。

这是替换main的私有driver复用实际1110生产164对象，不是生产EXE/原生根启动器点击验收，也不是VisualMail/mock Service。后端是真实Django、真实config save/verify、真实smtp_runner/child/adapter；SMTP端点仅fixture本地TLS，临时CA继续验证，没有连接真实服务商、用户邮箱或使用旧聊天授权码。普通Check定时器未禁用，场景在其首次触发前完成；当前正常Check会清空本地工资表的限制仍存在。

| 核对项 | 实际结果 |
| --- | --- |
| HTTP/逻辑动作 | ordinary login1，start1，真实附件PUT3，commit1，retry1；query9，仅查询不发送 |
| SMTP | 配置probe1仅EHLO/AUTH/NOOP/QUIT，无MAIL/RCPT/DATA；发送4会话各MAIL/RCPT/DATA一次 |
| 收件角色尝试数 | accepted1、failed2、unknown1；总Attempt4 |
| 首轮/最终 | accepted1/failed1/unknown1 → accepted2/unknown1 |
| 明确失败证明 | 首次failed有smtp_final_negative_reply，显式重试后accepted；unknown原attempt无可重试证明、仍unknown |
| 真实附件 | 独立存储3份、引用3个、磁盘3个，长度/SHA与DB及SMTP MIME附件相符 |
| 附件内容 | 客户端独立只读3份实际XLSX XML：对应本人姓名、原显示金额、月份与4个所选字段完全相符；无其他员工、邮箱列或公式 |
| UI断言 | 9条通过，preview3、send确认1、failed-only retry确认1、unknown保留且不可结束 |
| 进程/端口 | fixture正常STOP/exit0，5child均已退出；HTTP/fakeSMTP请求线程、worker停，18086/59866无监听；客户端独立再核fixture+5child不运行与两端口关闭 |
| lease/guard | lease idle；原exit witness为released_with_idle_lease，owner另只读核guard路径已释放；未删guard强制释放 |
| 完整包 | 本次运行前后同f186/a964/b14各5793P；无额外截图，工资仍18/票据36 |

探测首child PID34656实际exitCode1，其余4个发送child为0。原配置verify操作completed、revision1 unverified→2 verifying→3 ready，probe真实协议成功，均有持久化证据；但原fixture没有记录terminate事件且stderr=DEVNULL，runner确认后回收和异常退出均可能产生1，**无法唯一归因**。本次只确认probe已验证和进程已回收，不称所有子进程exit0或正常退出；不为补解释重新连接、重跑或补发。原码和未知归因保留。

## 固定身份与可重核材料

- 产品source f18697d2342fa2c6999ec6da59065a118f7c0f76，app tree e785860ad9fc23eb0e9c35a8df6be8d4afcec518；候选02仍0.4.3.1110/5793，manifest a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19，EXE b14db780387e6d745f485194ec514071a439be974b4b25ad03b9433a3fce448c。
- 后台local491502391f31e23af55268f97d252f275480c11b/remote f6df4c0010e2bc17690e4def81da50fd11f0aa68，同tree807face16d493df0df5583c61928de777ba9dd3b；fixture02fc4d60b9c1f1e38ff120a768f627397c187fffa4aecbfc8dbadbf11c6e2e63，原生产probe/send开关不改。
- 实际私有driver EXE f80683d326714ed00963b0ea42a2ed11c3ffa6d3978c6d7d95c4c375632b5d5e，168输入含164产品对象/cpp/pro/response/表；qmake/build0、输入前后无漂移。
- 三人匿名表004be8c2824120030e1e7eabe3506f6399383be4ad3e3f9cda2b0f5aff161866。原artifact导出时inspect提示missing sheetId，并非导入失败；包内worker实际读取3人/5字段及最终3附件内容均另核，不以导出成功代替解析证明。
- [原字节driver、表与recipe归档](../tests/payslip-http-1110/README.md)，identity.json固定各SHA。recipe为历史机器路径，不是通用安装入口；未提交凭据、DB、程序二进制或临时CA。

外部证据：paseo/artifacts/payslip-modern-assembly-20261109/http-1110-prep构建/冻结输入；http-1110-run01-client的ui-result、receipt、pre/post-package、independent-audit及final-classification；paseo/artifacts/payroll-http-1110-run01的commit/retry-complete、exit-db/exit、probe-persistence、independent-audit14项全true、RESULT及evidence-sha256。原backendExitPending、probeExitOneExplanationPending字段是初始快照，不覆盖，最终分类另存。完整匿名临时现场保留，未清场。

原Standards仅静读driver/build/run四wrapper，未发现新确定规范/测试流程缺陷；明确预览收件人断言不能单独证明附件金额，已由上述实际存储XML/MIME hash补核。本作者独立审计不替代业务Spec。ca331精确云端42760113263 failure/job129643554821无steps/可用日志，原因未取得；本归档提交云端另核，不称CI通过。

## 尚需完成与回退

三项视觉修复已按[限定复判](payslip-v2-visual-verdict-20261110.md)关闭，fresh documenter只读核对完成；角色替代/视觉先验限制保持。全局PRODUCT/DESIGN/sidecar/README旧漂移不改，documenter同步前快照语义另留followup，本阶段仅修当前implementation“待核”措辞。

尚无真实163/其他服务商连接或认证、真实受控收件箱投递、生产后台部署、产品EXE登录点击、系统150%或干净Windows验收，也无本阶段用户验收。后续真实邮箱配置只接受受保护后台新生成的授权码，聊天旧码不使用；用户填写显示名称。待确定本机内测或已有测试服务器，再提供具体配置入口与受控投递步骤，任何实际发信须有指定收件人和逐人确认。当前只申请环境信息，不自动连接真实provider。

普通Check清空限制未改；被自动安全审核拒绝的独立Spec保持停止，不重试/换人，也不拿Standards、视觉或作者测试补写通过。旧统一包Caishui_20261106_window_assets_01/f2f1714/5570及桌面入口保持，candidate01也保留；candidate02仍指18087且后台未部署启动，不作为当前生产登录包。源码回退ca331，运行回退用旧整目录。无新增流程规则。用户go on为手动继续，goal usageLimited未恢复、重建或标complete。
