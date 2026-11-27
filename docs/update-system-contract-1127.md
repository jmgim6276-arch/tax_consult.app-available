# 税参谋桌面更新协议 P0.1（2026-11-27）

本协议用于 Issue #95 统筹的 A–E，适用定稿方案 SHA256 `3c2d737d09c074c2d07f7e519d6343f91fb0708a87602de618526800bb960f5c`。桌面交付基线 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`，对应已交付程序源码 `8e7a1e3a43e631239e35caae94db861eb3d02b57`。账号服务开发基线 `054a0b6a7eeeca5365d74304a30ceb2f3d3ce5e2`，该提交含现役重新绑定逻辑。A/B 与 C/D/E 同期，模块共享本协议和测试向量；修改协议需更新 #95、版本号及所有受影响消费者。

## 1. 1125/1126 兼容与公开首装

旧 GET `/api/v2/updates/{stable|test}/latest.json` 保留 schemaVersion=1、product=caishui-expert、channel、version、notes、downloadUrl、bytes、sha256、sourceCommit；无当前发布为 204 空体。旧下载 GET `/api/v2/updates/releases/{uuid}/setup.exe` 继续同源 HTTPS 443、无查询、无重定向、完整 GET 为 200，旧客户端上限 512 MiB。旧执行器正常退出前后核对同一发行物。A 独立上线时现有已发布物可用，新客户端能力以后启用。跳过过渡版本的旧客户端始终可获取当前兼容全包，实测超过旧限制时需保留能从旧客户端直接安装的桥接全包并明确后续路径。

新客户固定 GET/HEAD `/downloads/shuicanmou/latest.exe` 只解析 stable 当前 published；有版本时 302 临时指向该版不可变的同源 UUID 下载地址，解析入口 no-store；无版本 404、绝不退到 test。最终响应支持完整 200、正确的 206/Content-Range、416、强 ETag 和 If-Range。老 v2 下载地址本身不跳转。X-Accel 内部 URI 只取服务端已验证的发行物标识，Nginx 对独立分发目录只有读取权。发布前/撤回后均拒绝新请求；既有传输可能完成。下载文件池的请求必须校验发行状态、渠道和清单成员关系。A 先交付独立 v2/首装能力；v3 依赖 B 的存储数据单独接入。

## 2. 新协议和双产物

新客户端 GET `/api/v3/updates/{channel}/latest.json`，无版本 204；有版本 200 JSON，字段 schemaVersion=3、product、channel、version、releaseId、manifestUrl、receiptUrl、fullInstallerUrl、blobUrlTemplate、notes。默认地址（大括号表示单个变量）为 `/api/v3/updates/{channel}/releases/{releaseId}/manifest.json`、同前缀 `receipt.json` 和 `blobs/{sha256}`。下载 URL 用绝对 HTTPS；模板唯一变量为 sha256。完整 EXE 使用上述 v2 不可变 URL。发现响应仅作定位，身份取自签名。默认信任配置内同源，未来 OSS 显式受信主机、短期 URL、失效后重新取得地址，保持对象哈希且不向其他域转发凭据。

清单信封为 JSON {key_id,payload,signature}，payload 与 signature 为标准带填充 Base64。Ed25519 签名覆盖原始 payload 字节；验签后解析，拒绝重复键、未知不兼容 schema、越界、过期或错渠道。清单内字段为 schema=2、product="caishui-expert"、channel="stable" 或 "test"、platform="windows-x64"（指 Windows 目标系统，保留现有混合 PE）、sequence（该渠道严格递增正整数）、release_id（1–48 个 ASCII 字母数字、下划线或连字符）、version（四段 0–65535）、min_updater、expires_at（UTC Unix 秒）、source_commit（40 位小写十六进制）、files=[{path,size,sha256}]。部署过该版本则相同序号仅接受相同清单。公钥预置于受保护的启动信任根；明确 key_id 轮换，正式私钥由发布方持有，联调只用测试钥。清单按路径 UTF-8 字节排序并固定序列化用于复现；验签始终对收到的字节。上限采用既有更新器的 8 MiB 信封、两万项和 5 GiB 受管内容。路径为发行负载内相对路径，使用 /，禁止绝对路径、越界、重解析点、Windows 保留名及大小写/父子冲突；允许零字节与中文。身份校验包含实际长度与小写 SHA256。

