# 零收入费用表错列与模板占比残留修复

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。基线为 PR #44 的 `83bc8ff3d1716d7124ba87ca0efca08a368c0504`。在准备收入/成本/费用原生章节时发现并先行修复；原生章节本身尚未交付。

## 实际失败

原 `GenSRCBFYPng` 在所选期间收入为零时，不生成费用表的“占收入比”表头和单元格。但五套模板的原始页 34 固定为五列（项目、比较期金额、本期金额、变动率、占收入比），35 固定为三列（项目、累计金额、占收入比）。`GenSRCBFY` 根据费用首行是否为五列选页。

- 两期比较且本期收入为零时，四列数据选到了三列表格：本期金额写进“占收入比”列，变动率被原表格助手静默跳过。例如销售费用从 10 到 15 万元，原页面把 `15.00` 显示在占比列下。
- 本年累计收入为零时，只有两列数据写入三列表格，占比列留下模板 `20%`，可能让用户误读为计算结果。

用真实 C++ 生成器和实际 python-pptx 表格助手复现：96 组输入中 32 组表结构错误；商业全矩阵加五主题代表页共发现 48 个错误页面。不是仅由静态源码推断。

## 修复

费用表始终生成“占收入比”列。分母不为零时保留原计算；分母为零时填入 `收入为0`，明确不能计算的原因。两期比较自然选择原五列模板，累计模式选择原三列模板；金额、变动率、字段顺序、随机选择、风险说明和税务规则不变。

修改仅在 `app/legacy-ppt/cwtjdcswppt.cpp` 的表头及 `GetWL_Data` 费用行构造处，保留原 UTF-8/CRLF 编码和未触及的内容。这是明确的原版显示错误修正，不将旧版错列作为原生恢复的正确基线。

## 验收

- Qt 5.9 / MinGW GCC 5.3 编译并运行：收入零/正/负 × 两期比较/本年累计 × 元/万元 × 一/四基础费用 × 四个受控种子，共 96 组。错误表结构从 32 降为 0。
- 执行原 `GenSRCBFY` 真实指令和表格辅助函数：96 组输入及五主题代表文件的错误页面从 48 降为 0，保存 60 张专项单页 PPT。
- 前后 96 组收入成本表及选中风险枚举一致；64 组非零收入费用表、删页选择一致；40 张非零控制页 XML 完全相同。
- WPS 实际导出 60 张前后页面，10 对零收入页面变化，20 对正/负收入控制页面像素一致。人工查看商业两期零收入的错列前后，以及暗黑累计零收入的示例百分比前后；修复后的值和原因完整可读。
- 图表有意未生成，本轮是费用表及所选页面的专项检查，不是整章图表或完整报告验收。COM 注册表确认实际渲染器为 WPS，未声称 Microsoft PowerPoint 验收。
- 头文件语法静态检查和差异空白检查通过。QA 比较 XML 时遇到 python-pptx 的 `XmlString.__eq__` 对多行文字解析异常，改为比较原字符串后完成重跑；没有忽略 XML 内容差异。

基线、候选及截图分别位于忽略的 `build/income-zero-before/`、`build/income-zero-after/`、`build/income-zero-visual/`，不提交私有模板或输出文件。

## 复跑

```text
python tests/prepare-tax-rate-oracle.py build/native-tax-payable-test
cd build/native-tax-payable-test
qmake ../../tests/tax-income-cost-zero-revenue.pro
mingw32-make -j4
release/tax-income-cost-zero-revenue.exe ../income-zero-after
cd ../..
python tests/tax-income-cost-zero-revenue.py build/income-zero-after <private-template-directory>
# 保留修复前基线时，在上一命令最后追加 build/income-zero-before。
powershell -NoProfile -ExecutionPolicy Bypass -File tests/tax-income-cost-zero-revenue-visual.ps1 -BeforeDirectory build/income-zero-before -AfterDirectory build/income-zero-after -OutputDirectory build/income-zero-visual
python tests/tax-income-cost-zero-revenue-pixels.py build/income-zero-visual
```

收入成本费用原生章节、其图表、完整财务/税务原生组合、HTML/PPTX 对照和十套完整报告逐页验收继续推进。本次没有合并、部署、安装包或客户发布。
