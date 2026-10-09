# 财税体检与票据处理 `_19` 独立包证据

关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)、[Draft PR #95](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/95)。源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`，`checkpoint/20261009-secondary-modules-compact-source`；从此提交的干净独立检出构建，不包含共享工作区另有的课程改动。完整内部包在 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_19\START.cmd`，manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`，业务 EXE SHA256 `2b2072d40cacdd3856cd7812978116d76b534b9122e6e206e10305927e247c83`，资源基线 U6 `_2` manifest SHA256 `fe72cdc20b404f439d0d412c1a989567a8f52937545bd2a0e4cb8e8220fc6233`。

| 检查 | 结果 | 证据 |
| --- | --- | --- |
| Qt 5.9/MinGW 隔离测试程序、`business_engine` 完整 EXE | 编译退出 0，业务版全局 `-ffloat-store` | [测试构建](logs/u4-288-secondary-isolated-qt-build.log)、[业务构建](logs/u4-289-secondary-isolated-business-build.log) |
| 1248×828 页面几何与既有算税几何 | 4 Pass、0 Fail；财税体检和票据四页签整页横纵滚动上限均为 0 | [原生 Qt 日志](logs/u4-290-secondary-isolated-geometry.log) |
| 既有算税结果动效/输出单项 | 3 Pass、0 Fail；首次组合执行中的报告按钮时序断言曾失败，不能视为未发生 | [单项重跑](logs/u4-291-secondary-isolated-result.log)、[首次失败](logs/u4-295-secondary-initial-test-failure.log) |
| 财税请求状态 | 通过旧请求失效等回归 | [状态日志](logs/u4-292-secondary-isolated-state.log) |
| 独立完整包 | 5519 条 manifest 逐件哈希、Windows Qt 平台启动、149 篇文库／1506 合同、匿名合成输入生成财务／税务 HTML/PPTX 四实物均通过 | [包级日志](logs/u4-293-secondary-package-verify.log)、[结果 JSON](evidence/u4-secondary-package-result.json) |
| 原生 Qt 空态截图 | 同一隔离源码的 Qt 测试程序 3 Pass、0 Fail；不是对 `_19` EXE 直接抓图 | [截图批次](logs/u4-294-secondary-shell-capture.log)、[财税](screenshots/u4-secondary-financial-1248.png)、[进销项](screenshots/u4-secondary-invoice-analysis-1248.png)、[批量](screenshots/u4-secondary-invoice-batch-1248.png) |

原帧 `frame_240` 的财税页含导入后八个真实指标卡和下方参数；本次空态仍是导入、核对、分析、报告的流程。原帧 `frame_256` 的进销项页是上下两张发票明细表，本次仍是两个真实文件入口和文件状态表。原帧 `frame_253` 的批量页有六列文件表与四组可操作控件；本次恢复了六列和四组的**结构位置**，但因完整工程没有 PDF/OFD 合并、报销单、批量导出接口，只读分区明确写“当前包未接入”。原帧 `frame_250` 的完整报告另页布局也尚未复刻。蓝白替代色仍依用户选定的 B 方案。

上述检查只覆盖本机 Windows 和匿名合成财报；不证明四种报告原版严格同输入同参数等价、不证明干净 Windows、生产账号、票据三项缺接口能力，也不构成客户发布。下一步从现有 `AnalysisReportComposer` 数值和 `InvoiceImportController` 记录建立展示数据通道，保持业务公式、税率、授权及字段语义不变，再对照录屏修正页面。
