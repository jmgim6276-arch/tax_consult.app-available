# 用户管理后端（B 阶段）

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。目标：你们线下收费后在浏览器后台开户、开通/续期、启停及换机，客户通过独立账号接口取得权限。财务报表、发票、报告和分析计算继续留在客户端。

这是可在本机操作和测试的第一阶段后端。独立 0.3.1.918 Windows 联网验证版已支持后台预开通手机号、客户自设密码注册和登录，见[手机号账号说明](../docs/phone-account-20260918.md)；原 0.2.1.914 安装版保持原状态。线上服务器、域名、正式更新源及批量运营仍待完成。[三万客户首轮预检](../docs/backend-capacity-20260914.md)已执行，未达满设备目标。当前没有签发离线许可证，“允许离线 7 天”仍未确定。

## 在当前验证电脑打开

双击 `backend/start-local.cmd`，自动启动并打开 <http://127.0.0.1:8787/admin/>。它调用仓库的 `scripts/start-backend-local.ps1`；PowerShell 执行策略仅对这一次启动进程设置，不改变系统策略。

本机管理员的随机初始凭证保存在仓库 `build/backend-local/local-admin.private.json`，启动脚本为该目录设置当前 Windows 用户的访问权限。凭证不写入源码或启动日志。重复启动保留账号和数据库，不重置密码。初始账号仅用于本机验证，可在后台修改密码。

1. 登录后在首页点击“用手机号开户”（也可进入“客户 → 客户开户”），只填写客户的 11 位中国大陆手机号，预览后确认。不填写客户密码、购买方名称或其他联系信息。
2. 点击该客户的“开通 / 续期”，填写明确的起止时间和模块。如果记录收款，同时填写唯一内部收款单号与金额；纯授权调整可同时留空。核对变更前后信息，再确认。
3. 客户进入桌面软件“我的 → 注册”，输入同一手机号并自行设置至少 12 位密码，注册成功后转到“登录”。仅开户、未开通期限或模块的手机号不能注册；首次注册不需要激活凭证。
4. “启停”控制后续联网资格；“换机”释放指定设备并撤销其会话。现有财务文件不受这些操作影响。
5. 在“人工收款”和“操作审计”查看收款、操作者、原因及授权变更前后值。普通页面不能编辑或删除这些记录。

忘记密码时，先核实客户身份，再通过“重置密码”取得一次性重置凭证。它 24 小时有效，关闭页面后不能再查看；由你们通过约定方式交付客户，在“我的 → 重置密码”输入手机号、凭证和新密码。重置会撤销旧密码及在线会话，再注册不能绕过凭证。当前手机号注册没有短信验证，不表示已验证号码归属；开通时应核对购买人号码并由本人及时完成首次注册。

后台“管理员账号”仅用于你们内部员工登录，因此仍需设置管理员密码；客户不要从这里添加。客户列表只显示“等待客户设置密码”或“客户已设置密码”，不显示客户密码。开户、授权与管理员登录安全的区别见[手机号开户说明](../docs/backend-phone-opening-20260918.md)。

“动态验证码（验证器）”原名 TOTP devices，用于管理员密码之外的动态验证码；“备用恢复码”原名 Static devices，在验证器不可用时用于恢复登录，每个码只能使用一次。这里的“设备”指管理员的验证方式，不是客户软件的四台电脑名额。生产后台仍强制多因素认证；两类设置仅超级管理员可管理，且只能关联内部管理员账号。

