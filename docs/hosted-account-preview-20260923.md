# 手机号审批账号：完整业务版候选（2026-09-23）

需求来源：[Issue #40](https://github.com/jmgim6276-arch/caishui-suiyue/issues/40)。账号服务由[账号服务 PR #41](https://github.com/jmgim6276-arch/caishui-suiyue/pull/41)提供；本次桌面适配从[启动画面与图标 PR #87](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/87)的 `48ea0be9f9c8991a52fe403f181bf005c2e3ffff` 开始，未改动该分支。

本页下方的包身份是首次账号候选的历史记录。当前客户自主设密安装器的源码、清单、SHA256 和测试入口统一见[当前版本](current-version.md)。

## 首次候选交付身份（历史）

| 对象 | 固定值 |
| --- | --- |
| 桌面应用源码 | `f3ab3806f364364c5d593079d86604db0ea6b68f` |
| 完整包 | `C:\Users\10255\Documents\财税分析工具验收\账号审批单设备_20260923_完整业务版_候选` |
| 入口 | 包根目录 `START.cmd` |
| `manifest.json` SHA256 | `b9eb1800c00ac7f6370b41da25b5c3eb96f0d2a0d75de96a0dbc537936f78bbd` |
| `program/caishui-ui-shell.exe` SHA256 | `a1ba5f1d13f8eb48d2775ec86621e3d8b11638df927e2a4277b5b4e3ce2b7357` |
| 资料与运行时基线 | PR #87 的完整业务版 `_2`；基线清单 SHA256 `90ec1c02ec780aee5a89c987ebc8a2fa5ac3c462825af68b81629027f3f11e3f` |

包内 5518 个程序文件已逐一按新清单核验。暂不使用旧账号 ZIP、旧 UI 壳或 PR #87 的未登录 EXE 来代表本候选。客户财务文件和报告仍存于本机，不发送给账号服务。

2026-09-23 曾将此完整包制成首个账号试用版 Windows 安装器，随后修订客户自主设密流程并重新打包。当前交付入口、安装器哈希、检查点和下一步统一以[当前版本入口](current-version.md)为准；包目录的 `START.cmd` 只供内部核验。安装器使用当前用户权限，固定安装到本地程序目录，并含 Windows 桌面快捷方式、使用说明和卸载入口。

## 行为

使用 Qt 5.9 / MinGW 5.3 i686、release `business_engine`、`-ffloat-store`、`CONFIG+=hosted_account_client`，账号地址编译为 `https://cwbg.tcintelligence.com`。软件打开后先显示手机号与密码登录；未登录或管理员尚未开通时不创建业务主窗口。客户在软件端自行设置并保管密码；后台只按手机号预建、开通或停用，无需输入客户密码。注册后可等待管理员核实手机号并开通；登录不需要短信验证码。

服务端同一账号只保留一个有效会话。后一次登录撤销前一次令牌；桌面端每 5 秒检查一次，给业务模块的本地授权最多 12 秒且失效后不可恢复。财务分析的校验、生成、结果页和导出在工作线程中向服务端重新确认，并在生成／导出后再次确认。断网、停用、过期或另一设备登录都会停止新的受保护操作并提示重新登录。无界面健康检查保留；旧的 `--verify-install` 报告命令在账号构建中不可用。

已有 `account_client` 配置是另一套四设备协议，本候选未与其混用。旧的无账号程序仍可能在持有它的电脑上独立运行；本次登录限制只约束此新包。该候选通过包内 `START.cmd` 直接运行，未接入自动更新启动器。

## 实际验证

- Qt 完整业务目标实际编译成功，使用与基线相同的 `-ffloat-store`。`tests/ui-shell-regression.ps1` 通过。
- `hosted-access-gate-test`：4 PASS，包含跨线程撤销与续权竞争。
- 线上 HTTPS 健康检查 200，匿名会话 401。使用一次性已开通账号运行同一 C++ 客户端的 `hosted-live-session-test`，验证首登可用、二次登录立即使首登失效、新会话可用、退出撤销会话；测试账号与手机号限流记录已删除。测试不记录手机号、密码或令牌。
- 包内 `acceptance/hosted-account/result.json`：5518 个文件哈希和 Windows 无界面健康检查通过。`acceptance/hosted-gate/result.json`：包内 EXE 的旧 `--verify-install` 命令在未登录时停留于登录入口，未生成报告。
- 安装器构建再次核对 5518 个文件；本机隔离安装、安装后清单与 Qt 健康检查、可见登录窗口及 Qt 模块来源、随包 Python、未登录拦截、快捷方式和卸载通过。该测试不是一台干净 Windows，且没有使用已开通账号进入业务模块；证据见当前版本入口指定构建目录的 `verification/installed-local-1/installer-result.json`。
- 资料、财税 HTML/PPTX 的四种报告以及启动画面运行时验证来自未登录基线完整包 #87；这次未把基线的报告通过误记为账号包的重新验证。

## 尚需验收

当前安装器是**试用候选**。尚未在安装后的可见 Windows 界面完成已开通账号登录、待开通状态、停用/断网和五模块操作回归；没有在账号包中重新生成四份报告，也未做干净 Windows、安装器代码签名或客户现场试用。正式客户发布应在这些路径验收后更新包身份与验收结论。不能仅凭本次源代码编译、服务端测试或本机安装测试认定正式发布完成。
