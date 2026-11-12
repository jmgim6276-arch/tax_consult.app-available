# Windows 系统缩放与最大化可读性候选

任务：[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)。基线 main `82323665dc80ee725ab12ab2d4ed6950c8568bec`；初次源码 ba6e488981ab28d075b37bf37042705e0fc582c3 / `checkpoint/20261111-display-system-readability`；最终源码检查点 `checkpoint/20261111-display-system-readability-verified`。这是独立源码候选，版本仍为 0.4.6.1111，未制作或替换任何安装包。协调负责人后续整合、升版并制作含新 OFD 的完整包。

## 当前要求与实现边界

本轮以协调负责人 11/11 转达的最新要求为准：自动适配 Windows；普通窗口基准 1248×828，并限制在工作区内；最大化后适度增大文字、图标及必要控件，还原时恢复。此前固定 100%、最大化卡片固定大小、手动缩放菜单及 85% 大窗口启动策略均已被后续要求替代。原有四列与卡片长宽比例保留。

- 系统层 S：启动前读取各显示器的原生有效 DPI，以原生 DISPLAY 名称生成 Qt 5.9 screen-factor map。显式 map 路径 global=1、auto=0，避免 automatic pixelDensity 与显式因子重复相乘。动态查询 API 不可用时回到 Qt 系统路径；分数舍入与未匹配配置属于未验边界。QApplication 后逐屏核名称和有效 DPR，不以系统设置文本代替实际结果。若可靠查询与 Qt 名称/DPR 不匹配，主窗显示持续状态提示和复制诊断入口；该情况没有声称已自动 fallback 或重开必定修好。
- 窗口层 R：只在真正最大化时根据当前 client 逻辑尺寸计算。先扣 190 导航、40 页面边距及 40 页头/32 状态区预算，再加完整外壳放大后的容纳检查；5% 步进，限制 1–1.5。空间不足时 R=1，使用既有滚动。普通/还原窗口 R=1；没有额外启动补偿 C。
- Qt UI 样式每次从基准重新生成。词法扫描仅处理尺寸声明中的 px/pt，保留 URL、字符串、注释、颜色、选择器数字。应用级字体和样式不被修改；主窗自身后续合法样式更新可保留。原有子控件字体经 polish 后保存，R 按基准计算；QPointer 避免访问已销毁对象，还原时恢复原显式/继承状态。晚创建的继承字体从未修改的 QApplication 类默认值计算，不将已经放大的字号再次相乘；晚创建的显式自定义字体仍由对应页面负责。
- 导航图标重新绘制，24 张卡片统一缩放其 200×76 基准画布与格间距，仍是四列，不随窗口宽度单独拉长。保留 MainWindow 原 QObject 树、控制器、授权与关闭生命周期。
- 富文本正文、阅读器自身缩放、私有绘图字号、页面 inline QSS 和独立弹窗不承诺全部跟随 R；仍需分别检查可读性/可达性。报告 HTML/PPT/Excel 生成源码没有改动，不能把本轮显示测试当作全部业务导出等价证明。
- Qt 5.9 的启动 map 不承诺实时重建。真实 DPI/显示器拓扑改变后提示重新打开软件；既有工作区限制和滚动负责继续操作。

## 诊断与实际证据

“复制版本信息”由用户明确点击后才收集：政策前/后的白名单环境变量、Qt 编译/运行版本、所有屏幕逻辑/物理 DPI/mm/DPR/工作区、原生进程/窗口 awareness、请求/实际字体及固定中文样本的 glyph family。没有账户文本、财务正文、任意动态 objectName、全量环境、自动上传或截图。位图卡片的文字不以 QWidget 字体元数据冒称已测像素。

构建与测试证据在此 worktree 的 `build/evidence/`，外部审计在 `C:/Users/22865/Documents/paseo/artifacts/display-audit-20261111`。测试使用匿名控件、私有临时 INI，不修改用户安装、系统 DPI 或实际业务文件。

