# U7 当前状态与 U6 文库复核

> 本页保留 2026-10-09 Issue #48 的阶段状态与 `_18` 运行记录；下面入口和“当前”均限于当时。本分支最新年薪入口/版本见[当前版本](../current-version.md)，功能及未完成项见[年薪台账](ANNUAL_PLANNING_V11_AUDIT.md)。其它分支的后续候选不在本页审计范围。

**核对日：2026-10-09。** 本页是 Issue [#48](https://github.com/jmgim6276-arch/caishui-suiyue/issues/48) 的当前交接摘要；[Draft PR #94](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/94) 和[版本入口](../current-version.md)记录提交、标签、包清单及回退。旧 `codex-spec.html`、`phase1-report.html` 是 2026-09-23 的阶段设想；界面以用户指定的原始录屏为排版依据，以 B 蓝白方案为配色依据。下文的“通过”只覆盖写明的证据，不代表全部场景逐页原样验收。

**最新视觉证据：**用户额外批准的一轮已用于现役 `_18` 同 Qt 界面源码，四形式、居间费、多地收入各空态和实算共六张原生图已直接贴入聊天；[截图与原帧对照](U7_LAYOUT_EVIDENCE.md)及[4 Pass、0 Fail 日志](logs/u7-281-approved-u18-visual.log)可复查。前两页主要卡片位置接近录屏且测试状态零滚动；多地收入页仍缺录屏左栏八条和结果下方五条资料入口，最低月工资模式控件排版也不同。六图来自 Qt 测试程序，不是包内 EXE 直接截图。`_18` 包未变，尚不能标记逐页视觉验收完成。

## 用户现在可以测试什么

双击 `C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_18\START.cmd`。`_18` 是独立完整内部候选，manifest SHA256 `cc825e582d36d9c4848fc05bed89cd68c66d34fdc15097b6158b42a6371412e2`，包含 5519 个清单文件；启动器已按清单哈希核对，并实际拉起同目录 `program/caishui-ui-shell.exe`。[包级结果](evidence/u7-report-seam-package-result.json)、[验证日志](logs/u7-272-report-seam-package-verify.log)和[启动记录](logs/u7-273-report-seam-launcher-smoke.log)分别证明清单、Windows Qt 健康、四份匿名合成财务/税务 HTML/PPTX 输出及入口启动。业务 EXE 对应源码 `06df256915b9f083640aa9d4ba26a27f3417d362`，其 Qt 界面源码与 `_17` 相同，仅修正股权／注销报告的编译参数边界；`_17` 整目录保留为运行回退。这是内部开发包，尚非客户发布。

`_13`—`_15` 旧测试目录的根目录 `START.cmd` 实际缺失，早先文档所写入口错误；它们的 EXE 直接运行和当时的包级计算结果并未因此失效。当前请用上面的 `_18` 入口。运行回退用 `_17` 或 U6 `_2` 整目录。

## U6 文库为何曾显示为空

当时启动的是 `build/business-engine/deploy/release/caishui-ui-shell.exe` 所在的旧 U7 测试目录，而非 U6 `_2` 完整包。该目录缺少程序旁的 `library/index.json`，因此文库查询得到空结果；[复现与目录对照](U7_LAYOUT_EVIDENCE.md)已记录。`LibraryCatalog` 默认从 EXE 旁的 `library` 加载，只有设置 `SYY_LIBRARY_PATH` 才改用指定目录。正确 U6 `_2` 包含 149 篇文章和 1506 份合同，你已在实际 U6 窗口确认显示 149 篇；`_18` 包级清单再次核对这两个数量。新增[原生 Qt 双目录功能回归](U7_LAYOUT_EVIDENCE.md)分别指向 U6 `_2` 和 U7 `_18` 的真实文库，均通过资料打开请求的真实文件路径、模块往返及 149 条列表断言，且未新增截图；外部 PDF 阅读器未在该测试中实际打开。业务部署脚本现会在缺资料目录时拒绝生成可运行包；`_18` 的资料目录随包交付。

## U7 已有证据与仍缺的证据

**新增源码与完整包证据：**业务版全局 `-ffloat-store` 与历史注销报告的原版浮点显示有差异；仅将该报告源文件单独按 `-fno-float-store` 编译后，[269 组原版源指纹](logs/u7-267-seam-report-source-oracle.log)及[267 份展开 HTML／离线浏览器报告](logs/u7-268-seam-expanded-browser.log)零差异，116 个图表选项零差异。[同源 Qt 54 场景及十页回归](logs/u7-269-seam-calculation-layout-regression.log) 7 Pass、0 Fail；[业务版编译](logs/u7-270-report-seam-business-build.log)退出 0，且已装入上述 `_18` 完整包。所有本轮检查均无新截图；报告严格等价仅覆盖该两类 HTML 的被测合成输入与参数，见[详细边界](U7_LAYOUT_EVIDENCE.md)。

独立 UI 壳也按其自身构建约定重新编译并短时启动：[构建与运行边界](U7_LAYOUT_EVIDENCE.md)证明共享报告 `.pri` 规则未使普通 Qt 工程无法构建；该壳没有完整业务资源，不能替代上面的 `_18` 包。

| 项目 | 当前证据 | 尚未证明或待完成 |
| --- | --- | --- |
| 窗口与计算 | 主窗口最小尺寸为 1248×828；与 `_18` 同 UI 源码的[54 场景原生 Qt 无截图回归](logs/u7-269-seam-calculation-layout-regression.log)在 100% 下 7 Pass、0 Fail，逐一实算、保存并检查可见滚动区；[十页定向回归](U7_LAYOUT_EVIDENCE.md)在 100% 与 Qt 1.5 均通过，同屏位置及结果渐显已测。 | 54 页仍未逐页人工对照录屏；零滚动和实算不能证明文字、按钮原样一致。Qt 缩放覆盖参数不是 Windows 系统显示设置；真实 125%/150% 下的文字裁切与视觉尚未实测。`QT_FONT_DPI=144` 在本机探针中未生效。 |
| 四形式与居间费 | `_18` 含四形式免税额文字宽度、居间费原程序初始值、原帧字段名称及六处单位修正；[Qt 1.25](logs/u7-233-qt-scale-125-targeted.log)与[1.5](logs/u7-234-qt-scale-150-targeted.log)各 5 Pass、0 Fail。新获准的[同界面源码四张原生图](U7_LAYOUT_EVIDENCE.md)显示两页空态与实算、输入、按钮、资料和结果卡在 1248×828 内，测试状态零滚动。 | 图来自 Qt 测试程序，不是 `_18` 包内 EXE 直接抓取；录屏输入值不同，不能作同输入金额对照；真实 Windows 缩放和其它状态仍待验。 |
| 结果呈现与报告 | Qt 预览的结果渐显、立即显示及参数变更失效已有源码和既往[实测记录](U7_LAYOUT_EVIDENCE.md)；完整 HTML 报告另开。`_18` 四份匿名合成财税报告实际生成。同源码的 Windows Qt 测试通过[269 组股权／注销原版源指纹](logs/u7-267-seam-report-source-oracle.log)，且[267 份展开 HTML、116 个图表配置及 Edge 离线渲染](logs/u7-268-seam-expanded-browser.log)在被测合成输入与参数下零差异、零错误。 | Qt 图不能证明动画手感；源码测试未直接驱动 `_18` 包内报告入口做同输入对照。四份财税合成输出不等于其它格式的原版严格等价；报告类型/格式须分别按[对照要求](../report-parity.md)验收。 |
| 资料链接 | 文章库 149 篇、合同库 1506 份；有唯一目标的资料走本地文件与既有授权，缺件入口禁用并提示。[_18 资料清单精确核对](U7_RESOURCE_AUDIT.md)列出结果区 8 条、年薪另 3 条未找到同名正文。 | 这 11 条仍缺原版正文或可验证的唯一目标；不以近似文章或编造内容替代。 |
| 股权及专用页 | 股权四类卡片、十个席位、拖放/占位冲突与原报告席位号已有测试；税负双场景和多人同步等已部分实现。 | 原媒体、嵌套图契约及其它专用页的按钮、字段分组、资料目标尚未逐项闭合；完整差异见[布局证据](U7_LAYOUT_EVIDENCE.md)。 |

按用户“无法做到的先跳过”的指示，P2 中缺 GIF/正文的说明弹窗、P3 依赖缺失媒体的股权说明、P4 缺课程资源/播放器的内容、P5 缺原问卷题目与评分契约的问卷均暂不伪造；[_18 缺件核对](U7_RESOURCE_AUDIT.md)记录了本轮可复查的资源边界。P3 的基础股权拖放已实现；P6 的结果渐显已实现。原资料或契约一旦补齐，可按 Issue #48 重新评估跳过项。

## 下一步与状态边界

`impeccable` 额外获准的一轮已用于上述六图。下一步先按原帧核对多地收入的左栏／底部资料目标及最低月工资模式交互，修正可证明的 UI 差异；新增自动视觉核验须再取得许可。其余 54 页逐页原帧核对和未覆盖报告类型的同输入 oracle 仍待完成。PR 保持 Draft，不合并、部署或客户发布。

| 事实面 | 状态 | 依据 |
| --- | --- | --- |
| 代码 | verified-current | 本分支 `checkpoint/20261009-u7-report-compiler-seam-package`，269 组原版报告及 267 份浏览器输出、十页和 54 场景无截图回归、业务版编译和 `_18` 包级检查 |
| 本机运行包 | verified-current | `_18` 清单、Windows Qt 健康、四报告及 `START.cmd` 冒烟；生产环境仍 pending |
| 文档 | changed-and-verified | 本页以当前包/源码为准；历史检查点只说明当时状态 |
| Agent 规则 | verified-current | 根 `AGENTS.md` 与 Issue/PR/检查点流程均存在，未作规则更改 |
| Agent 记忆 | out-of-scope | 未获准修改生成记忆，也未以记忆作为代码或运行证据 |
| 工作区清理 | pending | 旧候选包和构建证据保留作回退与复核；未删除分支、工作树或产物 |
