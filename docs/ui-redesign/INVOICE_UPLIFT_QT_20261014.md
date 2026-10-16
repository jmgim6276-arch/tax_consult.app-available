# 开票加点测算：原版同屏布局与毛利率弹窗

任务：[Issue74](https://github.com/jmgim6276-arch/caishui-suiyue/issues/74)，父任务[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。固定业务起点 `11d49319e2e39cd6be86ecff55def5d5366aa50e` / `checkpoint/20261013-module-integration-closeout`，分支 `codex/next-74-invoice-uplift`，PR目标 `main`。文档快照 `checkpoint/20261013-next-round-launch-kit` 只作规则参考，不改变业务起点；PR115/116不是运行依赖。

## 目标、来源与边界

用户2026-10-14提供《开票加点测算.txt》并要求完成、交付新入口。图2只定义布局、控件、交互、文案与图标位置；沿用现有蓝白配色、字体和计算。图3提供22项历史行业毛利率参考，不代表当期统计值或新税收规则。输入文件、三幅图及原计算源的哈希见[来源凭证](evidence/invoice-uplift-reference-20261014.json)，私有原图和源码没有复制到仓库。

74-R1用户裁决：本页不增加社保／专项，仅做毛利率弹窗。74-R2用户裁决：本次允许额外最多2轮自动视觉核验，旧U2预算保留；实际用量由本模块验证凭证记录，不随新会话重置。

本页固定元，隐藏全部分类、单位选择及所有问号；两行企业选项、五行交易字段，毛利率右侧铅笔入口。弹窗选择后还需确定才回填，取消不改输入或结果；重新打开按当前数值预选，未知值不强选。一般纳税人的增值税税负率仍由用户输入，不套用毛利率表。直接显示全部原计算正文，隐藏完整报告入口；完整HTML保存仍使用未经预览改写的原计算结果。

底部保留五个原版标题：合同复用当前真实开票加点销售合同填写入口；三组说明只读现有原版字段原文，不冒充原动画；“增值税税负率计算方法”缺少原内容，保留禁用入口及缺源提示，不编造政策或方法。原版行业弹窗实现缺源，由用户提供的表格图恢复数据和选择行为。

## 修改归属、接口与联系

共享范围以[范围回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/74#issuecomment-6165748424)和[单处捕图IO回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/74#issuecomment-6165956781)为准：`SmartTaxWorkspace`仅修改精确 `invoice-uplift` 场景的装配、布局、固定元、草稿归一、全文预览、弹窗及退出恢复；共享测试仅更新该场景过时的问号、上下文菜单、单位期望，并将一处无保护捕图改用原有guard。其他数值、144组oracle、错误、保存和异步判定保留。

私有实现 `app/invoiceupliftpanel.h`；私有测试 `tests/invoice-uplift-panel-test.cpp/.pro`；私有打包器 `scripts/stage-invoice-uplift.py`。没有修改MainWindow、全局样式、资源／构建清单、计算引擎或其他模块实现。

公开业务接口没有增加。输入继续使用 `SmartTaxRequest`，本页金额固定元，百分比按原引擎约定；输出仍为原 `SmartTaxResult`。消费者为现有Workspace显示、复制与完整HTML保存。参数变更使结果失效；异步完成必须匹配既有请求版本；弹窗回填另外核对场景、输入存活、版本和权限。离开本页恢复结果滚动策略及共享布局，其他页保留各自单位和草稿。

| 职责 | 平台／服务／真实回邮ID | 状态 |
| --- | --- | --- |
| 执行 | Codex / 本机codex_tui / `01a135a2-0c8c-7862-8fc1-7ef05cb3a253` | 独立worktree `C:/Users/10255/.codex/worktrees/caishui-invoice-uplift-20261014` |
| 本轮协调 | Codex / 本机codex_tui / `01a13595-be84-7423-8a84-0296b2ee751e` | 已收到真实范围回执及N0开始／结束回执；工具投递成功不替代回执 |
| 用户 | 本执行会话 | 最终试用验收待记，执行者不自行合并 |

## 本轮验证

Qt5.9 / MinGW5.3 i686 Release。私有测试按正式程序设置Fusion、Microsoft YaHei UI 10pt、原QSS、HighDPI及原图标。支持窗口1248×828、1360×860；没有新增更小窗口支持。

GUI-74-N0：10 Pass / 0 Fail / 0 Skip，exit=0，无截图。覆盖144组原版正文哈希、元／万元同输入等价、输入边界；两个窗口各144组完整显示及无滚动；保存全文逐字节相等；弹窗未选／选择／取消／确定／重开；参数错误、异步过期、权限失效及切页返回。该轮绑定六输入快照 `5ae011e3563dbaea944075730945102cf5349e7ec496773ed2e73762e8e5c1e8` 和测试EXE `41895f82145b4ffe4e161ac4d91b2e751884aca8814066e1ca8e872f84710767`，它们不是源码提交身份。

完整 `business_engine` Release `-O2` 已实际编译exit0；全局无 `-ffloat-store`，既有注销报告单文件例外保留。静态10项中9项通过；`build-readiness.ps1` 报 `caishui-version.h`、`account-endpoint.h` 未解析，原门槛只扫描源码目录、未识别构建生成头及条件包含；原失败保留，未改脚本，不能将其写成通过。实际qmake构建与静态门槛分开记录。首次私有测试编译因Qt5.9不支持 `qEnvironmentVariable` 失败，改用 `qgetenv` 后重编通过，原失败日志保留。

GUI-74-N1共享受影响回归实际完成19个指定slots，21 Pass / 0 Fail / 0 Skip，exit0，67256ms，无截图并已明确释放时段。覆盖54场景、原函数／对话框／优化器／行业表／工资表及269组原报告oracle、全文保存、单位／草稿／导航和动画时序。明确使用Windows平台，移除 `SYY_REDUCE_MOTION` 以保留原动画断言，`SYY_SKIP_CAPTURE=1`且清空其他capture环境；没有修改源码断言。详见[共享回归凭证](evidence/invoice-uplift-shared-n1-20261014.json)。视觉轮次和完整候选运行验证待各自实际开始编号。历史测试数字不计入本轮通过。首个ABA采用本基线 `invoice-uplift→annual-planning→invoice-uplift`；与本轮Issue68新实现的组合由协调者在冻结两个head后另行安排，未将基线组合扩写为新模块整合通过。

## 完整包、回退与用户验收安排

统一现役包仍是 `C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`，Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`；manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`，EXE `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。本次实际扫描5530项中5528匹配，横版3行／竖版6行两份费用报销模板不符原清单，旧包和证据原样保留。

本模块新候选尚待源码冻结后组装。私有打包器先核验全部继承文件，只允许上述两项已知差异；在**新目录**中取完整回退包里符合原声明哈希的原模板，并在新manifest逐项说明来源，不覆盖旧包或修改旧清单。新包携带完整Qt、workers、文库、合同和原PPT环境；普通UI壳不作为交付替代。候选入口及实际源码／EXE／manifest身份将单独记录。

用户试用按上述两窗口核对空态、两类企业输入、毛利率弹窗确认／取消、完整结果、错误及切页恢复；验收结论需绑定具体候选目录、运行源码SHA和PR head，日期／范围待用户在本会话给出。未自推定验收通过，协调者负责后续核对合并。

运行回退：`C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`整目录；源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。源码回退另建worktree至固定11d基线，保留当前现场。

继续保留：统一整合包用户整体验收待记、奖金额外压缩39px历史压力失败、干净Windows／生产账号／全部原报告等价未验。本任务不宣称消除这些限制，不执行客户发布、部署、清理或自动委派。


## ??????????2026-10-14?

V1?????????????9????1248?828?1360?860???????????????????????????exit0?3/0/0??????SHA256?[evidence.json](evidence/invoice-uplift-v1/evidence.json)????????????????????????????????????????????

??????????2??V1??1/2??U2?????????????????????invoice-uplift?????????????????????FullPreview??BlueSamplePreview??????????????????????????HTML??????????????????????

??????????business_engine Release -O2 exit0?EXE SHA256 `cf2791e94ca94308edb03b480a470b3e4ea8e68d6ab805dddcd8876dd976ecdd`?????EXE `d24b0aeb76e1d47749c75a159ad3cb04e9652fc4ce1e4c4cbf6ac3dc645d0d03`?????EXE `ed600284bae1a1d321075223bb835ff291a8c6a22872a8d1a7f32d19894358ac`?????????5/0/0?exit0????????? `1efd7545c510d9f8044f5903770217e9a1e1de273a147d6e2cb144f8f16cbc52`??????????N1?V2????? `build/run-invoice-v1-fix-n1.ps1`?`build/run-invoice-visual-v2.ps1`?????????????????ID?????????????V2??????????_02????????????

## 视觉复核与修正冻结（2026-10-14）

V1按协调者实际桌面时段完成：9张图覆盖1248×828／1360×860的空态、小规模／一般纳税人结果、错误及毛利率弹窗；测试exit0，3/0/0。图片与逐图SHA256见[evidence.json](evidence/invoice-uplift-v1/evidence.json)。发现两项视觉不符：结果正文仍用旧深蓝底浅字；标题显示长业务介绍而不是“开票加点测算”。

用户授权本次最多额外2轮，V1计为1/2，旧U2不重置。按协调者确认的既有页面范围，只针对invoice-uplift将页标题固定为“开票加点测算”，并仅在私有FullPreview中把BlueSamplePreview的旧暗色内容转为页面蓝白色；不改计算、完整原文、保存HTML或其他场景。现有图片保持原样作为失败前证据。

修正代码已编译：完整business_engine Release -O2 exit0，EXE SHA256 `cf2791e94ca94308edb03b480a470b3e4ea8e68d6ab805dddcd8876dd976ecdd`；私有测试EXE `d24b0aeb76e1d47749c75a159ad3cb04e9652fc4ce1e4c4cbf6ac3dc645d0d03`；共享测试EXE `ed600284bae1a1d321075223bb835ff291a8c6a22872a8d1a7f32d19894358ac`。纯无窗口修正测试5/0/0，exit0；冻结源码语义快照 `1efd7545c510d9f8044f5903770217e9a1e1de273a147d6e2cb144f8f16cbc52`。更新后的私有／共享N1与V2脚本分别为 `build/run-invoice-v1-fix-n1.ps1`、`build/run-invoice-visual-v2.ps1`；两者仍待协调者分别发实际桌面开始ID，不能据批次许可自行启动。V2尚未运行，完整新候选_02尚未组装，用户验收待记。

### N1-FIX首轮结果与后续修正（2026-10-14）

协调者实际开始ID `GUI-74-N1-FIX-20261014-2030`。修正冻结提交 `349a65322743cb3ee79859c7f54e2a73438d0848` 的实际Qt测试显示页标题仍被 `ChangeScenario` 后段的通用sample说明覆盖。私有N1实测6通过／1失败／0跳过、exit1，24894ms；仅 `pageContractAndLifecycle` 的页标题断言失败。全文输出两窗口、过期回复、毛利率选择等其余私有槽通过；脚本按私有失败停止，共享N1未运行，实际截图0并已释放。完整失败输出由本段配套证据保存。

该检查发现应在sample文案分支中按invoice-uplift选择标题；修复后完整程序与两测试目标已重新编译。私有无窗口原版oracle、边界、配色共5通过／0失败／0跳过，exit0，698ms。候选_02在发现前已用提交349a653组装，文件完整扫描5527运行文件＋4辅助文件无差异，但其标题N1失败，保留作失败证据，不作为最终试用包；不得覆盖或续跑。后续源码冻结使用 `checkpoint/20261014-invoice-uplift-visual-fix-02`，新候选须用全新目录。N1失败、共享未运行及V2待实际开始分别记录。

第二次修正已移至 `sample` 分支内最终标题赋值处，避免随后通用文本覆盖。新源码快照语义SHA256 `bb0080c3a963a0b16224aa5e4305441c88ac55e4b7264cd4c147307b3d39035f`，详见[输入与二进制指纹](evidence/invoice-uplift-n1fix2-inputs-20261014.json)。私有测试EXE `247da5aa644253ff6012f7fc06fd6051d616435adb59d734d68504f232a7e7e9`、共享测试EXE `ac788d6880bdd6cfe452a8b18cbc194314c8ff0f57d1266180ff4eb49413d8dc`、完整程序EXE `b32bc528c84671e993f21673e078b04d2c66d43f2fbac36e5727e468fb759997`均在更正后重新构建。纯无窗口5/0/0已实际通过。新N1／V2脚本：`build/run-invoice-v2-fix-n1.ps1`、`build/run-invoice-visual-v2-fix2.ps1`，两者哈希和源身份记录在运行环境的冻结凭证中；待新N1启动回执，随后才申请V2实际开始ID。候选_02保留；新包计划使用不同的候选目录。

### 颜色合同单槽复验（2026-10-14）

协调者确认仅更新共享测试 `samplePagesAndCapture` 的 `invoice-uplift` 分支：预览验证白底 `#ffffff`、蓝字 `#163a5f`，并确保不含旧暗底 `#103d6b`；年度规划暗色期待、结果原文／数值、其余共享槽和捕图guard不变。共享测试源SHA256 `9ccea8afbbe628638506dcd8d3116cc66b7b8ae1aa6a6994dfe11b431047e62b`，重编EXE `daa3b7de777516c58f866af3a1079e4a17a5d4940121fa7131e0263f461da8c6`。

在 `GUI-74-N1-FIX2-20261014-B01` 中，私有槽7/0/0、exit0、26038ms；共享19个指定slots为20/1/0、exit1、77006ms，唯一失败为本段修订的旧深色期待。18个其他共享slots均通过。随后协调者另发单槽 `GUI-74-PALETTE-N0-20261014-B01`；只重跑 `samplePagesAndCapture`，QtTest总计3/0/0（含init/cleanup，目标slot通过），exit0、3948ms，实际截图0。全文／数值和年度规划深色期望均保留。完整两次共享日志及JSON见[颜色合同复验证据](evidence/invoice-uplift-palette-contract-20261014.json)。V2仍待独立实际启动ID；视觉预算仍为1/2，完整候选包运行验证和用户验收待办。
### Preview palette code fix and candidate 04 (2026-10-14)

The V2 visual result remains failed: small-business and general-taxpayer result text was unreadable on a dark-blue surface. The nine images are preserved, and the authorized V1/V2 visual budget (2/2) is exhausted. No additional screenshots were taken.

The preview now normalizes `background`, `background-color`, and HTML `bgcolor` values, maps `#103D6B` text to `#164B82`, and applies a white result-widget surface only to invoice-uplift. Engine calculations and saved HTML are unchanged. Private offscreen QtTest passed 6/0/0, exit 0, including palette contract, page lifecycle and both viewport full-output matrices; evidence is under `evidence/invoice-uplift-palette-fix-20261014/`. This does not establish visual success.

Frozen app source: `a117f0ec5e135ece33f9280138c5b5c4c62bb5d6` / `checkpoint/20261014-invoice-uplift-preview-palette-fix`. Candidate 04 is `C:/Users/10255/Documents/财税分析工具验收/开票加点测算_内部候选_20261014_04/START.cmd`; manifest SHA256 `61382b74dd2396bd1ceb1696543177e234bb2bc85e080eed89b5b67e75177c7b`, EXE SHA256 `e1ead5a0c7f715bf9de94a9825e7094666f36c53a329792a91d3284c533ffaa7`, 5,527 runtime + 4 auxiliary files, zero mismatches. The two inherited template discrepancies were repaired only in this new candidate.

Package health/four-report/hidden-window verification is pending a coordinator start ID; user acceptance is pending. Do not describe candidate 04 as visually accepted or fully usable.

The package-only verification runner is `scripts/verify-invoice-candidate-04.ps1` (SHA256 `34e864cb9938ff18e2498c7fc7ea2a347b852bef9cc0da19dea7bbf36b672bee`). It checks candidate manifest and EXE identities before use, then runs internal health checks, validates all four report exports, and creates/responds/closes its own main window hidden with capture disabled. Expected duration is 10–15 minutes. It has not run; wait for a coordinator-issued actual start ID.
