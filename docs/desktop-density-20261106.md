# 固定100%桌面显示密度

## 安装验证的最终安全边界

5c9ee84的旧版保留模式在实际执行前被两轴复核否决：卸载前未比较完整类型快照可能删外部新值；读快照后再Delete/Create及快捷方式恢复存在交错窗口，不能称原子CAS。12项fakebackend测试虽通过，不能覆盖这些情形。该模式没有运行过，现已全部移除；保留历史提交与复核结论，不把它记录为旧安装保护已通过。

执行器恢复只允许未登记的测试环境，任何稳定/目标安装键即使没有InstallLocation值也拒绝，权限读取错误同样中止；5项实际guard函数的受控测试通过。只读探查未发现WindowsSandbox、Hyper-V Get-VM、VMware/VirtualBox命令，没有新建系统用户、启用系统功能或关闭其他用户进程。当前用户已有0.4.3.1105，新Setup的真实本机安装/卸载11项未运行；这项限制不由旧版历史结果、合成夹具或源包健康检查替代。

完整5570项候选前后校验、真实根EXE健康及ZIP5571条目CRC/逐文件哈希仍有效。界面六态fixture复核可单独进行，只覆盖本机Qt固定密度渲染；最终向用户交付时分别说明免安装与Setup验证范围，并在原150%电脑复测。工具检查点checkpoint/20261106-installer-isolation-guard，base5c9；产品源仍a674965，没有更改正式Setup身份绕过检查。下节为已撤销、从未执行的历史保留模式设计。

## 安装验证工具的旧版保留边界

完整候选5570项前后校验、实际根启动器健康和ZIP5571项CRC/逐文件哈希通过。真实Setup测试发现本机用户已有0.4.3.1105，默认guard在任何变更前停止；未把拒绝当作安装通过，也未卸载或修改用户旧版。独立票据候选进程保持原状。

协调批准仅测试工具增加显式older-install-preservation模式，生产a674/EXE不变。目标新版卸载键必须原本不存在；旧目录、四段版本及两EXE哈希需精确固定，旧卸载登记须一致，新测试路径不得重叠。安装前保存稳定键原类型/值、旧卸载登记、目录文件尺寸/mtime及快捷方式字节/目标/存在性到新的私有证据目录，测试只安装/卸载独立新目录。恢复以完整原类型快照及本测试写入身份比较，只有自己写入的状态或明确由本测试卸载完成后删除的状态可恢复；用户/其他安装器的并发状态、额外值、快捷方式编辑或外部删除均保留并报告。旧目录只读，验证EXE哈希、卸载登记、目录元数据未变；不尝试“恢复”用户文件。

12项回归实际执行恢复函数，使用受控注册后端和临时文件，覆盖原类型恢复、己方卸载后恢复、不变无需写入、并发登记/额外值/外部删除、旧EXE/卸载键漂移，以及快捷方式编辑和删除。此为测试工具安全验证，不代实际新Setup运行验收。工具检查点checkpoint/20261106-installer-preserve-verifier，base a674965；固定送审后才能执行保留模式。finally不覆盖强杀进程等中断，恢复凭据保留，不宣称原子事务或任意崩溃恢复。

## 用户要求与状态

关联[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)。2026-11-06用户在真实150%电脑试用0.4.3.1105，反馈智能算税变成两列、图标巨大；随后明确选择“保持100%的大小和四列布局：文字、图标都不随Windows的150%放大”。这是全应用固定100%显示密度的明确要求，不能只保证按钮可滚动到，也不能只保留列数而继续整体放大。

独立树desktop-density-20261106，分支codex/desktop-density-20261106，固定base040e79124a27a64ab02caebb3a18b0e06be383cc，依赖PR176/PR174，拟Draft叠PR176。协调确认main初始化、新desktopdisplaypolicy.h、SmartTaxWorkspace::FilterCategories移除列数断点及专用测试；必要版本/构建注册随包统一。业务计算、鉴权、全局QSS、报告内容不在范围。0.4.3.1105完整包及六图保持冻结，新候选版本0.4.3.1106；本源码阶段尚未交付新包，0新图。

## 诊断与覆盖缺口

原18组几何/可达及六图使用显式QT_SCALE_FACTOR/DPR模拟，Windows截图logicalDPI为96；它们不证明真实Windows150%或固定100%密度通过。新探针构造实际MainWindow/SmartTaxWorkspace，记录列数、逻辑/物理卡片尺寸、字体、DPR、logicalDPI及原生DPI awareness，不操作登录或真实数据。

