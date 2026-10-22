# PDF 财务报告复核

关联 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13) 与 [PR148](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/148)。用户从桌面临时测试包提供一份文本型财务 PDF，反馈负债合计错误为零、1.2／1.3 分析缺失。本记录不包含客户文件、名称、标识、原始金额或截图。

## 解析修复

起点 `189bb09db9e03a9d92edfb1668ee81db8a0e0453`，检查点 `checkpoint/20261022-pdf-table-data`。范围为 PDF worker、PDF workbook reader、合成回归与封包时配套 worker。未改风险阈值或评分。

确认两处原因：worker 按字符间距合并时，会把左半表金额末尾数字与右半表科目拼为同一片段；reader 按文字右端聚类列，导致长度不同的科目与居中表头落在不同列，丢失负债／权益分组。还需处理分开的“资／产”表头及换行的总计名称。

worker 保留 V1 原片段与全文，附加可选且有真实字框的数字／文字 runs。reader 对识别出的财务表头使用固定物理列，按单元格合并片段后转数值；科目内括号和数字保持在科目中。短距换行名称附着到数值行；公司、期间、单位保持原元数据路径。未识别的通用页面沿用原重建方式。分片继续受总数和响应大小限制。

`scripts/package-report-test.ps1` 必须显式传入同源码构建的 `-PdfParser`，同时替换 EXE 与 worker，防止新主程序继续调用旧 worker。

实际验证：

- 修改前真实输入解析：负债合计零、负债／权益明细为空，probe exit1。修复后 probe exit0。
- `pdf-financial-layout-test`：合成季度／年度、元／万元、列互换、行调序、负数、真实零明细、括号、粘连数字、换行总计、缺利润表通过。合成负债期初3500、期末3700，权益期末-700。把相同最终测试链接到起点 reader，exit8，检出零明细／换行总计损失；修复版 exit0。
- `pdf-segment-parts-test`：真实 BuildSegments／序列化保留 V1 文本及边界，并提供正确的独立数字／科目字框，exit0。
- 用户 PDF 私有复核：53 行资产负债表、32 行利润表，共170个金额单元格全部按来源核对；管理费用、财务费用、利息、亏损进入业务模型，exit0。原文件与逐格断言仅存本地 ignored build，未发布。
- Qt5.9／MinGW5.3 Release：普通 business_engine、临时报告入口、PDF worker 均编译通过。Windows 实际界面从原 PDF 校验、分析到四类导出 exit0；财务 HTML 1.2 的负债变动／偿债指标／关键项目，1.3 的权益变化与负权益结论恢复；PPT 实际引用页面含正确汇总／明细，CRC与XML通过。
- input-pipeline、business-adapter、report-period 三项源码回归通过。未执行 Office 像素级验收，不主张所有 PDF 版式都已覆盖。

复核同时发现：原 HTML 在营业收入和营业成本为零时跳过费用组成，即使费用非零；此项作为下一独立修复，尚未计入本解析检查点的完成范围。

运行包仍为旧桌面 `_01`（source 75e3330）。本阶段源码候选 pending，待费用修复后配套封装新目录。源码回退为起点，运行回退保留完整 `_01`，用户原报告与原输入不覆盖。

## 零收入时的费用遗漏修复

解析检查点实际提交 `d19c185586f260d5004e7520bc65d0956190db40`。以此为本阶段base／源码回退，检查点 `checkpoint/20261022-zero-revenue-expenses`。

HTML 原入口仅在营业收入或营业成本非零时调用组成分析；组成分析还要求收入侧与费用侧同时存在。PPT 三处沿用同样的双侧判断，会删除已有费用页。结果是零收入但有管理／财务费用时，只剩简短亏损结论，费用明细消失。

HTML 现在独立列示实际存在的一侧，同时说明另一侧均为零、占比不适用；两侧均为零时输出明确说明。已有双侧数据的原分析与图表保留。PPT 分别决定收入页与费用页是否保留，图表准备只在双侧均无金额时跳过。未更改税务评分／阈值。

验证：

- `native-report-smoke --check-single-composition` 修改前exit21，修复后exit0：元／万元×零收入有费用／有收入无费用／两侧均零，检查HTML金额和提示、PPT费用候选页保留情况。
- 原明细元／万元72组合通过；普通完整合成四报告仍七表、金额、章节、风险等级一致性通过。
- 真实生成合成零收入HTML／PPT，`scripts/check-zero-revenue-output.py` 检查9.00／1.00万元费用实际表格与PPT实际引用页通过；以费用修复前输出重放，exit1检出费用表缺失。
- 原PDF再次经Windows界面完成四导出exit0；私有170金额与业务模型复核通过。HTML／实际PPT费用页具有对应费用，负债／权益复核继续通过。此例HTML为六表：收入为零用说明替代无意义的收入组成表，新增费用表。表数可以随实际可分析内容变化；固定的是随机说明模式不得再省略资产／负债明细表。
- 普通业务变体与临时报告入口Release编译通过。原生单测首轮因没有设置Qt平台插件路径而未进入测试；指定已验证运行环境的platforms后执行并得到上述红／绿结果，临时诊断输出已移除。

Runtime仍pending，下一步将这两个独立源码检查点封装新桌面目录并从最终位置验证。Office版式、原工具同输入逐页等价尚未验证。原客户PDF、报告和测试截图不入库。

## 最终桌面验证

运行源码 `6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d` 已封装为桌面 `_02`，原快捷方式已指向新版。原PDF与匿名Excel在最终目录各完成四类导出，exit0；PDF逐格、业务模型、HTML负债／权益／费用与实际PPT页检查继续通过。最终文字检查按章节和金额断言，兼容原随机文案的同义表达，不把单一措辞当作固定结论。声明2560文件在两轮导出后全部长度／hash匹配。四份复核报告连同本地HTML资源复制到新版“报告输出／原PDF复核”，复制后报告hash一致，客户材料不入Git。

交付记录检查点 `checkpoint/20261022-pdf-desktop-verified`，base与源码回退为上述运行源码，运行回退保留 `_01`。程序、worker、manifest精确身份见[当前版本](current-version.md)，匿名验证摘要见 `docs/evidence/report-test-entry-20261022/pdf-desktop-validation.json`。实际UI中文已检查，Office排版仍未验证；下一步用户复测更多文件，未合并或客户发布。源码阶段6bbc760的两个远端regression-checks均completed/failure，steps为空，未将其称为通过；文档最终head状态交接另核。
