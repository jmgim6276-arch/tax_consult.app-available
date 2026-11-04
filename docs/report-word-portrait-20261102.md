# 综合 Word 全竖版实施

## 当前结论（2026-11-02，取代下方阶段性 pending）

用户已明确回复“好的，验收通过”，本阶段全竖版 Word 内部验收完成。验收对象为下述固定 a85 运行包；后续修改以此为已验收基线。下方“下一步用户验收”为交付时历史记录。本次仅登记结果，不改变运行包或扩大既有验证范围。

生产源码 `a85c157685cb8303b810cbc50bbc651ee923af57`，检查点 `checkpoint/20261102-report-word-portrait-fix`；[PR167](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/167) 保持 Draft。全部分节 A4 竖版，表格保留全列及可编辑性。以下源码阶段/候选记录为历史，不代表当前待办。

独立包 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261102_report_word_portrait_01`，manifest `ee04c03d6d248c94cc505496c6ce67fc94cc011d879effd6b6614bb0237f0a54`，EXE `e4f9279ff4aa6761d1d36653699610220bf0d0faf0931bdf7b8edf7e885be9fa`。固定清单 before/after 均5581项通过；实际 CHECK_COPY、EXE health/install 均退出0。桌面 `C:/Users/22865/Desktop/报告中心Word全竖版验收_20261102/开始测试.cmd` 已实际启动精确新EXE并验证响应窗口，随后仅关闭自有窗口；目录含两份匿名导出样例与资料。

同源 MainWindow QtTest 使用新包真实 runtime/输入及 Edge，四表、PDF各3P；不是EXE UI自动化。新参考与快照逐项对账分别9章/37表/859格/34图、9章/35表/1059格/34图；实际导出的 document.xml 与参考一致。真实冻结完整报告为9章/49表/9158格/42张字节一致PNG。最终Word测试23P/1专用浏览器取消测试跳过，真实render→writer20场景、投影7项通过。

实际 WPS、Word03 保存重开通过：空白120页，填写后122页，目录物理第2页。Word03输入是WPS保存副本。Office空白副本49表9158虚拟格逐格相等；填写副本仅对账前47表9156格，最后两张单格交流表已填写，交由原生编辑测试验证。Office保存重编码图片，审计仅确认42图片实例，不声称全42图内容/字节等价；原始Writer输出才验证PNG字节一致。

固定视觉预算为21次捕获/18个最终代表页：初轮16页，修复后5页替换/补充；候选03对02仅93–113页内容流/资源改变，未变代表页按等价证明复用。fresh review发现的余额表元信息竖排F1已关闭，修复批次有限ship；不声称120页逐页或Word像素验证。Word普通打印、干净Windows、全产品组合未验。

私有证据根 `C:/Users/22865/Documents/paseo/artifacts/report-word-portrait-20261102`：`package-before.json`、`package-after.json`、`desktop-launch.json`、`desktop-files.json`、`candidate03/office-content-audit.json`、`candidate03/word-real/result.json`、`candidate03/wps-real/result.json`、两份capture index及finish-verdict02.md。原04保留，下一步用户验收；无合并、发布或清理。

任务：[Issue108](https://github.com/jmgim6276-arch/caishui-suiyue/issues/108)。用户于2026-11-02确认“ok，可以全部转换成竖版”。承接[竖版样稿](portrait-table-sample-20261030.md)，本次进入生产导出实现；不把样稿验收当作完整报告验收。

## 基线与范围

独立树 `report-word-portrait-20261102`，分支 `codex/report-word-portrait-20261102`；固定base `cd31b67ef9835d2eeb74fab7b51e488387a46752`，Draft PR叠PR166，依赖PR166及PR162链尚未合入。协调已确认私有Word Writer、必要布局与定向测试；不改HTML、PPT、算法、解析器、账号、授权、MainWindow和其他模块。

封面、目录、正文、附件、客户交流全部A4竖版，20mm页边距。去除按宽表/宽图切横页及正文横向分列；保持全列与纵向分页。原生表格9.5pt，中文宋体、数字Times New Roman，沿用样稿的发票/余额表列宽；完整表头签名匹配后才用专用列宽。其他表按内容分配，并为小数金额预留完整宽度，不改原值。早期明确元数据且其后全空的来源行可跨空格展示，虚拟展开仍逐格恢复，非空/公式/runs不能被合并。图保留完整PNG字节、比例和全部内容，最大170mm宽，需实际视觉验证密集标签。

## 源码阶段验证

启动文档门禁157链接/10锚点通过。Qt5.9 / MinGW5.3 Release编译Word CLI与测试；候选02定向测试21通过/1专用浏览器取消测试跳过，新增金额列测试另3通过（含初始化与清理）。首次金额预检发现2项换行，候选02已增加最小列宽，后续复测与视觉尚待完成。

候选01真实冻结快照9章、49表、9158虚拟格、42图及全部有序段落/标题对账通过；候选02同一快照再次通过。匿名候选01为9章、37表、859格、34图，同样通过。均全分节A4竖版。输入为04留存的冻结快照，不冒称本轮新解析。

候选01实际WPS12.1及Microsoft Word16编辑客户交流90段、更新目录、保存重开通过；WPS空白120页。Word测试以WPS保存后的副本为输入，未验证原生Word PDF打印；既有Office许可限制不改变。候选02完整验证、视觉、新完整包均待完成。原始失败与候选01保留。

私有证据位于 `C:/Users/22865/Documents/paseo/artifacts/report-word-portrait-20261102`；含商业资料的快照/文档/PDF/截图不进入Git。新截图预算需固定计划获协调核定后执行，尚未捕获；不能借旧样稿证明全稿。正文、金额、列及图片对账与可读性分别登记。

## 回退与下一步

源码回退cd31b67；完整运行回退04 source `1b4d793f62074ec3a10828c4424a9e61b065c17d`，包 `Caishui_20261030_report_center_template_04`，manifest `810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0`、EXE `1fe6fd02bff0956c6f8c5f408b95f06d2e69e79b16fd81d3afe9bcc023fa8577`。旧包和桌面入口保留。

下一步完成候选02金额/Word/WPS复核、固定代表页视觉评审及独立完整包前后核验，再交用户验收。未授权合并、生产发布或清理；本阶段没有流程规则变更。

## 2026-11-02 修复候选03

候选02实际Word16/WPS保存重开通过；120页PDF几何预检无越界，286种金额单行存在。初轮16张代表页按固定计划一次捕获，fresh reviewer结论fix：余额表首两元信息仍逐字竖排；页脚疑似缺位复看后撤回，不改未经证实问题。候选03精确识别独立余额表标题及账套名称标签，在相邻全空时横向展开。

协调源码审查发现两个边界并修复：附件native适配器保留mergeProtected布尔，避免公式空缓存被当空格合并；不输出公式表达式、不改HTML值。表头专用宽度需匹配全部数据的最大列数，后行更多列时回退通用宽度。真实render→Writer链20场景通过；投影测试7通过；完整Word测试23通过/1专用浏览器取消测试跳过。候选03有序9章/49表/9158格/42图精确通过；实际WPS保存重开与金额/边界预检通过。最终代码重生成DOCX所有未压缩部件与候选03逐字节相同，仅ZIP时间戳不同，保留独立凭证。

16张初轮图保留；只针对F1及实际受影响页面提替换计划，未新捕获。下一步固定修复head、协调源码续审/视觉预算，Word03及独立包待验。已验收04完整5581文件本轮只读核验通过，未改变旧包。
