# 报告中心 Word 用户反馈修复

## 2026-10-28 交付回执

feedback_03固定源码f729456及完整身份见[交付证据](evidence/report-center-word-feedback-delivery-20261028.json)。本机5572项前后、实际EXE健康、CHECK_COPY、同源原生页面Excel/PDF各3P，原表4工作表350含表头格逐坐标匹配6物理表；UI夹具无合并区域，合并仍由独立14P覆盖。WPS原始UI输出另存、更新目录重开后91页34表35图；真实Microsoft Word原始88页和WPS副本转Word91页均保存重开，NoPdf不证明打印。

协调核定45张144dpi各一次：1–28、30–40、42–45、81、83。同一reviewer对F1标签、F2指标、F3核查列表评分resolved，并检查变化页；46页按明确旧页映射复用已有完整93页阅读，另核新页脚连续。结论为这一范围的有限ship，旧93页fix和未落盘旧reviewer事实保留。原引擎随机措辞／图色／内部排序使两次原生样例不宜全字节互比；另外冻结同一诊断HTML证明修改前后文字、表格、图形语义及图表数据配置保持，不把这份诊断产物充当最终UI产物。

桌面新目录“报告中心Word修复验收_20261028”含程序入口、已核WPS副本Word、匿名输入、说明与清单；样例SHA ae5ba0b3caaac989096f889a392789f92cb22b50ead59674b4cadeab65114ad4，原文件未另改字节。用户本轮验收待反馈，旧包全部保留。交付检查点为文档记录，实际Runtime仍f729456。云端该源码三failure实际原因是付款／额度未启动；完整Word打印、干净Windows／全主题／全产品未验，无客户发布或合并。


## 2026-10-28 最终分页复核修正

反馈02的固定原生页面样例为8章、34表、35图，WPS保存重开93页，目录物理第2页起；真实64位Microsoft Word原始样例89页，WPS保存副本再由Word重开93页，均34表35图。Word普通打印未验。02完整清单5572项前后、实际EXE健康、CHECK_COPY以及同源页面Excel/PDF各3P通过，不等于完整视觉通过。

旧reviewer口头摘要没有正式记录，未补称原签发。新reviewer只读现有93张原图，逐页完成正式五节 `fix`：p7/8健康标签与解释、p31/32指标名／值／期间、p33/34/36核查数字与正文需要语义绑定。p8雷达、p29/38三维裁切核对原PNG后归入既有源图限制。私有修正为健康标签和税务指标段落链的keepNext，以及LI双子结构的数字／正文同段keepLines；不再用48px渲染尺寸判断列表编号。保留所有内容、顺序、原图与算法。

新增真实采集到OOXML用例先复现缺绑定，完整Word17P／0F，包含原15秒实际取消门槛；前3次测试夹具准备失败日志保留，不冒称业务红例。同一冻结诊断HTML逐块核对文字／表格／图形语义，图表数据配置相同，33图字节相同、词云和整体圆环两图PNG不同，未据此声称全图字节或最终UI视觉等价。documenter只追加局部契约，无新世界或全局漂移修复。

检查点 `checkpoint/20261028-report-center-word-binding`，base1cfc974；最终候选独立feedback_03，旧01/02和失败记录保留。新运行、精确补图及有限verdict尚待回填，不能用修改前93页fix称交付完成。下文为此前阶段记录。

## 协调复核修正

源码0c821ed的PR160复核发现附件合并范围说明遗漏（P2）；本轮只删除格式码并未授权删除该信息。新增单／多／无合并及空格、零值坐标用例先出现3项预期失败；最小补回原合并范围、起始值说明及元数据未知说明后，附件全14P、业务全31P通过。Word保留原网格和说明，不模拟物理合并。图形／指标代码未变，原局部ship不扩成附件视觉结论；documenter已复核。

修正检查点 `checkpoint/20261027-report-center-word-merge-notes`，base0c821ed7296fc20f725e6619272bc11e0c804502，新完整候选改feedback_02，Runtime仍pending。feedback_01保留不交付，其实际EXE健康和CHECK_COPY通过；首次helper因缺测试Qt5Test DLL启动失败保留，已只在helper旁补工具链DLL，不污染产品包。最终02同源UI样例和整本有限复核待验。0c821ed三项云端failure已核annotations，均因付款／消费额度未启动；不算测试执行。

任务：[Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100)。用户提供 Word、HTML 与三张截图，确认附件直接展示可编辑原表、不嵌文件。本轮不改算法、公共 reader 或独立原版报告。

## 来源与行为

