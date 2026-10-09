# 单节飞书课程 `_20` 内部候选

关联 [Issue #49](https://github.com/jmgim6276-arch/caishui-suiyue/issues/49)。源码提交 `80aaa1cf9bd86e31476fa1c487575e1444762ac4` / `checkpoint/20261009-feishu-course-source`，在独立工作树编译完整 `business_engine` Release 后，以 `_19` 的已核验完整资源为基线生成新候选。

入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_20\START.cmd`。包内 `manifest.json` SHA256 为 `ef71177991b2e4378b8476dd5db876a6eef4a6332551c2c25a512157f4b1935b`；业务 EXE SHA256 为 `a8f9dc64e455dc27fc8fb44b920c7ad3cfe2ef3ecf6582c124f9a5959379b9be`；资源基线 `_19` manifest SHA256 为 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`。`_20` 的 5520 个清单文件比 `_19` 多一份 `program/courses.json`，内含且仅含“查账个体户报个税季度预缴申报实操”的 HTTPS 飞书链接；真实 URL 保留在内部包中，不进入源码和文档。

| 验证 | 结果 | 证据 |
| --- | --- | --- |
| 隔离源码 Qt 5.9/MinGW 课程链接测试 | 3 Pass、0 Fail、0 Skip；真实标题、请求 URL、拒绝本地文件 URL | [QtTest 日志](logs/course-qt-focused.txt) |
| 完整业务程序 | `business_engine` Release 编译退出 0；包内 EXE 与编译产物 SHA256 相同 | 本地 `build/course-business-build.log`、上述 EXE 哈希 |
| 包级完整性与运行 | 5520 个文件逐件哈希、Windows Qt 平台启动、149 篇文库、1506 份合同、匿名财务／税务 HTML/PPTX 四份输出通过 | [包级结果](evidence/course-package-result.json) |
| 课程画面 | 1248×828 原生 Qt 测试程序截图显示单节标题与打开按钮 | [课程截图](screenshots/course-single-1248.png) |

截图来自与候选相同的 UI 源码和测试配置，不是 `_20` 包内 EXE 直接截图。包级脚本验证了实际 EXE 与课程目录的哈希，但没有使用飞书账号打开课程正文；用户需在本机从 `_20` 入口点击“视频课程”→“在飞书中打开”，确认默认浏览器可以读取该飞书文件。此包仅供内部测试，不代表客户发布、干净 Windows 验收或完整产品验收。若需回退，请启动 `_19` **整目录**的 `START.cmd`，不要混用两个候选的 EXE 与资源。
