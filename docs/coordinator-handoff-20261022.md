# 新协调 Agent 接管说明（2026-10-22）

目标是接管本财税项目的协调职责：先核验已交付版本和工作边界，再根据用户下一项业务目标安排后续任务。当前源码、运行包和会话地址以[当前版本](current-version.md)为准；本页提供可重复执行的接管顺序，不建立第二套版本台账。

## 打开哪个项目

本机为新会话准备的源码工作区：`C:/Users/22865/Documents/CaishuiDev/worktrees/coordinator-main-20261022`，起点为统一主线检查点`checkpoint/20261022-workflow-main`。该标签对应本次PR149合main的提交；交付前由旧协调者验证存在并与远端main一致。将这个目录作为新会话的项目目录；其他模块继续各用独立worktree。

`CaishuiDev/source`仍是旧e3d6881，不能因名字是source就作为最新起点。原工作区、分支、工具链、资料和完整包保留；需要更新基线时先比较，不reset、覆盖或删除原现场。

## 首次接管步骤

1. 先读`AGENTS.md`、本文、`docs/current-version.md`、`docs/module-development-workflow.md`和`docs/agents/issue-tracker.md`，然后核对实际Git及[Issue94](https://github.com/jmgim6276-arch/caishui-suiyue/issues/94)、[Issue95](https://github.com/jmgim6276-arch/caishui-suiyue/issues/95)的最终交接。PR147/149应均为MERGED，主线检查点应可解析；不把草稿PR或文档提交当作运行源码。
2. 在该目录执行下列命令；开发Python使用已安装的Python311，不使用包内Python3.8执行开发检查。核对commit/远端tag；如果main已继续前进，比较来源及差异，不按时间戳选版本。

```powershell
git status --short
git rev-parse HEAD
git rev-parse "checkpoint/20261022-workflow-main^{commit}"
& "C:/Users/22865/Documents/CaishuiDev/toolchains/Python311/python.exe" scripts/check-development-workflow.py
& "C:/Users/22865/Documents/CaishuiDev/toolchains/Python311/python.exe" -m unittest discover -s tests -p development_workflow_test.py -v
& "C:/Users/22865/Documents/CaishuiDev/toolchains/Python311/python.exe" scripts/verify-runtime-package.py --package "C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02" --repo . --expected-source 33b6de3b8532541433c8d59cef46ad1b3ce77f72 --expected-manifest bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03 --expected-exe d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a
```

3. 本轮已验基准为流程测试11项通过、0跳过，02包5564项声明文件全部匹配。文档链接数随正常文档更新可变化，以零错误为准。不得为接管成功删测试、放宽断言、重写包清单或隐藏非0退出码。校验失败时记录具体缺项并继续独立可核内容；无法完成的核对标pending，不记接管通过。本轮不要求再次运行GUI或报告oracle。
4. 登记新协调会话的真实投递地址。当前旧协调Codex threadId为`01a14461-d238-7520-8213-166ec1adb15f`；它是追溯地址，不是新会话ID。新ID须由宿主明确提供或原生任务工具实证，不能用目录名、分支名或猜测代替。将已验证的新地址及核对日期回填`docs/current-version.md`的协调入口和Issue95；相关文档变更按检查点/PR规则保存。如果工具无法取得真实ID，明确写“投递地址待登记”，使用Issue记录并由用户转交，不声称直接投递已可用。
5. 向用户发不超过10行的接管回执：工作区/HEAD/固定tag、PR147/149状态、检查命令及结果、运行包身份、新会话投递地址或待登记状态、待办和权限边界。进度与阻碍沿用当前版本及Issue，恢复会话时先查它们，不另建重复总记忆。核对完成后接收用户下一项具体业务任务，不自行扩充产品范围。

## 协调职责与当前边界

共享`mainwindow`、构建/资源清单、全局样式和版本入口由协调者统一装配；模块任务使用固定共同基线和独立工作区，声明共享文件及实际PR head。业务目标明确后按现有授权连续完成实现、定向验证、提交和交接；新业务目标、合并、发布及清场分别核对授权，当前“合并147/149”授权不能转成后续所有PR自动合并。

当前已接六报告入口，视频课程已移除。02包是内部试用交付；用户整体验收、R10剩余功能、生产账号、干净Windows和全报告严格等价仍待完成。原进销项HTML与同目录通用PPTX输出有边界差异，不能统称原版PPTX已恢复。

CI历史FAILURE由GitHub付款/额度导致作业未启动，本机成功不替代云端执行；开工核对最新head状态。通用运行执行器、既有多套打包脚本迁移仍是后续流程任务，不默认优先于用户业务目标。

本次文档/流程合并不改变Runtime源码或02完整包。源码回退、整目录运行回退和必须保留的旧协调分支见当前版本与[知识收尾凭证](knowledge-closeout-20261021.md#清场预览)；不清理、不客户发布、不直接修改平台生成记忆。
