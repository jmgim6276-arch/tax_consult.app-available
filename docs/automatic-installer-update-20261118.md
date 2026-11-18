# 自动下载与正常退出后安装

任务：[Issue148](https://github.com/jmgim6276-arch/caishui-suiyue/issues/148)。用户确认自动检查、后台下载并校验、正常退出后安装和重启，不跳网页、不手动运行EXE、不强制中断业务；旧程序和用户数据保留。旧客户端无此能力，需手动安装一次过渡包，之后更高版本自动更新。

## 实现和边界

启动及每6小时检查现有渠道。WinHTTP匿名HTTPS下载，禁止重定向/自动认证/cookie，最多512MiB，流式写临时文件，核对大小/SHA256与PE四段版本后提交。下载取消不替换已有缓存，窗口线程不做整包哈希。执行器以当前用户权限无控制台运行，取得父进程句柄并ACK后才显示退出更新；ACK超时取消并释放锁。

正常退出且非系统会话保存时写退出标记；独立执行器等待原进程退出码0，并要求标记和无取消。安装前重新读取发布信息，撤回或身份变化不执行；锁定安装包后再次校验，拒绝同版/降级。执行NSIS静默/AUTOUPDATE，在新目录解包、逐文件校验并通过真实启动健康检查后才登记新版本和快捷方式，随后启动新版。旧目录没有被覆盖删除，可作回退；失败记录24小时退避，安装失败可重启旧入口。账号数据仍位于原AppData，用户报告保留。

早期Rust更新器使用签名版本目录协议，与当前后台上传EXE不是同一路径，本轮不变更其格式。测试helper的本地feed/cache只在编译宏CAISHUI_AUTOMATIC_UPDATE_TEST下存在；正式recipe拒绝带测试入口的helper。

## 固定基线与验证

- base/rollback：9c4767eeaaac65407c6822fc7bb3c4314ed2068c，依赖PR215；分支feat/automatic-installer-update-20261118。
- 源码检查点：`checkpoint/20261118-automatic-installer-source`；候选内部2.0.0.1120，界面2.0。
- 当前已交付包仍1119：业务源d9983ef65418b899dbfcac402a6bbb3352024be9，manifestac07540679f5da40f7932642431c7f558e94bcc4e15f120bf54ca3b3b4c2235d；本阶段新完整包待封装，不把源码测试当成已交付。
- 正式Qt5.9/MinGW5.3 account_client/business_engine及独立执行器编译通过；build/automatic-production-final-build.log、automatic-helper-final-build.log。
- 协议及取消48断言通过；build/protocol-test。下载取消保留原缓存。
- 真实生产stable下载HTTP200，313MB/312951788字节自动下载、SHA256与PE校验通过；build/live-download-1119.exe，未执行该下载文件或更改后台发布。
- build/automatic-lifecycle-final-2/result.json：10项真实helper/NSIS隔离测试通过，包括锁竞争无ACK、无正常退出标记、标记后非零退出、取消释放锁、撤回、同大小损坏、PE错版、退出安装重启、同版不重装、健康失败保留原版本/报告。网络为编译期本地fixture，不等同生产后台端到端自动安装。
- build/auto-recovery-2/result.json：12项恢复通过；build/auto-upgrade/result.json：8项升级卸载通过。首次恢复重跑遇快捷方式失败退出20，证据保留于automatic-installer-recovery；重试独立fixture通过，具体瞬态原因未证明。
- 两轴审查无剩余P1/P2；UI哈希阻塞、缺ACK、退出码及迟到ACK锁占用已修正并补测。早期Qt兼容性及执行清单失败日志保留。

## 完整包交付

2026-11-18最终EXE已完成精确安装验收。桌面入口 `税参谋2.0-自动更新版/税参谋2.0-完整安装包.exe`；完整运行目录 `C:/Users/22865/Documents/CaishuiDev/packages/Shuicanmou_2_20261118_Auto`。资料基线仍为固定原1112归档，保留业务依赖；正式account_client/business_engine构建增加独立执行器，共6400文件。

后台上传填写：

- 版本：`2.0.0.1120`，界面显示2.0。
- 源码提交：`33067fb9790d4fcfadae549705c76918f221966d`，不是后续文档提交。
- EXE SHA256：`f5e8bd105c982066ab94ccb37a890b0ac67e2ecac790e70d4f307079a5d29b38`。
- 大小：312966454字节。
- manifest SHA256：`9cbc78fed7bc06b3852324f1d5c2248e6fb0ff534c272f925ea2c64e114d7bfb`。

证据目录 `C:/Users/22865/Documents/paseo/artifacts/automatic-update-1120`：assembly/assembly.json记录固定构建身份；before-runtime.json与after-runtime.json各6400文件通过；runtime.json记录启动器/主程序健康、错版拒绝及执行器启动检查。exact-install.json记录最终EXE的/AUTOUPDATE静默安装健康门禁、6400安装文件、启动器、执行器、同版不替换、卸载保留用户报告及旧快捷方式六项通过。真实旧1112应用未关闭或替换。

源码检查点远端已固定33067fb；[PR216](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/216) draft/open依赖PR215，源码CI44263187243 failure，原因未确认。本次交付文档检查点checkpoint/20261118-automatic-installer-delivery，base/rollback33067fb，运行源码不变；远端提交后再次核对head/tag/CI。程序可回退保留的1119安装修复包，无数据迁移。

## 待验与下一步

源码、完整包及隔离安装阶段完成。真实客户自动升级、生产完整升级链路、关机/断电现场、慢网和干净Windows待验；真实网络下载测试与隔离安装测试不能冒充生产端到端验收。生产后台未由本会话部署/发布，旧包和所有证据保留。旧用户先安装1120过渡版，之后后台发布更高版本才触发自动更新；1120不会下载1119或同版。下一步客户验收，发布按具体授权执行。
