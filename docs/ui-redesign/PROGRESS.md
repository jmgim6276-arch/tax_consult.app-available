# UI 重设计进度

关联 Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/42

| 阶段 | 状态 | 证据 | 后续 |
| --- | --- | --- | --- |
| U0 真实工程核验 | 已完成 | `BASELINE.md`、`SCENARIOS.json`、`NAVIGATION_MAP.md`、`GAPS.md`、`baseline/`、`logs/u0-*`；原算税测试 21 Pass、0 Fail、2 Skip | 进入 U1；Excel worker 专项另验 |
| U1 主框架与首页 | 原阶段已完成，视觉已纠偏 | `screenshots/u1-*.png`、`logs/u1-*`；当时的分组筛选、收藏和最近使用现已隐藏；算税测试 22 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 两个真实样板 | 原阶段已实施，视觉已纠偏 | `screenshots/u2-*.png`、`evidence/u2-*.html`、`logs/u2-*`；原请求/结果哈希一致，Qt 回归 23 Pass、0 Fail、2 Skip | 以纠偏行和当前截图为准 |
| U2 录屏纠偏 | 已按用户确认的唯一视觉基准再校正，待用户按聊天内截图复核 | `screenshots/replica-*.png`、`logs/video-source-*`；原卡片图、工作区外边距、年薪深蓝内框及页签位置，两样板实际计算回归 | 保持 Draft PR；用户确认前不进入 U3；剩余可见差异见 `GAPS.md` |
| U3–U7 | 未开始 | — | 等待 U2 视觉确认，不自动启动 |

当前源码起点：`48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。主工作树的既有未提交改动保持原样。每阶段实际命令、退出状态与差异写入 `TEST_RESULTS.md`；未运行的项目明确标注。
