# UI 重设计进度

关联 Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/42

| 阶段 | 状态 | 证据 | 后续 |
| --- | --- | --- | --- |
| U0 真实工程核验 | 已完成 | `BASELINE.md`、`SCENARIOS.json`、`NAVIGATION_MAP.md`、`GAPS.md`、`baseline/`、`logs/u0-*`；原算税测试 21 Pass、0 Fail、2 Skip | 进入 U1；Excel worker 专项另验 |
| U1 主框架与首页 | 原阶段已完成，视觉已纠偏 | `screenshots/u1-*.png`、`logs/u1-*`；当时的分组筛选、收藏和最近使用现已隐藏；算税测试 22 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 两个真实样板 | 原阶段已实施，视觉已纠偏 | `screenshots/u2-*.png`、`evidence/u2-*.html`、`logs/u2-*`；原请求/结果哈希一致，Qt 回归 23 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 录屏纠偏 | 当时待用户复核；2026-09-24 用户已授权开始 U3 | `screenshots/replica-*.png`、`logs/video-source-*`；原卡片图、工作区外边距、年薪深蓝内框及页签位置，两样板实际计算回归 | U2 Draft PR 不等于视觉已验收；剩余可见差异见 `GAPS.md` |
| U3 场景迁移 | 进行中；54 场景计算与 Qt 自动 UI 流程通过，逐页录屏外观待验 | `U3_LEDGER.md`、`logs/u3-full-with-resources-test.log`：26 Pass、0 Fail、0 Skip；`screenshots/u3-*.png` 六张代表页 | 居间费六结果区、独立股权对话框与其余逐页外观仍需对照 |
| U4–U6 | 未开始 | — | U3 当前改动完成检查点后逐阶段推进 |
| U7 可选增强 | 未开始 | — | 按执行包在 U0–U6 可用版本验收后单独启动 |

当前源码起点：`48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。主工作树的既有未提交改动保持原样。每阶段实际命令、退出状态与差异写入 `TEST_RESULTS.md`；未运行的项目明确标注。
