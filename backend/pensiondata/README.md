# 养老金地区年度数据（Issue72）

任务：[Issue72](https://github.com/jmgim6276-arch/caishui-suiyue/issues/72)，客户端：[Issue70](https://github.com/jmgim6276-arch/caishui-suiyue/issues/70)。这是现有 Django 后台中的独立应用；不修改账号、授权、MFA、CSRF 或数据库配置。线上部署和真实数据发布另行安排。

## 本机独立试用

在本分支根目录执行，Python 使用按 `backend/requirements.lock` 安装的独立环境：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File backend/pensiondata/start-trial.ps1 -Python <后端虚拟环境的python.exe>
```

脚本只使用本工作树 `build/pension-trial-72/` 的隔离 SQLite，绑定 `127.0.0.1:18772`，端口占用即退出；不会停止其他进程。窗口保持前台，Ctrl+C 停止试用并保留数据。`-PrepareOnly` 仅初始化，不启动服务。默认 Python 为 `build/backend-venv/Scripts/python.exe`。

打开 `http://127.0.0.1:18772/admin/`，从受当前 Windows 用户 ACL 保护的 `build/pension-trial-72/pension-admin.private.json` 读取随机本机凭证；勿粘贴到 Issue 或报告。重复启动保留凭证、草稿和历史版本。初始化写入37条原版草稿，**不自动发布**。此入口和账号只用于本机试用，不连接现役后台或生产库。

1. “养老金数据 → 地区年度基数草稿”：按地区、年度筛选；可以中文搜索“沈阳”。每条保存地区、年度、元/月金额及来源。保存草稿不会影响客户端。
2. 新年度可新增，或打开旧年度后另存为新记录；同一地区年度不能重复。金额必须大于零，来源必填。
3. “核对并发布全部草稿”：核对完整清单，填写发布说明，再确认。发布权限为 `pensiondata.publish_pensiondata`；维护草稿还需要相应模型权限。沿用原 AdminSite 权限与生产 MFA，不默认给旧员工组扩权。
4. 历史版本只读，显示发布人、时间、说明及内容指纹。草稿在预览后变化会拒绝发布，须重新核对。回退数据时把正确内容作为**新版本**发布；不覆盖历史。
5. 客户端“更新设置”填后台根地址，本机试用为 `http://127.0.0.1:18772`；点击“更新地区数据”后使用有效发布版本。没有已发布版本时返回404，客户端继续使用已有数据。

## 初始数据来源

用户于2026-10-14明确确认：“2025年的平均养老金计发基数……2025元（所有地区都一样都是2025）”。`seed/legacy-2025.json` 按录屏37地区分别存 `base_year=2025` 和 `amount="2025.00"`，单位元/月。这是用户核对的原版显示数据，不声明为官方现值，不使用离职补偿平均工资表，不由年份生成金额。

种子SHA256：`a44ef87b3b67c1cefe048c5693f91b4f45d56a3c1263e2a3e18ec6f6699306e3`。导入命令默认只校验，`--apply` 才新增草稿，遇重复整批拒绝，不覆盖既有记录，不自动发布：

```text
python backend/manage.py import_pension_bases backend/pensiondata/seed/legacy-2025.json
python backend/manage.py import_pension_bases backend/pensiondata/seed/legacy-2025.json --apply
```

对现役数据库执行迁移、导入或发布不在此次实施授权内。上述命令应仅用于明确选定的隔离试用数据库，或后续另行授权的部署。

## 客户端合同 v1

公开只读 `GET /api/v1/pension/latest/`。没有发布返回404及 `code=pension_data_not_published`；其他方法405。只返回最高已提交版本，不返回草稿、客户财务资料、账号或凭证。

200 JSON 为 `{ "payload": "规范JSON字符串", "sha256": "小写64位SHA256" }`。指纹计算对象是 **payload 字符串的原始 UTF-8 字节**，不能解析后重新排键计算。规范序列化为 `ensure_ascii=False, sort_keys=True, separators=(',', ':')`。

payload字段：`schemaVersion=1`、`dataset=pension-calculation-base`、单调整数`version`、ISO8601 `publishedAt`、`unit=CNY/month`、`entries`。服务端发布版本从1开始；客户端随包原版初始数据为0。

每条entry包含 `regionId`、`regionName`、整数 `baseYear`、两位小数的十进制字符串 `amount`、必填 `source`、可空 `sourceUrl` / `sourceSha256`。稳定地区标识和显示名见 `regions.py`；37地区是原版分组，不是官方行政区代码。地区年度唯一，年份1900–2200，金额0.01–9999999999.99元/月。完整快照1–10000条且payload不超过4MiB，客户端envelope上限8MiB。

唯一现有消费者为Issue70退休/养老金页。它只在点击更新时GET，正式地址使用HTTPS，本机可用127.0.0.1 HTTP；不发送财务数据、账号或许可。完整验证后用QSaveFile原子保存，断网、错误HTTP/JSON/指纹/单位/金额/地区、降版、同版异文、写入失败均保留原有效版本。相同有效版本允许修复损坏的缓存。地区与原计算所需年度精确匹配，缺项不填0或借年，保留手填。离页、授权失效或输入变化后到达的回复不应用。

客户端默认无生产后台地址：用户“更新设置”写QSettings `pensionData/origin`，或候选包提供 `program/pension-data/source.json` 的 `origin`。缓存为 `QStandardPaths::AppLocalDataLocation/retirement-pension/published.json`；初始文件为程序目录 `pension-data/initial.json`。仅隔离测试允许 `SYY_PENSION_CACHE_FILE` / `SYY_PENSION_INITIAL_DATA` 覆盖路径。保存报告记录数据版本、内容指纹或手填来源。

## 验证与恢复

真实配置下：`BACKEND_LOCAL=1`，`BACKEND_STATE_DIR` 指向受保护隔离目录，运行 `python backend/manage.py check`、`makemigrations --check --dry-run` 和 `test pensiondata accounts --noinput`。本轮配置/迁移检查通过，61项中56通过、0失败、5跳过（4项需PostgreSQL并发、1项需生产配置MFA）；无生产通过声明。

设置 `PENSION_DESKTOP_TEST_EXE` 为Issue70实际编译的Qt测试EXE，`DesktopContractTests` 会启动临时Django LiveServer，实际通过Qt/WinHTTP测试更新、断网保留和过期回复。不开启截图、不访问现役服务、不使用真实凭证。Qt单独运行时该项明确跳过，不能记为联网通过。

在已安装 `tests/requirements-backend-browser.lock` 的测试环境中再设置 `PENSION_ADMIN_BROWSER=1`，实际通过无头Edge登录、修改草稿、确认发布和历史只读；无截图或真实凭证。本轮11项养老金测试全部通过。第一次浏览器脚本遇ORM异步上下文错误，第二次定位器匹配多个表格；调整测试线程边界及精确定位后重跑通过，原错误日志保留。

源码回退另建worktree至 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，保留当前现场。试用停止只关闭本前台进程，数据库与凭证保留；生产数据库回退/清理须另行安排。客户端完整包回退沿用原20261010_02整目录。
