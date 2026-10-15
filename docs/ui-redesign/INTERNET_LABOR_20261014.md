# 互联网劳务页面（Issue 82）

任务：[Issue 82](https://github.com/jmgim6276-arch/caishui-suiyue/issues/82)。源码基线 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，分支 `codex/next-82-internet-labor`，PR 目标 main；仅内部开发候选，不代表用户验收或合并授权。

## 范围与实现

仅 `internet-labor` 分支接入私有 `app/internetlaborpanel.h`。四个季度排列十二个月输入，固定元，隐藏本场景分类返回、单位切换和字段问号；社保、公积金、专项扣除复用原弹窗。原引擎、税率、金额口径、其他场景实现与原始 HTML 保存契约不改。

原生 QTextDocument 使用 HTML 表格的 `width='1000'`，不会用 CSS max-width 约束它。独立复现中，800px 容器产生 1049.63px 文档；展示副本改为百分比宽度并收紧单元格间距。重复的年度汇总、参数两列表以每行三对排布，保持全部文字、数值和先后顺序；逐月八列表保留。归一化空白后的完整示例文字比对相等。保存仍输出原始 HTML。

结果失效时清除私有展示缓存，避免几何刷新重新填入旧结果；退出本场景恢复滚动表单的高度上下限。测试覆盖 `internet-labor → salary → monthly-payroll → internet-labor` 草稿和结果隔离。

## 2026-10-15 实际验证

- Qt 5.9 / MinGW 5.3 i686 Release `business_engine` 编译成功；全局没有新增 `-ffloat-store`。普通 UI 壳不作为完整包交付。
- 原始宽度复现：2 Pass / 1 Fail；修后专属宽度测试 3 Pass / 0 Fail。原版逐月明细文本逐字保持。
- 当前无模态 offscreen 专属测试：5 Pass / 0 Fail（含 init/cleanup），覆盖宽度、页面控件/固定元、ABA。
- 共享引擎定向回归：15 Pass / 0 Fail / 0 Skip；覆盖 3564 原函数、8745 对话框、1307 完整说明（含互联网劳务42例）、414 优化器、924 表格、88 工资原版输出，以及54场景契约/单位/非法输入、边界、展示合同、269股权注销模板等。不是全套 UI 回归。
- offscreen 模态测试在 Qt QMessageBox 内发生 `0xc0000005`，不能将其当作业务失败或原生运行通过。原生 Fusion 固定窗口测试尚待共享队列；保留失败日志。
- 固定窗口新增硬断言：1248×828、1360×860 不得被布局撑大，结果底部须在窗口内、文档两轴不超过实际 viewport。收入样本改为12个月均有收入；不得以导出参数里的“12月”冒充十二行月度结果。
- 原始长表合成示例在940px宽、14px字号时高912.219px；三对排布后522.219px，12px时455.188px。此为无窗口文档测量，不是可读性或原生窗口验收。
- 原始准备阶段共享基线为69 Pass / 5 Fail / 5 Skip，失败见Issue82原记录；本轮未用定向通过替代全套结论。

## 完整包与未验边界

现役入口仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`，未覆盖。
基础manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；本轮全量核对5530个声明文件，5528匹配、0缺件、2份费用报销XLS存在已登记历史hash差异。候选记录实际字节，不修改旧包或将差异抹掉。

独立候选暂存 `build/internet-labor-candidate-declared` 按清单复制5527运行文件及START，复用现役Qt、PDFium、Excel/PDF workers、文库合同和PPT运行环境，不带入日常日志。EXE SHA256 `47f0c3fd804688aa65ac0124c163ac9161ed111ec80042689f6da3f0434e2c4b`。

offscreen包级健康退出0；使用现役匿名示例执行 `--verify-install` 通过，核149文库/1506合同、真实财税分析和财务/税务各HTML/PPTX共4份输出。未完成原生窗口、全部交互与视觉验收，不作为可验收版宣告。正式测试入口已改为与主程序一致的Fusion、Microsoft YaHei UI 10、HiDPI及正式QSS；其无模态三项与init/cleanup合计5 Pass/0 Fail。

视觉历史：旧 `build/smart-tax-test/capture` 有177个文件，其中120张PNG；两张互联网劳务PNG为2026-10-14 21:01:20的基线。旧内存grab及剩余额度未知。本次没有新增截图/抓图，不重置预算。原参考图文件当前不可读取；既有基线图只证明旧外观。

本地详细日志在 `build/internet-labor-test/`：`width-before.txt`、`width-after.txt`、`engine-regression.txt`、`current-nonmodal.txt`、`measure-report.txt`、`base-audit.json`、构建及offscreen失败日志。这些生成物不提交。

原生排期 B01 因测试字体/QSS初始化修正而在启动前撤回；B02 命令 SHA256 `ac7cdf86b6b17eddd88131514a674b107151eb0ff990e267dd61269c1a83b1af` 被 exec 自动策略以 `blocked by policy` 拒绝，未给具体原因。实核无测试进程、无该批日志/JSON、无截图；未运行不能记通过。更小启动方案仅准备，未经允许未执行。该阻碍与字号/重复参数呈现选择分别记录。

下一步：按协调冻结命令运行原生零截图定向测试；在用户确认重复参数呈现选择后完成同屏结果布局，补全部适用回归与独立候选manifest，再登记START入口、源码/EXE/manifest和远端Draft PR/head/checks。源码回退另树使用11d；运行回退沿用现役整目录或记录的20261010_02整目录。
