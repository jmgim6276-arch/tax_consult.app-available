# 启动画面与窗口图标：2026-09-23

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)。本阶段从股权对话框交付检查点 `4f1fd048f98b0572f716d6d897e14590ffdb9afe` 开始；当前源码、完整包和 PR 的唯一入口是[当前版本](current-version.md)。本记录不替代账号产品或客户发布验收。

## 实现

- `StartupAppearance` 复用 FontAwesome 4 的 `f080`，提供 32／64 像素蓝圆白色柱状图；字体缺失时使用“财税”文字。QApplication 与 MainWindow 共用窗口图标，供 Windows 原生大小图标使用；本次不修改 EXE 的 Explorer 文件资源图标或已有固定快捷方式。
- QSplashScreen 使用 480×300 逻辑像素蓝底白字，产品名、副标题与阶段文字分层；按屏幕像素比绘制。保持既有账号启动及授权连接，初始化失败先隐藏启动画面再显示账号提示。
- 计时从启动画面显示前开始，初始化包含在最短 1500ms 中，通过 QTimer 等待，不阻塞休眠；主窗口显示后由 `finish` 等待窗口可见并关闭启动画面。较慢硬件或初始化会延长时长，不能承诺所有环境严格两秒。健康检查、安装验证保持在启动画面创建之前返回。
- 完整资料包最初使初始化约耗时 9.7 秒。删除重复列表构建，按单次筛选批量解析一次资料根目录，逐文件的存在性、扩展名和规范路径检查仍保留。MainWindow 将文库／合同的初次列表填充延后到首次显示；目录、分类、全部内容和打开／另存前检查不变。默认直接创建 LibraryWorkspace 的行为仍立即填充，场景资料链接可在首次显示前选定分类。

## 实际验证

证据在忽略目录 `build/startup-verification`，交付时复制到完整包的 `acceptance/startup`。编译为 Qt 5.9.0 / MinGW GCC 5.3.0 i686 / release business_engine / `-ffloat-store`。

| 检查 | 结果与边界 |
| --- | --- |
| 业务主程序 | 实际 qmake/MinGW 构建成功 |
| 可选账号入口 | 带账号宏的 main.cpp 编译成功；未运行生产账号服务 |
| 资料库 QtTest | 15 PASS、0 FAIL，含初始化／清理；2962 个资料与图片哈希，149 篇文章、1506 项合同、64 个原模板；覆盖延后填充、分类保留、缺失／恢复及路径越界 |
| UI 壳回归 | `tests/ui-shell-regression.ps1` 静态检查通过，不能代替运行验证 |
| 最终启动计时 | 实际 main.cpp 加只读事件探针并链接生产对象；Windows 平台、完整资料路径。`timing-accepted/result-1.json`：主窗口 Show 1623ms、Splash Hide 1813ms；scale 2：1505ms、1666ms；两次零失败 |
| 视觉 | 两轮预算内，第二轮 Qt QWidget／Win32 PrintWindow 证据有效；480×300 与 960×600、原生标题栏与大／小 HICON，独立结论 **ship**，仅指本次视觉与图标 |

首轮桌面遮挡和焦点失败、早期约十秒的启动、`timing-hide` 2.56 秒失败均保留。早期只记录 MainWindow Show 的通过不等于 Splash 已隐藏；最终记录同时检查 Hide。原生 16px 图标曾因纯蓝像素阈值过严报错（62 对 64），截图中图形完整，未据此修改图标；视觉结论来自有效截图及原生句柄，不能把早期复合结果写成全部通过。

两档缩放是本机 `QT_SCALE_FACTOR=1/2`，不代表更换物理显示器的 DPI 验收。原生 WM_GETICON 检查提供 Windows 窗口／任务栏使用的大小图标，未对已固定旧快捷方式作承诺。既有股权输入表单暖灰外观仍待用户同意额外复核，属于前序 PR #86；本次未修改。

## 首轮实包后的启动收敛

首轮源码 f37eefb8c542cdf59de09ceaa396362be95fe692 的完整包通过 5518 文件哈希、Windows 自检、149／1506 资料及四份报告，但原生窗口事件观测的 Splash 总显示为 2244ms。进一步定位：智能算税注册时提前构建五个未显示对话框，额外约 1 秒。改为首次请求时创建并复用实例，仍先检查授权；股权／分红别名共用 QGQDlg，工资综合到逐月工资的连接在创建时建立。未改变对话框绘制、布局或计算逻辑。

补充 Windows 功能验证：股权套件 7 PASS，包含五类按需创建、重复打开、别名和权限检查，原 162 组黄金输出仍通过；劳务 4、个体户 3、开票 3、工资综合 5 PASS，仅运行相关功能槽，均含初始化／清理。重新编译后，无截图探针 scale 1 在独立运行时 Show／Hide 为 1525／1712ms，scale 2 为 1510／1676ms。scale 1 与其他测试编译并发时曾为 3032／3325ms，保留该测量并纠正时长测试的资源竞争；不能用并发负载测量证明普通启动时长，亦不能承诺任意负载都两秒内就绪。最终实包数值以当前版本入口及包内事件日志为准。原视觉绘制未变，不新增视觉轮次。

## 复现与交付

业务构建遵循 [app/README.md](../app/README.md)。资料功能测试从新构建目录运行 `qmake tests/library-test.pro CONFIG+=release CONFIG-=debug` 与 `mingw32-make`（项目路径按工作目录调整），设置 `SYY_LIBRARY_PATH` 到完整包的 `program/library`；本次执行槽为 `fullMigrationIntegrity safePathsAndCopy availabilityRefreshesAfterFileChanges deferredListingLoadsOnFirstShow missingAndInvalidCatalog loadErrorSurvivesFiltering readableArticleNavigation pdfArticleOpenAndCopy`，未重新运行带旧资料截图的 `browseSearchAndOpen`。

从已验股权完整包复制依赖，仅替换新主程序，使用 `scripts/stage-smart-tax-internal.py` 绑定源码 SHA。再运行 `tests/verify-smart-tax-internal.py --package <新包> --workbook <新包>/samples/synthetic-financial.xlsx --evidence <新包>/acceptance/bundled-windows --platform windows`，核对清单、Windows 自检和财务／税务 HTML／PPTX。实际包结论、清单哈希及 PR head 登记到当前版本入口。

收尾事实面：代码与局部文档 changed-and-verified；规则 verified-current，沿用逐提交检查点流程；宿主记忆 not-applicable，未改写；运行包与远端提交按当前版本记录；生产部署、客户分发 out-of-scope。旧运行包、分支、worktree、调试和失败证据均保留，不执行清场。

## 最终交付实测

最终应用源码 a9c58625d78dbdd47d92f61505bf9f3fe60418d3 的完整业务版 _2：直接启动包内 EXE，Windows 原生事件观测 Show 1530ms、Splash Hide 1826ms；大小图标句柄存在，非工具窗口，可在任务栏显示；无界面健康检查期间 0 个可见窗口，退出码均为 0。5518 文件哈希、149／1506 资料、四份报告均通过，5517 个依赖／资源与股权基线一致。包内 `acceptance/startup/packaged-window-events.json` 与 `acceptance/bundled-windows/result.json` 为对应实物证据。当前身份、完整清单哈希与入口见当前版本，首轮包保留为被替代候选。
