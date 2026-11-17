# 税参谋2.0完整测试包

Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/146
PR：https://github.com/jmgim6276-arch/tax_consult.app-available/pull/213 （draft，依赖PR212）

## 固定身份

运行源码6db47a629b25468b25812a7c3416810f45ccfa81，checkpoint/20261117-shuicanmou2-source；Qt5.9/MinGW5.3 Release business_engine/account_client，原服务地址不变。生产构建/补编译0、launcher0。主程序SHA256fec5edd8bdcea9498e062aa2d235c750f870b8c7ee9415319f14a6ba538b14e8，launcher a757e30c0fed40e03988913e718fe3fc12f36d64abdd6411f24dc6c61530d8e3，PE均2.0.0.1117。

包目录 `C:/Users/22865/Documents/CaishuiDev/packages/Shuicanmou_2_20261117_01`，manifest12d913b790094456b19d6c12fb6cc2ec3ffd9d5c6f37c3db99adaad2f5cb1929。完整6399文件，原1112不可变ZIP依赖逐项核验；新regions.json与源码字节一致。未改原数据标识，因此本机配置继续可读。

桌面“税参谋2.0-完整版测试”：安装包312337414字节，SHA25687903701ded6e847a3073c4a8152aadb4095dbfb6fd893ed055c66d594e325b3；免安装ZIP386698680字节，SHA2561371473c4bdfd9bf642ad4d9ffb5094baeb656648cf510fc149f928db5123b93。桌面复制件复核一致；ZIP全部成员校验通过。

## 实际验证

证据 `C:/Users/22865/Documents/paseo/artifacts/shuicanmou-2-1117-01`。运行前后6399文件无漂移/额外文件；launcher/main健康0，错误版本21。固定源码测试调用包内Python/依赖及原生worker：工资15、报告解析21、OFD边界及真实中文/双页/印章转换2通过。独立PDF oracle依赖仅在验证环境。

NSIS升级隔离测试8通过；启动器漂移测试旧驱动错误固定20261105源码导致门禁拒绝（失败证据保留），改成显式source/checkpoint参数后3通过，不放松生产门禁。两轴代码审核无P1/P2。社保业务沿用9be3afa的组件13/schema7/实际入口与集成19项证据，本次未重新冒称完成全部业务实机回归。

实际安装身份Shuicanmou2Acceptance，显示名税参谋2.0。空目录安装0、非空拒绝12、重复安装11、安装后6399文件核验、health0。卸载0、全部6399受管文件与登记/快捷方式移除，自建报告保留；原财税专家快捷方式哈希不变。使用原位卸载测试模式留下测试卸载器和自建文件，证据目录保留。

## 未完成及续做

用户旧版1117进程16340正在运行；新启动进程通过单实例机制唤起旧窗口并退出，因此本轮新登录窗口未观察、运行中卸载保护未做实际窗口复验。已请用户保存关闭旧版；未强制结束其进程。旧v3.02进程11600及旧包保留。下一步用户关闭1117后使用独立空测试目录补验新登录/退出/运行中卸载。

真实账户、其他电脑、物理4K150%/300%待验；本包不是全国逐项官方标准已核验的声明。后台新结构未部署，无正式更新发布。旧1117/sourcea7c96ec及原1112ZIP整包可回退。CI需查实际结论，不能用本地通过替代。
