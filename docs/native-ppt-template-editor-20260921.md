# 原生 PPT 模板编辑基础验收

关联 [Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。本阶段补上保留原母版、主题和页面布局的原生编辑能力，作为财务、税务原版 PPT 接入的前置依赖。尚未接到产品导出入口，不宣称两类业务报告完成。

## 接口和边界

`NativePresentationTemplate::Write` 接收模板、输出路径和类型化操作清单：按原模板页码替换文字、填写表格、插入 PNG、条件删页。页码从零开始，始终引用原模板，最后统一去重删页，避免页码移动导致误删。文字匹配顶层文本框中去除首尾空白的完整 run；表格匹配顶层表格，列数必须一致。与原辅助函数一致，不自动删除未填写的模板行。

未编辑部件保留原字节，编辑正文和表格仍是可编辑 OOXML；图片使用明确的 EMU 坐标。所有操作成功后通过 QSaveFile 原子保存，错误保留上次文件，拒绝覆盖原模板。模板缺失、CRC 错误、内部关系缺件、无效替换目标、越界页码和列数错误均返回失败。

ZIP 后端封装 Qt 5.9 自带的 QZipReader/QZipWriter 私有接口；DOM 使用 QtXml。`nativepresentationtemplate.pri` 要求同版本 Qt GUI 私有头文件，后续接入内部包时须包含匹配的 QtXml DLL，并重新做干净 Windows 验证。生成不调用 Python、PowerPoint 或外部 ZIP 命令。Python 标准库仅用于独立验收，PowerPoint 仅用于本机视觉检查。

## 实际检查

- Qt 5.9 / MinGW GCC 5.3 编译并运行通过。
- 财务、税务各五套模板：空操作往返后，所有文件部件原字节一致。
- 十套编辑样例：中文及 `& <中文>`、字号、表头及未修改行、两行金额、PNG 内容和关系、坐标、形状 ID、原页面顺序均经独立 ZIP/XML 检查通过。
- 十套表格扩展样例：16 行数据完整，原 14 行表格扩到 17 行，新增单元格样式来自原模板。此项验证结构，不验证长表适配页面。
- 缺占位符、错误列数、页码越界、非法 PNG、覆盖模板被拒绝；原输出不变。坏 CRC、截断、非 ZIP、缺幻灯片和缺布局五种损坏输入均失败且保留已有文件。
- PowerPoint 实际打开十份源模板和十份编辑文件；财务 40→38 页，税务 107→105 页。各渲染封面、插图页和附表，共 60 张 PNG。抽查财务五主题封面/附表以及税务红色封面、插图、附表和绿色附表，中文、金额、模板配色保留。不是全部页面视觉验收。

视觉测试首次发现人工双行标题超出红色封面横条、税务插图覆盖指标卡片。测试输入已改为原版使用的单行标题，税务插图移至其下方图表区域，重新生成和渲染；红色税务对应页面已查看。编辑器保留指定几何信息，不负责自动布局，不能借此认定任意长标题或坐标均适配。

## 复跑

将 Qt/MinGW bin 加入 PATH，在独立构建目录运行：

```text
qmake ../../tests/native-ppt-template.pro
mingw32-make -j4
release/native-ppt-template.exe <原模板目录> <输出目录>
```

在仓库根目录运行：

```text
python tests/native-ppt-template-check.py <原模板目录> <输出目录>
python tests/native-ppt-template-errors.py <测试程序路径> <cw_commercial.pptx> <错误样例目录>
powershell -NoProfile -ExecutionPolicy Bypass -File tests/native-ppt-template-render.ps1 -Templates <原模板目录> -Output <输出目录> -Visual <截图目录>
```

原模板须本地提供，不提交私有素材、生成文档或截图。本次证据位于工作区 `build/template-output`、`build/template-errors` 和 `build/visual`。

## 仍需完成

财务/税务业务生成器需要把各 Gen 分支、随机选择、原图表数据及分页转为操作清单；接入 NativePresentationWriter 和产品导出路径；补长文本、行高及长表分页策略；进行同输入 HTML/PPTX 内容对照、十套最终报告逐页视觉验收，以及无开发环境的内部包验证。本阶段不修改规则、评分或 HTML。
