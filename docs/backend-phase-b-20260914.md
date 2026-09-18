# 用户管理后端 B 阶段记录

日期：2026-09-14。关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。用户在确认本机更新成功后授权开始后端实施。本页保留后台第一版与 CSRF 修复的证据；后续独立桌面账号版已完成本机接入，见 [C 阶段](desktop-account-phase-c-20260914.md)。真实服务器部署、批量运营和三万客户容量验收尚未完成；[容量首轮预检](backend-capacity-20260914.md)未达目标，不关闭整个 B 阶段或原产品发布门槛。

## 当前入口

- 源码：独立 [backend/](../backend/README.md)，与 Qt 桌面代码、PPT Python 环境分开。
- 本机启动：双击 `backend/start-local.cmd`，或执行 `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/start-backend-local.ps1`。
- 本机页面：<http://127.0.0.1:8787/admin/>。
- 本机初始管理员：账号及随机密码位于 `build/backend-local/local-admin.private.json`，目录已限制为当前 Windows 用户访问；不在源码、工具输出或本记录写入密码。
- 停止：`scripts/stop-backend-local.ps1`，核对进程身份后停止，保留账号、数据库和凭证。
- [逐步使用说明](../backend/README.md)、[客户端 API 契约](../backend/api-contract.md)、[生产部署与备份说明](../backend/deployment.md)。

当前后台使用本机 SQLite 供逐个客户操作验证，实际四设备并发另在 PostgreSQL 17.11 运行测试。开发模式只监听并接受回环请求。用户安装的一次安装/自动更新验证版仍按 [A 阶段记录](auto-update-phase-a-20260914.md)运行；已接入登录的独立版本入口见 [C 阶段](desktop-account-phase-c-20260914.md)，没有替换原安装。

## 本轮实现

1. 购买方与一机构一客户账号，内部人员使用独立后台账号。客户列表支持搜索、状态/日期筛选、每页 50 条。
2. 人工开户、开通/续期、模块选择、明确起止时间、唯一收款单号和金额；变更先预览再确认。确认数据签名、绑定操作者/对象/动作，10 分钟有效；旧授权版本的预览被拒绝。
3. 操作 ID 去重及收款单号唯一约束，重复提交不重复增加期限。收款与授权事务一致，纯权限调整不强制虚构收款。
4. 24 小时一次性激活凭证，客户设置密码；密码采用 Argon2。重置立即撤销旧密码、激活凭证及在线会话，激活原值只在生成页显示一次。
5. 客户登录、15 分钟访问令牌、最长 30 天会话、刷新令牌轮换与重放撤销；数据库只保存令牌摘要。
6. 客户父记录行锁下原子分配最多 4 台设备，安装 UUID 与随机设备密钥绑定。退出/换机撤销设备会话并释放名额，失联不会自动释放。
7. 授权到期、尚未生效、账号停用及重新启用均有明确行为；重新启用不复活旧会话。已有登录会话可读取到期状态，客户已有文件保留在本机。
8. 运营客服、审计只读、发布管理员角色隔离。普通后台表单不能直接修改/删除授权、收款与操作审计；发布管理员本期没有账号变更权限。生产配置强制 django-otp MFA，本机验证管理员仅接受回环访问。
9. 账号 API 只接受最多 16 KiB 的白名单 JSON，无财务文件/报告上传或同步接口；错误不回显输入，账号响应 `no-store`。共享数据库限速，记录必要安全事件，提供过期临时记录清理命令。

收费仍由你们线下收取，权限期限由后台明确填写，不假定年费或永久授权。离线许可证本轮不签发，7 天离线仍是未确认的建议。后台只接收开户/授权/设备数据，不替客户分析财务文件。

## 实测证据

| 验证 | 结果与边界 |
| --- | --- |
| Python/Django 静态检查 | Ruff 的导入、未使用变量和语法相关规则通过；`manage.py check` 通过；`makemigrations --check --dry-run` 无待生成迁移 |
| 本机 SQLite 功能测试 | 28 个账户/后台功能测试通过；明确跳过 3 个 PostgreSQL 并发用例及 1 个生产配置用例，不以跳过视为成功 |
| PostgreSQL 17.11 | 31 个账号/后台测试全部通过、无跳过，包含 5 台同时登录、同一收款并发重复提交、刷新凭证并发重放 |
| 生产配置 MFA | 独立用例通过：HTTP 重定向策略、无 MFA 的后台会话被拒绝、正确 TOTP 登录成功、相同验证码重放被拒绝。属于框架集成测试，不是公网 TLS 实测 |
| 生产部署静态检查 | 无 ERROR；保留 W005（HSTS 子域）与 W021（preload）两项建议，实际域名未盘点，未擅自对所有子域启用 HSTS/preload |
| PostgreSQL 备份恢复 | 在新建隔离库中完成迁移→合成账号/授权/收款/设备→`pg_dump`→`pg_restore`；17 张账号/auth/迁移表的行内容摘要完全一致，恢复后授权状态有效 |
| 本机实际 HTTP | Waitress 已启动；健康接口、HTTP 客户端表单登录、客户列表、后台 CSS 均返回成功；停止→重启通过，现有管理员和数据库保留。这项初始检查没有模拟浏览器的 Origin 行为，后续 CSRF 修复见下节 |

