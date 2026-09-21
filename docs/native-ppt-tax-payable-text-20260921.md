# 应交税费原生文字章节候选

关联 [报告恢复 #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。起点为负号修复 `63991fa1d6ff29b04c8969ca2af1dd9cc33d388c`（源码 PR #36）。前一轮两项 Source checks 均已通过。

## 实现范围

`HistoricalTaxPayableChapter::BuildText` 将原 `GenYJSF`、`GetYJSF_Card` 转为原生模板操作计划，复用既有 `HistoricalTaxPresentationSections::RiskConclusion`。原始零基页号 75 为金额概览，76/77/78 为一至三栏说明，79–87 为风险结论候选。保留以下行为：

- 期初、期末“应交税费”分别为零时回退读取“应交税金”；两期仍为零则删除整章。
- 主金额、增减方向、百分比或减少金额、累计期间选择及元/万显示阈值。负号使用 PR #36 已修复行为。
- 原版使用资产负债表单位标记生成本章卡片；本次没有改成按利润表单位判断。
- 复用原 `GetYJSF_FXMS`、`GetYJSF_ZHFX`，保持章节顺序、随机措辞、说明栏数、段落换行和风险模板选择。不改 SWTJ 规则或评分。
- 输入金额非有限值、说明结构不合法时返回明确错误，已有输出计划不变。

未插入 `GenYJSFPng` 的双面板图表，未切换产品导出入口；本阶段为文字章节候选，保持草稿。财务 HTML、税务 HTML 与财务渲染器均未修改。

## 实际验证

Qt 5.9 / MinGW GCC 5.3 构建并运行 `tests/native-ppt-tax-payable.pro`。11 个金额（负值、零、正值及 ±100 边界上下）×24 组期间/单位/比较金额/科目别名组合×2 个受控随机种子，共 **528 组**。同时覆盖不同原版行业、纳税人和企业类型；不把这个矩阵当作规则合法性或全部行业边界证明。

对照程序执行原版实际生成的 Python 文本替换指令，与候选计划逐项比较标题、正文、字号、占位符及删除页面；528 组全部通过。实际出现空章、无说明、一/二/三栏说明和不同风险模板分支。非有限金额失败且保留原计划的检查通过。

13 组代表输入 × 五套原模板生成 **65 对真实 PPTX**，比较可见章节的整页 XML（包含文本、格式、换行及布局），全部通过。原样例与候选都不插图，避免将空图区域误记为图表验收。

五组代表输入（`case-0-0-0`、`case-2-4-0`、`case-10-20-0`、`case-5-0-0`、`case-10-14-0`）覆盖一/二/三栏、空章和无说明，共五主题 **120 张 WPS 页面截图、60 对像素完全一致**。记录注册表实际服务端为 WPS `wpp.exe /Automation`。人工查看简洁主题三栏长文、暗黑大额负数概览、商业主题三风险及建议页面，确认正文与负号可读。

Microsoft PowerPoint 兼容性、完整报告逐页验收和税务规则核准仍未证明。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/native-ppt-tax-payable.pro
mingw32-make -j4
release/native-ppt-tax-payable.exe <private-template-directory> ../native-tax-payable
cd ../..
python tests/native-ppt-tax-payable-oracle.py build/native-tax-payable <private-template-directory>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-tax-payable-visual.ps1 -ReportDirectory build/native-tax-payable -OutputDirectory build/native-tax-payable-visual
python tests/native-ppt-tax-payable-pixels.py build/native-tax-payable-visual
```

构建需要 Qt/MinGW PATH，测试副本的措辞 RNG 由既有准备脚本替换；生产随机函数不变。对照和图像检查使用现有 Python QA 环境，不给原生产品增加 Python 依赖。私有模板及合成报告/截图位于忽略目录，未提交。

## 后续

继续接入原版应交税费双面板图表：左侧期初/期末，右侧三项利润表数据，累计期间单序列、普通期间双序列；分别核对单位、图例、标注与原始布局。之后才能进行整章图文验收。四项完整报告主线仍未关闭。
