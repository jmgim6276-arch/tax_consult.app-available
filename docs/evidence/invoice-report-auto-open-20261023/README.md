# Issue97：生成进销项报告直接打开 HTML

用户2026-10-23要求生成后直接显示HTML，并去掉多余的“查看已生成报告”。[任务](https://github.com/jmgim6276-arch/caishui-suiyue/issues/97)和[共享确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/97#issuecomment-6356553501)约束本阶段。固定base为2030657e91e297396b04c0c3f53bd312278d2128。

`AnalysisWorkspace`沿用实际HTML读取校验和原请求ID；成功时打开本地HTML一次并隐藏内联预览，移除票据查看按钮与弹窗。已明确撤销的权限拒绝完成结果；默认浏览器不可用时显示实际保存路径。生成器与报告字节未改，财税的结果页和导出流程保留。

## 本轮实际验证

- 新定向Qt用例：初始2F（目录和直接HTML两种返回均未打开），修改后11P/0F/0S。覆盖中文空格路径、输出字节保持、重复/迟到回调、输入变化、生成失败、缺失/空白/错误格式、撤权后回调以及默认程序不可用。`file:` URL handler记录实际调用目标；不可用用例固定offscreen平台，无桌面浏览器服务。该测试验证调用行为，不冒称观察了真实浏览器窗口。
- `invoice-processing-main-test`：5P/0F/0S，实际主窗口、queued控制器、原Excel worker、原HTML生成；进销项合并与单侧销项两次自动打开。保留原10000/20000金额、交易对方、独立清空、错误和权限/乱序断言。1248×828、1360×860功能几何检查通过；0截图。
- `inline-preview-test`：4P/0F/0S，保留原预览组件内容/图像/动画回归，将票据交互期望更新为直接HTML打开。旧单文件测试夹具修为票据真实两槽；旧“换文件清空全部参数”断言与基线`HandleFileChanged`中的票据保留行业逻辑不符，失败记录保留，改为精确保留manufacturing行业并拒绝旧回调；未修改该产品逻辑。
- `analysis-workspace-state-test`：exit0，财税生命周期、票据独立清空/滚动、迟到及无输出检查通过。
- 原`FinancialControllerFlowTest`：3P/0F/0S，匿名真实两报表Excel，经原worker→控制器→财税结果，保留9.0/1.84数值及请求次数断言。首次生成夹具缺openpyxl，后在本工作区build/fixture-deps安装固定3.1.5后成功，不改公共Python或包内依赖。
- Qt5.9/MinGW5.3 i686 Release business_engine -O2构建exit0，无全局-ffloat-store。历史编译告警保留。文档门禁131链接/10锚点零错误、流程11P/0S，exit0；交接按更新文档再执行。
- 旧02包使用固定source/manifest/EXE校验，5564/5564通过；本阶段不将新源码称为02已更新。

QtTest数字包含init/cleanup。小型最终日志与失败日志随本目录保留；完整构建日志、各轮verification.json及runner在本worktree的`build/invoice-report-auto-open`、`build/invoice-processing-main`、`build/business-engine`，工作区不清理。

首次测试另有4个错误选择到结果页同名statusTitle的断言，修正选择器后剩2个真实未打开失败；权限检查首次把尚未绑定授权对象的独立组件测试误拒，修为只对实际绑定对象检查Allows后11P。PowerShell环境脚本被执行策略拒绝时未编译成功，改为显式Qt/MinGW路径后构建成功；一段中文shell替换未命中即断言退出，实际编辑使用UTF-8 patch，未留下问号文案。上述失败均未伪记通过。

## 交付边界

源码检查点`checkpoint/20261023-invoice-report-auto-open`，源码/runtime为`29143ed3e43ff85b776e46c32d4af4b9c8baeca2`；交接检查点`checkpoint/20261023-invoice-report-handoff`仅补证据。独立候选使用`tests/package-invoice-report-auto-open.py`从固定02清单逐文件校验、复制，替换新编译EXE并记录新身份；拒绝覆盖目录和脏源码。统一02及回退包保持。

模块试用入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_invoice_report_auto_open_01/START_ABSOLUTE.cmd`。manifest SHA256为`c73f6f1f3c9fd6dea72242b1c89d58d8388f942c70b0ca2e16dd2cbd221d2d81`，EXE SHA256为`481adf1d53bbbc76369b5be3a70040f7212a685ba909de768215a29bbcf74584`。运行前后同一固定身份5564/5564通过；系统PATH、包内依赖健康检查exit0；匿名安装验证实际生成财务/税务HTML/PPTX四份报告通过，文库149篇、合同1506项。证据为本目录candidate-before/after/install/runtime-commands.json及CANDIDATE_IDENTITY.json。封包manifest的pending为历史快照，不改写身份。

[Draft PR151](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/151)未合并。源码提交的三个regression-checks实际为failure；注释端点被连接器拒绝，尚未取得本次失败原因，不能沿用历史付款原因。最终交接head及CI另在PR和Issue97记录。

未验：真实默认浏览器窗口/用户操作验收、干净Windows、生产账号、原报告全格式严格等价。既有截图预算不重置，本轮无新增截图。Impeccable提示旧design sidecar漂移及Windows Qt不在其平台枚举中，本轮沿用原生实现并只改已授权交互，未扩展设计系统整理。