按同一最终负载生成候选清单与完整 EXE。另生成独立签名的发行回执，使用相同信封，payload 包含 schema=1、type="release-receipt"、product、channel、platform、version、release_id、sequence、source_commit、manifest_sha256（完整清单信封字节）、installer_sha256、installer_bytes、bootstrap_sha256（根启动器）；回执不嵌入自身所绑定的安装器，避免自引用。清单成员是可版本化负载，以 program/... 等实际路径为准；根启动器由引导安装管理并列入发行回执，签名材料、状态目录、客户生成文件和安装生成的卸载器不算增量负载。引导器变化须有独立安全交接或使用已验证的完整安装包。B 发布事务同时检查两份签名、共同身份、PE 版本、整包与所有成员可用性，最后一次切换渠道指针。保留原始发行证据与审计。A/B 接口由 B 提供只读发行查询，A 拥有公网路由；发布、撤回和清理只由 B 写入。

## 3. 下载器与启动器交接

以当前 Windows 用户和规范安装根隔离状态与锁，同机两个安装根不共用待应用指针。E 管理稳定入口、引导/卸载注册、候选与活动版本；D 管理网络、下载缓存与用户意愿。引导目录结构为固定根 + versions/<release_id>/（完整负载）+ state/current.json（E 独写）。根启动器根据指针定位版本内 program/caishui-ui-shell.exe。等待下载的文件按内容哈希缓存，续传核对身份、长度和 Content-Range，200 整文件重下、416 复核、429 按 Retry-After 加抖动，最终逐项校验。D 通过同卷临时文件后替换 state/staged-ready.json，字段 schemaVersion=1、product、channel、releaseId、version、sequence、manifestSha256、intent（deferred 或 restart-now）。签名清单与回执放 state/staging/<releaseId>/manifest.json、receipt.json；已验证的下载缓存由两组约定为同安装根 state/downloads/<sha256>.blob，未完成文件用 .part。标记不携带可执行命令或任意路径。

E 从固定根再验证签名、安装身份、文件和序号；完整候选就绪且健康检查通过后才持久切换 current，保留 previous，断电后按已落盘状态恢复。撤回要拒绝新下载；激活前 D/E 通过协议检查当前发布身份。离线且无法确认候选时继续打开原已验证版，保留候选等网络恢复；已明确撤回/篡改的候选不得执行。普通启动共享使用、切换才独占，锁覆盖本安装的窗口与子进程。restart-now 在所有相关窗口接受正常保存/关闭后执行，任一取消即回 deferred。deferred 不在退出、注销或关机启动界面或安装器，下次打开时才进入中文进度。只在已验证候选激活后启动新进程；标准用户权限不足、UAC 取消或健康检查失败可打开旧版。D/E 共同验收两次同时打开、不同安装并存及同一候选只有一次切换。

## 4. 排期与放行

P0 固定契约后 A/B/C/D/E 同时开工。M1-A 独立隔离验证真实 Nginx、尺寸/哈希、Range、草稿/撤回权限和同出口压测，记录登录 P95、429 比例、实传吞吐、带宽和磁盘，再报用户决定是否切线上。M1-B 独立验证分片幂等、异步校验、发布事务和引用回收。M2 在隔离 Windows 用真实安装的 1125、1126 及干净首装验证过渡包，多窗和关机按上述口径。M3 两个真实构建分别覆盖单 GIF、主程序、增删、跳版、回滚，三条路径最终受管文件清单逐项相等。所有中断场景保留客户报告与设置。进展、证据、回退点记录在任务 Issue；模块代码与 CI、Windows 实测、线上生效分别登记。线上 Nginx/服务和正式渠道发布各需用户单独授权。
