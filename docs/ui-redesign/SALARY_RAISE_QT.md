# 涨薪规划 Qt 模块交付

[Issue #55](https://github.com/jmgim6276-arch/caishui-suiyue/issues/55) 的涨薪页已接入真实工作区：七行纵向输入、蓝白配色、输入尾部对齐、两个现有扣除弹窗及完整同页结果。用户验收和模块整合仍待完成。阶段源码与包身份见下方交付记录及[机器证据](evidence/salary-raise-20261012.json)。

## 固定基线及修改范围

起点始终为 `checkpoint/20261011-knowledge-closeout` → `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9`。任务 0 从源码远端取得并核对附注标签提交目标；标签对象 `a620d065e2932fde9b6343ef4eaeb1934bd17caf` 不是提交。续做再次核对本地标签、远端 API 解引用及统一包身份。PR103 仍 OPEN／Draft、目标 main、三个 Source checks SUCCESS；本模块 PR 目标 `codex/integrated-financial-payroll-20261010`，依赖其未合入状态。PR101／102／98 所需源码已在基线中，未重复 cherry-pick；PR101 历史检查 FAILURE 保留。

负责人 light-squid，整合负责人 slick-emu，父任务 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)。[共享范围确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/55#issuecomment-6118749932)允许 `smarttaxworkspace.h/.cpp` 的 salary-raise 私有装配与生命周期，以及 `current-version.md` 本模块末尾追加。147 行初始接入补丁已应用并补齐真实借用控件归还；原补丁／字节 manifest 在 `build/salary-raise-task0-20261011/` 保留。

私有组件 `app/salaryraisepanel.h`，独立测试 `tests/salary-raise-test.cpp/.pro`。未改 mainwindow、全局样式、presentation 元数据、公共引擎／税率、构建／资源／packaging 清单或共享 `smart-tax-test.cpp`。PR105（salary／annual）、PR106（boss）、PR107（bonus）的共享工作区差异由 slick-emu 后续协调组合；本分支通过不表示这些 PR 已完成组合验证。

## 已确认行为

七行顺序：月份、每月涨薪幅度、涨薪前税前月工资、预计年终奖、个人月社保、个人月公积金、每月专项附加扣除。月份下拉 2—12 月。单位和编辑图标占固定列，所有输入右边缘一致；仅社保和专项有编辑图标。

社保直接复用 `SocialContributionDialog`，回填弹窗显示的个人社保、公积金金额，全年固定。专项复用 `DeductionItemsDialog`，仅回填 `monthlySpecialCents`，不取其他／年度折算的面板月均总额。配置与年薪分开；取消保持输入和结果，手改金额解除对应配置，确认和测算前核对规则版本。切页保留草稿和配置，元／万元转换保持金额与快照。

沿用现有 SalaryRaise、50 元搜索步长和预算限制。截图只参考展示，按实际输入重算。保留原版完整正文／金额，只去除外层“原版计算过程与说明”包装标题并调整颜色：深蓝正文、蓝色计税方式、深橙金额、红色比较与税负。没有摘要、省略号、结果内滚动或文字滑动。结果按实际文档高度增长；清空保留输入，输入修改使结果／导出失效，已有请求版本与场景边界拒绝过期回调。

切页归还共享表单、文档及操作区的父子关系、布局位置／stretch／alignment、样式／字号、尺寸／策略和显隐。原字段容器留在借用表单内直到正常场景清理；关闭窗口按父子树销毁，避免 Qt 5.9 祖先销毁中的焦点链重新挂接。

## 本轮验证

Qt 5.9／MinGW 5.3 i686 Release `-O2`，完整程序 `business_engine`。无全局 `-ffloat-store`，保留原注销报告单文件编译规则。

专属 `dedicated-round2.log`：**12 Pass／0 Fail／1 Skip**。唯一跳过为按需截图，另实际执行捕图 target。覆盖 44 条原版全文 SHA256 与显示正文对照、无效输入／月份／预算边界、元／万元等价、真实主窗口尾部坐标、按钮可见与完整尺寸、字段区在按钮上方、全文高度、两弹窗确认取消／版本、草稿／单位／权限／失效／过期回复。salary、annual、bonus、boss、batch 与独立原始窗口逐项比较样式、尺寸、策略及父布局 stretch。

共享回归使用未修改的 `tests/smart-tax-test.cpp`。先前完整运行 `shared-final.log` 实际为 **56 Pass／0 Fail／1 Skip**；最终样式批次在 `shared-round2.log` 重跑，仍为 **56 Pass／0 Fail／1 Skip**，已在机器证据记录日志哈希。使用统一包的 `SYY_LIBRARY_PATH`／`SYY_EXCEL_PARSER_PATH`，设置 `SYY_SKIP_CAPTURE=1`，不设置 reduce-motion，保留动画判定；唯一 Skip 为按需批量工资截图。原 PNG 色彩配置警告保留。

实际命令在对应 build 子目录执行，Qt／MinGW bin 加入 PATH：

```powershell
qmake ../../tests/salary-raise-test.pro CONFIG+=release
mingw32-make -j2
./release/salary-raise-test.exe -o dedicated-round2.log,txt

qmake ../../tests/smart-tax-test.pro CONFIG+=release
mingw32-make -j2
./release/smart-tax-test.exe -o shared-round2.log,txt

qmake ../../app/caishui-ui-shell.pro CONFIG+=release CONFIG+=business_engine
mingw32-make -j2
```

完整业务编译 exit 0，实际最终日志 `build/salary-raise-business/business-round2-build.log`。九个 Source 静态回归脚本均 exit 0，记录在 `static-results.json`；本地未重跑 cargo worker，GitHub CI 另执行。静态检查与 Source checks 不代替编译和运行测试。

## 两轮原生视觉

真实 MainWindow 批量捕获 1248×828、1360×860 未测算／结果及两个现有弹窗。首轮 reviewer 判定 fix：字段区灰底、清空按钮底边裁切、1360 空状态残留结果。第二轮一次修正全部三项，最终 **ship（本模块图像范围）**，无遗留材料性问题。预算 **2/2**；不追加截图，也未重做财税视觉。

每轮捕图 target **3 Pass／0 Fail／0 Skip**；实际窗口尺寸与请求一致。两种尺寸字段滚动最大值 0，结果文档 178 px／viewport 188 px，全文可见。证据在 `build/salary-raise-capture/round1/`、`round2/`，评审在 `build/salary-raise-task0-20261011/finish-review-round1.md`、`finish-review-round2.md`。两个弹窗保持既有样式和事实内容。detector 无发现只作静态线索；Windows Qt 的原生捕图才是视觉依据，工具 web 回退不是业务数据。

## 失败与修复证据

日志保留，未弱化共享断言。初始测试工厂把整数月份写成 `7.00`，改为整数并加强断言。初次 viewport 余量不足导致全文高度失败，补齐 CSS frame／padding 高度。早期共享测试缺文库环境、误设 reduce-motion 导致失败，修正依赖／环境并保留动画检查。

字段滚动宿主改为只覆盖输入区，使用 Fixed 高度策略，保留旧容器供正常清理；原位置断言保持。归还父布局时遗漏 stretch 造成后续 severance 的 53 px 内滚动，补齐原比例及消费者断言后通过。退出焦点链崩溃由 gdb／带标签探针定位，修复后定向和完整专属测试通过。所有临时 DEBUG 探针已移除。历史日志路径／哈希在机器证据；原失败暂存不作为候选。

## 交付与验收

源码阶段 `checkpoint/20261012-salary-raise-source` 保存已验证源码；候选阶段 `checkpoint/20261012-salary-raise-candidate` 补完整包健康／安装和交接证据，文档提交不改变真实 Runtime。每个提交保存 base／runtime／rollback／next-step，推送后核对远端 PR head／附注标签提交目标。包与 PR 的最终身份由候选记录及 Issue 承接，不在装包前预称通过。

统一已验收入口仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd`；Runtime `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`，EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`。历史完整包编译与用户验收同本轮测试分开。

用户下一步从独立 `build/salary-raise-preview-20261012/START.cmd` 验收“智能算税→工资个税规划→涨薪规划”。输入月 5、涨薪 2000、工资 30000、奖金 6000、社保 671、公积金 488、专项 444，测算显示完整真实输出；试两个编辑图标确认／取消、清空、单位转换和切页恢复。用户确认后由 slick-emu 协调整合。未合并、未客户发布、未清理或覆盖统一包与其他 Agent 现场。

源码回退用固定基线另建 worktree；运行回退使用已验收 `_02` 整目录，不能仅覆盖 EXE。下次先读 current-version 和 Issue #55，核对分支、未提交变化、PR／checkpoint、候选清单及日志。干净 Windows、生产账号、全报告等价、全部输入／DPI 和客户发行仍未验；界面审查不替代用户验收。

## 已验证独立候选（2026-10-12）

- 独立入口：`build/salary-raise-preview-20261012/START.cmd`（本 worktree）；[PR108](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/108) OPEN／Draft，目标整合分支，依赖 PR103 未合入。
- 真实 Runtime／源码阶段：`d4b30473ac23a3605dceab01fe5b02ed27d5fe42`，`checkpoint/20261012-salary-raise-source`；交付文档阶段：`checkpoint/20261012-salary-raise-candidate`。文档阶段不生成新 EXE、不改变 Runtime。最终交付 SHA 与远端 checks 在 PR／Issue 最后评论核对，不能将源码阶段检查当成最终 head 结果。
- manifest SHA256：`d406583f66c26f6341b08eed5d5f8d7615f089b1fde545047f14215d86f14fe4`；EXE SHA256：`61ff0ea3552c08ce138a1276adbfea991c06cd638c9394d086b1148aaa03f195`。构建配置及完整文件清单在候选 manifest；装包时 pending 字段按其历史时间保留，实际验证由独立证据承接。
- 5521 个运行文件、2 个辅助文件，包含完整 Qt／PDFium／workers／library／PPT 运行环境及工资外置资料。已验收基包全部逐件核验；候选只替换 EXE，其余 5522 项文件与基包哈希一致，运行后再核对全部清单通过。没有修改共享 packaging 文件。临时装包脚本保留在 `build/salary-raise-task0-20261011/stage-candidate.py`。
- 包内 EXE 实际 `--update-health-check 0.2.0.914` exit 0；实际 `--verify-install <candidate/匿名示例.xlsx> <new evidence json>` exit 0、status passed，文库 149／合同 1506／包内 PPT 环境、匿名工作簿分析、财务和税务的 HTML／PPTX 共四份输出均通过。四份输出身份在机器证据记录；文件生成成功不等于全报告视觉／数值等价。
- 日志／身份：`build/salary-raise-task0-20261011/package-proof.json`、`candidate-health.log`、`candidate-install.log`、`candidate-install.json`；最终专属 **12/0/1**、共享 **56/0/1**、完整编译、候选健康和安装均为本轮实际执行。
- 源码与包身份已保存后提交候选文档阶段；最终 head／peeled tag／三个 Source checks 按实际远端返回写入 Issue／PR，失败或 pending 不隐藏。本地版本文件无法提前记录自己的最终 SHA，按候选标签解析。

本候选等待用户本页验收和 slick-emu 整合。统一 `_02` 包、所有分支／工作树／测试输出／旧包保留；无合并、客户发布或清理。干净 Windows、生产账号、全报告等价仍未验。
