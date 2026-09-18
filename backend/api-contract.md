# 客户端账号接口 v1

关联 Issue #10，服务端代码入口 `accounts/api.py`。本机根地址 `http://127.0.0.1:8787`；生产必须 HTTPS。所有 POST 使用 `Content-Type: application/json`，最多 16 KiB；禁止附带报表、企业分析数据或自由文本诊断。错误只返回预定义 `code`，不回显提交的值。

| 方法与路径 | 输入 / 行为 |
| --- | --- |
| `POST /api/v1/auth/register/` | `phone`、`password`；仅后台已开户且当前授权有效的手机号可首次设置密码；返回 201 `registered`，不创建客户、授权、设备或会话 |
| `POST /api/v1/auth/activate/` | `activation_token`、`password`、可选 `phone`；一次性重置密码，不自动分配设备。新版桌面必须填写手机号；服务端校验凭证归属，省略手机号仅兼容旧版激活请求 |
| `POST /api/v1/auth/login/` | `username`（新版值为手机号）、`password`、`installation_id`、`device_secret`、`device_name`、`client_version`；检验授权并原子申请最多四台额度 |
| `POST /api/v1/auth/refresh/` | `refresh_token`；轮换访问与刷新令牌，旧值不得再次使用 |
| `GET /api/v1/me/` | Bearer 认证；返回当前账号、授权状态、模块/日期、四台额度、有效设备及服务器时间 |
| `POST /api/v1/auth/logout/` | Bearer 认证，空对象 `{}`；释放当前设备，撤销其所有会话 |
| `POST /api/v1/devices/{device_id}/release/` | Bearer 认证，空对象 `{}`；仅能释放本账号的设备 |
| `GET /health/` | 最小存活检查；不暴露数据库或依赖详情，不等同数据库就绪 |

新开户、注册及新版桌面登录使用 11 位中国大陆手机号，规则为 `1[3-9][0-9]{9}`，不接受国家码、全角数字或分隔符。数据库沿用唯一 `User.username` 保存手机号，不另存一份可漂移的手机号映射。旧版登录 API 仍兼容既有 3—80 位账号；不会自动猜测或改写已有账号的手机号。设备名称最多 80 字，客户端版本为 2—4 段数字。安装时生成随机 UUID 和至少 32 字节随机设备密钥，密钥使用 URL-safe Base64 字符（43—128 字符），在本机保护保存。新版桌面默认设备名称为“我的电脑”，不从系统主机名、财务路径或企业名推断。

注册及重置密码至少 12 位，并通过框架的常见密码、纯数字和账号相似度校验。服务端使用 Argon2 哈希；所有 API 密码字段最多 128 字符。客户行锁串行化首次注册与重置、停用、授权操作；重复注册不修改密码。任何曾发行重置/旧激活凭证且尚未设置密码的账号，必须走凭证流程，不能通过再次注册绕过，即使凭证已过期。注册按来源 IP 每分钟 20 次、手机号每 5 分钟 5 次限速；密码和手机号不回显到错误响应。

当前是人工预开通手机号注册，未接入短信验证，不能把号码格式检查称为号码归属验证。管理员需核对购买人号码并由本人及时完成首次注册；重置前核实身份。客户端不能自助创建付费权限。

登录和刷新成功返回 `access_token`、`refresh_token`、`token_type: Bearer`、`expires_in`（秒）、`server_time`（ISO 8601）、`device_id`。客户端原子保存新凭证后删除旧值；同一安装中的进程必须串行刷新，不自动重试旧刷新令牌。网络丢失刷新结果时重新登录；轮换重放策略优先保证旧令牌不能持续使用。

`me` 返回：

```json
{
  "account_id": "<opaque customer UUID>",
  "username": "<customer login>",
  "status": "active",
  "can_start_work": true,
  "entitlement": {
    "starts_at": "<ISO 8601>",
    "expires_at": "<ISO 8601>",
    "modules": ["financial-statements", "purchase-sales-invoices", "smart-tax", "tax-library", "contract-library"],
    "revision": 1,
    "device_limit": 4
  },
  "server_time": "<ISO 8601>",
  "offline_license": null,
  "devices": [{"id": "<opaque device UUID>", "name": "电脑 1", "client_version": "0.2.1.914", "last_seen_at": "<ISO 8601>", "released_at": null}]
}
```

`status` 为 `active`、`not_granted`、`not_started`、`expired`、`account_disabled`；设备与客户资料通过认证上下文确定，不接受客户端传入别的客户 ID。已有有效会话遇到授权到期时，`me` 仍能返回到期状态；新登录则被拒绝。停用账号、无效或撤销会话返回 401。任何客户都不能靠账号权限删除本地已导出文件。

| HTTP | 常见错误码与处理 |
| --- | --- |
| 400 | `invalid_request`、`weak_password`：修改输入；服务端不返回敏感原值 |
| 401 | `invalid_credentials`、`invalid_activation`、`invalid_session`：重新登录或联系运营激活；账号不存在与密码错误一致 |
| 403 | `not_granted`、`not_started`、`expired`：展示期限/联系运营；不丢弃本地文件 |
| 403 | `registration_not_available`：手机号不存在、未开通、未生效、到期或停用均不能注册 |
| 403 | `device_identity_mismatch`：不能用新密钥覆盖已有安装；需要重新登记/换机 |
| 404 | `device_not_found`：跨客户访问和不存在设备一致 |
| 409 | `device_limit_reached`：第五台被拒绝；在其他已登录设备或由运营释放名额。本阶段登录失败不会额外签发设备列表访问令牌 |
| 409 | `already_registered`：直接登录；`reset_required`：联系管理员取得重置凭证。均不修改原密码或会话 |
| 413 / 415 | 请求过大或非 JSON：客户端修正请求，不重试原文件 |
| 429 | `rate_limited`：按 `Retry-After` 等待并加入随机退避 |

当前不签发离线许可证。独立 0.3.1.918 桌面验证版已接入手机号注册和登录、统一模块鉴权、DPAPI、设备管理及联网失败/到期提示，详见[手机号账号说明](../docs/phone-account-20260918.md)。原 0.2.1.914 安装程序仍未受后台账号约束。7 天离线政策与生产上线仍待确认/实施；本地已导出报告查看和取回继续保留。
