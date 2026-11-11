# 当前版本与下次续做

## 2026-11-11 Unified 0.4.6.1111 Setup and ZIP delivered

Documentation checkpoint `checkpoint/20261111-unified-daily-delivery`; base/document rollback `430eb49d3fdc9dd67932c6211c5489989d93fa1e`, runtime remains that product. [Delivery identities, validation and limitations](unified-daily-delivery-20261111.md). Complete02 manifest `434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7`, 5792 files/noextras. Main EXE `632f8397eb97210cfa513c7c7aea9e92182ea16d842a783ef84086e9913d1357`. Desktop `C:/Users/22865/Desktop/Caishui-0.4.6.1111` contains customer-named Setup (255737622bytes, SHA d16283f8c9bbcd05215780a25ea845c9ea5f4904c82ce3f647867443e33f7323), ZIP (325642137bytes, SHA 3af3d9f9adf54ad71a4f4266212759d6aa6cc18b6781579e2d7d00a0924cdac9) and instructions.

Actual new build0, root/main health0, wrong version21, worker15, integrated panel39/0skip, complete-package postcheck5792, ZIP5793 all hashes and NSIS compiler/payload checks passed. Pre-runtime assembly and client independent checks passed. Actual install/uninstall/clean Windows NOT RUN, existing installation untouched. Corrected stale inherited distribution text by rejecting initial01 and stopping only own incomplete installer; all rejected artifacts preserved. No extra SMTP or new images. Backend daily-enabled and independent normal-client status ready; six original user-confirmed emails unchanged. Source CI42953621690/job130303447024 did not execute, not green; documentation CI checked separately. PR195 still Draft and stacked on desktop dependency, not main. Next: user acceptance and separately authorized main-bound dependency review. Old packages retained; no new workflow rule.

## 2026-11-11 Unified customer handoff candidate 0.4.6.1111

Checkpoint `checkpoint/20261111-unified-daily-source`; base/source rollback `5608a088efec1c6e998b5d256e3e14ebb424c2ec`. Runtime pending this checkpoint. User expanded scope to daily payroll sending and a complete customer Setup/ZIP, relayed by module owner; prepare a reviewable PR, do not merge main or publish an automatic-update channel. Existing 0.4.5.1110 package remains unchanged.

Integrates only panel and panel tests from product `24c6274f86e3feda9fea9498421658bca67e0548`, [PR197](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/197), evidence head `fcd46ed9b3a9ad623a255ce752bc283bfae2d747`. Visible send-state explanation and read-only refresh preserve imported rows, column selection and templates; sending authorization is unchanged. Module panel39 passed. Coordinator's independent Standards and narrowly scoped new-UI Spec reviews found no definite findings; neither replaces historical business Spec limitations. Two fixed anonymous images (cumulative24) passed author/reused-reviewer and coordinator pixel inspection; no new screenshots in integration. Source CI42952265675/job130299072837 failed without steps, not passed.

