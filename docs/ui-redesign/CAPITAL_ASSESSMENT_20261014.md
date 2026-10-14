# 出资方式评估 Issue73

任务来源：[Issue73](https://github.com/jmgim6276-arch/caishui-suiyue/issues/73)，父任务 [Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)。用户原文件 SHA256 `a71a2feb42e43cc45b848d43e55e56222fd345d962f12c82079961eb9a412615`；图一 `5e7df77a190776851f640360b82e810bb890a98f6f66782a49c1788de0d4c43a`，图二 `ab32523958e1f85c7d5b01be776a948619848fd009971e9ed120a6ae3627da9f`。图二只参考分组布局、控件和文字位置，沿用蓝白配色、字体、原算法与数字，图二空结果不作数值或正文 oracle。

执行：Codex / 本机 codex_tui / `01a135a1-9a4c-7551-aef9-df247ebab1f4`；协调：alert-bedbug / `01a13595-be84-7423-8a84-0296b2ee751e`。共享回执：[SCOPE-73](https://github.com/jmgim6276-arch/caishui-suiyue/issues/73#issuecomment-6165057987)。

## 范围与契约

本轮从 `11d49319e2e39cd6be86ecff55def5d5366aa50e` 建立 `codex/next-73-capital-assessment`，业务树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/popular-unicorn/build/next-73-capital-assessment`，PR目标 main。原 popular-unicorn/ec74943 保留。文档快照 acb29b26a1fcd561842793abad6f16bb71a9064e 只作启动依据，PR115/116为文档依赖，未改变业务起点。

私有 `capitalassessmentpanel.h` 显示16个互斥出资选项，保持原编号0–15；出资价值固定元、原精度到分、原上限10亿元。输入、类型与隐藏的原模型双向同步，原请求/草稿/worker/保存路径保留。结果直接显示全部历史段落，仅改预览排版和颜色，完整保存保留原 HTML。清空结果保留输入；类型/金额变化使结果失效。旧计算返回仍用原 revision/scenario 判定，权限撤销后不发布结果。

共享仅 capital-assessment 的进入退出、固定元、草稿归一、错误/结果/权限桥接及私有声明；根布局可见控件、间距、边距和伸展值进入时保存，退出时恢复。公共 Capital/Engine/税率、其他模块、mainwindow、全局style/资源不改。工程只登记私有头文件。现有 article-4-1 为真实实缴风险来源，不自编参考图底部无来源文章。

CA-05社保/专项弹窗待用户解释：本模块及两图无对应参数，未增加虚假按钮或计算。未确认部分独立待定，CA-01–04继续。

## 阶段1实际验证

检查点 `checkpoint/20261014-capital-assessment-stage1`。完整包运行仍未变；本阶段不是原生视觉或用户验收。

- 新专用测试 qmake/make，Qt5.9/MinGW5.3 i686 Release -O2，exit0；首编 Qt5.9 环境函数不支持的 exit2 保留，改为 qgetenv 后通过。新增头依赖实际在 Makefile.Release。
- `originalOracleAndBoundaries`：offscreen纯引擎3Pass/0Fail/0Skip/exit0。48原fixture×元/万元共96原输出 SHA256，原fixture不改；16方式的零、负、分精度、上限及非法选项。0–3方式原样拒绝零，其余允许零。
- `offscreen-round3`：5Pass/0Fail/0Skip/exit0，6980ms。128次（16方式×4金额×2窗口）完整正文、原detail、保存UTF-8字节、控件/结果/外层无滚动几何；错误、清空、草稿、旧回复、权限、出资→借款/股权结构/年薪→出资及首页返回。1248×828最小结果viewport443px，最长正文367.969px；1360×860也通过。离屏使用真实系统字体目录，这不是Windows原生GUI外观通过。
- 首离屏2Pass/2Fail为新增测试固定导航序号和借款场景ID映射错误，按原元数据修正；round2为3Pass/1Fail（原正文342.656>328px），diagnostic仍2Pass/1Fail；修复空旧布局占用的134px，保留全部正文/字号/原判定。各失败日志保留。阶段末仅焦点桥接新增，后续原生验证须重新编译该版本。
- 九项现成静态脚本与 git diff --check 通过；只算静态。完整业务版初次编译exit0，但其后容量/焦点桥接改变，旧EXE不交付，下一步按冻结提交重编。

历史数据：旧九模块验收、共享77/0/2等只属于11d/218e基线，不记本轮通过。奖金额外压缩39px历史失败、干净Windows/生产账号/全部原报告等价未验、统一包用户整体验收待记保持可见。

用户本轮明确授权额外最多2次集中截图，当前0/2，旧记录不重置。原生GUI等待协调串行时段；旧共享uiLifecycleAndCapture的capital宿主映射申请独立待回执。新包、截图、实际远端checks及用户验收尚待后续实际记录。

## 回退与下一步

阶段2推进记录：源码阶段1已推送，[Draft PR123](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/123) head515dd12e79240a39c58d459fc5c09b507832462c、远端分支和peeled标签一致。新候选入口 `C:/Users/10255/Documents/财税分析工具验收/出资方式评估_内部候选_20261014_01/START.cmd`；运行源码515dd12、manifest `2fe26d28fc96a89981870dfec5f896f6c339568e69f92ce26ce19aeed5b48ead`、EXE `6c8de4aa8095e2fa8b7b66ebb29e382dcac5bd9c9a93d816bed3fbc66d3b4a08`。重编完整业务exit0，私有鼠标16互斥/128完整输出保存几何离屏5/0/0。新共享capital宿主回执6165747503已生效并接入，app代码与515相同，后续阶段只含测试/打包/证据。

候选offscreen健康/实际四报告exit0，17/21页PPT ZIP/XML/五主题校验exit0。首次运行后审计sitecustomize.pyc一项失配（copyfile重置源时间戳导致缓存重建）；首失配证据保留，私有packager改copy2，仅新候选恢复.py元数据和声明缓存，四报告复测后5531项全匹配，manifest未改。候选两旧模板baselineDrift及相关待验仍可见；旧包未动，不以新manifest全匹配称旧漂移已修。

共享当前树原oracle/元数据等14函数加init/cleanup16/0/0 exit0，27748ms；其中退休日期用例包含无guard window.grab，误生成1退休离屏PNG，保留但不是出资视觉证据，保守扣本轮批数为1/2，正式出资只余一批。共享离屏sessionDrafts/uiLifecycle/salaryIntegration 4/1/0 exit1，uiLifecycle先行salary分支横scroll12!=0，offscreen屏幕800×600/DPI100，尚未到capital。原断言不改，原生时段待复核。初次命令选了不存在的restoredReportParity，未运行且exit1；核实际-functions后重跑记录单列。

远端分支/tag Source checks两SUCCESS；PR事件job FAILURE、steps=[]，annotations明确GitHub账户付款或额度导致任务未启动，待账号方恢复，不写全绿。新候选moduleUserAccepted=false，CA-05、原生/正式图/适用共享回归/候选原生窗口/用户验收均待完成。执行者测试生成capture/report-oracle-output及两个JSON在本树独立保留并排除提交。下一步按协调GUI-73-N0回执运行native无图，然后剩余一批正式图及包原生验证。

随后GUI-73-N0实际获开始回执且运行结束释放：Windows正式Fusion/微软雅黑UI10/原qss/icon/DPI初始化，当前私有EXE79eaac9cfd23091d886bfbf2486c8bb5ca4fa9dbcd70cb4bd7544350054462b0，两函数4Pass/0Fail/0Skip、exit0、17612ms。128原正文/数字/保存/鼠标互斥与两尺寸无滚动几何、错误/旧回复/权限/草稿/ABA通过；最长正文383px，最小viewport432px。本时段0图，无共享GUI或额外slot。后续共享/最后正式图批/包原生验证分别等待开始回执，不能推定延长N0。

源码回退在新worktree使用11d固定检查点，保留原树和当前源码。运行回退 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` 整目录，源码 a69e2da8b21be0b051d036f2d3283ab1a45d2dbc，manifest cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5。

下一步：从阶段1冻结源码重编，原生无图功能/几何验证，再集中捕图；共享受影响回归、独立完整候选与manifest/EXE/资源审计、包级健康/四报告/窗口验证后交用户试用。新moduleUserAccepted=false，旧九模块验收另记。现役两模板原SHA差异已登记，候选如原样继承须同时记录旧expected/actual和单列待验，不覆盖旧包或掩盖差异。用户验收绑定具体候选、运行SHA、PR head，再由协调者按既有授权合并；执行者不合并。
