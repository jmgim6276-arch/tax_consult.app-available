# 单节飞书课程入口

关联 [Issue #49](https://github.com/jmgim6276-arch/caishui-suiyue/issues/49)。本阶段从 `7944a8974811ff822a1ef1af70c6bce97e817d45` 出发，依赖现有主窗口；原分支 [Draft PR #95](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/95) 的财务与票据页面改动另行审阅。

用户提供旧课程页截图，并确认目前只接入“查账个体户报个税季度预缴申报实操”这一节。新 Qt 页面沿用蓝色课程区与目录卡片结构，点击“在飞书中打开”把有效 HTTPS 飞书地址交给系统默认浏览器。没有内置播放器、离线视频、虚构的总课时、时长或学习进度。浏览器能否读取正文取决于飞书文件权限，本机自动测试不代替账号访问验收。

分享地址仅放在内部候选的 `program/courses.json`，不进入源码、Issue 或截图。软件读取 EXE 同目录的目录文件；无有效链接显示空态，非 HTTPS／非飞书链接被过滤。内部测试可通过 `SYY_COURSES_PATH` 指定另一份文件。打包脚本校验目录并把它加入包级哈希清单。

已生成并验证含单节课程的 `_20` 完整内部候选，入口、哈希、资源基线和包级证据见[课程包记录](COURSE_PACKAGE.md)。

Qt 5.9/MinGW 的 `smart-tax-test` 在设置现役 `_18` 资料目录后为 40 Pass、0 Fail、1 Skip；Skip 是未设置 Excel worker 的既有导入用例。隔离分支重新编译后，[课程链接单项测试](logs/course-qt-focused.txt)为 3 Pass、0 Fail、0 Skip，覆盖真实标题、链接请求与不安全本地文件 URL 过滤；原组合测试还覆盖主窗口导航。独立 UI 壳 release 部署构建、完整 `business_engine` Release 编译均退出 0。实际 Qt 1248×828 画面见[课程页截图](screenshots/course-single-1248.png)，该图来自同源码 Qt 测试程序，并非打包 EXE 的直接截图。本阶段没有修改解析、税率、计算或报告输出；报告各类型和格式的原版等价状态仍按 [report-parity.md](../report-parity.md) 的既有范围。
