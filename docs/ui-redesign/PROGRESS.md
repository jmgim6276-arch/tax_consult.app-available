# UI 重设计进度

关联 Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/42

| 阶段 | 状态 | 证据 | 后续 |
| --- | --- | --- | --- |
| U0 真实工程核验 | 已完成 | `BASELINE.md`、`SCENARIOS.json`、`NAVIGATION_MAP.md`、`GAPS.md`、`baseline/`、`logs/u0-*`；原算税测试 21 Pass、0 Fail、2 Skip | 进入 U1；Excel worker 专项另验 |
| U1 主框架与首页 | 已完成 | `screenshots/u1-*.png`、`logs/u1-*`；七项导航、24 入口分组搜索、收藏和最近使用；算税测试 22 Pass、0 Fail、2 Skip | 进入 U2 两个样板 |
| U2 两个真实样板 | 已实施，待用户视觉确认 | `screenshots/u2-*.png`、`evidence/u2-*.html`、`logs/u2-*`；原请求/结果哈希一致，Qt 回归 23 Pass、0 Fail、2 Skip | 停在 U2 验收点；等待确认后再规划 U3 |
| U3–U7 | 未开始 | — | 等待 U2 视觉确认，不自动启动 |

当前源码起点：`48ea0be9f9c8991a52fe403f181bf005c2e3ffff`。主工作树的既有未提交改动保持原样。每阶段实际命令、退出状态与差异写入 `TEST_RESULTS.md`；未运行的项目明确标注。
