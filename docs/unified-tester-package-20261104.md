# 统一测试运行包和 EXE 安装程序

关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)。用户明确授权生成统一运行包与 `.exe` 安装版，发给别人测试；OFD阶段暂不处理。本轮开发基线 `9bd2876d1a47378ca1816c61d9fc931765371662` / `checkpoint/20261104-accepted-three-main-final`，包含已合年薪、全竖版Word、账号和资料管理，排除票据PR169/171及OFD。

生产主程序以 Qt5.9/MinGW5.3 i686 Release-O2，`business_engine account_client` 重新编译，版本0.4.2.1104，端点固定 `https://scm.uf-tree.com`，无account_verification/local_rehearsal。EXE SHA256 `9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365`。首次直接执行PS1被当前执行策略拒绝，未编译；随后仅本次子进程ExecutionPolicy Bypass运行已有构建脚本，编译exit0，未改系统策略。

`scripts/package-unified-tester.py` 只复制已核云02清单的program文件；云02 manifest `6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282`，原云包与报告全竖包program除EXE外逐项相同。父包全项核验，复制后的继承项逐项hash核对，仅替换固定EXE；新清单记录源9bd、main检查点、服务30f8和测试分发授权。旧包/数据库/账号DPAPI、凭据和日志不复制，匿名样例只接受明确四个文件。

安装器使用固定NSIS3.11，官方项目发布页列示ZIP SHA256 `c7d27f780ddb6cffb4730138cd1591e841f4b7edb155856901cdf5f214394fa1`，编译器下载与该hash一致后解包使用。首次SourceForge下载得到HTML被hash门禁拒绝，另一镜像连接失败，后从MacPorts镜像取得同hash归档；失败文件保留未执行。出处：[NSIS发布文件](https://sourceforge.net/projects/nsis/files/NSIS%203/3.11/nsis-3.11.zip/download)、[NSIS许可](https://nsis.sourceforge.io/License)。安装目标64位Windows10/11，用户目录/无提权，不含签名；Windows可能显示未知发布者。

安装定义 `packaging/unified-tester.nsi` 逐项嵌入经验证的payload，不按通配符把工作区或运行后新增文件装入。拒绝叠写非空目录及已安装同版本；独立AppId/快捷方式；卸载只删除清单文件和自身快捷方式，不递归删除用户报告或AppData。安装/卸载及新包运行前后完整校验待本候选执行；原主线组合回归不是新包验证。真实其他电脑/干净Windows验收仍由测试者反馈。

本阶段检查点 `checkpoint/20261104-unified-tester-packaging`，base/源码回退9bd，Runtime pending:新统一候选；旧cloud02/报告/年薪包不覆盖。下一步独立审查打包边界，生成新包并固定manifest，实测安装/资料/导出/窗口后生成Setup.exe、测试说明和SHA256供用户分发。

## 安装生命周期审查修复

两轴独立检查确认program-only父清单和路径/保密边界。规范审查发现运行中卸载可删部分文件却丢失卸载入口，已新增卸载位置核对、主程序写句柄预检，删除清单逐项检查失败则保留注册和卸载器，不强杀程序。静默拒绝有固定退出码和默认响应。首次NSIS编译因UTF-8无BOM被按错误编码读取而失败，已显式INPUTCHARSET UTF8；原失败输出保留，新构建用独立输出目录。

新统一目录已生成5569清单项，manifest4dfde380e18da767cc55525697cb90bb5fc679c5a96f4d002c786f9324f27433，首次全部通过。实际生产EXE健康exit0，启动观察到0.4.2.1104响应窗口，仅对自有测试PID受控结束；不是普通退出测试。账号构建禁用--verify-install，首次调用实际进入账号流程，未生成该诊断成功记录；四报告将由隔离同源业务helper使用本包worker/资料验证，不把helper称实际EXE操作。安装器/卸载实测继续待完成。

本修复checkpoint/20261104-unified-installer-lifecycle，base c64a792，产品source9bd及已固定EXE/包不变。下一步实际安装/运行中拒卸载/正常卸载与用户文件保留检查，再登记最终交付。

## 路径边界实测与修复

候选02的首次非空目录拒绝exit12正确，但正向安装选用130字符根目录，加最长132字符相对路径超过传统Windows路径上限，逐项验证失败（一个lxml XSL缺失）。该候选不交付。新增按最大UTF-16相对长度计算安装根上限，超限exit17且创建目录前退出；每个SetOutPath/File检查错误，解压失败exit16且不登记完成。卸载跳过已缺失文件，对已存在文件删除失败仍保留登记与卸载器。仅核实并移除本次失败测试自己的注册键以便复测；其目录/日志保留。安装候选03使用同一未漂移payload，验证待实际结束。

修复检查点checkpoint/20261104-unified-installer-path-guard，base1ad0359；业务源与旧包不改。隔离业务helper使用新包实际运行时已完成93P（四报告和资料/账号），无生产库/真实票据和截图。

## 最终验证与交付

候选03 Setup.exe 实测通过，安装到本机独立短中文空格目录，退出0，5569清单文件逐项bytes/hash一致；默认当前用户安装，未改其他产品。非空目录拒绝12、超长目录拒绝17（未创建）、重复安装拒绝11；清环境实际安装后EXE健康0。真实本版进程运行时拒卸载14，另用文件共享占用反例也拒卸载14并保全部文件和卸载登记。结束仅自有smoke进程后，正常卸载去除5569载荷和注册项，同时保留根目录及program目录两份模拟用户报告。并非干净Windows或普通用户完整业务点击验收。

证据：build/installer-smoke-result03.json、installer-smoke03.log；失败候选02 installer-smoke-result.json和目录保留。Setup由固定44bf对应安装逻辑编译，本轮最后仅文档收尾。实际包前/后/最终receipt分别build/package-before.json、package-after-business.json、package-final.json，均5569/5569。实际健康和窗口记录package-health-result.json/package-window-result.json；初始账号版--verify-install未执行诊断，已明确不计通过。

隔离业务helper使用本包runtime后93P，4份财务/税务HTML/PPTX；网络白名单与无财务标记外发通过，临时服务已停止，截图0。完整receipt位于整合树build/customer-v2-verification/c0eb05576aa0；package-business-result.log记录调用和结果。本包PDFworker11P含实际合并输出读回，未合并OFD能力不进入本包。原main年薪/Word测试仅按原来源继承。

桌面目录：C:/Users/22865/Desktop/财税专家统一测试版_20261104。

| 产物 | 大小（字节） | SHA256 |
| --- | --- | --- |
| Caishui-Unified-Test-0.4.2.1104-Setup.exe | 254911755 | c62c86c2e874ff50da7f13b30bae5eced4dc65db23d95ca0cc0e9c6b446f8649 |
| 统一运行包_0.4.2.1104.zip | 322707862 | 40a3caf534832352692a46a97c0dbea2599e1b847002da61d1dcffdb17984438 |

ZIP逐项来自固定清单，另含manifest，共5570项，独立CRC全通过；桌面Setup复制后hash再次一致。附测试说明、给测试人员说明和SHA256.txt。可只发送Setup.exe，ZIP是免安装备用；使用者自有手机号登录或注册，试用/开通按真实后台，不提供管理员密码。测试版未签名，真实其他电脑的界面/Edge/Office行为需测试反馈。本任务授权测试分发，不扩大为其他客户生产发布。

最终检查点checkpoint/20261104-unified-tester-delivery，base44bf4e9，产品Runtime verified:9bd2876；下一步收集外部测试反馈，保留旧云02/报告/年薪及失败候选，OFD另等安排。