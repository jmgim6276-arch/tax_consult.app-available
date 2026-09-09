# 税务 HTML 中断恢复记录

恢复日期：2026-09-07。关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。中断已恢复；税务 HTML 阶段 2 于 2026-09-08 通过用户验收。当前范围、验证结果和交付入口统一见[阶段 2 记录](original-tax-html-20260907.md)。

## 接续位置

- 工作区：`C:/Users/Public/syycszj/.scratch/original-tax-20260907`；`restore-tax-html-20260907` 保留税务阶段，当前续做分支为 `add-smart-tax-20260908`。最新交付和 GitHub 同步统一见[当前续做记录](smart-tax-adaptive-ui-20260909.md)。
- 阶段 1 基线：`a5acd6f32f26763992603bed6106261efd9b49e9`；已验收税务 HTML 位于 `dcfbd11`，后续智能算税分支已包含该提交。
- 当前会话原先打开的 `cottontail-brushfire` 与桌面开发目录仍在旧基线 `d6e3fec`；不要在那里重复实现或覆盖已验收版本。
- 税务报告的下一阶段是原版 PPTX；当前用户任务还包含智能算税，按最新续做记录处理。本页不再保留已完成的税务 HTML 待办。

## 保留恢复凭证

恢复前 36 个修改/新增文件的原始字节备份位于 `build/recovery-20260907-182954/files/`，清单保存 SHA-256。阶段 2 交付时的 112 份源码、测试及资源快照位于 `build/tax-final-source-snapshot/`；这些是按日期保留的历史现场，当前状态以仓库阶段记录为准。未清除这些证据。

当时冒烟测试固定要求七张财务表，误报了原版内部随机分支产生的五表布局。恢复时确认两张可选明细表必须成对省略，并补上对应断言；产品随机行为未改变。其后已完成测试隔离、240 组逐图和最终页面对照、离线资源清单及实际工作簿六主题验证，详见阶段 2 记录和[可重复对照命令](../tests/tax-report-oracle/README.md)。
