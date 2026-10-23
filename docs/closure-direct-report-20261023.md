# 企业注销直接打开HTML报告

任务：[Issue96](https://github.com/jmgim6276-arch/caishui-suiyue/issues/96)，继续[Draft PR153](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/153)。本阶段起点及源码回退为`4390ffc66da8c199b28f437510975600c9840336`；共同基线仍为`2030657e91e297396b04c0c3f53bd312278d2128`。

用户要求点击“出具注销算税报告”直接打开HTML，不要页面结果栏。注销成功计算后复用现有OpenReport及SaveResult，页面始终隐藏结果面板且不占位，保留表单。HTML正文及计算公式不变。浏览器打开的文件是临时预览，需要留存可用浏览器另存为；失败时可见状态给出重试说明或可复制的实际临时路径。其他场景打开机制保持。

注销增加计算时授权对象及revision快照，回调时检查权限及修订，防止撤权或撤权后重新授权的旧结果打开；原有输入/场景修订保护与重复点击保护保留。共享修改范围已由协调者在Issue96确认，未引入公共接口或worker变更。

## 本轮验证

- 原生Qt UI 9P、股权自动打开6P、导入13P均0F/0Skip；直接打开测试拦截QDesktopServices的file URL，核对真实临时HTML字节与ResultHtml一致，避免测试弹真实浏览器。成功仅一次，重复点击、非法文本、金额超限、输入过期、场景ABA、撤权及授权ABA均不增加打开次数。
- 1248×828、1360×860成功后结果面板及其导出按钮不可见，表单各项完整、无横纵滚动；状态可见。继承原有空白表单、输入清空取消/确认、草稿及单位测试。无新增应用截图，不声称像素视觉验收或默认浏览器实际渲染验收。
- 首次UI测试8P/1F发现状态仍隐藏，修正后9P通过；失败日志保留。浏览器打不开及写盘失败分支有恢复文案，未注入实际操作系统失败。
- business_engine Release构建通过；UI结构、报告路径、头文件3项静态检查通过。金额/报告oracle及候选包核验将在交接凭证补充。
- 本轮开工门禁134链接/10锚点及11项流程测试通过。完整命令、stdout、stderr、exit原始记录在本机`C:/Users/22865/Documents/CaishuiDev/evidence/20261023/closure-direct-report/`。

## 检查点与交付

源码检查点`checkpoint/20261023-closure-direct-report-source`，运行包待封装及固定身份前后验证。统一现役02及所有之前候选保持，上一候选为`Caishui_20261023_closure_import_layout_01`。源码及资料仅内部开发；用户验收、干净Windows及云端CI结果分别记录，未合并、发布或清理。

下一步：以该源码检查点封装全新独立包，验证5564项固定身份、健康检查和真实START正常退出，再提交交接文档检查点并核对远端PR/tag/CI。
