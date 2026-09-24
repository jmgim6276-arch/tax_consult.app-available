# UI 重设计进度

关联 Issue：[U0–U2 #42](https://github.com/jmgim6276-arch/caishui-suiyue/issues/42)、[U3 #44](https://github.com/jmgim6276-arch/caishui-suiyue/issues/44)、[U4 #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)、[U5 #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)。

| 阶段 | 状态 | 证据 | 后续 |
| --- | --- | --- | --- |
| U0 真实工程核验 | 已完成 | `BASELINE.md`、`SCENARIOS.json`、`NAVIGATION_MAP.md`、`GAPS.md`、`baseline/`、`logs/u0-*`；原算税测试 21 Pass、0 Fail、2 Skip | 进入 U1；Excel worker 专项另验 |
| U1 主框架与首页 | 原阶段已完成，视觉已纠偏 | `screenshots/u1-*.png`、`logs/u1-*`；当时的分组筛选、收藏和最近使用现已隐藏；算税测试 22 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 两个真实样板 | 原阶段已实施，视觉已纠偏 | `screenshots/u2-*.png`、`evidence/u2-*.html`、`logs/u2-*`；原请求/结果哈希一致，Qt 回归 23 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 录屏纠偏 | 当时待用户复核；2026-09-24 用户已授权开始 U3 | `screenshots/replica-*.png`、`logs/video-source-*`；原卡片图、工作区外边距、年薪深蓝内框及页签位置，两样板实际计算回归 | U2 Draft PR 不等于视觉已验收；剩余可见差异见 `GAPS.md` |
| U3 场景迁移 | 进行中；54 场景计算与 Qt 自动 UI 流程通过，逐页录屏外观待验 | `U3_LEDGER.md`、`logs/u3-full-with-resources-test.log`：26 Pass、0 Fail、0 Skip；`screenshots/u3-*.png` 六张代表页 | 居间费六结果区、独立股权对话框与其余逐页外观仍需对照 |
| U4 财税体检/票据 | 可运行部分已验，录屏全部功能未完成 | `U4_LEDGER.md`、匿名财报及发票实物输出、`logs/u4-*`、`screenshots/u4-*.png` | 三个票据页签缺接口；取消/权限/打开实物等桌面手动链路和完整报告 parity 待验 |
| U5 资源/账号/说明 | 可运行部分已验，三份说明和课程等缺资源/接口 | `U5_LEDGER.md`、`logs/u5-*`、`screenshots/u5-*.png`；资料 16 Pass、算税 27 Pass，UI/业务/账号本地演练编译 | PDF 正文全文索引、课程/三份动画正文、生产账号与默认程序实开未完成 |
| U6 综合验收 | 未开始 | — | 按执行包 ACCEPTANCE 逐条记录，不把源码候选冒充已验完整包 |
| U7 可选增强 | 未开始 | — | 按执行包在 U0–U6 可用版本验收后单独启动 |

本轮 U5 起点：`9fd99b27f3deb912afa25f445f1735be90e4780c` / `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`。U0 历史起点为 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff`；各阶段以 `docs/current-version.md` 的最新检查点为准。每阶段实际命令、退出状态与差异写入 `TEST_RESULTS.md`；未运行的项目明确标注。
