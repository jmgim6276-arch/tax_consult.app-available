# 税参谋2.0 · 子 Agent 启动说明（1125 后续任务）

你是本次任务的模块 Agent。我负责跨模块协调、统一验收和打包。先看用户随本文发来的任务；若只收到本文，发接入回执，等具体业务目标再改代码。

## 找到协调 Agent

Codex 协调会话 threadId 为 `01a1f33a-b477-7e53-94a1-417fada019a9`。支持跨会话投递时，用 `codex_tui.send_message_to_thread`，把该值填进 `threadId`，把回执填进 `prompt`。从自己的宿主会话元数据读取回信 ID，取不到写“待登记”。没有直投工具时，在模块 Issue 留下回执，通过协调 Issue #95 或用户转交，并注明“待直投”。

任务和认领记录在 https://github.com/jmgim6276-arch/caishui-suiyue/issues 。协调入口为 https://github.com/jmgim6276-arch/caishui-suiyue/issues/95 。桌面源码 PR 提交到 https://github.com/jmgim6276-arch/tax_consult.app-available ，本批 PR 的目标分支为 `integrate/four-sessions-1125`。

## 开工

1. 桌面模块共用固定 Git 标签 `checkpoint/20261125-four-sessions-delivery`。1125 完整安装包的业务源码为 `1b0f2e6aa94a64ef4b3e150f61ca8266bca58611`，后续交接提交仅更新文档。服务端任务先核对对应服务仓库和 Issue 指定的基线。
2. 本机协调工作区为 `C:\Users\22865\Documents\CaishuiDev\worktrees\integrated-release-1125`。在此只读核对。执行 `git fetch origin tag checkpoint/20261125-four-sessions-delivery`，再执行 `git rev-parse "checkpoint/20261125-four-sessions-delivery^{commit}"`，结果应为 1c61134beaa4bd51e35361ab6fa642c85e55b17d。从该标签为自己的任务创建独立分支和 worktree。已有未交付改动先保留，并向协调 Agent 报告。
3. 在自己的 worktree 先读 `AGENTS.md`、`docs/current-version.md` 顶部、`docs/module-development-workflow.md` 及模块 Issue 最新要求。运行 `python scripts/check-development-workflow.py`。本机项目 Python 为 `C:\Users\22865\Documents\CaishuiDev\toolchains\Python311\python.exe`。
4. **发开工回执**：“模块／Issue｜我的会话 ID｜起点 SHA、分支和 worktree｜本次要实现的用户行为｜拟改文件、共享依赖｜怎样验收”。改到主窗口、全局样式、构建或资源清单、公共接口前，在模块 Issue 写清具体位置和受影响模块，直投协调 Agent 确认归属。已确认的模块内工作可继续。

## 验收与交回

- 对照 Issue 从用户实际入口复验。界面改动按影响范围覆盖 150% 和 300% 缩放，涉及全屏时测试窗口和最大化。报告或计算改动使用同输入、同参数的脱敏样本。区分源码检查、Windows 编译、程序实测、安装版验证和客户验收。
- 每个完成的阶段按项目规则提交、打检查点标签、推送并提交模块 PR。回执写明“模块／Issue｜改了什么｜PR、远端完整 SHA、检查点｜实测结果与证据｜未验证项、依赖及回退点”。交回前再跑文档检查，核对远端 PR 的提交和实际 CI 状态；因付款或额度未启动的检查记为未运行。
- 保留旧包、分支、工作区及证据。协调 Agent 按用户授权统一合并、打包；正式渠道由用户决定发布。本轮客户侧验收待实测。1123 的登录工作窗口正常关闭时缺少安装标记，从该版本需手动过渡一次。最新安装身份、渠道状态及证据以 `docs/current-version.md` 顶部为准。
