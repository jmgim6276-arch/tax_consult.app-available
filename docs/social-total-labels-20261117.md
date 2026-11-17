# 社保合计行遮挡修复与完整包

Issue：https://github.com/jmgim6276-arch/caishui-suiyue/issues/146
PR：https://github.com/jmgim6276-arch/tax_consult.app-available/pull/214 （draft，依赖PR213）

## 原因与修复

正式字体Microsoft YaHei UI10pt时，“个人公积金合计”需要91px，旧标签仅90px且金额框紧接其右。原默认测试字体需要90px，未触发。新增原生回归在旧实现2pass/1fail；底部改QHBoxLayout按文字尺寸分配标签，金额框80×23不变，未改基数、比例、公式和保存回填。

组件14/14，Qt_SCALE_FACTOR1.5和3各3/3，文字宽度/金额框不重叠/父容器边界通过，100%和300%截图已查看；不是物理4K全屏验收。初次测试环境缺Qt插件路径失败保留，显式配置后得到真正红/绿结果。两轴审核无P1/P2。

## 固定包身份

内部2.0.0.1119，界面仍税参谋2.0；运行源码d9983ef65418b899dbfcac402a6bbb3352024be9 / checkpoint/20261117-social-total-labels。Qt5.9/MinGW5.3 Release business_engine/account_client原配置，生产和启动器构建0。

包Shuicanmou_2_20261117_03，manifest ac07540679f5da40f7932642431c7f558e94bcc4e15f120bf54ca3b3b4c2235d；6399文件完整依赖，运行前后无漂移。主程序65c468d857a73a70f6429ffa68cc5392684e3094fa728af99aa0eca65c6c889f，启动器024f518ae13adc05abd7f0e9f1207555554b28b11325c19f68859bd2d0be4599。

当前桌面：税参谋2.0-社保显示修正版。

- 税参谋2.0-完整安装包.exe，312335572字节，SHA256 bd54eedeead2d0d61d6ff5efcfd2978cc8368fdca56ead7095741e9f784135d0。

- 税参谋2.0-完整免安装包.zip，386699235字节，SHA256 56aa5e4f8107b5fa90cec56d9d8057d5d918cfbe6e05414f99ce7f4ba3aae6b3。

## 验证、限制与续做

证据artifacts/shuicanmou-social-labels-1119：完整文件前后、ZIP全部成员、main/launcher健康0、错版本21；实际安装0/非空12/重复11/安装后6399文件/卸载0通过。用户自建报告和旧快捷方式保留，原位测试卸载器与哨兵文件保留。用户旧窗口未被强制关闭；新GUI为组件原生验证，未冒称最终安装主窗口业务验收。旧1118启动退出/运行卸载14属历史证据；本轮不冒称全部模块回归。

源PR214/head d9983ef已核对，CI44071690071/44071333194/44071334046 failure，原因未确认，不记通过。最终文档head/tag/checks提交后复核。旧完整1118包和源码base3a5770a308abf04efa44aaeba4594ae20dddaa9a可回退。无主线合并、生产部署或自动更新发布。下一步用户关闭旧版后复测截图场景及物理150%/300%。
