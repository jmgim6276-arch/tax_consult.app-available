# UI 重设计进度

关联 Issue：[U0–U2 #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42)、[U3 #44](https://github.com/jmgim6276-arch/caishui-suiyue/issues/44)、[U4 #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)、[U5 #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)、[U6 #47](https://github.com/jmgim6276-arch/caishui-suiyue/issues/47)、[U7 #48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48)。

| 阶段 | 状态 | 证据 | 后续 |
| --- | --- | --- | --- |
| U0 真实工程核验 | 已完成 | `BASELINE.md`、`SCENARIOS.json`、`NAVIGATION_MAP.md`、`GAPS.md`、`baseline/`、`logs/u0-*`；原算税测试 21 Pass、0 Fail、2 Skip | 进入 U1；Excel worker 专项另验 |
| U1 主框架与首页 | 原阶段已完成，视觉已纠偏 | `screenshots/u1-*.png`、`logs/u1-*`；当时的分组筛选、收藏和最近使用现已隐藏；算税测试 22 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 两个真实样板 | 原阶段已实施，视觉已纠偏 | `screenshots/u2-*.png`、`evidence/u2-*.html`、`logs/u2-*`；原请求/结果哈希一致，Qt 回归 23 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 录屏纠偏 | 当时待用户复核；2026-09-24 用户已授权开始 U3 | `screenshots/replica-*.png`、`logs/video-source-*`；原卡片图、工作区外边距、年薪深蓝内框及页签位置，两样板实际计算回归 | U2 Draft PR 不等于视觉已验收；剩余可见差异见 `GAPS.md` |
| U3 场景迁移 | 进行中；54 场景计算与 Qt 自动 UI 流程通过，逐页录屏外观待验 | `U3_LEDGER.md`、`logs/u3-full-with-resources-test.log`：26 Pass、0 Fail、0 Skip；`screenshots/u3-*.png` 六张代表页 | 居间费六结果区、独立股权对话框与其余逐页外观仍需对照 |
| U4 财税体检/票据 | 可运行部分已验，录屏全部功能未完成 | `U4_LEDGER.md`、匿名财报及发票实物输出、`logs/u4-*`、`screenshots/u4-*.png` | 三个票据页签缺接口；取消/权限/打开实物等桌面手动链路和完整报告 parity 待验 |
| U5 资源/账号/说明 | 可运行部分已验，三份说明和课程等缺资源/接口 | `U5_LEDGER.md`、`logs/u5-*`、`screenshots/u5-*.png`；资料 16 Pass、算税 27 Pass，UI/业务/账号本地演练编译 | PDF 正文全文索引、课程/三份动画正文、生产账号与默认程序实开未完成 |
| U6 综合验收 | 部分完成；内部候选可运行，8 项阻塞/1 项未执行 | `FINAL_REPORT.md`、`U6_ACCEPTANCE.md`、`RUNBOOK.md`；55 项矩阵 44 Pass、0 Fail、8 Blocked、2 NotApplicable、1 NotRun；5518 文件哈希、四报告、28 项算税测试、三尺寸 Qt 截图 | 补资源/接口、报告严格等价、生产账号、125/150% DPI 与 U3 逐页视觉后再申请完整验收 |
| U7 用户追加的录屏尺寸与结果修正 | 两个源码检查点已验，视觉待用户逐页确认；完整业务包未更新 | `U7_LAYOUT_EVIDENCE.md`、`screenshots/u7-*.png`、`logs/u7-*`；54 场景首屏零滚动，年薪/居间费/逐月/股权及收入形式四象限截图，算税/Qt 与 UI/业务源码构建通过 | 对照剩余专属编组、插图与交互；U6 阻塞项维持原状态 |

U7 源码起点：`0c2fb3e2b49fa63ae1ef416bc5fa9b3441b6586d` / `checkpoint/20260924-ui-redesign-u6-internal-acceptance`；四象限续做起点为 `fd66abc50bc790f57947442b8a66d3a575139717` / `checkpoint/20260924-qt-recording-layout-results`。U6 的历史起点为 `074b117969d80b6091c74a8ed62ac4d90838ba6f`，U0 为 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。各阶段以 `docs/current-version.md` 的最新检查点为准；U7 详细命令与限制见 `U7_LAYOUT_EVIDENCE.md`，以前阶段见 `TEST_RESULTS.md`。
