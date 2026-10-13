# 应交税费金额卡片负号修复

关联需求：[报告恢复 #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。起点为 `96a694bf6f6a6f7e5bf6785a6d591d549502c835`，依赖税负率图文章节分支；本阶段独立修复原版复用路径的显示错误。

## 失败与修正

期初/上期为零、期末/本期为负数时，`GenYJSF` 和 `GetYJSF_Card` 用 `strValue.remove("-")` 生成减少金额，同时意外修改主金额。实际示例：输入 -99.99 元，主卡片显示 `￥99.99元`，下方显示减少 99.99 元。

两处改为先复制 `QString(strValue)` 再移除负号，主金额恢复为 `￥-99.99元`。没有修改 SWTJ 规则、评分、金额计算、单位选择或减少金额提示。

## 实际验收

- Qt 5.9 / MinGW GCC 5.3 构建并调用实际 `CWTJ_DC_SW_ppt::GenYJSF`。11 个金额（负值、零、正值、±100 边界上下）× 两种单位 × 累计/当期 × 三种比较期金额，共 132 组。原版跳过四组全零章节，实际检查 512 张金额卡片。
- 修复前 50 张卡片缺负号，程序退出 9；修复后缺失数为零，退出 0。
- Python 检查全部 512 个金额的正负号、千分位、小数位和单位；前后只有 50 个主金额增加负号，其他所有替换字段完全相同。
- 六组代表输入 × 五套税务模板 × 修复前后，生成 60 份实际单页 PPT。检查实际文本运行内容后，由本机 WPS 演示渲染 60 张 1280×720 页面。注册表提供者记录在 `visual-renderer.json`，不将 `PowerPoint.Application` 名称当作 Microsoft PowerPoint 验证。
- 20 对受影响页面有可见改变，10 对非零比较期/零当期控制页面像素完全一致。人工查看简洁主题 -99.99 元前后，以及暗黑累计期间页面，确认主金额负号可读、累计字段选择保持原状。

## 复跑与证据

先在修复前提交与当前提交分别构建 `tests/legacy-ppt-tax-payable-sign.pro`，调用 `legacy-ppt-tax-payable-sign.exe <输出目录>`。修复前退出 9 是预期复现结果。

```text
python tests/legacy-ppt-tax-payable-sign.py <before> <after> <private-templates> <decks>
powershell -File tests/legacy-ppt-tax-payable-sign-visual.ps1 -ReportDirectory <decks> -OutputDirectory <screens>
python tests/legacy-ppt-tax-payable-sign-pixels.py <screens>
```

本次产物位于忽略目录 `build/tax-payable-sign-{before,after,decks,visual}`，编译目录为 `build/tax-payable-sign-test`。QA 脚本使用已有 Python/python-pptx/Pillow 环境；没有给原生产品增加 Python 依赖。私有模板、报告及截图不进入 Git。

## 验收边界

本次仅接受金额卡片负号修复。单页保留原第 75 页，未生成底部图表，空图表区域不代表完整章节验收。应交税费原生图文章节、完整财务/税务 PPT 产品入口、HTML/PPTX 全内容对照和十套完整报告逐页视觉验收仍待完成。Microsoft PowerPoint 兼容性未验证。原六项主线仍为两项已解决、四项未完成；此项是验收中新发现并修复的显示缺陷。