2026-09-14 的浏览器登录 403 已修复：后台来源策略改为 `same-origin`，保留正常表单的来源校验。若页面是在修复前打开的，请重新进入登录页再填写，不要重发旧表单；无需开启 DEBUG。修复及浏览器验证见 [B 阶段记录](../docs/backend-phase-b-20260914.md#浏览器登录-csrf-403-修复)。

停止本机服务用 `scripts/stop-backend-local.ps1`；它校验进程路径、启动时间和脚本，保留数据库与账号。不要把该本机后台或其凭证文件发给客户。

## 新开发环境

后端使用独立 Python 3.11+ 环境，不能复用客户安装包里的 PPT Python。当前锁定 Django 5.2.17、DRF 3.16.1 及全部传递依赖与文件哈希。

从仓库根目录执行：

```powershell
uv venv --python 3.11 build/backend-venv
uv pip sync --python build/backend-venv/Scripts/python.exe --require-hashes backend/requirements.lock
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/start-backend-local.ps1
```

本机模式只绑定 `127.0.0.1:8787`，同时拒绝非回环来源，使用 SQLite 的 `IMMEDIATE` 写事务。它不代表生产容量或 PostgreSQL 并发验收。`build/` 中的虚拟环境、凭证、数据库、备份及日志均被 Git 排除。

## 代码职责

| 文件 | 职责 |
| --- | --- |
| `accounts/models.py`、`migrations/` | 购买方与客户账号、期限/模块、设备、会话、人工收款、操作与安全记录 |
| `accounts/services.py` | 事务、四设备额度、幂等开通、凭证轮换与撤销；不调用财务解析器 |
| `accounts/api.py`、`authentication.py` | 版本化 JSON 契约、白名单输入、客户端认证 |
| `accounts/admin.py`、`forms.py`、`templates/` | 内部运营页面、签名确认、权限隔离、分页与搜索 |
| `accounts/middleware.py` | 请求体限制、共享数据库限速、禁止缓存账号响应 |
| `config/settings.py` | 默认要求生产密钥与 PostgreSQL；显式本机模式是唯一例外 |

购买方是一家购买软件的机构，一期对应一个客户账号；不建立“被分析企业”云端档案。内部运营是平台级角色，客户永远不能进入后台。发布管理员暂不授予账户或授权操作权限，发布功能在 D 阶段实现。

## 接口约定

参见 [API 契约](api-contract.md)。接口没有文件上传或报告同步入口；只接受 JSON，未知字段会被拒绝。密码、激活凭证、访问与刷新令牌不得放入 URL、日志或截图。桌面联网验证版已使用 Windows DPAPI 保存安装身份与刷新凭证；密码不落盘。

访问令牌有效 15 分钟，会话最长 30 天；刷新同时轮换访问和刷新令牌，重用旧刷新令牌会撤销整个会话。服务端只保存令牌摘要。客户重置、停用和设备释放均撤销相关会话；重新启用不复活旧会话。授权按 `starts_at <= server_time < expires_at` 判断。

设备名额按尚未释放的设备记录计算，不因心跳停止而自动释放。同一安装标识必须持有原设备密钥；重装或密钥丢失需新设备申请或客服换机。这是账号额度控制，尚不构成客户端离线授权或完整防破解方案。

## 验证与部署

```powershell
$env:BACKEND_LOCAL='1'
build/backend-venv/Scripts/python.exe backend/manage.py check
build/backend-venv/Scripts/python.exe backend/manage.py makemigrations --check --dry-run
build/backend-venv/Scripts/python.exe backend/manage.py test accounts
```

真实 PostgreSQL 并发测试需要设置 `BACKEND_DB_*`；SQLite 下明确跳过四个 PostgreSQL 并发用例。用例覆盖手机号注册及重复提交、开通重复请求、收款去重、陈旧预览、四台/第五台、跨客户设备访问、期限边界、停用、重置、刷新重放、CSRF、角色、请求字段与体积限制。

浏览器回归另使用独立 Edge 配置，检查真实表单提交的 Origin、登录、开户预览和退出。测试只预览，不确认开户，不保存截图、HAR 或凭证正文。测试工具不进入后端运行依赖或客户安装包：

```powershell
uv pip install --python build/backend-venv/Scripts/python.exe --require-hashes -r tests/requirements-backend-browser.lock
build/backend-venv/Scripts/python.exe tests/verify-backend-browser.py --credentials-file build/backend-local/local-admin.private.json --receipt build/backend-verification/browser-check.json
```

以上命令从仓库根目录运行，需本机已安装 Edge，且保护文件中的管理员凭证仍有效；如果密码已自行修改，通过受保护文件提供有效测试凭证，不把密码写到命令行。

`tests/verify-backend-customer-entry.py` 在独立数据库中使用合成管理员和手机号，验证只填手机号开户、授权前拒绝注册、授权后客户自设密码，以及桌面/窄屏下的后台入口；支持 `--no-captures` 仅执行功能回归。它不创建真实客户，也不使用本机后台的凭证。

部署配置、备份与剩余验收见 [部署说明](deployment.md)；本轮实测结果以 [阶段记录](../docs/backend-phase-b-20260914.md) 为准。

依赖选型依据：[Django 维护版本](https://www.djangoproject.com/download/)、[DRF 3.16 对 Django 5.2 的支持](https://www.django-rest-framework.org/community/3.16-announcement/)、[Django 行锁](https://docs.djangoproject.com/en/5.2/ref/models/querysets/#select-for-update)、[django-otp 后台认证](https://django-otp-official.readthedocs.io/en/stable/auth.html#the-admin-site)。使用数据库事务限速，避免把 DRF 默认非原子限流误当成并发保证；参见 [DRF 限流边界](https://www.django-rest-framework.org/api-guide/throttling/)。
