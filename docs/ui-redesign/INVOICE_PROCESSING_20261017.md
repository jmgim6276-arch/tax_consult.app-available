# 票据处理阶段记录 — Issue92

任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/92；父任务 Issue88。
固定起点 e3d688191af15bfe8bcf53f588d16a1a5405b8f5；分支 codex/invoice-processing-20261017。
阶段检查点 checkpoint/20261017-invoice-processing-stage1；目标 integration/20261017-existing-functionality。
PR140 已含于固定起点，不重复挑入；PR121 排除。

## R1 页面与交互

进销项按原参考改为销项在上、进项在下，两侧独立导入/清空、记录数、可滚动双表；保留蓝白样式、字体、原行业参数与报告链路。购买侧显示销方名称，销售侧显示购方名称。预览保留原 1000 条上限，报告仍用全量数据。保留已有状态和生成反馈动画；未证明与旧软件逐帧一致。

原 AnalysisWorkspace 定向测试修改前有 5 项失败，修改后通过。更新原状态测试中过时的三行分页及第0页不可用断言，其余财税生命周期、迟到回复、无实际输出检查保留；新增独立清空后保留另一侧文件且旧预览失效的断言。

## R2 接口与计算

实际 LegacyBusinessAnalysisAdapter 验证匿名 XLSX：进项对方匿名供应商，销项对方匿名客户；原金额 10000/20000、含税额 10600/21200 未变。原发票 HTML/PPTX 生成、缺列、企业不一致、坏文件、缺文件和不可写输出回归通过。本阶段不改变计算公式或报告正文，也未证明原版所有报告完整等价。

复用现有 Calamine Excel reader 与 PDFium PDF 文本 reader 已实测。新增私有 PDFium 子进程适配器支持票据 PDF 检查、顺序合并及 A4 两张/四张拼版；不是恢复原版 worker，也不是 OFD 或票据字段识别。匿名 PDF 合并输出重新读取原文字及金额通过。原输入 SHA256 不变；已有输出、重复、损坏、OFD、不可写路径明确拒绝。

新面板异步运行自有 QProcess，检查账号权限，100ms 监测撤销，60s 超时；切页、清空、取消停止自有任务。子进程只写私有暂存；当前请求且授权有效才通过同目录临时文件发布，禁止覆盖目标。空授权拒绝。新增 mainwindow 的唯一授权 setter 接线已由协调确认。

## R3 验证与运行

本机 Qt5.9/MinGW5.3 i686 Release -O2，保留逐文件浮点规则、无全局 -ffloat-store。

- invoice-processing-panel-test：5P/0F/0S（两尺寸布局、独立清空、1000条、负值/前导零）。
- invoice-processing-workspace-test：实际页面六项布局断言通过，修改前五项失败记录保留。
- analysis-workspace-state-test：财税生命周期、票据滚动/独立清空、旧回复、无输出检查通过。
- invoice-processing-data-test：原 XLSX→HTML/PPTX 及错误回归、交易对方与金额检查通过。
- invoice-processing-adapter-test：实际适配器、金额及错误数据隔离通过。
- invoice-processing-reuse-test：真实 Excel 和 PDF 文本读取、损坏拒绝通过。
- invoice-processing-pdf-test.py：11 项 worker 合并/拼版/拒绝与输入哈希检查通过。
- invoice-processing-pdf-panel-test：最终开发/账号宏两分支各5P/0F/0S，缺授权/过期/缺组件/真实处理/已存在输出/取消/执行中撤销/恢复/旧回复/超时。非账号构建仅空入参可使用显式本地授权；账号构建空指针与所有构建非空拒绝对象均不放行。
- 完整 business_engine 主程序已构建。独立完整包身份、原生截图和远端检查在后续证据中记录；此处不预称运行验收。

原始日志在本工作树 build/invoice-processing-*；截图预算本阶段最多2个集中轮次，历史预算不重置。实际使用与图像证据另记。用户试用、干净 Windows、生产账号到主程序的完整交互、文件对话框手动确认/取消和全部原版报告等价尚未验。

可追踪日志见同级 invoice-processing-20261017 目录。补充测试曾3P/1F：组件无法启动提示被后续“正在处理”覆盖，修正状态写入顺序后两宏分支均通过；原失败保留。原生R1 windows平台捕获局部1020/1120×748空态共4图，日志0failures，PID19232已释放，但PowerShell返回exit=null，不能写exit0；AppliedDPI=96仅注册表值。R1使用默认测试字体，后续测试已统一主程序字体/Fusion并限制PDF表高；R1不代替最终布局或主窗口验收。

## 未完成项与来源调查

用户补充的 syycszj 中找到旧可执行程序、PDF/libxl DLL 和 hts 报销单、spzsbg.xlsx 等模板；ofd/pdfreader/excel 目录为空，未找到可核验的完整接口源码。模板存在不等于算法可调用。桌面候选包的缺失说明只适用于该候选包，仓库另有旧 cjxxtj.cpp/.h 报告代码，不能笼统称全部原报告源码缺失。

OFD、报销单及票据明细导出、传统电票 PDF 版式、工资条发送、商品周转报告尚未接通。第2/3页保留明确不可用说明，不能声称四页全恢复。不发送邮件、不读取邮箱凭证、不自编原文/公式/报销数据。

统一回退包保持 Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd，源码4796a156c58f162790ae065f26479a31c76e8ef5，manifest 5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3。源码回退固定起点另建工作树；不覆盖旧包、不合并、不部署、不客户发布。
下一步：试用本阶段独立候选；核对原 DLL 接口文档或原源码后，再恢复未接通的原功能。

原生R2（最后第2/2轮）已完成：PID16940，windows，2尺寸×2页共4图，0failures、exit0、进程已释放，约1.05秒。使用主程序字体/Fusion，PDF操作与缺口说明可见；仍为局部工作区证据，非主窗口验收。R1 null退出码与补充1F均保留，未追加截图。

打包首尝试保留为失败目录invoice_stage1_01，未修改旧包；路径校验在并发建目录时拒绝，改为先串行校验/建目录后复制并保留严格边界检查。invoice_stage1_02为空路径诊断目录；不作为运行入口。后续候选使用新目录。
最终候选03的完整身份和实测JSON见 invoice-processing-20261017/package。源码43ca76834c066611522a3c23867ab4c4c55d23cd，manifest f0da02bd36ac4194fea4145d3111ddaccbd0f13438a078b60d1b3779a1949b17；运行后5562文件校验通过，系统PATH offscreen健康及匿名安装验证均exit0，包内PDF11项通过。仅本模块候选试用，不替代统一现役包。PR145保持draft；Source checks在43ca768上failure、job无steps，原因未进一步确证，不沿用历史计费原因作本次结论。