PostgreSQL 验证命令为 [tests/verify-backend-postgres.py](../tests/verify-backend-postgres.py)。本次成功证据目录：`build/backend-verification/c99ffb64049e/`，包含 `receipt.json`、测试、生产检查、备份和恢复日志。数据一致性 SHA256：`021203b65eb8c287339442aa550b82a6975f99845d211aa3d1811eb23a72e0bf`。使用全新虚拟客户，不使用真实客户报表、联系人或收费记录。

验证工具使用 EDB 官方 PostgreSQL 17.11 Windows 二进制，来自 [官方二进制下载页](https://www.enterprisedb.com/download-postgresql-binaries)。本地下载压缩包 SHA256：`4b8db0930c38f6ef845db919551dedda3b6b845aeb0927b3d79a6e8e9e4537cf`。工具、合成备份、测试数据库文件和密钥全部位于 Git 忽略的 `build/` 内，不进入客户安装包。测试生成的隔离数据库已移除，专用 PostgreSQL 进程已停止；本机后台保持运行供用户验证。

本轮未运行原财务解析/报告或安装升级回归，因为没有修改这些业务代码、运行时或现役安装目录。现役 0.2.1.914 EXE 的 SHA256 再次核对仍为 `6dc347d9f8429fa90f00ebf4eadd464b5cca56d0195810756887266eed404d75`。已有源码的未提交/未推送状态继续保留；没有发布 GitHub 评论、创建远端任务、提交、推送或部署。

## 浏览器登录 CSRF 403 修复

关联 Issue #10。用户实际浏览器登录出现“禁止访问 (403)，CSRF 验证失败”。日志明确为 `Origin checking failed - null does not match any trusted origins`，发生在密码校验之前。

根因是本阶段初版错误设置了 `SECURE_REFERRER_POLICY = "no-referrer"`。真实 HTML 表单 POST 因此带上 `Origin: null`，被正常工作的 Django CSRF 防护拒绝。此前 urllib HTTP 检查没有发送浏览器会生成的 Origin，原集成测试也没有真实浏览器，因此遗漏了此问题。该行为与 [MDN 对 Referrer-Policy 与 Origin 的说明](https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Referrer-Policy)一致；[Django 官方建议](https://docs.djangoproject.com/en/5.2/ref/middleware/#referrer-policy)也明确指出完全禁用来源信息会干扰 CSRF。

修复仅将策略改为 `same-origin`：同站点表单保留来源，外站不接收后台页面的 Referer。CSRF 中间件、令牌校验和 DEBUG=False 均保留；没有把 `null` 加入可信来源、关闭验证或清除账号数据。

新增 [真实浏览器回归脚本](../tests/verify-backend-browser.py)，使用隔离的 Microsoft Edge 152.0.4191.66 配置。旧进程运行原设置时，脚本实际失败：登录 POST 403、Origin=null；重启加载修复后，同一个流程通过：Origin 为 `http://127.0.0.1:8787`，登录 POST 302，开户预览 POST 200，退出 POST 200。开户仅预览，没有确认创建客户。脱敏证据保存在 `build/backend-verification/csrf-fix/browser-before.json` 与 `browser-after.json`；不保存密码、Cookie、表单正文、截图或网络请求包。

另新增三个开启真实 CSRF 检查的测试，验证正确来源及令牌允许登录，空/外站来源仍被拒绝，缺失/错误令牌仍被拒绝。浏览器测试工具单独锁定在 `tests/requirements-backend-browser.lock`，不改变后端部署或客户安装包运行依赖。此处验证本机 HTTP；真实服务器 TLS 仍属于后续部署验收。

用户需要重新打开登录页取得修复后的页面策略，不重发修复前已打开的表单。初始账号、密码和数据库继续保留。

## 本机重复启动与停止修复

C 阶段交付复查时发现，Windows venv 的 `python.exe` 会将监听交给基础解释器子进程。旧脚本只比较记录的父 PID 与端口 PID，后台健康时再次启动也报“端口被其他进程占用”；只停止父进程也不足以证明端口释放。`scripts/backend-local-process.ps1` 现在先核对父进程路径、启动时间及脚本，再识别来自该 venv 基础解释器的直接子进程。启动复用已验证的服务，停止按子进程、父进程顺序执行并确认端口释放，不接受仅凭健康接口认领进程。

复现命令为 `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/start-backend-local.ps1 -NoBrowser`，修复前在实际运行后台返回端口占用错误。`tests/verify-backend-local-launcher.py` 对同一个本机后台验证重复启动、停止监听、重新启动、客户/账号/授权数量及凭证保持不变；它会短暂重启本机服务，并最终保持后台运行。证据位置为 `build/knowledge-closeout-backend-20260914/local-launcher-regression.json`。

## 继续实施

- C 阶段：桌面联网登录与激活、模块统一鉴权、设备管理、Windows DPAPI、到期/断网入口已实现；待离线政策、生产地址构建与客户分发。原报表与本地资料流程保持独立。
- B 部署与运营补齐：服务器/域名盘点、TLS、服务守护、员工 MFA 配置、真实数据库备份恢复、仪表盘与批量预览。
- D/E：正式更新发布后台、签名/CDN、启动器自更新；30,000 账号/120,000 设备本机预检未达目标，待服务器压测及故障演练。

本轮已询问服务器云服务商、系统、CPU/内存、带宽与域名；不需要用户发送密码或私钥。未获得这些配置前，本机第一版可先验证，不能声称服务器容量或正式交付已验收。