独立分支 `codex/report-center-word-feedback-20261027`，起点 `90cede0ee2655374fc55b6dec54d4abe26095102` / `checkpoint/20261027-report-center-word-delivery`。Draft 目标 `codex/report-center-word-20261026`，叠加 PR159→158→157→155；不修改旧包，不合并。

1. 圆环采集画布和 HTML 中心标签的完整组合，保留中心分数与满分文字。原缺字属于导出缺陷，不再归为源报告限制。
2. 六项健康评分保留原生可编辑小标题；分数、权重及 CSS 条形图成为组合图片，保留零／满值和原颜色。
3. 财务指标卡成为可编辑的“名称：数值，本年累计名称：数值”段落，保留负号、精度、单位和源文字。
4. 仅综合报告副本删除用户指定的企业科目建议来源段、股权 `smart-tax-context` 整块。每项删除记录章节、种类、字数、SHA256；其他正文和独立报告保留。
5. HTML 附件去掉 Excel 格式码标注，日期、前导零、缓存及隐私规则保留。
6. Word 附件从同轮冻结的 worker／工作簿模型直接建立原生表格，完整展示各工作表行列、空格、数值及隐藏标记。PDF 复用既有识别表格模型。不嵌入文件，不经附件 HTML 转写；失败资料保留原因，缺模型明确失败。只有 Word 请求取得这份额外模型。

请求 token、授权 revision、输入指纹、取消和原子发布校验保持；导出持有冻结副本，不回读活动 GUI。客户原 Word 和 HTML 生成时刻不同，不充当同输入算法 oracle；对应 HTML 只作为组件内容与显示参照。

## 导出进程回收

早期真实取消曾约63秒退出，并有临时目录／QProcess 警告，原失败记录保留。模块私有 Windows Job 现管理本轮 Edge 进程树：挂起启动、入匿名 Job 后恢复，入组失败停止本轮根进程，正常／取消／失败均回收和释放句柄。不会按进程名结束用户浏览器，也不声称 OS 沙箱。Qt 持有进程和线程句柄，私有层只管理 Job。

依据：[Qt5.9 QProcess 实现](https://raw.githubusercontent.com/qt/qtbase/v5.9.0/src/corelib/io/qprocess_win.cpp)、[Microsoft Job Objects](https://learn.microsoft.com/en-us/windows/win32/procthread/job-objects)。连续三次实际取消仍遵守原15秒门槛，未放宽测试。

## 已执行验证

- 综合业务31P：原报告 oracle、章节状态、企业与期间、授权、PDF、附件及新增原表逐格对账。
- Word16P：正常输出、启动失败、终止根进程后拒绝入组、连续三次真实取消、原生附件绕过 HTML 哨兵及活动回调修改不影响冻结副本。
- 附件12P：日期、前导零、零／空值、公式缓存、隐藏行列、原生数据与格式码显示边界。
- 综合删文3P：仅两项指定删除，源副本及非目标章节不变。
- 最小真实采集七项信号通过：中心／圆弧、六评分图片、零／满进度及负利润／比率／零指标。原红例和修复绿例分别保留。
- 三组同源 HTML／WPS 共六图，固定源、快照、DOCX、PDF、生成器及图像哈希。fresh reviewer 检查三张用户截图、全部六图、40项哈希后，对三处组件给出 `ship`；小标题为原生 Heading4，指标为四个原生段落。没有借用旧 ship。

上述六图只证明局部修复。客户未提供原上传表格，不从客户 HTML 反造“原表直写已验”；直写另用匿名工作簿逐格核对。完整匿名样例另有 WPS 原生91页、35表、34图，目录物理第2页开始；与旧93页不是已证同输入，不借用旧分页视觉。整本视觉、完整候选及最终运行另行登记。Word 普通打印仍未验，不能用 WPS 或 NoPdf 代替。

## 检查点与回退

源码检查点 `checkpoint/20261027-report-center-word-feedback`，新 Runtime pending。旧 Word_01 完整包保留：source f902d8d26faf234b36322cd6a3a2935a54b8e090，manifest `0b62c41b32b95bab877151fda71e8114745d9665df0031cce459725ef609ebb3`，EXE `a60253e346113ec4fab71319790e120daf9870be0bad358294ecec8e7c3ee17b`。

新候选独立目录 `Caishui_20261027_report_center_word_feedback_01`，继承 Word_01 的资源、worker 和养老金503资料，分别记录程序／数据 source。私有证据留在新工作区 build，包外回执为 `C:/Users/22865/Documents/paseo/artifacts/report-center-word-feedback-20261027`；不提交客户文件或截图。下一步固定源码交协调复核生命周期，核定整本有限视觉范围，再做新旧完整包前后身份校验与原生页面测试，交内部试用。用户验收、合并、客户发布分别登记。