初次显式DPR1.5检查看到76逻辑像素映射114物理像素，只能证明缩放发生。该探针当时以“物理卡片必须76”为假设返回7，在用户明确固定100%之前不能倒写成已经证明产品错误。offscreen下QT_FONT_DPI=144未改变logicalDPI，亦不能排除真实Windows字体路径。

随后Windows平台、显式DPR2、请求1280×660时，原生工作区约束使窗口实际962宽、分类grid579宽；原代码选择两列，卡片278×76逻辑像素/556×152物理像素。独立启动重复3次均两列、exit7。相同路径100%时四列，1248宽窗口卡片201×76。分类图文是整张原卡片位图，原绘制将198×74图像拉伸到卡片全矩形，两列宽卡片使横向比例也改变。

可重放命令为固定旧探针，在其Qt/MinGW运行时PATH下设置QT_QPA_PLATFORM=windows、QT_SCALE_FACTOR=2、QT_SCREEN_SCALE_FACTORS=1，执行`desktop-display-probe.exe 1280 660 4 76`。旧探针及所有失败记录保留build/density-red和build/evidence/density-exact-red.json；源码与产物身份见[源码验证摘要](evidence/desktop-density-20261106/source-summary.json)。这是本机显式DPR2复现，不是用户电脑DPI的测量。

Qt5.9的[Windows屏幕源码](https://raw.githubusercontent.com/qt/qtbase/5.9/src/plugins/platforms/windows/qwindowsscreen.cpp)在pixelDensity中将logicalDpi/96取整数，144/96会取2；[缩放初始化源码](https://raw.githubusercontent.com/qt/qtbase/5.9/src/gui/kernel/qhighdpiscaling.cpp)亦接受显式环境因子。因此显式1.5模拟不足以覆盖自动取整路径。这为真实150%触发类似现象提供解释，但用户仅确认版本，未取得其完整DPI/工作区信息，不将该推断当作其设备确定根因。

## 实现语义

Windows在QApplication创建前一次调用DesktopDisplayPolicy::Initialize：关闭Qt自动高DPI坐标放大、启用96DPI字体基准、清除本进程继承的手动屏幕/旧DPR因子并固定全局因子1。Qt仍创建原生DPI-aware窗口，不把进程设置成DPI-unaware后交由系统拉伸；不修改Windows缩放、注册表或其他应用设置。非Windows保留既有高DPI行为。

用户选择固定密度后，程序文字与图标将保持100%时大小，即使系统选择150%或200%。Windows原生标题栏/文件选择器等系统界面仍由系统管理。窗口可用工作区限界、过大Qt弹窗及滚动策略继续工作；智能算税首页固定四列，小屏滚动画布，保持卡片图文的原有关系。

生产main、密度探针及综合显示探针共用同一个初始化函数，避免测试入口与产品入口使用不同缩放设置。新密度回归18例覆盖offscreen/Windows平台，继承因子1/1.5/2，1248×828、1280×660及800×540工作区；四列、DPR1、应用字体13px、所有卡片76逻辑=76物理像素均通过，Windows进程DPI awareness查询为2。它们验证共享策略与继承环境压力，不冒称改变系统真实DPI或跨机实测。

## 后续验证与回退

源码检查点checkpoint/20261106-desktop-density-source，Runtime pending此候选。完整生产账号构建exit0，PE与根启动器版本均0.4.3.1106；使用该生产对象重新链接的密度18例、综合显示18组（含登录、注册、客服、报告及工资/绝对定位弹窗滚动可达）通过。9项静态门禁、11项流程测试及文档门禁通过。固定源源码审查、最小绑定视觉计划、新Setup/ZIP前后固定校验及用户实际150%复测仍待闭环。构建初次外层PowerShell5日志重定向将qmake普通Project MESSAGE变成NativeCommandError，在编译前中止；失败日志保留，改用Python记录PowerShell7原始输出，不将该次wrapper失败称产品编译失败或成功。

源码回退040e791；完整运行回退保留的0.4.3.1105/source cb3cbaac1901463ffe39b80e63569bbde9465236/manifest e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5。尚无main合并、正式更新渠道或现役后台发布。下一步固定源码并完成候选验证，再由用户在原150%电脑确认100%大小及四列。
