# 工资条客户免配置装配候选

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。用户明确普通客户从exe安装后使用工资条，不填写SMTP参数、授权码或本机后台账号；发件邮箱由发行方统一维护。用户随后表示入口已可使用且完成填写，后台只读核本机revision1/unverified、批/尝试0、两网络flagFalse；未复现或宣称修复双击问题，不读取/搬运新授权码、不自动认证或发信。

正式目标为https://scm.uf-tree.com。后台只读核TLS/health200，但生产仍release30f8b05、无payroll模块/worker，工资status404；本机配置已保存不等于正式服务就绪。后台owner正在独立准备Linux部署/worker/额度/回退方案，未改生产。发行方将在正式HTTPS管理入口统一配置，客户仅普通登录、导入、选择列、显示名称及确认发送。SMTP秘密和Django/本机admin/桌面脚本均不进入客户包。

本独立树基于统一候选ef561eb3199b870ccf4cfa840bd31b738367db06，移植原产品f18697d2342fa2c6999ec6da59065a118f7c0f76的22项app差异，排除product-version.pri。工资私有文件与AnalysisWorkspace/MainWindow/AccountSessionFlow方法块、.pro两行依赖，以及AccountClient类型化工厂/当前会话失效/析构断连块均已协调。AccountStore、AccountTransport、WorkAuthorization与global样式无差异，不导PR190。status属于工资私有Wire/Transport，不是generic transport改动。

原Cpp/header字节一致；.pro只有checkout行尾差异且逻辑文本一致，首次严格raw断言失败保留。统一树未写，报告a130的8项未提交差异不复制进本树；.pro最终由协调合并两模块。版本/launcher/manifest/安装器归协调，本树保留1107仅内部编译，不向客户交付中间EXE或占用版本号。

本源码检查点checkpoint/20261110-payslip-customer-source，base/回退ef561；编译与新基线回归待执行，不能用原f186结果改称本次通过。已加入status HTML404时不可available/canSend、真实有效稿也不能start/upload/commit的定向反例，与原会话销毁/失效/边界回归一同执行。正式编译使用business_engine account_client和HTTPS，不定义account_local_rehearsal。修后实际结果另记。

原三项视觉限定复判和旧18工资图/36票据图保留，本阶段不自动新图；旧客户端Spec拒绝仍停止，新范围协调不等于审查通过。普通Check清空工资表限制保留。旧完整包与所有本机配置/现场保留，不在本阶段清理或迁移。用户已清除goal，不新建或标complete；本阶段属于后续明确的客户交付任务。无新增流程规则。

下一步：从固定本源码编译正式HTTPS profile，运行定向模块与账户边界回归，提供最小装配patch及221项工资依赖清单给协调统一安装器；后台部署须先完成具体可审计划，未授权执行生产或真实发送。


## 2026-11-10 固定源码验证与交接

产品源码8f341898556370ca232fef8ca8fb41034875f22d，文档/清单检查点checkpoint/20261110-payslip-customer-verified，文档回退8f341，整体源码回退ef561。正式HTTPS完整business_engine/account_client编译通过，529个app输入前后一致，无local_rehearsal/测试入口/float-store。PE版本1107、EXE SHA d96c53ddac63b9c1da8917c9d44bcb08002d40c9dd1b61bcdcd41352a4ee0c0f；仅内部编译，没有客户安装器或根启动器健康验证。

本新基线实际Qt服务19P（含HTML404对status和有效submit均禁发）、页面34P、会话wire11P、流水线6P、窗口真实服务装配4P；请求边界Python6P。均0F/0skip，匿名本机mock已停，无SMTP或真实登录，0新图。私有runner的源码哈希/固定日志见[evidence](evidence/payslip-customer-assembly-20261110/results.json)。Standards增量静读无确定新finding；客户端业务Spec此前被自动安全审查拒绝，本轮未重试，也不以测试/Standards/后台新模块审查替代。普通Check清空工作簿限制仍在。

221项工资依赖均与固定父manifest7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d一致；[依赖清单](evidence/payslip-customer-assembly-20261110/payslip-dependencies.expected.json) SHA 4a1d1c07c257f731e13b01b0ac6c8013422e11ae85d5c9ea6b927d94f0889751，仅program/payslip-deps/，长度/哈希/路径/大小写重复检查通过，未复制运行包。协调负责将该清单和22项app最小patch合入统一候选，合并.pro两行、分配版本并重建整个安装器；本树不含未提交报告a130差异。

后台Linux候选[PR134](https://github.com/jmgim6276-arch/caishui-suiyue/pull/134)及单客户授权[PR135](https://github.com/jmgim6276-arch/caishui-suiyue/pull/135)已准备；生产仍30f8b05/status404。Linux实测/备份迁移演练/真实SMTP受控收件/业务额度及角色规则仍待完成，CI无执行失败独立披露。未部署或启用发送。本机已保存rev1/unverified不搬运，发行方须在正式HTTPS管理入口配置；客户无需SMTP/后台账号/本机脚本。

下一步先核本检查点与新Draft PR远端head，交协调统一安装器并保持404禁发；生产变更与真实SMTP另行明确授权后执行。旧完整包5570、私有candidate02/5793、本机保护配置均保留；无用户对此新阶段验收或客户发行。前文“编译待验”为源码阶段快照，由本条实际结果覆盖。
