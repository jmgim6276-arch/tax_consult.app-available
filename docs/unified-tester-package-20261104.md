# 统一测试运行包和 EXE 安装程序

关联[Issue121](https://github.com/jmgim6276-arch/caishui-suiyue/issues/121)。用户明确授权生成统一运行包与 `.exe` 安装版，发给别人测试；OFD阶段暂不处理。本轮开发基线 `9bd2876d1a47378ca1816c61d9fc931765371662` / `checkpoint/20261104-accepted-three-main-final`，包含已合年薪、全竖版Word、账号和资料管理，排除票据PR169/171及OFD。

生产主程序以 Qt5.9/MinGW5.3 i686 Release-O2，`business_engine account_client` 重新编译，版本0.4.2.1104，端点固定 `https://scm.uf-tree.com`，无account_verification/local_rehearsal。EXE SHA256 `9242520973554c3f72576592ae8ab2b9ec7716b1784159704a2c3851640af365`。首次直接执行PS1被当前执行策略拒绝，未编译；随后仅本次子进程ExecutionPolicy Bypass运行已有构建脚本，编译exit0，未改系统策略。

`scripts/package-unified-tester.py` 只复制已核云02清单的program文件；云02 manifest `6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282`，原云包与报告全竖包program除EXE外逐项相同。父包全项核验，复制后的继承项逐项hash核对，仅替换固定EXE；新清单记录源9bd、main检查点、服务30f8和测试分发授权。旧包/数据库/账号DPAPI、凭据和日志不复制，匿名样例只接受明确四个文件。

安装器使用固定NSIS3.11，官方项目发布页列示ZIP SHA256 `c7d27f780ddb6cffb4730138cd1591e841f4b7edb155856901cdf5f214394fa1`，编译器下载与该hash一致后解包使用。首次SourceForge下载得到HTML被hash门禁拒绝，另一镜像连接失败，后从MacPorts镜像取得同hash归档；失败文件保留未执行。出处：[NSIS发布文件](https://sourceforge.net/projects/nsis/files/NSIS%203/3.11/nsis-3.11.zip/download)、[NSIS许可](https://nsis.sourceforge.io/License)。安装目标64位Windows10/11，用户目录/无提权，不含签名；Windows可能显示未知发布者。

安装定义 `packaging/unified-tester.nsi` 逐项嵌入经验证的payload，不按通配符把工作区或运行后新增文件装入。拒绝叠写非空目录及已安装同版本；独立AppId/快捷方式；卸载只删除清单文件和自身快捷方式，不递归删除用户报告或AppData。安装/卸载及新包运行前后完整校验待本候选执行；原主线组合回归不是新包验证。真实其他电脑/干净Windows验收仍由测试者反馈。

本阶段检查点 `checkpoint/20261104-unified-tester-packaging`，base/源码回退9bd，Runtime pending:新统一候选；旧cloud02/报告/年薪包不覆盖。下一步独立审查打包边界，生成新包并固定manifest，实测安装/资料/导出/窗口后生成Setup.exe、测试说明和SHA256供用户分发。
