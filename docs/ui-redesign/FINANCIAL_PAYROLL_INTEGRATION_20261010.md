# 财税体检与年度／批量工资统一整合

> 当前结论：用户于 2026-10-10 明确验收通过，见 [独立验收凭证](evidence/integrated-financial-payroll-user-acceptance.json)。运行源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`、交付清单和程序均未改变；入口与完整身份见 [当前版本](../current-version.md) 和 [包级证据](evidence/integrated-financial-payroll-package.json)。后续流程规范已获确认，但未实际拆分模块或创建看板；PR 尚未合并。下文“待验”与“建议”保留各阶段当时状态，不作为当前结论。

关联 [Issue #52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52)、财税 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45) 和工资 [Issue #51](https://github.com/jmgim6276-arch/caishui-suiyue/issues/51)。用户确认整合、独立提交及整合 PR，并明确采用 PR98／PR102 的编译配置、不添加 `-ffloat-store`。

## 来源与范围

- 财税来源 `190c643306df2e7e76e39b00cec85b029f3e1de3`／`checkpoint/20261010-financial-review-source`／PR101：即时填值、一次入场动画、预设隔离、完整正文与真实主题面板，保留资源和票据阶段。
- 工资来源 `6c3a2708d46a7eabdc5fe21d34222f114c4addae`／PR102，包含 PR98 年度规划历史；未单独挑选批量最后一个提交而漏掉年薪、社保和专项扣除依赖。
- 整合源码检查点预定 `checkpoint/20261010-financial-payroll-integrated-source`，独立工作树 `C:/Users/10255/.codex/worktrees/caishui-integrated-20261010`。
- 原分支、已验收提交、旧财税目录和原年薪／批量运行目录不覆盖、不重写；不擅自合并远程原 PR。`main` 作为整合 PR 目标，其 `fdef13c0a298ecf482fdf48739023ed418e01e12` 是两条来源的祖先。

生产代码采用两边的原实现；合并资源和文档，更新集成测试对财税新布局的预期。工资税率／计算、财税解析器／规则／报告模板不改变。设计与版本文档的冲突手动保留两边历史，并以统一版本入口为当前答案。不做目录重构；后续组织建议见 [模块工作流](../module-development-workflow.md)。

## 实际源码验证

Qt kit `C:/Users/10255/Qt/5.9/mingw53_32`、MinGW `C:/Users/10255/Qt/Tools/mingw530_32`。在独立空 build 目录执行：

```powershell
qmake ../../app/caishui-ui-shell.pro CONFIG+=release CONFIG+=business_engine CAISHUI_APP_VERSION=0.2.0.914
mingw32-make -j2
```

实际业务 EXE 与测试编译退出 0，CXXFLAGS 具有 `-O2`，没有 `-ffloat-store`。不把静态检查当编译结果。

- `smart-tax-test`：最终 56 Pass／0 Fail／1 Skip，覆盖工资历史 oracle、年度配置和批量 XLS／XLSX／CSV、200／201 人、结构化结果、输入失效与过期回复。跳过项仅按需批量原生捕图；本次不扩大原阶段视觉验收。
- `financial-controller-flow-test`：3 Pass／0 Fail，真实匿名 Excel → MainWindow → 队列 Controller → 原 Adapter → 首次分析前八指标；改参不重新导入、不自动导出。
- `reading-view-test`：10 Pass／0 Fail。`analysis-workspace-state-test` 和 `analysis-result-flow-test` 均退出 0，覆盖新企业预设、状态、完整正文、模式／主题、隐私和导出选择。
- 九项源码静态检查退出 0：header syntax、Python reference、report period、output path、offline assets、Adapter、input pipeline、Excel build isolation、UI shell。未改解析器；Calamine CI 测试在远程检查中另行记录。
- 旧 `secondaryModuleViewport` 断言双文件卡／标题仍可见，与获准的单导入界面不符；按新合同修正后定向 3 Pass／0 Fail，再完整重跑至零失败。错误工作目录导致的样本失败也已用既有 `build/smart-tax-test` 工作目录复测，不修改 fixture。
- PR101 源码静态 CI 的旧文件名／空预设词条失效。本整合静态测试核对新的匿名文件名及小规模预设和拒绝过期值的证据；本机通过，远程整合 CI 另报。

本地原始证据为 `build/integrated-*`。财税原生截图预算已经 2／2，本次不再捕取财税图片，也不声称整合包截图或用户验收已经通过。

## 完整包策略与待验范围

以原已核验财税整目录为资源基线，重编后的统一 EXE 替换新目录中的业务程序；原基线不动。与批量清单比较，除 EXE 外所有共享文件哈希相同；批量新增的两份外置数据为 `program/deduction-items/rules.json` 和 `program/social-contribution/regions.json`，从对应源文件补入并核对。不直接叠加两个程序目录。

使用 `scripts/stage-integrated-financial-payroll.ps1`，强制目的目录不存在、源码 SHA 与 HEAD 相同、Release 配置无 `-ffloat-store`，先核验全部基线，再复制并逐件核验。预计清单 5521 项，保留 Qt、PDFium、Excel／PDF workers、原 PPT 环境、149 篇文库和 1506 项合同。

本源码检查点时完整包验证仍待完成；随后运行包内 `--update-health-check` 与 `--verify-install`，后者实际生成财务／税务 HTML／五风格混排 PPTX，并记录 ZIP/XML 和包文件哈希。票据真实匿名数据另用 `secondary-data-smoke`，不只验证空壳 UI。下一阶段记录实际源码 SHA、manifest SHA256、EXE SHA256 和唯一 `START.cmd`。

回退选择原财税整目录或原批量整目录，不能仅覆盖 EXE。用户同意整合不等于新包验收；未验干净 Windows／生产账号／全部原报告等价／客户发行。分享仍缺接口，模块目录拆分仅为建议。

## 完整包实际结果

首次暂存因地区数据来源误写为 `app/social-contribution` 而失败；实际来源为 `app/assets/social-contribution`。修正装包脚本并增加所有数据源的复制前检查，生产代码和数据不变；独立提交 `a69e2da`／`checkpoint/20261010-integrated-package-staging`。首次不完整目录保留并标注“请勿运行”，不删改旧原包；正式候选使用独立 `_02` 目录。

- 源码在该提交重新 qmake／make，实际编译退出 0；运行 manifest 记录该 SHA，不把后续文档提交伪装成新的程序构建。
- 5521 运行文件、2 个辅助文件最终哈希全部通过；原财税清单哈希仍为 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。
- 包内 `--update-health-check 0.2.0.914` 与 `--verify-install` 通过。后者使用包内 Python／PPT 模板、全部资料和 Excel worker，真实生成财务／税务 HTML／PPTX。
- `python tests/verify-integrated-exports.py build/integrated-package-install.json build/integrated-exports-verified.json` 通过：四份报告均非空；两个 PPT 的 ZIP CRC 和全部 XML／关系文件有效，财务 17 页、税务 21 页。必须按 `presentation.xml` 的 slide ID 顺序映射关系目标，不能把未使用的根目录 slide 文件或关系节点顺序误当成实际展示顺序；五模板逐页循环核验通过。
- 新配置编译的 `secondary-data-smoke` 退出 0，实际校验财税预览、最终参数、完整说明、源变更拒绝、匿名进销项数据及缺字段拒绝，并额外生成四份报告。
- 原源码整合 `3d0b428` 的远程 Source checks 成功；装包修正源码 `a69e2da` 的检查在交接时持续核对。后续文档 head 的 CI 单独显示，不沿用旧 head 的通过状态。

用户使用同目录 `匿名示例.xlsx` 试用财税体检；年度／批量入口仍在智能算税。此次未创建新的 GitHub Project、未实际抽取通用模块；[单仓模块工作流](../module-development-workflow.md)为后续建议，不称已经拆分完成。
