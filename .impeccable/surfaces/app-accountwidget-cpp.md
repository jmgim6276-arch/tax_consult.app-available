---
version: 1
slug: "app-accountwidget-cpp"
primary_target: "app/accountwidget.cpp"
related_targets: ["app/accountwidget.h", "app/mainwindow.cpp", "app/styles.qss"]
---

# “我的”手机号账号入口

关联 Issue #10。Operate；这是现有 Windows Qt 主窗口的功能扩展，继承已确认的白灰蓝操作面，不改变产品视觉世界。原生窗口最小尺寸 1120×720，默认 1360×860；无栅格资产，无独立设计稿。

## Direction contract

THESIS: 在原模块导航旁提供“我的”入口，让已由后台开通且当前授权有效的手机号自行注册、设置密码并登录，继续管理四台设备。

OWN-WORLD: 现有白色工作面、浅灰侧栏、深色中文与蓝色主按钮；原生编辑框、页签与列表。

STORY: 管理员先开户并开通权限；客户用手机号注册、自设密码，再登录查看模块与期限，按需释放设备。忘记密码通过独立重置页使用管理员凭证。

FIRST VIEWPORT: 侧栏保留五个模块，底部“我的”与页面标题一致；内容依次为标题、说明、状态、最大宽度 660px 的带标签表单与本地文件入口。登录／注册／重置密码分为三个原生页签，当前表单仅一个蓝色主动作；登录后同一位置显示手机号、已开通模块和设备列表。

FORM: 现役主界面的窄功能扩展；沿用已确认 code-first，未进行新视觉世界选择。

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance

## Implemented state · 2026-09-18

- “我的”沿用白灰蓝、660px 左对齐内容、248px 固定侧栏与既有间距；选中当前账号页时清除业务模块选中，进入获准模块取消“我的”选中。
- “登录”只填手机号和密码；本机名称不再输入，默认“我的电脑”。“注册”填手机号、设置密码和确认密码；“重置密码”另含管理员提供的重置凭证。手机号格式为 11 位中国大陆号码，字段保留可见标签、原生输入、隐藏密码、可访问名称与焦点。
- 首次注册仅允许后台已开户、当前授权有效且尚未设密码的手机号；自设至少 12 位密码，无需激活凭证。注册成功回到预填手机号的登录页并聚焦密码。没有短信验证码；后台预开通不等于号码归属验证。
- 已有账号不能通过重注册改密码。重置凭证须与手机号匹配；空凭证错误独立提示“请输入管理员提供的重置凭证。”，已由无截图功能回归验证。密码不一致时聚焦确认项，请求期间禁用表单，提交时清空密码与凭证字段。
- 会话显示手机号、已开通模块、有效期和最多 4 台设备；设备释放确认、退出需重开、本地文件入口及文件不上传边界沿用原实现。未新增视觉主题、动效、图标或栅格素材。
- 当前规则见[手机号注册记录](../../docs/phone-account-20260918.md)；设计样式与预览同步至 [DESIGN.md](../../DESIGN.md) 和 [design.json](../design.json)。

## Current verification · 2026-09-18

- 当前已有证据：`build/desktop-account-verification/17bdec5c1533/`，包含登录、注册、重置密码、会话各 1120×720 与 1360×860，共 8 张有效 Qt 截图；`test.log` 为 42 PASS。这是已提供的运行结果，本次 documenter 未重跑测试或截图。
- 该目录 `finish-review.md` 的判定仍为 `fix`，不构成界面验收通过。手机号占位文字对白底实测 3.059:1，低于 4.5:1，尚待修改与实际 Qt 视觉复核。空重置凭证提示已修正，`build/desktop-account-verification/efb86c148770/` 的无截图功能回归为 43 PASS，未增加视觉轮次；设计文档陈旧项已同步。
- 两轮自动视觉检查已经使用；追加轮次已请求但尚未获准。本次不新增捕图、detector 或 UI 修改，不能以文档同步替代复核。
- 平台仍为原生 Windows Qt；Impeccable 的 web/iOS/Android 枚举与默认 web detector 不适用，HTML 预览不构成 Qt 证据。正式部署、容量与客户系统验收仍未由本轮证明。

## Historical implementation · 2026-09-14

以下为原“账号与设备”激活流程的历史记录；当前流程以上述 2026-09-18 手机号版为准。

- 原生 Windows Qt Widgets，关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。账号版启动进入账号页；五个模块保持可见，账号入口选中时清除业务模块选中，进入获准模块取消账号选中，未授权或失效返回账号入口。
- 页面外边距左右 48px、上 36px、下 32px；标题、说明、状态之后为最大宽 660px 的左对齐内容。账号登录与首次激活／重置密码采用原生页签及带标签表单，当前页签仅一个蓝色主动作；请求期间禁用相关动作。
- 登录后状态显示后台返回的有效期（本地时间），摘要显示登录账号与已开通模块；设备列表高 120–200px、行高提示 36px，标注本机，最多 4 台。
- 释放其他设备先确认，默认“否”，明确需要重新登录且本地文件不受影响；确认目标在模态打开前固定，列表刷新不会改变目标。释放本机复用退出确认，提示先保存及重新登录／切换账号需关闭后重开。
- 重新连接与本地文件入口为次级动作。退出后表单与重连禁用，仍可打开本地文件；底部明确财务资料不随账号上传或同步。
- 继承既有白灰蓝、字号与轻圆角，无新增动效、图标或栅格素材。设计规则与预览同步至 [DESIGN.md](../../DESIGN.md) 和 [design.json](../design.json)。

## Historical verification · 2026-09-14

- 已有证据目录：`build/desktop-account-verification/665fcdc73319/`。同一最终构建的 `login-1120x720.png`、`login-1360x860.png`、`session-1120x720.png`、`session-1360x860.png` 已由父代理与 finish reviewer 直接查看。
- 第 2/2 轮修正复核记录为该目录的 `finish-review.md`；32 项运行检查见 `test.log`，覆盖范围见 [C 阶段记录](../../docs/desktop-account-phase-c-20260914.md)。本次 documenter 只核对源码并同步文档，未重新运行测试或截图，也未增加视觉轮次。
- Impeccable 的平台枚举没有 Windows Qt，不改写为 web、iOS 或 Android；默认 web detector 与 HTML 预览不构成 Qt 验证。实际原生页签、控件尺寸和确认行为以 Qt 源码及上述运行证据为准。
- 当前是本机联网验证版；正式服务器部署、容量、离线政策和客户系统验收仍按 C 阶段记录处理，本界面复核不替代这些验收。