Backend owner reports [PR142](https://github.com/jmgim6276-arch/caishui-suiyue/pull/142) production `a7bba0c5feacf81c33a47c9ca554cf32dff5367f`, approved/send true, probe false, bounded dispatcher and health timers active. Daily policy: 1000 items, 1MiB/file, 100MiB/batch, expanded4MiB/100entries, upload1800s, content7days, idempotency90days, global interval10s, claim120s. Two empty scheduled ticks and health passed; existing six accepted receipts unchanged. Coordinator read owner `daily-activation-20261111.json` and client `daily-independent-ready-60692681.json` under external payroll-production-20261110 artifacts: normal AccountClient/service status available/canSend true, public GET checks passed, no submission/extra email. This is not production EXE manual end-to-end acceptance. Owner retains exclusive production writes and shutdown/source rollback records. Backend Linux140 passed/2 skipped, stop7 passed; cloud jobs did not execute.

Includes previously integrated desktop/report/payslip; new invoice/OFD remains excluded. Next: rebuild formal HTTPS main executable and launcher, verify new complete payload before/after runtime checks, create versioned ZIP/Setup and disclose actual installer verification. Preserve every previous package, failure and evidence; no new workflow rule.

## 2026-11-11 工资条邮件发送部分用户验收通过

文档检查点 `checkpoint/20261111-payslip-mail-partial-accepted`，base/文档回退 `a3005f3e0d55b71e8c03206e27e8040251135bf9`，仍属[PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195)/[Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)。本阶段只登记验收，产品源码仍 `34712edb6584168c0580f47d9e1a4daa96df7d31`，0.4.5.1110包/ZIP/Setup身份沿下条不变，无重编、重测、补发或新截图。

工资条Agent会话01a162ad-1517-7df3-bf4f-2f8cf51aa973转达用户11/11确认：两个邮箱各收到3封，并确认工资条邮件发送项目部分验收通过。用户收件确认与服务器SMTP接受回执分列；不推断用户逐格检查附件或完成安装器验收。协调此前只读核实际脱敏凭证 `C:/Users/22865/Documents/paseo/artifacts/payroll-production-20261110/six-final-redacted-20261111.json`：三轮各accepted2，consumed/Attempt总6，未补发，空displayName成功。此流程使用正常客户端服务辅助器，不是生产EXE手点全流程。

测试收尾已证实policy原字节恢复approved/probe/send=false，临时Grant禁用，lease idle、无SMTP子进程、窗口inactive/MainPID0，web active。该验收不表示常态发送已开放。用户新规则“发送资格与账号使用权限一致、无需独立开通”另阶段处理中，灰按钮原因提示亦待后续固定源码/验证；不可用本次部分验收覆盖其未完成状态。历史Spec/视觉角色/CI/安装器未验限制保留，不合main、不清理、不扩大发信授权。下一步完成已授权的统一资格及状态提示技术收尾，无需用户重复提供邮箱资料。无新增流程规则。

## 2026-11-10 Unified 0.4.5.1110 reference UI test delivery

Documentation checkpoint `checkpoint/20261110-unified-reference-delivery`; base/document rollback `34712edb6584168c0580f47d9e1a4daa96df7d31`. Product remains that source/checkpoint/20261110-unified-payslip-reference-source; this stage only archives recipe and actual delivery. [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195), not main-merged.

Current complete candidate `Caishui_20261110_unified_reference_01`, 5792files, manifest `66c15cf0df141dd19b35601812c62a7950fe0b7d1354817b47e15c0a9a41d393`, EXE `2e4e930ef5ea8615ff061914ca114fc60aaa901aa92296cd1cd93b810dcbcbf7`. Desktop `C:/Users/22865/Desktop/Caishui-Test-0.4.5.1110` has ZIP/Setup/instructions/local shortcut. [Complete identities and evidence](unified-reference-delivery-20261110.md). Formal HTTPS build/root launcher rebuilt; before/after5792 and no-extra checks passed, root/main health0 and wrong-version21, integrated native panel36/package Python worker15 passed. ZIP all members+manifest verified; Setup compiler and payload verification passed, actual install/uninstall not run.

Only user-approved payslip reference UI changes are new: simplified controls, one display/attachment column selection, exact empty display name, original XLS/empty-sheet handling. Other modules retain0.4.4.1110, with new invoice/OFD still excluded. This is not every outstanding agent project. Module visual-role/execution gaps, original service timing failure, strict Check input clearing and business Spec refusal remain documented. Source CI42816651739/job129831315368 failure/no steps or logs; doc head checked separately, no cloud pass claim.

Six controlled real sends are a separate backend/client operation, not initiated or validated by this package. No normal-customer sending or inbox-receipt claim. All old packages/ZIP/installers retained; full rollback0.4.4.1110 complete02/source d77f2a8/manifest6ad858… remains. Next: user tests the new fixed UI, separately finish controlled sending evidence. No cleanup, main merge or new workflow rule.

## 2026-11-10 Payslip reference UI unified candidate 0.4.5.1110

Checkpoint `checkpoint/20261110-unified-payslip-reference-source`; base/source rollback `74d6257184a5aec0d88497fa3b04441568ccc2c6`. Integrates only the six private payslip product files and four tests from product `58133f20c85b851462a224c2fa16abfc87f197b7`, documented at `44e67d5523ab31c3942d958d6e9d7a53f15fecc6` / [PR196](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/196). User approved the simplified screenshot-led UI, one shared display/attachment column selection, unchanged XLS import and optional empty display name. No new invoice/OFD or unrelated pending module is added.

Version becomes 0.4.5.1110; runtime pending this source checkpoint. Existing 0.4.4.1110 complete02, ZIP and installer remain unchanged and usable within their documented limits. The new version needs its own main/launcher build and complete-package checks, not inherited passes.

Module-owner evidence: panel36/worker15/wire12/service20; initial service timing failure and unchanged rerun passes retained. Original XLS two employees and six attachments checked separately from anonymous screenshot fixture. Four new images total22; author and a reused non-fresh, non-original reviewer resolved two text/cropping findings, limited to depicted states. Initial capture executor rebuilt helper but bytes stayed equal; second capture-only flow has package pre/post but did not perform the later requested outer expected-plan assertion. Those limits remain; no retroactive strict-flow or business Spec pass. Source58133 CI42815030029 failure, no steps/logs404. Final backend empty-name compatibility and six-attempt guard are separately owned, no real delivery implied.

Next: compile this fixed source for formal HTTPS, verify new complete package and generate versioned ZIP/Setup, preserve all previous evidence. Six real sends await the separate explicit execution gate and are not triggered by packaging. No new workflow rule.

## 2026-11-10 Unified 0.4.4.1110 test ZIP and Setup delivered

Documentation checkpoint `checkpoint/20261110-unified-test-delivery`, base/document rollback `d77f2a893cc3be9cf738193d44806ab34943737c`. Runtime verified within the stated scope: that same product source, new complete `Caishui_20261110_unified_test_02`, 5792 files, manifest `6ad8582e8d837ccac5fb5862b694ec149a6b19a460bf88482a7e9eb116ddde0d`, EXE `160bafd5f7f828b7c7f453c3e1fa49a2f8362dd1211f04c17ec9fb25b0ce8df8`. [PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195) remains Draft, not merged.

Desktop `C:/Users/22865/Desktop/Caishui-Test-0.4.4.1110` contains the complete ZIP and Setup.exe, instructions and a local test shortcut. Both deliver the same pinned payload. Detailed identities, actual checks, preserved failed attempts and limits are in [delivery record](unified-test-delivery-20261110.md). Complete-package pre/post5792 passed, launcher/main health0 and wrong-version21; package worker13, integrated panel34/report choice6/cache7, earlier report25/boundary6/workflow11 passed. ZIP all-file and manifest verification passed; installer compiled and payload recheck passed, but actual installation/uninstallation and clean-Windows testing were not run.

This supplies the requested software test package with report improvements and payslip import/preview/export over the formal HTTPS account service. New invoice/OFD is excluded. Real mail sending is still not enabled/validated; customers do not configure SMTP. Prior Spec refusal, strict Check input clearing, CI failure without steps, and other-PC/whole-report limits remain. Initial runner failures and cache-contaminated candidate01/first ZIP are retained; clean02 uses the exact unchanged manifest and fixed bytes. Old packages and production rollback evidence remain. Next: user testing of this fixed delivery and separate server-side email readiness. No new workflow rule.

## 2026-11-10 Unified test package 0.4.4.1110 build in progress

Checkpoint `checkpoint/20261110-unified-test-version`, base/document rollback `92d28590d25cada7bef1ab87db8c801232cbe102`, product integration `4270a97f351f120bccc3e00c5507642d2aeac3ef`. Only the single product version changes to 0.4.4.1110. A new production HTTPS executable and native launcher must be rebuilt; no old binary is renamed. Runtime pending: this checkpoint. PR195 remains Draft.

The user requested a runnable unified package and EXE for others to test. This delivery preserves old invoice features and excludes the deferred OFD chain, so the optional newer invoice choice does not block report and payslip testing. It includes the accepted desktop baseline, report a13096c and customer payslip 8f34189. SMTP/operator configuration stays server-side; this package does not contain local-backend scripts, credentials or admin accounts. Mail sending is currently disabled server-side and is not part of the ready-to-test claim.

Next: build from this fixed source, assemble a new complete directory from pinned 5570-file parent and 221 payslip dependency files, verify independently before/after runtime checks, create ZIP and Setup. Keep all previous packages and installers. Backend deployment and validation details below still apply. This entry is not a delivery or test pass.

## 2026-11-10 Production payroll module deployed; client package still pending

Documentation checkpoint: `checkpoint/20261110-unified-backend-status`. Base/document rollback: `4270a97f351f120bccc3e00c5507642d2aeac3ef`; product source remains that same commit, with no rebuild or package delivery in this documentation stage. [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195) remains the unified candidate.

The backend owner completed the authorized module deployment to the existing https://scm.uf-tree.com service: remote source `43ad48661b897c051b9962824b4863c6a67e8eae`, local `a705288821f39e764312d2ca25f5d089f7f6b95b`, tree `0363aa6216817f7e5595cf71b44e144c9407a12f`. Owner reports migrations 0001-0006 complete, approved/probe/send false, worker/timer not enabled, and Grant/SenderRevision/Batch/Attempt all empty. Production rollback evidence is retained by the owner at `/root/scm-payroll-backup-20261110`; this is not a client package path.

Coordinator independently checked public HTTPS with normal TLS validation: health 200/status ok and anonymous payroll status 401. The client agent additionally verified old anonymous session 401, admin login 200, and both payroll admin entrances redirecting anonymous users (six checks total), with receipt `C:/Users/22865/Documents/paseo/artifacts/payslip-scm-module-20261110/after-235be47776.json`. Its first TLS timeout/SSH disconnect and successful unchanged retry are preserved separately. Anonymous endpoint checks do not prove authenticated customer use or email delivery.

The earlier production 404 record below is historical. Real SMTP verification, controlled delivery, operator configuration, quotas and customer grant decisions remain pending; no sending is enabled. Backend final Linux evidence is 225 total: 223 passed and two Windows-only skips, not 225 passed. Client Spec/hosted CI limitations are not erased by backend deployment. Full ZIP and installer remain unbuilt; old packages are unchanged. Next: finish fixed client integration runtime verification and packaging, resolve pending invoice scope, and obtain the backend owner's final deployment receipt. No new workflow rule.

## 2026-11-10 Unified test integration preflight (not delivered)

Checkpoint: `checkpoint/20261110-unified-preflight`. Base and source rollback: `ef561eb3199b870ccf4cfa840bd31b738367db06`. This isolated integration combines report source `a13096cb0230900a3a59e901385cadf015e02f6e` with payslip source `8f341898556370ca232fef8ca8fb41034875f22d` ([PR194](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/194)), preserving the desktop baseline. Tasks: [Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125), [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126).

Runtime pending: `checkpoint/20261110-unified-preflight`. The complete rollback package remains `Caishui_20261106_window_assets_01`, source f2f1714850ebefc38d116ca4663088e8a36e5c38, manifest 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9. No existing package or desktop entry was changed.

Actual integration checks: clean patch application and diff check; production HTTPS `business_engine account_client` compilation exit 0, Qt5.9/MinGW5.3 i686 Release, no local rehearsal. Internal EXE SHA256 7069383c7f040cb8e056f9d5cf950372e036fdce58d6f0f4be23577c1c450e52. Version remains 0.4.3.1107 for this internal preflight only, not a new delivery. Report batch tests 25 passed; account request boundary 6 passed; workflow tests 11 passed; document links passed. Build evidence: C:/Users/22865/Documents/paseo/artifacts/unified-test-20261110-build-preflight.log. Module-owner tests are separate from these integration checks.

Invoice choice remains pending: the accepted new invoice chain contains OFD; the user previously deferred OFD. This preflight retains the old invoice feature set, except the report's shared sheet-selection policy. No new invoice/OFD chain was applied. Production https://scm.uf-tree.com is healthy but payroll status returns 404; deployment, quotas, grants and controlled real SMTP acceptance remain pending. The local Windows backend is not a customer dependency. Prior client Spec review rejection remains unresolved and was not retried or replaced. Hosted CI has not passed by inference from local checks.

Next: resolve invoice scope, verify the assembled native/report/runtime paths, assign the delivery version, rebuild launcher and full package, and produce the ZIP plus installer with independent pre/post identity checks. Production deployment and real sending require their concrete authorized steps. No main merge, production mutation, distribution or cleanup occurred. No new workflow rule was introduced.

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
