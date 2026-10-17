# 合伙创业股权评估：自动打开报告

任务：[Issue90](https://github.com/jmgim6276-arch/caishui-suiyue/issues/90)，父任务[Issue88](https://github.com/jmgim6276-arch/caishui-suiyue/issues/88)。用户要求评估成功后结果栏只显示“分析报告已生成。”并直接打开完整HTML。仅修改`smarttaxworkspace.cpp`的股权成功结果分支，复用现有`OpenReport()`通过系统默认浏览器打开本地HTML；计算、正文、图表、公共接口和其他场景未改。

## 源码与协作

- Base/源码回退：`e3d688191af15bfe8bcf53f588d16a1a5405b8f5` / `checkpoint/20261017-local-development-handoff`，本地与远端peeled SHA一致。
- 分支：`codex/equity-report-auto-open-20261017`；工作树：`C:/Users/22865/Documents/CaishuiDev/worktrees/equity-report-auto-open-20261017`。
- 源码检查点：`checkpoint/20261017-equity-report-auto-open`；PR目标：`integration/20261017-existing-functionality`。PR140仍Draft/Open、未合main，内容已在基线，不重复导入；PR121不接入。
- 本模块专属测试为`tests/equity-report-auto-open-test.cpp/.pro`，复用现有Qt测试构建依赖。旧`equity-review-test.cpp`假设初始两行，而现版默认空席位，保留原文件；旧`recordingEquityDrag`要求手动报告按钮可见，与本次明确需求不一致，不据此宣称整个旧UI套件通过。
- 按本批启动说明，`docs/current-version.md`由协调者整合；申请及本模块路径已登记[父任务评论](https://github.com/jmgim6276-arch/caishui-suiyue/issues/88#issuecomment-6232694303)。本页记录模块阶段，不改写统一交付结论。

## 本轮实跑证据

证据目录：[equity-report-auto-open-20261017](evidence/equity-report-auto-open-20261017)。Qt5.9.0/MinGW5.3 i686 Release `-O2`，无全局`-ffloat-store`。

- **修改前**：`equity-report-auto-open-test.exe successfulReport`，两尺寸均因结果栏显示股权比例摘要而失败，2P/2F/0S，见`before.txt`。
- **修改后原生Windows**：同一测试工程全套6P/0F/0S、exit0，见`native-after-02.txt`。真实拖放股东、异步计算，1248×828和1360×860；精确提示文字、每次成功恰好一次打开、打开的文件与完整`ResultHtml()`逐字一致、保存相等、二次修改重算、重置，以及非法/过期/切场景结果不打开；注销场景保持不自动打开。
- `QDesktopServices`的file URL处理器仅在测试内记录本地路径，未实际启动系统浏览器。这验证真实报告写入和打开请求，不证明默认浏览器渲染或人工视觉验收。没有新增截图。
- **原报告回归**：`smart-tax-test.exe reportSourceOracle reportValidation`，4P/0F/0S、exit0，269组独立原版股权/注销模板及图表程序基准通过，见`report-regression.txt`。不扩大为全浏览器/全部业务或现行政策验证。
- **完整业务构建**：本工作树执行`scripts/build-ui-shell.ps1 -Configuration release -EnableBusinessEngine`，显式使用本机Qt/MinGW及统一包worker/PDFium/library路径，exit0。EXE SHA256：`9680e0e3aab94b0e48530feacc87ba5d53a227ad1b2f6ea28d840cf6a64b3c75`。完整构建日志在工作树`build/business-build.log`；普通build目录不作为完整包。
- `git diff --check`通过。源文件仅5行新增/2行删除；报告生成器无变更。

保留失败：首次测试编译使用`slots`作为局部变量触发Qt宏冲突，已改为`ownerSlots`；首次启动缺显式Qt插件路径exit3，无测试日志，补`QT_PLUGIN_PATH`后正常。离屏全套在重置`QMessageBox`处0xc0000005崩溃（`after.txt`），与本批既有离屏限制相符，未记通过；原生首轮5P/1F因注销测试未填写完整余额，补真实有效输入后6P/0F，保留`native-after.txt`。libpng旧资源iCCP警告保留。未放宽产品断言。

## Runtime与交付

源码阶段Runtime：`pending:checkpoint/20261017-equity-report-auto-open`，完整独立候选尚待组包核验。统一入口仍为`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`；运行源码`4796a156c58f162790ae065f26479a31c76e8ef5`，manifest SHA256 `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`，EXE SHA256 `2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`，本轮均已核对。

运行回退使用上述统一包整目录；源码回退另建工作树到固定Base，保留原现场。不合并、不部署、不客户发布、不清理。下一步：将本检查点业务EXE与完整原包依赖组装到独立候选，重新绑定清单并实跑健康/全量文件校验，然后交用户操作验收。远端CI按实际PR记录，不能以本机通过替代。
