# 年薪规划社保配置窗口：Qt 接入记录

关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50) 与 [Draft PR #98](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/98)。需求依据为用户桌面《社保配置窗口_接入App_Codex任务书_2026-10-09.html》及 831×719 原图。本页维护社保与公积金接口；截至 2026-10-10，专项附加扣除已另页接入，同方案月表及原动态说明仍待恢复。现役入口与清单统一见[当前版本](../current-version.md)。

## 实际调用与数据

- 年薪主页 `smartTaxFieldHelp_social`、独立 `QGZCHDlg` 的 `socialContributionEdit` 及两处窗口的两个模式勾选框都打开 `SocialContributionDialog`；两个模式互斥，社保确认是测算必选项。取消及右上角关闭返回 `Rejected`，恢复点击前模式及方案，不会写回主方案；确定才交付地区 ID、名称、版本、内容指纹、社保／公积金各自上下限以及七项个人／单位比例。仅社保联动时公积金由用户手填，双联动时由系统计算并只读回填。个人社保始终只读，复用未配置/已配置/已计算字段样式；切到仅社保模式时需重新手填公积金。
- 唯一初始配置是 `app/assets/social-contribution/regions.json`，共 38 地区。构建脚本 `-Deploy` 复制它到 EXE 旁的 `social-contribution/regions.json`。技术人员在内部候选上用 `python prototypes/social-contribution/server.py --data-file <部署目录>/social-contribution/regions.json` 打开本机维护页；维护页的版本冲突检查与原子写入针对 App 实际读取的文件。正常 App 使用原生 Qt 直接读文件，不需要 8766 Python 服务。
- 窗口每次新建时读最新文件；地区切换重新读取。确认、引擎计算前及异步结果发表前再校验地区版本与内容指纹。技术人员更新后，旧版本确认及旧默认比例导入都被拒绝。默认比例由用户本机 `QSettings` 保存，不会修改地区源数据。
- 黄色金额只展示最低基数预览。社保与公积金基数分别按输入候选月工资夹取上下限；养老、医疗、失业、工伤、生育、基本及补充公积金各项按整数分位四舍五入后求和。已确认规则作为结构化 `SmartTaxRequest::socialRules` 进入引擎，每个 50 元步长候选工资都重新求扣款，最终社保／公积金回填到表单。元／万元输入统一换算为元参与规则计算。
- 数据源基数精确到分，比例最多两位小数；维护接口与 Qt 读取都拒绝超出精度的值，避免窗口显示比例与后台实际比例不同。
- 新规则只用于带地区确认快照的年薪联动请求。两个当前 Qt 年薪入口设置 `requireSocialConfirmation=true`，未确认地区规则不能测算。旧手工参数路径和固定金额模式仅为历史引擎/Controller 基准调用保留，不是当前 UI 的可提交模式；税率、阈值和方案搜索未变。社保分位差异和 7547 元例子已在 [Issue 评论](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50#issuecomment-6079809940) 先行记录。

## 验证

当前必选配置、勾选弹窗、取消恢复及回填的原生测试见[当前验收台账](ANNUAL_PLANNING_V11_AUDIT.md)。以下日志/哈希是 2026-10-09 初次接入阶段证据。

- 原型 `python -m unittest discover -s prototypes/social-contribution -p 'test_*.py' -v`：5 Pass，含技术人员对指定数据文件更新后版本递增及旧版 409。Qt `smart-tax-test` 的年薪相关回归见[日志](logs/u8-social-qt-final-test.log)：13 Pass、0 Fail、0 Skip；包含真实 Qt 窗口的取消、确认、比例编辑、默认保存／导入、旧版拒绝、后台改版后重开、跨地区切换、上下限与元／万元、仅社保保留公积金、最终候选工资扣款及旧样例 C。
- [独立年薪对话框回归](logs/u8-social-qgzch-regression.log)为 4 Pass；[三个原模式](logs/u8-social-qgzch-original-modes.log)为 3 Pass。[历史工资计算基准](logs/u8-social-payroll-oracle.log)对照 88 个完整原版工资／表格样例，为 3 Pass。
- [Qt 窗口截图](screenshots/social-contribution-qt-831x719.png)由实际 `SocialContributionDialog::grab()` 取得，尺寸 831×719；原图字段、顺序、基数和上海合计对应。Qt 自带微调箭头与原图橙色箭头样式仍有差异；这张图来自同一 Qt 控件的测试程序，不是部署后 EXE 直接抓屏。
- 业务版 `scripts/build-ui-shell.ps1 -Configuration release -Deploy -EnableBusinessEngine` [实际退出 0](logs/u8-social-qt-business-build.log)，部署目录为 `build/business-engine/deploy/release`，EXE SHA256 `83e7009aab1ece9afd744c102dd956d927e34b350b316c8eb0034fd6986dd4da`；地区文件 SHA256 `77b1d85ee9f5136cc95643cfb396102fc7a59b336d4694689625418695b4166f`，与仓库初始源一致。文库 `index.json`、Excel/PDF worker、PDFium 文件均存在。直接启动该 EXE 后 4 秒进程仍在运行；该启动冒烟不代替用户操作验收或完整报告验收。

## 当前边界

录屏整理的 38 地区参数没有政策适用期核验；只用于内部候选。四地区单位医疗与录屏转录相差 0.01 元的原型记录继续保留。窗口能显示实际单位缴费，历史年薪结果中的单位支出仍使用个人社保约 2.5 倍的旧估算；把七项单位缴费引入公司成本须另行明确会计口径和回归范围。模式切换自动弹窗及取消恢复已实现并实测。原版 A→B／黑龙江／福建同参数数字和客户版验收尚未完成。当前年薪试用目录从 `_19` 继承完整资源，包含 PPT Python/模板，并有逐件哈希清单；目录存在不代表本轮报告验收通过。旧 `build/business-engine/deploy/release` 是前序且不完整的部署目录，勿作为最新入口；运行身份统一见[当前版本](../current-version.md)。

## 2026-10-09 用户试用后的布局修正

用户在实际 App 中报告内容缺失、错乱和弹窗无法移动。复现测试先在 App 样式与 `SmartTaxWorkspace` 父级下得到基数字段高度 36 像素（设计值 22），并发现无边框标题栏没有拖动处理；两项测试均先失败。原因分别是主页面针对所有后代 `QLineEdit` 的 `min-height:34px` 串入弹窗，以及 `Qt::FramelessWindowHint` 下未处理标题栏鼠标移动。弹窗自身样式现在将输入框最小高度和按钮内边距归零，保留原 22～23 像素控件几何；标题栏安装拖动事件处理，关闭按钮仍按原取消语义运行。

修正后年薪主页面与独立 `QGZCHDlg` 父级的控件高度和边界、38 个地区按钮、七项金额／比例、底部操作均通过程序检查，标题栏拖动和原社保联动回归通过。使用 App 完整样式的[新截图](screenshots/social-contribution-qt-app-style-fixed.png)是测试程序中的真实 Qt 控件抓取，尚待用户用部署 EXE 复试确认。业务版构建和随包依赖见[构建日志](logs/u8-social-dialog-layout-fix-build.log)；EXE SHA256 `c5cf8d54d9c96f00f6001b30538450776bc591e04e6ac45bf7836a9468a08de8`。当时桌面社保快捷方式指向该内部目录；截至 2026-10-10 已保留为旧入口待复核。最新蓝白同屏入口见[当前版本](../current-version.md)，`_19` 原目录未替换。
