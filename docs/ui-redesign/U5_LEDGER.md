# U5 资源、账号与原版说明台账

> 本页保留U5阶段资源核对。2026-10-18后视频课程已移除，新增报告中心；当前导航及完整包以[当前版本](../current-version.md)为准，下表的课程空态不再是现役入口。

关联 [Issue #46](https://github.com/jmgim6276-arch/caishui-suiyue/issues/46)；起点 `9fd99b27f3deb912afa25f445f1735be90e4780c` / `checkpoint/20260924-ui-redesign-u4-financial-invoice-shell`。本阶段沿用 Qt 5.9、SmartTaxEngine 和既有授权接口；原始录屏决定入口结构，用户选定 B 蓝白配色。下表区分实际资源与当前源码缺件。

| 入口 | 当前可核验事实 | U5 操作及状态 |
| --- | --- | --- |
| 财税文库 | 已验 `_2` 包目录有 149 篇索引文章；`LibraryCatalog` 按标题/分类查找，本地 HTML 正文阅读，PDF 交给系统默认程序；没有正文全文索引 | 搜索框明确写“搜索标题与分类”；正文缺失、文件缺失、无权限各有文本和禁用状态。没有把标题搜索称为全文检索 |
| 合同下载 | 同包有 1506 项索引；`LibraryCatalog::SaveCopy` 是真实文件复制，部分条目另有真实预览图；外部默认程序可打开 DOCX 等原文件 | 明确“系统程序预览”和“下载工作副本…”；打开失败、复制失败不显示成功。没有缩略图文件时不显示假图 |
| 视频课程 | 当前工程/已验包未发现正式课程素材或播放器接口 | 仅显示“无可核实课程素材”和“播放接口未接入”，不造课时、封面或播放操作 |
| 我的 | `CAISHUI_ACCOUNT_CLIENT` 构建继续使用既有 `AccountWidget` / `WorkAuthorization`；普通壳没有账号服务 | 普通壳只显示缺接口状态，不造账号/设备/授权统计；账号版只做本地演练编译，不代表生产服务验收 |

## 五个原版说明入口

原版源码目录 `C:\Users\10255\Desktop\岁月财税完整代码\岁月财税专家算税代码` 只读核验。`app/assets/smart-tax/source-info.json` 从下列原始 UTF-8 `.cpp` 的 `ui->label_*->setToolTip(...)` 逐字提取，记录源码 SHA256；只供显示，不参与计算、税率或政策判断。窗口可搜索/选择/滚动，Ctrl+F、Enter 查找，Esc/关闭返回表单。现行政策未逐条核对，窗口明确标为原版历史说明。

| 原版入口 | 源码 SHA256 | 文字/动画来源 | 当前状态 |
| --- | --- | --- | --- |
| 个体户成本 `qgthcbdlg` | `e1dab029d9df71d284193502b30a9a1ad9ef79cd0b1fe448edbcbd92938aa581` | 16 条字段提示；`seps/gthcb` 动画未在当前工程或已验包找到 | 原文可阅读/搜索；动画缺资源 |
| 工资与劳务 `qgzvslwbcdlg` | `274f766e8be55d333eb5dae82611986bf61db4dbd06e5ea89361e51d1e253d59` | 只有 `:/new/prefix1/img/gzvslwbc.gif` 动画入口，未找到动画/正文 | 可达缺资源说明；不推断“五大差异”正文 |
| 工资组成 `qgzzcdlg` | `cb69789eb5190295127c77b8991e1504e3abf99b898e391faec25ef0fa212590` | 只有 `:/new/prefix1/img/gzzc.gif` 动画入口，未找到动画/正文 | 可达缺资源说明；不推断“六个部分”正文 |
| 减资流程 `djzlcdlg` | `19ff1ee2b978b71f0a4da455cff87b777e547fd434ed284e488b15eb18933df6` | 只有 `seps/jzlc` 动画入口，未找到动画/正文 | 可达缺资源说明；不推断流程步骤 |
| 混合持股分红 `qgqfhzrjsdlg` | `d76005dca8a04b496b204bbc673a4e9fbac58bafbac7a5706cf23be52b73f2e6` | 11 条字段提示；`seps/gqfhjs` 动画未找到 | 原文可阅读/搜索；动画缺资源 |

待核对另 10 个原版弹窗名：`qrdqdlg`、`qdhdlg`、`qdhcontroldlg`、`qgzssdlg`、`qnzjssdlg`、`qgzmonthdlg`、`qgzhgdlg`、`qzfdkfpdlg`、`qjjfhgdlg`、`qrzlcdlg`。当前目录无相应文字/动画契约，只登记，不生成政策或计算内容。

## 验证边界

资料 QtTest 16 Pass、0 Fail、0 Skip（目录 149/1506、全库哈希、可用性、原文、搜索范围、权限、外部打开路由与字节副本）；算税 QtTest 27 Pass、0 Fail、0 Skip（54 场景/请求/报告/说明）。本地演练账号版、UI 壳和业务源码 release 均编译成功；截图来自真实 Qt QWidget/QDialog。文件保存对话框取消和系统默认程序实际显示 DOCX、生产账号服务、全库逐件手动打开、课程播放、三份缺失动画及正文全文检索未验/缺件。构建详情见 `TEST_RESULTS.md`。
