---
name: shuicanmou-regression-gate
description: 税参谋桌面项目的历史回归校验。每次代码或资源修改完成、候选封包、发版前，以及接到“回查老问题”时调用；在独立 Windows 测试环境运行全套，核实磁盘证据、签名安装包和历史版本连续性。
---

# 税参谋发版防回归总校验

1. 从当前桌面仓库根目录读取 `docs/historical-regression.md` 与 `scripts/regression_gate/catalog.json`。对照任务和 Git 历史，有新修复就先补可失败的匿名测试与登记项，再运行全套。外部 skill 只定位流程，测试符合当前候选源码才有效。
2. 使用 D 盘独立工作区、测试资料、缓存、用户配置与全新的回执目录。只用合成样件。勿打开客户文件或取用真实账户、凭据、截图与业务日志。涉及系统设置、升级、卸载、网络及交互测试，只使用隔离资源。缺少环境就记为未验。
3. 每次修改完成运行 `python -B scripts/shuicanmou_regression_gate.py run --config <D盘本机配置.json> --program <D盘待测program目录> --out <D盘全新证据目录>`。退出非零时查看具体项，区分产品回归、测试损坏、测试条件缺失。修正后在新的目录重跑，保留此前失败证据。
4. 正式封包传 `--regression-receipt <本次regression.json>` 给 `seal-managed`。上传前对真正安装后的目录运行全套，再以 `release-check` 核对安装器、签名清单、回执、启动器、blobs 与实际文件。参数以仓库命令的 `--help` 为准。
5. 每轮汇报写明源码 SHA、运行文件 SHA、通过/失败/未测数量、失败项和证据路径。历史通过、CI 未启动、编译成功或源码扫描均不能替代要求的实机点击、播放、升级或回滚。任一必验项缺证或失败即停止放行。
