# #162 桌面增量下载与重启选择

起点为 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`，本模块检查点为 `checkpoint/20261127-update-d-stage`。目标分支为 `integrate/update-desktop-1127`。验签来自 C 的 `b4b0d9e0a38d2656348457f1a2a5bf80da0bd54f`，启动和窗口保存来自 E5 的 `ff339bdc92f62e44955bd87ec2da09659ec3e583`。正式完整包入口由协调维护。[任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/162) · [P0.1 契约](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95#issuecomment-7209022167)

## 客户操作和磁盘交接

受管版本通过启动器的 `stage` 命令检查渠道，核对发现、原始签名清单和独立签名回执。客户端下载前逐文件比对现用版本与缓存。下载中显示完成百分比、字节进度和实测速率，中断保留按 SHA256 命名的分片。更新器确认当前仍发布同一候选后，落盘签名材料并原子写入 `state/staged-ready.json`。活动版本指针由 E 维护。

同一安装根同时只显示一个重启选择框。“稍后”把更新留给下次启动，“检查更新”可再次选择。“立即重启”在 `operation.lock` 内匹配清单哈希和原意图，写入 `restart-now`，释放锁并关闭选择框后调用 E 的保存和关闭流程。用户取消时只恢复相同哈希的 `restart-now`。打开选择框期间持有的 `update-choice.lock` 随进程结束自动释放，以便中断后重新选择。

## 在 Windows 复跑

从 D 工作区运行以下命令。参数中的目标应是新目录。脚本从本地 Git 对象取固定 C/E 源码，编译生产传输代码和 Qt 窗口交互，用临时安装目录、签名测试材料和回环 HTTP 运行。工具链为 Rust 1.88 GNU 与 Qt 5.9 MinGW，vendored 依赖由协调按 Cargo.lock 准备。

```powershell
$dev = 'C:/Users/22865/Documents/CaishuiDev'
& "$dev/toolchains/Python311/python.exe" tests/run-desktopdelta-joint.py `
    --tools "$dev/toolchains" `
    --vendor-config "$dev/evidence/update-system-1127/e-tooling/cargo-vendor.toml" `
    --output "$dev/evidence/update-system-1127/d/repeat-01"
```

联测证据位于 `CaishuiDev/evidence/update-system-1127/d/final-joint`。Rust 日志为 `rust.log`，Windows 窗口日志为 `windows-ui.log`，实际下载进度与选择框截图为 `download.png`、`choice.png`。测试覆盖 206 精确续传、200 整体替换、416 复核、429 重试、超时、断网重开、过期地址重新验签、拒绝异源地址、撤回及缓存复用。Windows 测试覆盖立即重启、稍后、再次提醒、关闭遭否决、另一进程拒绝、候选在表决前或期间改变、独立测试窗口的结束会话消息，以及真实网络进度进入状态栏。

## 交付与回退

本阶段验证 D/C/E 接口、真实签名数据及受控 Windows 进程。完整包的两条旧版升级、真实 Windows 关机和重启、A/B 完整服务与渠道发布由协调继续验收。程序回退入口为已交付 1126 完整包，源码回退点为本页所列起点。下一步在固定联合候选上验证客户报告和设置保留、三条安装路径的最终文件清单，并记录整包身份。