| 证据 | 已证实的范围 |
| --- | --- |
| `product-build-final-auto-07.log` | Qt 5.9.0 / MinGW5.3 正式 HTTPS、business_engine/account_client Release 编译通过；未打包 |
| `final-system-scale-04/result.json` | 6 项通过：实际本机原生96、注入144/288及字体DPI压力、API不可用 fallback；有效 DPR 为1/1.5/3，无3/9；隐私负例、R预算、样式保留反例和校验失败可见提示通过 |
| 外部 `native-dpi-result-01.json` | 本机原生96，隐藏原生查询窗未显示；线程上下文恢复，Qt随后进程 awareness2；DISPLAY2 与 Qt 名称匹配 |
| `final-product-scale-06/result.json` | ba6 产品对象6组通过：每组8次 max/restore 原几何/R无漂移，小窗24卡可达、状态按钮不裁切；工资/票据button/table原字号与中文glyph outline增大并恢复、继承/新增cell/对话框/应用全局与合法主窗样式恢复通过。最终delta只补上方提示，R代码未变 |
| 原 `system-scale/old-policy-red.json` | 固定基线原政策对新“跟随系统”属性契约为 red，exit7；不代表已复现客户实际4K小字根因 |

原政策审计覆盖 445 个源文件，UI/pt/px/绘图/geometry 与 manifest 证据分列于外部审计报告。旧安装的主 EXE 无 RT_MANIFEST 不等于 Qt 进程无感知，Qt 5.9 还可能通过 API 设置 awareness。原生现场诊断未取得前，不声称唯一客户根因已确定。

失败证据保留：`product-build-final-auto-01.log` 为 styleSheet 静态/实例调用编译错误，02 起修复；最初手动缩放试验和其字号/行框断言失败已归档于 `superseded-manual-*`，不进入产品；`final-product-scale-01/offscreen-96.json` 的伪4K fixture resize 导致 max 状态丢失，未算产品通过；`final-product-scale-03/windows-0.json` 记录现有工资/票据字体增大且恢复，但新表格输入框仍回退默认字号的 red，随后修复。48/72 DPI 注入仅扩展逻辑画布，绝不是实际4K、实际 Windows150%/300% 证明。

`final-product-scale-04/windows-48.json` 捕获 restore 时清字体覆盖 QSS 的13→27，06产品构建将清继承字体放到样式恢复前。`final-product-scale-05/windows-72.json` 则含探针主动 card.winId() 引入 native 子窗后的几何漂移，原 probe06 源码/exe/失败数据保留；最终 probe07 仅查询已有主 HWND，不改生产卡片 native 属性，不调整期望，06回归72亦无漂移，cycleFailures为空。`final-general-display-01.json` 是缺 MinGW DLL 的驱动失败；补 PATH 后02的18项工作区容纳通过，使用修复最大化清字体顺序前的05产品对象，不能替代最终06的最大化回归。

隔离 proxy 方案已明确 NO-GO：实际 MainWindow centralWidget 包装后 `findChild(workspaceSearch)` 从 true 变 false，状态栏在缩放层外。三档注入交互、稳定后10次还原、controller/授权/关闭探针虽通过，不能覆盖结构破坏；真实 IME 候选窗和原生文件框未证实。外部 `proxy-pilot/interaction-result-01.json` 保留；最终实现没有 QGraphicsProxyWidget。

## 交接与未验范围

真实 Windows150%/300%、客户3840×2160/100%、多显示器切换/远程桌面、真实中文输入法候选窗、所有报告与干净电脑安装仍 UNKNOWN。没有截图或客户数据输入。用户原话“核验通过”暂未关联到本轮尚未交付的 S×R 候选，不能登记成此新包验收。

源码回退 main823；现有客户完整包仍为 source430eb49，manifest `434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7`、EXE `632f8397eb97210cfa513c7c7aea9e92182ea16d842a783ef84086e9913d1357`，该旧包不含新 OFD。本工作没有写 D:/0.4.6.1111，没有升版、安装器/ZIP、合 main、邮件或部署。

两轴固定ba6：Standards无确定finding；Spec指出 map 失败只有诊断bool的P2，本次最终delta补可见提示并有定向断言，delta复核随PR交接。原有私有页面动态 FontChange 可能在下一次R变化时被基准覆盖，未把该范围冒称全面适配；未新增泛化字体owner机制。下一步由协调负责人整合编译并验证新完整 OFD 包，再进行真实客户显示环境验收。没有新增工作流程制度。
