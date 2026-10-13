# 后端部署与运维准备

关联 Issue #10。此文是部署操作说明，不代表已有服务器完成上线。真实服务器的云平台、系统、规格、域名、部署连接方式和网络拓扑待盘点。[3 万客户/12 万设备首轮本机预检](../docs/backend-capacity-20260914.md)已执行，未达满设备目标，真实环境仍需容量验收。

`scripts/package-backend-deployment.py` 可从当前工作区生成带逐文件哈希的源码部署候选 ZIP，输出到 `build/backend-deployment/<批次>/`。它只包含后端源码、模板、锁定依赖和说明，排除数据库、凭证、日志、测试、虚拟环境及本机启动/管理员初始化程序；不是已部署服务，也不是客户桌面安装包。

## 生产配置

使用独立服务账号及受保护的密钥目录。移除 `BACKEND_LOCAL`，按 `requirements.lock` 的版本与哈希安装依赖。不要把本机 SQLite、初始管理员凭证或开发密钥复制到生产。

| 配置 | 说明 |
| --- | --- |
| `BACKEND_SECRET_KEY_FILE` | 单独生成的至少 50 字符随机 Django 密钥文件；多实例一致，不能复用更新签名私钥 |
| `BACKEND_ALLOWED_HOSTS` | 逗号分隔的实际后台/API 域名，禁止 `*` |
| `BACKEND_DB_NAME` / `BACKEND_DB_USER` | 专用 PostgreSQL 数据库与数据库用户 |
| `BACKEND_DB_PASSWORD_FILE` | 受保护数据库密码文件，不通过命令行传递明文 |
| `BACKEND_DB_HOST` / `BACKEND_DB_PORT` | 数据库地址与端口，默认回环/5432 |
| `BACKEND_DB_SSLMODE` | 默认 `verify-full`；跨主机部署设置可信 CA 并验证主机名，不随意降级 |
| `BACKEND_STATE_DIR` | 可写运行目录，`collectstatic` 输出到其 `static/`；权限由服务账号管理 |
| `BACKEND_TRUST_PROXY=1` | 仅在受控代理覆盖转发头、应用端口不可外网访问时设置 |
| `BACKEND_HTTP_PORT` / `BACKEND_HTTP_THREADS` | 默认 8788 / 8；端口 1024—65535，线程 1—32。可为同机独立进程分配不同回环端口；不改变监听地址，不证明跨主机容灾 |

在 `backend/` 中执行：

```text
python manage.py migrate --noinput
python manage.py setup_roles
python manage.py createsuperuser
python manage.py addstatictoken <admin-username>
python manage.py collectstatic --noinput
python manage.py check --deploy
python manage.py deployment_probe
python run_server.py
```

`createsuperuser` 交互输入密码。`addstatictoken` 会在当前受控终端显示一次恢复验证码，用完后在后台登记 TOTP 设备；不得把它写入日志/工单。生产后台默认强制 MFA，没有跳过开关。准备并妥善保管恢复码，按权限为员工创建单独账号；运营客服、发布管理员、审计只读分组分别分配。本机 `local-admin` 不用于线上。

`run_server.py` 拒绝本机模式，只监听回环地址，默认 `127.0.0.1:8788`，由同机 HTTPS 代理转发。代理设置请求体上限 16 KiB、连接/读取超时，覆盖 `X-Forwarded-For` 和 `X-Forwarded-Proto`，转发真实 Host。Waitress 只信任回环代理，并清除不受信任的转发头。禁止通过来源不明的 `X-Forwarded-For` 绕过限速。更复杂的负载均衡/容器拓扑需单独核验可信代理链。

`deployment_probe` 只读检查生产模式、DEBUG、MFA、HTTPS 策略、PostgreSQL、迁移状态和应用数据库角色非超级用户；不输出秘密值，也不执行迁移。它不能替代实际域名 TLS、备份或容量验证。

正式进程应由目标系统的服务管理器守护，禁止暴露 Django `runserver`。静态文件由代理直接从 `STATIC_ROOT` 服务；API/后台禁止公共缓存。请求日志只保留必要路径、状态、耗时和请求标识，删除查询串、Authorization、Cookie、请求/响应正文，禁止捕获客户密码、激活凭证及令牌。监控 `health` 是存活检查；另由运维设置数据库、存储空间与证书到期监控。

HSTS 仅作用于已部署的主机，暂不启用 `includeSubDomains`/preload；需要在实际域名范围盘点完成后决定。`check --deploy` 可能对此给出建议警告，应保留说明，不以静态检查代替 HTTPS、MFA和网络验证。

数据库按客户父记录串行化设备分配、换机、停用和刷新关键事务；收款和操作标识具有数据库唯一约束。当前共享限速也使用 PostgreSQL 事务，避免多实例各自计数。它仍需与真实密码哈希成本一起压测，再决定缓存/连接池改造；不能凭采用 PostgreSQL 就宣称满足三万客户。

## 备份与恢复

至少每日对账号、授权、收款与审计数据库做加密备份，并与主数据库故障域分离。PostgreSQL 使用 `pg_dump --format=custom` 输出到受保护路径；认证通过权限受限的 `PGPASSFILE` 或服务端密钥配置，禁止把密码拼到命令行。MFA 密钥保存在数据库内，备份同样属于敏感数据。

恢复演练必须恢复到**新建的隔离数据库**，使用 `pg_restore --exit-on-error --no-owner`，核对迁移版本、客户/授权/收款/审计数量，以及合成账号的登录授权；不要把本说明的命令直接作用于现役数据库。完成恢复时决定是否撤销原有会话，避免事故前泄露的凭证继续有效。

运行 `python manage.py clearsessions` 清除过期后台会话；每日运行 `python manage.py prune_ephemeral` 清除过期限速桶、过期激活凭证、会话家族及超过 90 天的安全事件。收款、客户和人工授权审计不由该命令删除。刷新旧令牌摘要保留到其会话家族过期，避免失去重放检测。正式保留期限由负责人确认后再改。

## 尚未关闭的验收

- 真实服务器、域名、TLS、代理链、MFA 首次配置与恢复演练。
- [Qt 登录/激活、五模块鉴权、DPAPI、设备管理与退出/到期/断网](../docs/desktop-account-phase-c-20260914.md)已通过本机集成检查；待正式 HTTPS 地址构建、离线政策确定及线上验收。
- 运营批量开户/续期预览、仪表盘、按实际员工职责复核权限；本期先做逐个客户操作。
- 正式发布管理、HTTPS/CDN、更新资格接口、启动器自身更新与签名流程。
- 实际服务器数据库恢复、单实例故障及跨故障域恢复；本机恢复仅证明操作链可行。
- 30,000 账号/120,000 设备本机短测已执行并明确未达目标；待真实服务器定位瓶颈、带真实哈希成本复测登录突发与 30 分钟持续负载。
- 已有客户端升级兼容和干净 Windows 安装/登录/分析/导出；现有报表回归门槛不降低。
