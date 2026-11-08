# 最大化时卡片与资料封面尺寸（2026-11-06）

## 2026-11-08 用户核验通过（当前状态）

用户收到0.4.3.1107后在本会话回复“核验通过”。本次登记最大化时24卡维持原大小/四列、不拉长，以及合同列表封面随窗口等比放大这两项需求验收通过，见[用户原话与固定包身份](evidence/window-assets-20261106/user-acceptance.json)。下方“待用户验收/复测”的交付历史由此更新；不倒改其测试成绩或范围。

验收文档检查点checkpoint/20261108-window-assets-accepted，base/文档回退8e9f78c9ffec4f89673a1fd515e3f2ac13f74999。产品源f2f1714850ebefc38d116ca4663088e8a36e5c38、完整包/EXE/根入口/桌面ZIP/Setup哈希均不变，本轮未构建、运行程序或新增捕获；既有9图及失败记录保留。Setup实际安装/卸载仍0项未运行，实际混合DPI跨屏和Office/WPS等仍按原未验边界登记。用户确认不扩展为main合并、正式发布或其他独立模块/统一包验收授权。下一步交协调登记已验UI来源，后续整合范围独立核定。

## 需求与固定范围

[Issue123](https://github.com/jmgim6276-arch/caishui-suiyue/issues/123)。用户已验收0.4.3.1106固定100%密度，新增要求是最大化时智能算税24张卡片保持现状、合同下载资料图片随窗口放大。起点为4a6cb4c603862fdee7a377a5aff421419443aca2（已验收文档检查点），产品源a6749656d5935a85cc26c578090e84744f718417。独立候选0.4.3.1107，依赖PR180，目标分支codex/desktop-density-20261106；由协调方决定后续统一包整合。

本轮只改SmartTaxWorkspace卡片/网格、LibraryWorkspace可见m_contractGrid封面几何、专用测试、构建版本及本任务文档；共享DPI初始化、四列规则、业务算法、全局QSS、鉴权、资料打开/另存和隐藏预览不变。

## 行为与取舍

修复前，两次实际MainWindow原生最大化测量均出现智能算税卡片201×76变369×76、合同封面132×188不变。新卡片固定200×76，其中原画198×74加1像素边框；旧常规窗口多1像素来自布局余量分配。四列网格872px居中，新增空间留白，24项顺序与入口保持。退休卡原图207×86按比例居中绘制，其他原录屏裁片保持198×74，避免原图被横向拉伸。

合同页保留每页10项，常规及本机最大化为5列2行。封面按视口宽高等比增长，每次从原图重采样，保留标题区；纵向滚动按需出现。缩到800×540时仍可滚动访问全部10项。预留滚动条宽度，防止末列因滚动条出现而折成第三行。缩放窗口不重载列表，不重置页码或选中资料。缺图沿用占位封面；低分辨率原图放大可能变软，不虚称增加了清晰度。

## 本轮实测

- 完整account-client产品与根EXE编译exit0，PE版本均0.4.3.1107；哈希见[构建身份](evidence/window-assets-20261106/built-identity.json)。
- 生产对象链接的原生MainWindow fixture：继承因子1/1.5/2共3组通过，实际最大化/还原；24卡尺寸均200×76，内部原画框198×74。本机首张竖图142×203增至211×301；混合横图/方图/竖图、缺图、低分辨率图等比，正常/最大化/还原10项无裁切，页码和选择保留，小窗口全部可达。未生成UI截图。
- 通用工作区/密度矩阵18组通过，属于模拟工作区及继承Qt因子，不能替代真实Windows缩放或跨屏拖动。
- 资料功能回归16P/0F；私有runner强制SYY_SKIP_CAPTURE=1，独立目录新增PNG=0。九项静态检查及11项开发流程测试通过。详见[固定结果索引](evidence/window-assets-20261106/source-verification.json)。
- 实际Setup安装/卸载、真实混合DPI、Office/WPS、用户原机新需求验收未进行；已有D盘用户安装保持原样。

## 截图偏差与后续视觉门禁

首次运行旧library-test时漏设SYY_SKIP_CAPTURE=1，旧测试默认产生5张UI图；这属于未计划捕获。已停止新捕获，五图保留、未查看、不用于最终视觉验收，累计不得重置。路径/命令/环境/时间/来源哈希见[偏差记录](evidence/window-assets-20261106/library-capture-deviation.json)。

本轮私有scripts/run-library-regression.py已强制关闭捕获并检测意外PNG，16P/0新增图；不修改历史图和全局测试规则。后续拟对固定源码、完整包、helper、输入与环境锁定四帧（智能算税常规/最大化、合同常规/最大化），须按核准计划执行一次；已有5+新增4=累计9，源码检查点时四帧尚未批准/执行；后续完成状态以下节为准。tests/capture-window-assets.py在preflight模式不生成图，capture模式才按固定路径单次捕获，首个差异停止，不自动重拍。

## 完整包与固定四帧（限定验证通过）

产品源码f2f1714850ebefc38d116ca4663088e8a36e5c38 / checkpoint/20261106-window-assets-source，Draft PR184，叠PR180；源码CI42200538485 success。协调两轴无确定finding，且独立原生继承2一组P/0图；原功能helper17e14ee135a28f5de134b14f95e122b4bcc72d8997fb570e9d622c1fff8e0dd7保留。最终视觉helper02为0f4f8c0ef2cbc40ac4d45520fbe5f18c30c6fb610a6f9e08cc6c272071b90abf，仅修正JSON范围描述并显式include cstdlib，产品对象未变。

独立完整包Caishui_20261106_window_assets_01，5570项，manifest 446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9。资源、library、workers、PPT继承已验1106的固定manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa；Qt5.9/MinGW5.3 i686 Release-O2 business_engine account_client/既有生产HTTPS。完整包运行前、根EXE health0后、采图后均5570项通过；协调另有独立前后5570通过。不是只有EXE的替换交付。

协调核准计划aa66d4e13bd5af9ec2c629f99932ace58736c768dd0799fbcd396355a713cffd，12固定文件+241输入hash全部锁定；使用新包真实library，常规1248×828/max1920×1009，继承1.5/生效DPR1。无图preflight4/4通过后，各态仅一次生成4/4，无重拍；累计误采5+核准4=9。实施方逐张original查看新四图：24卡正常/max固定尺寸和比例、四列居中留白；真实资料首张125×203→186×301，10项和名称/底部操作完整，页码2/151和选择保持。旧误采5仍未查看、不用于验收。fresh视觉逐张original复核为ship，限四帧、无material finding；fresh documenter判定普通局部扩展，保留全局PRODUCT/DESIGN/QSS。采前pending表述已在本节归档回填，旧误采图不转作证据。凭证：[视觉终审](evidence/window-assets-20261106/window-assets-visual-review-01.md)、[文档复核](evidence/window-assets-20261106/window-assets-documentation-01.md)。

桌面C:/Users/22865/Desktop/财税专家测试版_0.4.3.1107_窗口显示优化，提供完整ZIP、Setup、说明、SHA和版本记录。ZIP325066803字节，SHA6b887344b8babe71984bb00f049ab03e2341dbc4ff495b1b1f397c538693b0ea，5571条目CRC及全文件SHA通过。Setup255288741字节，SHAf18977a32a2df8063ccc449fa268e5e1bdacee49817a71f1502ae57d2b5d1c7f，构建exit0、全负载复核通过、复制同hash；安装器NotSigned。本轮实际安装/卸载BLOCKED / NOT RUN（0项）：只读确认已有D:/Drivers/应用下载/0.4.3.1105登记，新1107键不存在；未执行Setup或卸载器、未变更旧安装/快捷方式/注册表。推荐本轮先解压运行包，双击根“财税专家.exe”，不运行脚本。适用64位Windows10/11是交付目标，当前编译为兼容i686客户端，不代表已覆盖所有系统实机。

固定凭证见[交付索引](evidence/window-assets-20261106/final-delivery.json)。文件校验/fixture视觉不能替代用户新需求验收、真实登录/业务全链、实际混合DPI拖动或Office/WPS实测。正式更新频道未发布。

## 续做与回退

交付文档检查点checkpoint/20261106-window-assets-delivery，base源码f2f1714850ebefc38d116ca4663088e8a36e5c38，产品/Runtime verified仍为该f2f（仅限完整包完整性/根EXE健康/本轮fixture范围）；文档不重建产品。下一步核对远端PR/tag/最终head CI并请用户复测新需求；只作为独立1107候选，不自动合main、发布更新频道或混入其他模块。

源码回退4a6cb4c603862fdee7a377a5aff421419443aca2，完整运行回退仍保留1106包及桌面ZIP/Setup，5570项manifest ba8c9a5fadb677cef0908c4f8b85f1064766de4ae33d68839bf8537f9b20beaa。所有旧包、旧D盘安装和失败证据保留。
