# 财务三张概览页正文原生适配

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)，依赖 [PR #23](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/23)。起点 `ea329f7809baac4914cfd0cfa14eb5f82282bd3a`。

## 行为与边界

此前原生概览页只有图表，分析正文位置仍显示模板键 `1`–`4`。新增 `HistoricalPresentationNarrative::FinancialOverviews`，从原版 `GenZCFZB_zzcbh`、`GenZCFZB_zfzbh`、`GenLRB_whole` 适配为直接写入模板的文字操作，填充原第 2、8、19 页。保留业务分支、金额/变化率、期间处理、零值回填及 `CWTJ_MS` 随机措辞；不生成或执行 Python，不改变评分或风险规则。

源方法中生成 Python 替换字典的边界改为 `PresentationTemplateReplacement`，其余正文逻辑保持原版。三个方法明确顺序调用；最初使用链式表达式时，C++ 参数求值顺序改变随机词的取用次序，受控比较失败，改为逐个调用后通过。

独立 `.pri` 仍未接入产品导出入口；可以与已实现的图表、封面、附表、总结章节组合，但其余财务正文/图型及税务正文未完成。原版内含的会计解释不因迁移就视为重新核准。

## 实际验证

2026-09-21，Qt 5.9 / MinGW 编译并运行 `tests/native-ppt-narrative.pro`。

- 18 组状态 × 4 个随机种子 = 72 组、216 个章节。包含元/万元、零、负数、正负混合、大跨度、资产/负债别名、资产负债不变、累计期间及营业利润/利润总额/净利润相等组合。用原 C++ 方法输出的替换字典逐字比较候选文字，全部通过；没有归一化措辞、金额或结论。
- 随机控制只用于测试构建：`prepare-ppt-narrative-oracle.py` 从现有 `cwtjms.cpp` 生成副本，仅替换随机入口为测试种子。产品 `cwtjms.cpp` 未改。参考和候选按相同种子分别从头运行，不用候选输出构造参考答案。
- 五套模板 × 六组输入生成 30 对正文文件；普通、零、负数三组另生成 15 对正文+图表文件，共 45 对实际 PPTX。独立 python-pptx 参考来自原版方法；检查 CRC、重复 ZIP 部件、三页顺序、完整段落/可编辑 run 属性、正文和占位符全部通过。XML 仅忽略属性排列顺序，保留属性值、文本、子节点顺序。
- 本年累计样例明确使用“本年累计”期间名；不复用“上年同期”图表来宣称该分支组合一致，因此它只进入正文文件对照。
- PowerPoint 实际渲染 60 页；21 对正文页面像素一致，其余 18 页为原生图表和正文组合。正文像素比较隔离了已知图表外观差异，不能用它声称整页图表像素一致。

查看普通资产长段落、累计期间正文、暗色及负值组合页面；模板键已替换，抽查正文可见。图表原有字体度量、图例遮挡及暗色对比度问题继续保留为未决项；不是本阶段的正文通过结论。

测试参考第一次通过重新打开已删页文稿再编辑而触发旧 python-pptx 重复部件警告；已改成从原模板一次完成替换、插图、删页、保存，并新增重复 ZIP 部件断言。最终 `build/narrative-final` 无该警告且断言通过，不使用第一次输出作证据。

## 复跑

先完成 PR #23 的 `build/chart-reviewed` 图表矩阵；只使用合成输入。准备测试源并在独立构建目录编译：

```text
python tests/prepare-ppt-narrative-oracle.py build/narrative-test
```

```text
qmake ../../tests/native-ppt-narrative.pro
mingw32-make -j4
release/native-ppt-narrative.exe <原模板目录> ../narrative-final ../chart-reviewed
```

回仓库根目录：

```text
<existing-oracle-python> -I -X utf8 build/narrative-final/oracle.py
python tests/native-ppt-narrative-package.py build/narrative-final
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-narrative-visual.ps1 -ReportDirectory build/narrative-final -OutputDirectory build/narrative-final-visual
python tests/native-ppt-narrative-pixels.py build/narrative-final-visual
```

原模板、生成报告、测试副本和截图不提交。完整原生财务/税务 PPT、HTML/PPTX 对照和十套完整报告视觉验收四项仍未完成，Issue #13 保持开放。
