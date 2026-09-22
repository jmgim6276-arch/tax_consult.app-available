# 算税迁移内部验收进度

本页保留 `24f3216…` 业务基线的验收证据；此后侧栏完整包和提交检查点统一见[当前版本与下次续做](current-version.md)。回退时按源码与包清单分别定位。

关联 [Issue #39](https://github.com/jmgim6276-arch/caishui-suiyue/issues/39)、[总任务 #16](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)。程序基线 `24f3216c809524c2283821f4055fcef97df73ae7`（PR #80），内部开发范围。

## 当前已验证范围

现有算税场景为 **54 个唯一 ID**。9 月 22 日定位文档中的 52 个是当时基线，不能作为当前数量。

| 工作 | 已落地 | 剩余边界 |
| --- | --- | --- |
| T1 工资 | [逐月累计、倒算及批量](monthly-payroll-20260922.md)，原工资主流程接入 | 客户会计核准样本 |
| T2 参数 | [版本化查询及缺项提示](tax-parameter-query-20260922.md) | 全国地区/生效期数据、专项扣除资格及分摊助手 |
| T3 帮助 | [场景、字段上下文帮助](calculator-context-help-20260922.md)，查找、复制和返回位置 | 缺源辅助内容的实际业务核对 |
| T4 注销 | [财报余额映射与人工确认](closure-balance-import-20260922.md) | 更多供应商格式与业务核准 |
| T5 合同 | [九模板、314 字段、正文核对及另存](contract-template-fill-20260922.md) | Microsoft Word、更多极端文本与最终条款核准 |
| T6 股权 | [一层股权比例、身份/角色确认](equity-review-20260922.md) | 保持一层边界；业务验收 |
| T7 内部包 | 5518 文件整包、Windows/offscreen 启动、四份报告及四组原生专项通过 | 干净 Windows、真实断网及跨 DPI/正式账号版另行验收 |

本次合同 7 项、股权 6 项测试全部通过；最终完整算税测试 **23 passed / 0 failed / 0 skipped**，包括 54 场景、真实 Excel worker 和资料入口。独立原版对照覆盖 3564 函数、8745 主对话框、1307 恢复对话框、414 优化器、924 行业表、88 工资表输出及 269 股权/注销报告。统计口径不同，不能相加作为“场景数”。注销整数截断问题已经[单独修复](closure-oracle-precision-20260922.md)，原金样未改。

Qt 5.9 / MinGW 5.3 i686 业务程序实际编译链接通过。两种本机原生窗口尺寸已有专项证据，不代表跨 DPI 或干净 Windows 通过。

## 内部包验收完成（本机范围）

`scripts/stage-smart-tax-internal.py` 从既有交付清单逐文件验证 SHA256，只复制清单内 program 资源，用指定业务 EXE 替换主程序，记录完整源码 SHA。输出必须为新目录；复制未结束时保留 `STAGING_INCOMPLETE.txt`，不会把残缺内容记为成功。输出不包含账号配置或原有报告。

旧 `build/complete-report-delivery/program` 中 Excel worker 已缺失；在早期验收目录找到的 worker SHA256 为 `ae6f194b67928f3a4304b3a84a9b40a501e65eca30fb7776b3e3fe79c3e8d11e`，与原清单完全一致。实际整套 Excel 导入回归使用了这一 worker。

首次打包通过原清单依赖哈希预检，复制主程序后，写入 `D3Dcompiler_47.dll` 遭到 `PermissionError: Errno 13`。Windows `Copy-Item` 独立复现相同路径拒绝访问。目标不存在、目录具有写权限，磁盘余量超过 190 GiB；具体拦截来源尚未确认，不能仅凭安装了安全软件就归因。本次没有关闭保护或改动安全软件设置。残缺目录 `build/smart-tax-internal-20260922` 已明确标记，不作为交付。

续验在用户文档目录复现同一拒绝。源码扫描没有 QOpenGL/QQuick/QWebEngine 使用，Qt5Gui 和 qwindows 的 PE 导入也无上述库。Qt 5.9 本地 `windeployqt --help` 提供 `--no-angle --no-opengl-sw --no-system-d3d-compiler`；[Qt 5 Windows 说明](https://wiki.qt.io/Qt-5-on-Windows-ANGLE-and-OpenGL)区分普通 Widgets 和 ANGLE 依赖。新增显式 `--raster-widgets` 配置，仅省略 D3Dcompiler_47、libEGL、libGLESv2、opengl32sw 四个可选图形库，原文件仍参与来源哈希校验，清单记录排除理由。没有更改应用渲染代码或安全软件设置；拒绝访问的系统原因仍未确认。

使用这个配置成功生成 **5518 个经过哈希验证的程序文件**。本轮证据：

| 实际检查 | 结果 |
| --- | --- |
| 移除开发工具 PATH 后的 offscreen 启动、Excel 分析、财务/税务 HTML/PPTX | 全部通过；149 篇资料、1506 合同；合成样例税务分数 96 |
| 同样环境的 Windows 平台启动和四份报告 | 全部通过；控制台日志确认实际加载随包 `platforms/qwindows.dll` |
| 随包 Qt/worker 的 `smart-tax-test` | 23 passed / 0 failed / 0 skipped；54 场景及 269 报告原文/图表对照 |
| 当前源代码重建的注销导入测试 | 9 passed / 0 failed / 0 skipped；元/万元、年度/季度、加密/损坏、文本/扫描 PDF、确认/取消与失效控制 |
| 当前源代码重建的合同测试 | 7 passed / 0 failed / 0 skipped；九份原模板从随包资料库按哈希提取 |
| 当前源代码重建的股权测试 | 6 passed / 0 failed / 0 skipped |
| 实际文本 PDF → 财报模型、两份合成发票 Excel → 发票 HTML/PPTX | 通过；测试入口的 UTF-8 环境字节与 `fromLocal8Bit` 不一致导致中文路径失败，统一测试入口编码后通过，生产代码未改 |
| 财务、税务、发票三种 PPTX 文件结构 | 全部通过；仅结构，不替代跨格式内容和 Office 视觉认证 |

原生测试仅额外携带 Qt5Test 测试库，运行库和资料/worker 全部指向候选包，不使用开发工具 PATH；测试工具不随交付程序发布。查看了本轮 1360 主目录与 1120 股权截图，中文、图标、表格及滚动区域正常。未启动新一轮视觉改版。

GUI 进程模块枚举没有返回有效模块，未采用其表面成功输出作为证据；Windows 控制台插件日志提供了实际插件来源。第一次日志断言失败只是 GUI 日志未输出到控制台，启用 Qt 日志输出后健康检查与四份报告均通过。失败记录均保留在本地，不覆盖为成功。

复现（输出与证据目录均必须新建）：

```powershell
python scripts/stage-smart-tax-internal.py --base <旧交付根目录> --application <本次业务EXE> --excel-worker <与旧清单哈希一致的worker> --source-commit 24f3216c809524c2283821f4055fcef97df73ae7 --raster-widgets --output <新目录>
python tests/verify-smart-tax-internal.py --package <新目录> --workbook <合成完整财报.xlsx> --evidence <新证据目录> --platform windows
```

最终目录为用户文档下 `财税分析工具验收/算税迁移_20260922_内部验收通过`。程序清单使用应用源码 SHA `24f3216c809524c2283821f4055fcef97df73ae7`；本阶段只修改打包、验收工具和记录。验收包包含启动入口、合成样例和精简证据，旧交付及失败候选均未覆盖。完整本地证据在 `build/smart-tax-bundled-verification`、`build/smart-tax-windows-verification2`；失败证据另保留在首轮路径。

本机没有可用的 WindowsSandbox.exe、Get-VM 或 VBoxManage 入口。没有宣称经过另一台干净 Windows、物理断网、跨 DPI 或客户数据验收。本内部包沿用无生产账号连接的业务验证构建，不作为正式联网账号版交付。

更广的项目仍有正式账号/更新服务部署、签名、清洁 Windows 安装升级回滚、更多会计核准样本、缺源辅助业务及跨格式验收门槛。当前提交不合并 PR，不部署或客户发布，也不把历史公式对照等同现行税法认可。
