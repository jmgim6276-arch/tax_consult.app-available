# 企业注销直接打开HTML报告

任务：[Issue96](https://github.com/jmgim6276-arch/caishui-suiyue/issues/96)，继续[Draft PR153](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/153)。本阶段起点及源码回退为`4390ffc66da8c199b28f437510975600c9840336`；共同基线仍为`2030657e91e297396b04c0c3f53bd312278d2128`。

用户要求点击“出具注销算税报告”直接打开HTML，不要页面结果栏。注销成功计算后复用现有OpenReport及SaveResult，页面始终隐藏结果面板且不占位，保留表单。HTML正文及计算公式不变。浏览器打开的文件是临时预览，需要留存可用浏览器另存为；失败时可见状态给出重试说明或可复制的实际临时路径。其他场景打开机制保持。

注销增加计算时授权对象及revision快照，回调时检查权限及修订，防止撤权或撤权后重新授权的旧结果打开；原有输入/场景修订保护与重复点击保护保留。共享修改范围已由协调者在Issue96确认，未引入公共接口或worker变更。

## 本轮验证

- 原生Qt UI 9P、股权自动打开6P、导入13P均0F/0Skip；直接打开测试拦截QDesktopServices的file URL，核对真实临时HTML字节与ResultHtml一致，避免测试弹真实浏览器。成功仅一次，重复点击、非法文本、金额超限、输入过期、场景ABA、撤权及授权ABA均不增加打开次数。
- 1248×828、1360×860成功后结果面板及其导出按钮不可见，表单各项完整、无横纵滚动；状态可见。继承原有空白表单、输入清空取消/确认、草稿及单位测试。无新增应用截图，不声称像素视觉验收或默认浏览器实际渲染验收。
- 首次UI测试8P/1F发现状态仍隐藏，修正后9P通过；失败日志保留。浏览器打不开及写盘失败分支有恢复文案，未注入实际操作系统失败。
- business_engine Release构建通过；UI结构、报告路径、头文件3项静态检查及布局detector []通过。金额/报告选定回归7P/0F/0Skip，包括54场景、3564独立原函数案例及269股权/注销原报告模板和图表程序。
- 本轮开工门禁134链接/10锚点及11项流程测试通过。完整命令、stdout、stderr、exit原始记录在本机`C:/Users/22865/Documents/CaishuiDev/evidence/20261023/closure-direct-report/`。

## 检查点与交付

运行源码`0eb1c5d74c0ec5cc232aa24fc478db77c31e668a` / `checkpoint/20261023-closure-direct-report-source`；交接文档检查点`checkpoint/20261023-closure-direct-report-verified`不改变app/tests。新入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261023_closure_direct_report_01/START_ABSOLUTE.cmd`。

manifest SHA256 `c59a6cf8553d2ac6c437ffc2d727bf9c0e10aac268dd89b45c9159e790a0b325`；EXE SHA256 `09e1749fa6f94f93a5f4fd2f7796aea11948f66d6d947509bd25106d48d93ebe`。资源基线统一02的manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`；Qt5.9/MinGW5.3 i686 business_engine Release -O2，无ffloat-store。

前后固定source/manifest/EXE及5564/5564文件验证通过；仅系统PATH健康exit0；真实START新进程9332/包装14304响应、标题、本包Qt通过，正常退出0，无强杀、无截图。业务行为由原生Qt测试验证，真实START仅验证启动退出。小型公开凭证见[verification](evidence/closure-direct-report-20261023/verification.json)。统一现役02及所有之前候选保持，上一候选为`Caishui_20261023_closure_import_layout_01`。

第一次push发生TLS连接EOF；单次HTTP/1.1重试成功，无全局配置或凭证改动。源码PR head已核0eb1c5d；Source checks实际completed/failure（run39926071776），不以本机通过冒充云端通过。最终文档head/远端tag/CI另在Issue核验。源码及资料仅内部开发；用户验收、干净Windows、真实默认浏览器渲染及系统失败注入仍待验证，未合并、发布或清理。

下一步：用户从新入口点击“出具注销算税报告”，确认直接打开HTML且页面无结果栏；续做先核对上述源码、包身份和PR153最终head。源码回退4390ffc，运行回退上一完整候选目录，保留所有现场。
