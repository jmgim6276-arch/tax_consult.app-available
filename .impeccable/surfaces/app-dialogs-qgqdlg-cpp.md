---
version: 1
slug: "app-dialogs-qgqdlg-cpp"
primary_target: "app/dialogs/qgqdlg.cpp"
related_targets: ["app/dialogs/qgqdlg.ui", "app/dialogs/calculatordialogsession.cpp", "app/mainwindow.cpp", "app/smarttaxworkspace.cpp"]
---

# 股权转让与分红计税对话框

- Scope: 2026-09-23 用户指定的单个原生 Qt 对话框迁移；关联原仓库 Issue #16。其他待迁移对话框不在本次范围。
- Visitor mode: Operate。
- Audience/job: 财税从业者选择主体、填本次交易条件、查看原版计算过程并保存测算结果。
- Direction: 沿用 PRODUCT.md、DESIGN.md 的既有企业软件设计，不建立新视觉方向或 comp；用户指定 ComboBox / LineEdit、720×520 最小尺寸、13px 等宽逐行输出。
- Inputs: 采用本次转让部分的价格和对应实缴成本，差额传入原 equity-income 模型。比例不重复乘算；双方与关联关系只作复核记录。该口径已作为默认实现假设向用户说明，可选澄清未获回复。
- Original evidence: 提供的 qgqdlg.cpp 有所得类型、四种投资者身份、三种被投资主体和企业所得税口径，未找到原 qgqdlg.ui；不声称像素级复刻原界面。

## Direction contract

THESIS: 在现有智能算税卡片上打开独立表单，保留输入上下文与原版逐行计算过程。

OWN-WORLD: 浅灰 #F3F5F7 底、白色表单和输出、深色中文正文、细边框和克制蓝色主动作；DESIGN.md 的企业软件密度。

STORY: 选个人或企业及被投资主体，填交易金额与复核信息，测算后逐行阅读，可显示全文、清除或保存；关闭返回原卡片。

FIRST VIEWPORT: 所得类型和主体选择在输入区上方，转让双方、价格、成本、比例和关系成两列，金额口径明确；输入和输出各自滚动，测算与返回始终可达。默认 940×760，最小 720×520。

FORM: 既有 Qt 企业软件方向的局部扩展，继承主界面的 seed `42aa4989`；用户指定的迁移不重新抽取概念或生成 comp，无新栅格资产。

## Verification scope

本任务的两轮视觉复核已使用。最终八张截图与几何检查在 `build/equity-dialog-verification/round1`，首轮证据保存在 `round1-before-fixes`。截图来自真实业务构建链接的 QWidget，使用合成数据，覆盖 940×760 和 720×520 的初始、转让结果、输入滚动、无效金额及分红状态。本机结果字体为 Consolas、13px；最终几何检查为 0 失败。没有 web detector；不为原生 Windows 表单套用 iOS / Android 规范。

2026-09-23 第 2/2 轮 verdict 为 `fix`，首轮唯一背景问题仅 `partial`：页签工作面由暖米白改为白色，输入滚动表单仍为 `#EFEBE7`，转让和分红页均可见；外层 `#F3F5F7` 与白色输出区符合约定。复核未发现本轮修复引入的新回归。暖灰是尚未生效的局部样式缺陷，不是 OWN-WORLD 的变更，也不得录入设计 token。

追加一轮已向用户请求但未获批准。获准后的续做仅处理输入表单背景：核实控件创建、命名及局部样式应用时序，再复核既有问题和修复引入的回归，不重新设计或扩展其他对话框。不能用编译、测试或几何通过替代该视觉验收。业务包与功能验证见[迁移记录](../../docs/equity-income-dialog-20260923.md)；本任务不扩张旧账号、其他对话框或报告阶段的验收范围。
