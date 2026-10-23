报告模块原版本记录，完整保留自PR148固定557b82c；统一完整包身份以[current-version.md](current-version.md)为准。

# 当前版本与下次续做

## 2026-10-22：PDF复核修复桌面包 _02 已验证

Issue13／PR148；交付记录base／源码回退 `6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d`，本次文档检查点 `checkpoint/20261022-pdf-desktop-verified`。唯一桌面入口仍为 `C:/Users/22865/Desktop/财税报告测试.lnk`，现指向 `C:/Users/22865/Desktop/财税报告临时测试_20261022_02/program/caishui-report-test.exe`。用户原PDF重新生成的四份报告已保存在新版“报告输出／原PDF复核”各次导出目录，连同本地HTML图表资源复制并校验；原输入、旧 `_01` 和旧报告保留。

Runtime `verified:6bbc7608c6ec1bbd3b93dc9d9bcce4d43a030d5d`，对应 `checkpoint/20261022-zero-revenue-expenses`；其依赖解析修复为d19c185／`checkpoint/20261022-pdf-table-data`。Qt5.9／MinGW5.3 Release，business_engine＋report_test_entry，无account_client，配套同源码PDF worker。manifest SHA256 `b2195e2f264224a331c472f689327a4ba2a1e94fffb3743f184e9c35e985e6d6`；EXE `4ca9c08d6e6d079c8eb8aae531e45d775bf4582485544917a5d70e21ff265328`；PDF worker `369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d`。2560个声明文件在最终位置完成两轮实际输入导出后长度与hash全部匹配，快捷方式目标已核验。

Windows最终包：用户文本PDF与匿名Excel各完成校验、分析、财务／税务HTML／PPT四导出，均exit0。原PDF的53行资产负债表、32行利润表，共170金额单元格与业务模型费用／亏损均已私有核对；财务HTML 1.2负债总额／偿债／明细、1.3权益分析、零收入时费用表，以及实际PPT引用页金额均通过。匿名四报告名称、历史渲染、章节、CRC／XML通过。实际UI中文与分析结果页已查看；客户数据与截图未发布。见[PDF复核记录](report-pdf-recheck-20261022.md)及 `docs/evidence/report-test-entry-20261022/pdf-desktop-validation.json`。

这是临时内部测试包，20261018 _02完整产品、原ZIP、资料基线与完整运行回退均沿用下方身份。临时运行回退可选择完整 `_01` 目录（其中仍有本次已复现PDF缺陷）。尚未Office版式验收、完整原工具同输入逐页等价、合并或客户发布。下一步请用户从原桌面入口复测该PDF及其他报表；新增差异继续保留输入／选择／输出对应关系。远端PR head与CI交接另核，本地annotated tags与同名远端checkpoint分支分别核对，远端tag接口限制仍适用。

## 2026-10-22：零收入时费用明细恢复（源码，待封包）

Issue13／PR148；base与源码回退 `d19c185586f260d5004e7520bc65d0956190db40`，检查点 `checkpoint/20261022-zero-revenue-expenses`。HTML单侧组成独立列示并明确零值／不适用；PPT费用页不再被零收入删除。元／万元六场景红exit21→绿exit0、原明细72组合、普通四报告及真实合成零收入HTML／PPT验证通过。用户PDF再次完成四报告和170金额复核，HTML与实际PPT费用页数据存在。普通／临时业务构建通过。见[PDF复核记录](report-pdf-recheck-20261022.md)及 `docs/evidence/report-test-entry-20261022/zero-revenue-validation.json`。

Runtime `pending:checkpoint/20261022-zero-revenue-expenses`，已交付运行仍是下方 `_01` source75e3330。下一步从此精确源码封装桌面 `_02`，配套新PDF worker，在最终目录验证用户PDF和匿名Excel，保存新报告并更新唯一快捷方式。原始输入、旧包和原报告保留；尚未Office验收、合并或客户发布。

## 2026-10-22：PDF 负债／权益数据恢复（源码，配套包待更新）

Issue13／PR148；base与源码回退 `189bb09db9e03a9d92edfb1668ee81db8a0e0453`，检查点 `checkpoint/20261022-pdf-table-data`。修复PDF文字粘连、财务列错位、分离表头与换行总计。合成季度／年度、单位、调序、负数／零值、缺表测试通过，旧reader负向重放exit8；原输入53＋32行的170个金额单元格及费用／亏损全部复核，实际UI四报告exit0。三个Release变体编译通过，见[PDF复核记录](report-pdf-recheck-20261022.md)及 `docs/evidence/report-test-entry-20261022/pdf-parser-validation.json`。

Runtime `pending:checkpoint/20261022-pdf-table-data`。旧桌面 `_01` source仍75e3330，manifest、完整产品及回退身份见下方，均不覆盖。封包现在必须传入匹配的 `-PdfParser`。下一步独立修复零收入时费用组成被跳过的问题，再以新目录封装、验证并更新桌面入口；尚未Office验收、合并或客户发布。远端检查点采用同名分支，本地保留annotated tag。

## 2026-10-22：桌面单功能报告测试包已验证

关联Issue13／PR148。用户临时测试入口：`C:/Users/22865/Desktop/财税报告测试.lnk`，实际包 `C:/Users/22865/Desktop/财税报告临时测试_20261022_01`，也可双击包内“开始报告测试.cmd”。只进入财税体检，可上传Excel／文本型PDF，随包“匿名示例.xlsx”可先试用；输出归属包内“报告输出”。

包源码精确为 `75e3330647b9fddb96158e3ec60b93a4a061573f`／`checkpoint/20261022-report-test-entry`；本次交付记录base／源码回退同此提交，检查点 `checkpoint/20261022-report-test-desktop-verified`。Runtime `verified:75e3330647b9fddb96158e3ec60b93a4a061573f`仅指本临时单功能包。manifest SHA256 `87806eb360c8aee85b913622f3a7c65f547abbb4ba40a3c86e244b0ca34cff85`，EXE SHA256 `8cbb1e1fa61952bff08423acaefaca95164ac7be991fe978a78a26c34af6f235`，Qt5.9／MinGW5.3 Release，构建配置business_engine＋report_test_entry、无account_client。2560个声明文件在最终位置自检后长度／hash全部匹配，依赖来自原20261018 _02 manifest bd0ece29，含Qt、Excel／PDF worker、Python运行环境与十套PPT模板、许可材料。

从桌面最终位置以Windows平台执行真实匿名文件→校验→分析→四类显式导出，exit0；单工作区、七表、CRC／XML／名称、HTML与PPT等级一致性通过，快捷方式目标已核验。窗口中文与金额已视觉检查。自检输出放在工作区build，交付包“报告输出”保持空目录供用户测试。证据 `docs/evidence/report-test-entry-20261022/desktop-validation.json`。操作与封包方法见[测试入口说明](report-test-entry-20261022.md)。

这是内部临时包，不替代下方20261018 _02完整产品，未合并、未客户发布。整体报告修复前源码回退仍c957aa6前各检查点，完整运行回退保留Caishui_20261017_existing_fix_02。下一步请用户从此唯一桌面入口试用并记录输入／选择／输出差异；不自动合并或发布。远端PR head／CI交接另核，本地annotated tags与同名远端checkpoint分支均保留，远端tag写入限制仍适用。

## 2026-10-22：单功能报告测试入口（源码通过，桌面包待封装）

关联Issue13／PR148。用户要求临时单一报告入口，base／源码回退 `c957aa6f13fed7e1074f939ef9ee6f4fac406ffb`，检查点 `checkpoint/20261022-report-test-entry`。新增显式构建配置 `business_engine report_test_entry release`，只打开财税体检，绑定包内Excel／PDF解析器和原版PPT环境；输出归属测试目录“报告输出”。正常构建的默认入口与输出设置保持原逻辑，账号变体不启用此测试配置。本会话负责main／mainwindow／构建清单及Adapter可选输出目录接口。

临时入口和普通业务变体均编译通过；Windows原生UI实测匿名文件校验、分析、财务／税务HTML／PPT四类导出全部通过；验证单工作区、输出归属、七表、9.00／5.00万元、CRC／XML及等级一致性。上传与结果页截图已检查，中文可读，UI shell／Adapter源码检查通过。首轮自检QTimer引用了已离开作用域的路径，按值捕获修正后重测通过，诊断跟踪已清除。证据 `docs/evidence/report-test-entry-20261022/source-validation.json`。

Runtime `pending:checkpoint/20261022-report-test-entry`。下一步以此精确提交打包桌面临时入口、在最终位置自检并建立交付检查点。20261018 _02完整旧包及全部原始输入不覆盖，完整产品source／manifest／EXE和回退身份仍见下方记录。未合并、未客户发布。本地annotated tag及同名远端checkpoint分支，远端tag写入限制仍适用。

## 2026-10-22：报告三项修复及数据覆盖复核完成（源码／测试构建）

关联 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)、[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)、[PR148](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/148)。检查点 `checkpoint/20261022-report-risk-and-validation`，本阶段base／源码回退 `d8690124fd5448a471f9f36c95cefd1b604b4fdb`，全部修复前回退 `f17e00ad8fbfeb284d846c9f03949684f9353f79`。此前名称与明细两个阶段检查点保留。

报告统一名称、完整输入固定七表、保留真实负数／零值明细、财务PPT多明细续页已完成；本阶段按实际枚举统一PPT结论标题，覆盖原版／原生路径和续页，未改评分／阈值／计算。72种HTML组合、770份等级矩阵报告／1190结论页、133正文方案及245对整页XML比较通过；商业／混配四报告生成及严格等级检查通过，负向控制仍能检出原失败。业务引擎变体Qt5.9／MinGW5.3 Release编译exit0（未启用可选account_client），UI流程exit0。完整过程、额外模板装饰文字发现及未验范围见[修复记录](report-fixes-20261022.md)，证据 `docs/evidence/report-review-20261021/fix-validation.json`。

Runtime `pending:checkpoint/20261022-report-risk-and-validation`：未重新封装完整产品。已交付包仍为20261018 `_02`，source `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`，资料基线 `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`；隔离原包5564文件生成后全部hash未变。运行回退完整20261017 existing_fix_02。本地annotated tag及同名远端checkpoint分支；远端tag未上传，连接器无tag写入接口。PR保持Draft，远端head与CI状态交接时核对。下一步从此检查点封装内部候选，做Office及真实匿名工作簿验收；原模板复制的装饰副标题另列发现。未合并、未部署、未客户发布。

## 2026-10-22：明细覆盖与表格稳定（源码修复第二阶段）

关联Issue13／PR148。检查点 `checkpoint/20261022-report-details`，base／源码回退 `14647a2f6126f9758a3db3267f3e994037b75cca`。财务HTML完整输入的资产／负债关键表始终保留，实际存在的零值／负数关键科目保留在表、文字和柱图；缺少明细明确说明、不补零。财务PPT同步保留这些已有明细；资产明细超过9行按原样式续页，避免表格超出页面。

修改前真实PPT：负数-12.34万元未出现，资产表底端6983857EMU超过页面6858000EMU。修改后压力报告18页、负数／末行科目金额／零值负债可见，所有表格均在页面内。HTML实际源码接口的6主题×6说明×元／万元72组合通过，缺明细说明通过；四报告真实生成及结构检查4/4通过，普通财务／税务PPT仍17／23页。证据 `docs/evidence/report-review-20261021/details-ppt-before.json`、`details-ppt-after.json`、`tables-after.json`。首次续页试验因缺source快照失败、未发布部分报告，修正后重新编译与生成通过。未完成Office文字溢出视觉检查，也未把选择性关键科目分析声明为完整原始报表转储。

Runtime `pending:checkpoint/20261022-report-details`，完整产品包仍未替换，原包身份与资源基线同上一条名称阶段，运行回退仍完整20261017 existing_fix_02。本地annotated tag＋同名远端checkpoint分支，远端tag未上传。下一步按实际枚举修复PPT低风险标题，覆盖五模板、混配及续页，再汇总源码验证与候选状态。PR保持Draft。

## 2026-10-22：报告名称统一（源码修复第一阶段）

关联 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)、[PR148](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/148)。用户已授权实施，并要求先检查生成内容是否遗漏已有数据。检查点 `checkpoint/20261022-report-names`，base／源码回退 `f17e00ad8fbfeb284d846c9f03949684f9353f79`。

报告选择项、HTML标题／正文／页脚、PPT封面、新导出文件名及返回路径统一为“财务状况分析报告／税务风险评估报告”，内部类型ID不变。原始oracle样本保留原文；新名称属于用户授权的预期差异。Qt5.9／MinGW5.3 Release真实生成四报告通过，XML／CRC／类型／合成金额检查4/4通过，UI导出流程测试exit0，证据 `docs/evidence/report-review-20261021/names-after.json`。尚无Office视觉证据。

新增数据覆盖检查已复现：负数资产余额、真实零余额负债被明细筛选排除，模式1无两张明细表（36/36组合失败）。下一步修复这两张表的稳定显示和已有明细覆盖，继续检查PPT容量与风险等级。此阶段不宣称这两项已修复。

Runtime候选 `pending:checkpoint/20261022-report-names`；完整交付包仍为20261018 `_02`，source `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`，资料基线 `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。运行回退完整 `Caishui_20261017_existing_fix_02`。本阶段仅测试程序已编译，未重新封装完整产品。保留本地annotated tag及同名远端checkpoint分支；连接器无tag写入接口，远端tag未上传。PR保持Draft，远端检查交接另核。

## 2026-10-21：三项重点问题修复方案（方案阶段，程序未改）

用户已明确：低／中风险不一致，以及报告名称不统一、财务HTML五／七表变化是重点，需要对应修复方案。[实施方案](report-fix-plan-20261021.md)提出统一“财务状况分析报告／税务风险评估报告”；完整输入固定输出资产、负债关键项目表，说明模式仅影响说明文字；PPT低风险等级标题按实际枚举显示。补充澄清：原模式1把两张表改为文字列表，不能称为对应分析数据全部丢失。真实缺资料保留明确说明，不虚构零值补表。

本阶段起点／源码回退 `2eb1491093061f447646cc130bb866251894d53f`，发布检查点 `checkpoint/20261021-report-fix-plan-published`，在现有PR148保存方案。仅修改文档；本轮实际验证为源码边界、文档链接、变更范围和差异检查，未执行修复后测试。原失败及合成报告证据保留，未来按36种主题／说明组合、四类导出、五模板／混配／续页验收。下一步依方案写修复前断言并逐项实现、独立提交和建检查点，不能把当前方案视为修复完成。

Runtime继续维持 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，完整20261018 `_02`包、入口、manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`和EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`均未改；资料基线仍为invoice_fix_02 manifest `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`。运行回退仍为完整 `Caishui_20261017_existing_fix_02`。不合并、不部署、不客户发布；远端PR/checkpoint与CI状态在交接时另核。

本地初始方案提交 `e48dc352f1e8e2a6a9065d73f8c82fdf1d7968ba` 及标签 `checkpoint/20261021-report-fix-plan` 保留。普通Git推送因缺少本机认证未完成，已终止其交互凭据进程；方案通过既有GitHub连接发布。最终发布检查点使用新的本地annotated tag及同名远端checkpoint分支，不移动旧标签。连接器无tag写入接口，远端annotated tag仍未上传。

## 2026-10-21：财税体检报告复核阶段（发现等级措辞不一致，产品未改）

关联 [Issue13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13) 与 [Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。本分支 `codex/report-review-20261021` 从当前 main `ba1eb06f586c8e43546ca87f3655d2017514dc4c` 开始，只新增审计／产物检查脚本、证据和[复核报告](report-review-20261021.md)，维护本分支交接文档；产品 app 树、公式与评分未改。阶段检查点 `checkpoint/20261021-report-source-review`，源码回退为上述 base。下一步先确认同一数据 HTML“低风险”／PPT“中风险”是否属于用户反馈，再按同输入同参数定位其余差异；本阶段不修改风险术语。

Runtime 维持 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`，完整包仍为下文 20261018 `_02`，入口和资源基线未变。用户桌面同名 ZIP SHA256 `59ace4d001b4a8c63212701c58e5afe18586456a633318edb869db92b9f68114`，manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。原包、原仓和其他 worktree 保留。运行回退仍为完整 `Caishui_20261017_existing_fix_02`；复核文档不是新程序交付。

本轮实测：原 ZIP 16 文件映射和 175 处源差异范围；发布包 5564/5564 长度/hash一致、十模板齐全；两项 Qt5.9/MinGW5.3 Release 测试新编译并退出0，四类导出请求及合成四报告生成通过，财务/税务 PPT 实际显示17/23页。PPT生成后隔离包5564项仍未改写。额外严格等级检查实际退出1：同一税负率板块HTML低风险／PPT中风险，保留为未修复发现。五税务模板各27个候选部件含中风险，均无低风险。初次UI测试缺MinGW DLL的失败、修正PATH后通过及负向检查均留档于 `docs/evidence/report-review-20261021`；无截图、无Office视觉或完整原工具同输入等价结论。用户尚未提供其他具体偏差样例。

本机普通 Git 网络连接不可用；源码 PR 通过已连接 GitHub 发布。本阶段保留本地 annotated tag，并以同名远端 checkpoint 分支固定提交；连接器没有 tag 写入接口，远端 annotated tag 未上传，不能把远端分支称作标签。远端PR head、检查点分支与本地标签目标应在交接时逐一核对；CI按实际状态报告。不合并、不部署、不客户发布。

## 2026-10-18：统一交付入口（四模块＋六类报告中心）

[整合PR146](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/146)；[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。用户已授权合并固定PR142–145，移除视频课程，报告中心先接六类既有入口。文档检查点`checkpoint/20261018-report-center-verified`，base与运行源码`33b6de3b8532541433c8d59cef46ad1b3ce77f72`，产品app树`471c203f4cf2893ed5a740fed97080236634f7c9`。目标main，整合合并检查点`checkpoint/20261018-report-center-main`；最终远端合并状态及主线回归附于Issue93。下方记录均为阶段历史，以本入口为准。

本机完整包唯一入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`。manifest SHA256 `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE SHA256 `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。Release -O2/Qt5.9/MinGW5.3，无全局-ffloat-store；全部5564项资源继承invoice_fix_02清单124b8af7，缓存例外按相同原hash从existing_fix_02取回。新包运行验证另存证据，清单pending字段是封包时快照，未覆写其身份。

02健康exit0、仅系统PATH匿名安装exit0：149文库/1506合同，财务与税务HTML/PPTX生成通过；周转8P且缓存仍5ed0bda1；最新源码报告中心5P。实际START PID25400/包装进程6176均正常退出，响应/完整标题/本包Qt插件通过，2.291秒，0截图/无强杀。源码阶段已有跨模块44P、公司类型12P、股权收入11P、股权自动打开6P、票据queued5P、九静态检查；报告中心原生两尺寸2图无裁切。双轴独立复审无阻断，独立验包前后5564项核对记录见`docs/evidence/integration-report-center-20261018/final-package-02`。

01包因周转改写缓存被否决并保留；修复为Python隔离进程显式-B，非业务算法变化。旧套件初始行假设失效及测试重置后悬空指针失败保留；专用测试只重新查表，原断言不减。CI实查FAILURE，GitHub注释为付款/额度导致作业未启动，不能称CI通过。整合回归与用户验收分开；生产账号、干净Windows、全报告等价、R10完整恢复未完成。

源码回退固定`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`另建工作区，运行回退完整`Caishui_20261017_existing_fix_02`。原分支、工作区、包均保留；本次不清理、不客户发布。下一步先核对上述源码标签/PR/完整包身份，使用02包人工试用六入口并反馈具体模块问题；不再接入历史列表、归档或检索。

## 2026-10-18：统一包周转缓存修复（新候选待验）

当前源码检查点 `checkpoint/20261018-report-center-cache-fix`，base/源码回退70b523819e10086719501a76aaba42fc9a754d20。四模块与六报告入口范围不变。01完整包健康/安装通过、周转8P，但周转后sitecustomize.pyc由清单5ed0bda1…变为8d402349…，01保留作失败证据，不交付。嵌入式Python隔离模式忽略环境变量，周转进程补显式-B；重编生产EXE与周转测试退出0，修后8P且缓存hash不变。

02候选待构建与完整验证，Runtime pending。旧invoice_fix_02该缓存也已漂移，新包仅从existing_fix_02取清单完全匹配的同一文件（294字节/SHA256 5ed0bda1cff461bc6e80d3fffd97cefde27a7b317db53cc118b15cbece9013c0），其他资源逐项验证原清单；旧包不改。下一步02包health/安装/周转/实际START及前后全量hash，再合主线。旧主线回退2dfc08fda9b6a750fe7060828d6166358ebc8ce2。现役说明同步当前六入口及票据能力；不清理、不客户发布。

## 2026-10-18：四模块统一整合与六类报告中心（源码验证，完整包待验）

[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。用户“合并.txt”授权PR142–145固定提交整合，另明确移除视频课程、报告中心先接已有入口。本阶段检查点`checkpoint/20261018-report-center-source`，base为四模块整合435a554，公共起点e3d688191af15bfe8bcf53f588d16a1a5405b8f5；主线回退2dfc08fda9b6a750fe7060828d6166358ebc8ce2。四模块来源、六入口/输出/权限映射见[整合记录](REPORT_CENTER_INTEGRATION_20261018.md)。尚未宣称远端合main。

完整业务Release编译exit0；报告中心离屏5P/原生5P，两尺寸2张图完整；跨模块44P、公司类型12P、股权收入原生11P、股权自动打开原生6P、票据真实queued主窗5P，九静态通过。旧股权测试假设初始两行失效及专用测试重置后持旧表指针的崩溃均保留；后者仅修测试重新取表，产品未改。证据`docs/evidence/integration-report-center-20261018`，不称全部历史套件通过。

新统一完整包pending，资源固定继承invoice_fix_02 manifest124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5全部5564项，含PDF worker及周转worker/template。当前旧统一Runtime4796a156c58f162790ae065f26479a31c76e8ef5和完整existing_fix_02保留。下一步组新包、health/匿名财税四报告、实际START、资源全量核验，再合主线并更新唯一入口。R10、生产账号、干净Windows、统一包用户验收未完成；不清理、不客户发布。


## 2026-10-17：本机续开发与PPT缓存修复（本机候选已验证，待用户试用）

任务[Issue87](https://github.com/jmgim6276-arch/caishui-suiyue/issues/87)，源码起点/回退`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`。修复源码检查点`checkpoint/20261017-local-ppt-bytecode` / `4796a156c58f162790ae065f26479a31c76e8ef5`；本次仅补验证记录，交接检查点`checkpoint/20261017-local-development-handoff`，app树保持`6489fcd16b610af422fffae9e528729638f4ca43`。Qt5.9/MinGW5.3 i686、Rust1.88、开发Python3.11与PowerShell7已配置；原基线业务EXE全新编译，修复后增量编译及部署退出0。9项静态、原跨模块44P/0F/0S、Rust解析器3P/0F及release构建通过。仅修复原版PPT进程写字节码缓存：真实Execute回归修复前exit2、修复后exit0；公式/正文/UI未改。

Runtime已验证：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_existing_fix_02/START_ABSOLUTE.cmd`；运行源码`4796a156c58f162790ae065f26479a31c76e8ef5`，manifest SHA256 `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`，EXE SHA256 `2db5aa5ce1977101ef25a6c5e0d30119d3a9d56299842cd2f9adde868b10fdf6`，Release -O2、无全局-ffloat-store。资料、worker、PPT运行时和Qt DLL沿用原包声明文件，基线manifest `f35e8afcd85bf2aa216fb5a34cef0614aec411e76451eec67c545badb99b4b8f`；仅替换业务EXE并重建身份清单。仅系统PATH的offscreen健康/匿名安装验证均exit0，149文库/1506合同、财务/税务HTML/PPTX四报告通过，17/21页PPTX的CRC/XML及HTML资源存在性通过；导出前后5561文件全量长度/hash均通过。证据：本机`CaishuiDev/evidence/20261017/fixed-runtime-03`。原桌面包保持保留，运行源码e88d、manifest f35e8afc、EXE1ed9ad4d身份未改。

详见[本机开发与验证](local-development-20261017.md)。整包用户验收、干净Windows、原生界面人工试用和全部报告等价仍待验，历史已知问题未在本轮解决。下一次先核对本交接标签、PR head与上述manifest，再按现有问题逐项完善，优先复现个体户清除状态问题；不重做已验收模块。保持草稿提交，不合并、不部署、不客户发布。

## 2026-10-16：20个已验收模块统一整合

用户以《最终合并资料》验收20模块并授权合并；[整合PR138](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/138)已MERGED，交接head `d45c55db6ddd1f8300656cd9f8fdd2145265b325`，主线整合提交 `18a007b13973a941e5341b85d13b3e937ff8dc0f` / `checkpoint/20261016-next-integration-main`。20个模块PR117–120、122–137逐个实际MERGED、head与验收来源一致，20份原提交均为main祖先，完整列表见[来源清单](ui-redesign/integration-20261016/module-sources.json)。任务[Issue66](https://github.com/jmgim6276-arch/caishui-suiyue/issues/66)保持整体新包验收待记；下方各模块“待用户验收”属于历史记录，本轮模块验收以用户最终合并资料为准。

本次交接文档检查点 `checkpoint/20261016-next-integration-closeout`，起点/文档回退为18a007b，Runtime保持e88d。主线app树 `56f76c024ba052c5919d0b10f04900d3c81a1bfc` 与运行源码完全相同；合main后重新执行qmake/make成功、复用已验证对象（make提示Nothing to be done，并非全量重新编译），EXE hash不变；重新执行跨模块44P/0F/0S，PID释放。证据见[主线核对包](ui-redesign/integration-20261016/main-verification.zip)。共同业务起点仍为11d，整合前main回退a2dc605；源码恢复另建worktree，原现场保留。

完整business_engine Release -O2已编译成功（Qt5.9/MinGW5.3 i686，无全局-ffloat-store）。共享冲突按实际消费者合并；新增21场景×两尺寸A→B→A检查，修复税负率倒算成本页继承买车页样式。九项静态检查通过；原数值/全文断言保留。各模块定向与旧工资回归、失败分类详见[整合记录](ui-redesign/NEXT_MODULE_INTEGRATION_20261016.md)，不宣称全部测试通过。

Runtime：已验证新统一内部包 `C:/Users/10255/Documents/财税分析工具验收/财税工资_20模块整合_20261016_02/START.cmd`；运行源码 `e88dce922df6f819781d0f732bb259d8b3425b9b`，源码检查点 `checkpoint/20261016-next-integration-source`。manifest SHA256 `f35e8afcd85bf2aa216fb5a34cef0614aec411e76451eec67c545badb99b4b8f`，EXE `1ed9ad4d0afd8ada97d23540a89c1d007e26af1e83962842368b1459cbf7901d`，资料基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`。5561个声明文件全量长度/hash一致；唯一未列文件为测试启动生成的syylog日志。新包用户整体验收待记。

包身份阶段检查点 `checkpoint/20261016-next-integration-package`，起点/源码回退e88d，Runtime保持上述已编译源码。第二包在仅系统PATH环境健康exit0、149文库/1506合同及四份匿名财税HTML/PPTX安装验证exit0；17/21页PPTX的ZIP/XML及五配色跨页结构通过，不增加报告等价结论。实际START原生主窗口响应WM_NULL、正常关闭exit0，包内qwindows.dll路径/hash已核，所有测试PID释放。新增截图0张。首包缺Qt5PrintSupport.dll的exit3221225781失败保留；第二包补同工具链打印DLL/插件。下一步请用户试用本节唯一新包入口，统一新包验收结论登记Issue66；不重做已完成模块、不开新业务任务。

20261013_01旧包manifest/EXE hash再次核对不变；两份模板只在新包恢复。运行回退继续使用20261010_02整目录，旧包/其它工作树均保留。PR138远端源码检查实际FAILURE，逐项annotation为GitHub计费/额度阻止启动，不作通过。未部署、未客户发布、未清理。PR121养老金后台不在本20项授权中，未纳入、未启动。

已知限制继续可见：原冻结模块复现的个体户清除状态、居间社保测试初始报告状态、买车特定输入3px滚动，以及奖金39px额外压缩失败；旧跨模块测试部分仍要求新设计已取消的单位/私有字段。干净Windows、生产账号及所有报告完整等价未验。

## Issue 82 / 82-R2 参考布局修订（2026-10-16，待用户试用）

本分支仅劳务报酬（互联网），沿 [PR136](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/136)；起点及本阶段源码回退 `f6fd138e11b605a6d16e385f45e36862af55e48a`，检查点 `checkpoint/20261016-internet-labor-reference-layout`。统一现役包仍为下文20261013整目录，未覆盖、未合并、未客户发布。

按10月16日用户新图改为三列逐月输入、快捷填入、按月预缴与年度汇算两段；原版逐月表及汇算两段正文直接显示，原公式不变，固定元，社保/专项弹窗，220ms结果反馈动画。年度保存保留完整原始HTML；仅计算月度时导出月表，避免输出未经扣除确认的年度结果。修复隐藏任职控件切页残留。

完整业务Release编译成功，EXE SHA256 `7d19052c22b9c16aaf21127230475f91003b7ce96d77312717f93e5b14dbbd1d`。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_劳务报酬候选_20261016_01/START.cmd`；源码及清单由包内manifest绑定本阶段提交，Runtime `checkpoint/20261016-internet-labor-reference-layout`，不替代统一现役包。

七业务槽原生回归中六槽通过，新机械槽发现输入裁切，修后定向通过3P/0F/0S；最终弹窗/保存及两尺寸截图批次3P/0F/0S。年度原始42样本×两尺寸全文与文档边界通过，ABA输入恢复和控件唯一性通过。不是最终冻结全七槽重复执行，也不证明动画每帧及全产品UI通过。引擎15P/0F/0S、九项静态检查通过。

用户追加的首轮四图：两个主页面视觉失败，两个弹窗完整；后续明确追加的两张主图已执行并通过本机核对，年度文字重叠、输入边框裁切及外层滚动已修复。图标20px上限曾把同行输入压到20px，改图标垂直居中后实际24px、内容22px，达到字体19px和最小23px要求；Qt段落行高改用百分比。全部失败日志保留；截图额度已用完，不自动再拍。

最终包依赖健康exit0、PID2660正常释放；5527运行文件和2辅助文件逐项核验通过。运行源码`74488c4800e99c7c39caf30f49988a4153006430`，manifest SHA256 `8c46602b34751584f8c3cc58b769436fc0a072db49ca73af69f31bbdd7eeb009`；health凭证绑定同一源码/清单/EXE。源tag远端peeled与PR136 head一致，OPEN Draft，三个checks均FAILURE且annotation确认因账户付款/额度原因未启动，不称CI通过。文档收尾检查点`checkpoint/20261016-internet-labor-reference-handoff`；文档提交不替代运行源码，下一步用户试用该候选，未授权合并。此前匿名安装验证exit0，149文库/1506合同及财税HTML/PPTX四报告生成通过，来源为前一UI构建，缺UTC起止，不冒充最终EXE重跑或视觉等价。用户试用待验；offscreen消息框崩溃、历史全套UI基线失败、干净Windows未验仍保留。详见 [模块修订记录](ui-redesign/INTERNET_LABOR_20261014.md)与 [阶段证据](ui-redesign/evidence/internet-labor-r2-20261016.json)。

## Issue 82 模块开发阶段（2026-10-15，待验）

仅本分支互联网劳务页面，检查点 `checkpoint/20261015-internet-labor-inline-draft`；业务起点／源码回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`，PR 目标 main。统一现役包及下文验收结论不变。

本模块完成蓝白季度输入、固定元、社保及专项弹窗接入、内联结果宽度适配和旧结果缓存清理。当前完整业务 Release EXE SHA256 `47f0c3fd804688aa65ac0124c163ac9161ed111ec80042689f6da3f0434e2c4b`；候选暂存 `build/internet-labor-candidate-declared/START.cmd`。运行状态 `pending:checkpoint/20261015-internet-labor-inline-draft`，不得称为同屏可验收版。候选最终源码与manifest身份由包内清单记录。

本轮引擎定向15 Pass/0 Fail，正式字体/QSS无模态offscreen专属5 Pass/0 Fail；结构静态检查通过。完整包offscreen依赖健康、149文库/1506合同及匿名财税HTML/PPTX安装验证通过，不代表原生窗口或报告视觉等价。原生完整交互/固定尺寸测试待执行；offscreen弹窗崩溃、完整内容高度限制及基线5项失败保留。基础包两份报销模板hash历史差异已实核，未修改现役包。

下一步：核原生零截图结果，确认重复参数呈现选择，完成适用回归/完整候选后提交用户试用；不合并、不客户发布。详见 [本模块记录](ui-redesign/INTERNET_LABOR_20261014.md)及 [Issue82](https://github.com/jmgim6276-arch/caishui-suiyue/issues/82)。运行回退继续使用下文现役整目录。

包身份记录检查点 `checkpoint/20261015-internet-labor-package-record`，文档起点/文档回退与候选运行源码均为 `8cdc710878ec836d020e05f4fec50424129628f7`。实际独立入口：`C:/Users/10255/.paseo/worktrees/1j4cssp1/polite-ape/build/internet-labor-worktree/build/internet-labor-candidate-declared/START.cmd`；manifest SHA256 `4225eda997e916bdbde12611e21e058061310693cae0cd43126fa45c8b9d895d`，资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`，5527运行文件及2辅助文件全量长度/hash匹配。原生B02被自动策略在启动前拒绝，无具体原因、无PID/结果；仍为待验开发包。

本轮九个模块已按用户验收与合并授权合入统一主线。[PR103](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/103)已MERGED，交接head `6813ba981b20d9cc686b9cf6d71ed26fd80612fb` 的三个远端检查最终SUCCESS；主线整合提交 `d9677cca84f80dead0c98295f4bc3da38beeb213` / `checkpoint/20261013-module-integration-main`。PR104–113已逐项确认MERGED，模块原交接及阶段标签保留。用户授权记录见 [Issue52](https://github.com/jmgim6276-arch/caishui-suiyue/issues/52#issuecomment-6138929582)。仅内部开发交付，未客户发行、部署或清理。

## 企业注销算税界面（Issue #83）

- **R3当前交接（覆盖下方R3待排状态）**：文档检查点 `checkpoint/20261015-company-closure-reference-layout-verified`，运行源码为 `a7f07953145caef05dcbf17d5075b75e935a3580` / `checkpoint/20261015-company-closure-reference-layout`，本次文档更新不改EXE。独立候选入口 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261015_03/START.cmd`；manifest SHA256 `92DE4B39788EC01AFA85A083EFB581D653408C156E5309A616B25FF825D97A2E`，EXE SHA256 `3097B3C3CFFD1F66A7AB8E786CBB47D952BCE45DCAEB93B384213530B24C21E6`。5531运行文件/3辅助文件均核验，仅两份继承的报销模板hash不符，原声明与实际hash均保留，未伪装修复；清单runtimeVerification为打包时快照，后续实际运行凭证以下述记录为准。现役统一包不变，旧02明确用户验收不通过，新03视觉/用户验收仍未完成。
- 原生Windows零图功能槽 `I83-NATIVE-NOCAP-20261015-R3-B01`：2026-10-15 15:01:56.207–15:02:02.642 +08，PID45024，Qt8/0/0，真实uint退出0，正常释放、未强停、PNG0增量；清空取消/确认、旧万元归一、两尺寸三块/三列/无裁切、完整HTML逐字保存、错误输入和ABA通过。日志 `build/company-closure-ui-test/I83-NATIVE-NOCAP-20261015-R3-B01.txt` SHA256 `B624C928C8629C8EAB3C64932F4F078CBEE6FCDA4E9A608BD039FC2221258A62`。offscreen QMessageBox历史崩溃仍保留，不隐去失败。
- 候选START槽 `I83-CANDIDATE-START-20261015-R3-B01`：2026-10-15 15:07:59.903–15:08:02.863 +08，wrapper15244/候选19940；响应与非启动标题稳定2次，实际加载候选qwindows路径/hash匹配，CloseMainWindow正常退出、真实uint0、未强停、进程释放；PNG1330不变、syylog变化0，无导航/UIA。日志 `build/company-closure-ui-test/I83-CANDIDATE-START-20261015-R3-B01.txt` SHA256 `C2CC6DCFEC0DC3AE6484497D36CFEF9C7BBC9F4360C5A58459E90945B02AB2FA`。其他PID37024/45032/49996保留；31924在本轮验证前已不存在，本会话未关闭。以上只证明指定功能及启动/退出，不证明原报告全部等价或用户视觉验收。
- 当前下一步：用户使用候选03对照图二验收，绑定上述运行源码、manifest/EXE及PR135最新head；截图仍2/2，无新增自动视觉验证。缺失资料入口保持不可用。源码回退另建worktree固定11d49319；运行回退统一整合20261010_02整目录。a7f0795的三项远端checks为FAILURE、各jobs.steps为空，未执行源码检查；最终文档head的远端状态另按Issue交接实核。

- **2026-10-15 R3修正中**：用户明确候选02“验收不通过”，并要求“按图二布局重新设计修正”；下列历史“待验”不覆盖此新结论。图二现位于 `C:/Users/10255/Pictures/Screenshots/第二阶段/企业注销算税/屏幕截图 2026-10-14 210357.png`，SHA256 `BF62C98E8690CE1396A2140B9CF0BFCE7F3B961AD23AF6C8100DAED308C095A7`。本阶段检查点 `checkpoint/20261015-company-closure-reference-layout`，从 `02a9736d16ea622fe5747cafcd69fe23ca4543e0` 续改，业务base仍11d49319。原左右栏改为顶部导入与条件同排、资产/负债/所有者权益纵向三块、组内三列、对应组合计及底部操作/资料入口。保留原18余额、计算和完整HTML保存；三条资料原文映射尚缺，入口禁用并提示，不虚构资源。
- R3 Qt5.9 Release business_engine编译退出0，EXE SHA256 `3097B3C3CFFD1F66A7AB8E786CBB47D952BCE45DCAEB93B384213530B24C21E6`；仍是构建产物，尚未运行新候选。无截图非模态定向测试7/0/0，覆盖1248×828、1360×860布局/无裁切、固定元、完整HTML和ABA；新增清空确认/取消测试在offscreen插件崩溃，独立无业务代码QMessageBox最小程序同样退出`-1073741819`，原生验证待排，不能记为通过。中间布局失败、残留字段失败和崩溃证据保留在 `build/company-closure-ui-test/layout-r3-*`。截图预算仍2/2，未增加截图或自动导航；旧02包和运行进程保留。
- R3运行身份仍为下列旧候选02（用户不通过），新候选待原生无图测试与清单核验。源码回退使用独立worktree固定11d49319；运行回退沿用旧统一整合20261010_02整目录。下一步：按协调者新槽验证清空确认/取消，准备独立新候选并交用户对照图二试用；新布局尚未视觉/用户验收，不合并。

- 独立任务工作树 `C:/Users/10255/.paseo/worktrees/1j4cssp1/next-83-company-closure-ui`，分支 `codex/next-83-company-closure-ui`，固定业务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；PR目标`main`。源码阶段检查点为 `checkpoint/20261014-company-closure-ui`，回退仍为上述base。
- 此阶段把注销页面改为分组紧凑布局，固定元并保留原公式、原报告及保存内容；金额余额、条件、合计均保留。现役统一完整包仍是下方 `_20261013_01`，其source/manifest/EXE身份未改。独立用户试用候选为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：任务base `checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`；候选复用的现役包source `218e2d329171f54a4b756b75c89b1cad48f9b402` / manifest `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。清单把先前九模块验收保留在 `baseModuleAcceptance`，明确其只适用于旧模块；`fixedModuleBase=7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 是继承元数据，不是Issue 83任务起点。企业注销UI用户验收、候选整合验收均为false。5,531个运行文件与3个辅助文件均通过长度校验；仅两份既有费用报销模板SHA偏差保留，其余声明文件哈希通过。候选文件校验通过；B01启动探测失败保留，后续B02候选START启动/正常关闭探测通过（详见下文）；尚未完成原生视觉验收和用户试用。源码回退使用独立worktree固定base；运行回退为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02` 整目录。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2` 全产品编译成功，日志有1,281条既有源代码warning、0 error；当前工作树生成EXE 19,585,536 bytes / SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。产物在源码提交固定前仅为本机编译证据，不冒充完整候选包。候选START探测B02通过；页面视觉与用户验收待完成。
- 本轮离屏验证和共享套件失败／跳过详见[Issue #83](https://github.com/jmgim6276-arch/caishui-suiyue/issues/83)。企业注销页候选视觉截图仍为0；首次共享测试产生的22张通用PNG保存在忽略构建目录中且未清理。结果正文继续使用现有计算来源，不编造图二缺失文字；现有结果展示动画保留，未新增动画。若结果内容或最小字号要调整，需用户给出有效来源/边界。
- 本轮原生Qt功能槽（与视觉截图/候选整包启动分开）：B01平台键错误失败且保留；按协调者B02重新分配后，`I83-NATIVE-UI-20261015-B02`四个指定槽+初始化/清理为6/0/0，真实子进程exit0；进程释放，PNG变化0。随后 `I83-NATIVE-IMPORT-20261015-B02` 两个指定槽+初始化/清理为4/0/0，真实子进程exit0；进程释放，PNG变化0。两段均用Qt 5.9 Windows平台插件（QPA key `windows` / `qwindows.dll`），严格0截图/0capture，非全套回归。候选包用户验收和原生视觉验收仍待完成。
- 候选启动检查 `I83-CANDIDATE-START-20261015-B01`（180秒上限、0 capture/grab/截图）实际失败：2026-10-15 00:29:45 +08 启动候选PID 25796，窗口仍为“财税分析工具·正在启动”，runner未核实到已加载的候选 `qwindows.dll`；CloseMainWindow等待15秒未退出，最终仅强停本次自有PID，实际子进程exit `4294967295`，已释放，PNG增量0。不得将其记为运行通过。其他目录同名进程PID 37024保留。B01完整失败记录见Issue #83。
- 已修订忽略构建目录中的探测runner：响应窗口标题必须离开启动态、真实加载插件路径与哈希匹配并连续稳定采样；若 `.Modules` 静默漏掉目标插件也回退Toolhelp32Snapshot；所有等待共用160秒截止时间。PowerShell静态解析通过，runner SHA256 `AB9776F44E4A75716D305D9A88CF8B89EE5C55F9A3B35BEBADD847E6EC7A6A7F`。B02使用该runner通过受限START探测：PID 23732、HWND 48108106、响应稳定2次，实际候选插件path/hash匹配，CloseMainWindow正常退出，子进程exit 0，未强停，PID释放，PNG增量0、日志增量0。只证明候选入口启动与退出，不是页面视觉或用户验收；失败B01仍保留。
- 候选页面视觉槽 `I83-VISUAL-20261015-R2-B01` 于2026-10-15 00:50:11 +08实际启动候选PID 30920；候选启动及插件身份通过后，首个UIA定位中空元素结果被runner错误包装，触发null-valued expression。未导航到业务页、未调窗口尺寸、0截图；CloseMainWindow成功、实际exit 0、自有PID释放、PNG数量1330不变、包日志变化0；同名其他包PID 37024保留。视觉槽结束，失败不得用同ID重跑。完整运行证据 `build/company-closure-ui-test/visual-r2-b01-result.txt` SHA256 `299883C3AD36075284668370F8C1C178E65779FC870E7E9CF8B843A7AC8D9F98`。
- 候选无截图组合诊断 `I83-A11Y-DIAG-20261015-B01` 按协调者编号于2026-10-15 01:24:49.702–01:24:54.935 +08执行，自动导航到此停止。候选PID44772及worker PID37632均释放，runner总退出1（诊断失败）；候选真实ExitCode=0、正常关闭、未强停，其他包PID37024保留。UIA仅枚举候选根窗口一个节点（ControlType.Window/Win32，NodesExamined=1、截断false、未发现导航入口）；MSAA未遍历，`WindowFromAccessibleObject`在COM `System.__ComObject`转`Accessibility.IAccessible`时失败，名称/角色/状态均未读取。全程0截图、0交互、0业务值、候选syylog变化0。runner输出SHA256 `9DF12131F48F22B5339FCE67AB76ECA65C429EB87ED0827E2576E878B63F8142`；worker stdout/stderr SHA256分别为 `342FB02C5CE1703A7275FE8F527839CBCFA19F66ADFE7792FBB82C5EC485D910` / `525AC845C552C16341138BD587C6AD09D2DA6ED4A0E327E2E7E3B342E6DF0B8F`。最终runner `build/company-closure-ui-test/run-candidate-accessibility-diagnostic.ps1` SHA256 `1F7689AFB0E32341C35949365797FF28EDC6210D7006AB0FF4E7D773BA2E1689`，worker `build/company-closure-ui-test/accessibility-structure-worker.ps1` SHA256 `30BE8F99E5186781D33BAC57D00A4215D9A9771C348DEF4E01FE173BF908407D`。worker stdout/stderr已隔离到worktree下时段独立日志；句柄保留后实测退出码采集，离线 `cmd.exe /d /c exit 37`得ExitCode37且子进程释放。离线证据SHA256 `7365E3F47D82131DE047AB3014E0E654860A2CD933BCEA441C8EC047A72B73EB`。按协调者指示不再自动导航；视觉预算2/2耗尽，UI验收未完成。完整日志见Issue #83。
- runner已仅修正UIA空集合处理并增强下次诊断日志；新SHA256 `762B1E9279D8277FA15B4DC65F0EDE30667D04CF4D52AF4E1C3BBCD56841A199`。PowerShell语法解析通过；不启动应用的mock确认0匹配会明确失败，未生成图。当前截图历史按协调者记为2/2轮（首次共享套件的22张通用图计1轮，视觉槽失败0图仍计2轮）；Issue35旧注销导入对话框2轮×2尺寸单独统计。任何新候选视觉启动/截图都需用户额外批准及协调者新ID，本轮未重启。
- 候选完整包仍为 `C:/Users/10255/Documents/财税分析工具验收/财税工资_企业注销候选_20261014_02/START.cmd`：候选source `8a92adf9e8f005419eb9a5548e8c88af522f5db4`，manifest SHA256 `6E20172E3ADC52C6195FB863B10693081677E9A0645C52644B099C3282D15D02`，EXE SHA256 `AFEF660D0A724180CC9EDAC4724E00242B8F155E6B42E0406D042A77D03A7635`。现有候选运行身份未变；结果正文来源、最小字号及额外动画目标仍待用户明确，缺少来源时不编写新正文。用户试用时绑定确切候选、源码、manifest、EXE和PR head。新包不继承九模块整合包的用户验收状态。

## 唯一现役检查点与运行包

- 下一批固定基线（复用）：`checkpoint/20261013-module-integration-closeout` / `11d49319e2e39cd6be86ecff55def5d5366aa50e`，起点为已合入且本机重新验证的主线 `d9677cca84f80dead0c98295f4bc3da38beeb213`。收尾短期分支 `codex/module-integration-closeout-20261013` 的文档PR目标main；最终head／标签／checks和合并状态由远端及Issue52核对。不要把附注标签对象SHA当成提交SHA。
- 本次文档链接修正检查点：`checkpoint/20261013-module-integration-closeout-links`，起点／文档回退 `11d49319e2e39cd6be86ecff55def5d5366aa50e`。恢复模块工作流和历史收尾指向本文的两个锚点；Runtime与下一批共同源码基线不变，下一步核对PR114新head/标签/checks后完成主线文档交接。
- 文档PR的main合并使用检查点 `checkpoint/20261013-module-integration-closeout-main`，基点／回退为 `d9677cca84f80dead0c98295f4bc3da38beeb213`；Runtime `verified:218e2d329171f54a4b756b75c89b1cad48f9b402`，其实际提交由远端标签解析，只记录事实，应用源码与包不变。
- 当前统一内部包入口：`C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01/START.cmd`。
- Runtime运行源码 `218e2d329171f54a4b756b75c89b1cad48f9b402` / `checkpoint/20261013-module-integration-source`；manifest SHA256 `c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5`；EXE SHA256 `3b1ee5d9ce4975b007fa8f085d7a46ebcde14648d01a02cbf77492415b19371f`。文档／merge提交不冒充运行源码。
- 资源基线 `c0bc275b91b3ff8aa4385dcde658bce8b05620ef8dd652b4223c83a36f9a7d38`；5527运行文件、3辅助文件，包括Qt、PDFium、Excel/PDF workers、149篇文库、1506合同、原PPT环境、工资扣除／社保／最低工资JSON和补偿金帮助素材。
- Qt5.9 / MinGW5.3 i686 `business_engine` Release `-O2`，全局无`-ffloat-store`，原注销报告单文件例外保留。窗口版本仍0.2.0.914，必须用源码／manifest／EXE身份区分完整包与普通UI壳。
- 本机包内健康、安装及四类实际财务／税务HTML/PPTX验证通过，17页财务PPT与21页税务PPT的ZIP CRC、全部XML／关系文件及五模板逐页循环通过；所有已声明文件长度／SHA256匹配。隐藏进程实际创建主窗口、响应原生消息、正常退出。详见 [包级凭证](ui-redesign/evidence/module-integration-package-20261013.json)。
- 用户已验收九个模块；新整合候选本机验证通过，整合包用户试用验收独立待记，未推定客户或干净Windows就绪。

## 本次实际验证与限制

源码整合回归（Pass/Fail/Skip）：smart-tax-test 77/0/2；salary-measurement-test 51/0/0；salary-raise-test 12/0/1；multi-source-income-test 22/0/1；bonus-planning-test 13/0/1；monthly-employee-test 8/0/0；monthly-payroll-panel-test 6/0/0。真实匿名财税Controller 3/0/0、阅读10/0/0、状态／结果／票据链路退出0，9项静态检查通过。工资原oracle、完整HTML保存、单位、过期回复、54场景、年度／批量和真实鼠标补偿金／逐月导航保留。

PR103合main后再次重编完整业务和共享测试，退出0；主线应用源码树与Runtime `218e2d329171f54a4b756b75c89b1cad48f9b402`完全一致，EXE SHA256相同，完整共享回归再次77Pass/0Fail/2按需捕图Skip。见 [主线验证](ui-redesign/evidence/module-integration-main-verification-20261013.json)和 [整合记录](ui-redesign/MODULE_INTEGRATION_20261013.md)。Source checks、本机构建／运行、用户模块验收、整合包用户验收分别记录，不互相代替。

已修复整合发现的老板纵向splitter、退出横向策略恢复、年薪输入底部2px滚动；既有测试按已验收私有面板选择活跃控件，生成时间跨秒仅对齐唯一经过格式和运行时间范围验证的字段，其他HTML逐字比较。双轴评审Standards／Spec发现均已处理，无剩余范围或规范阻碍。

**保留限制**：奖金实际最小窗口通过，但再人为压缩39px的历史压力用例仍失败，本次复现且源用例／失败日志保留，不宣称原完整bonus套件零失败。未验干净Windows、生产账号和全部原报告等价；分享及票据未接入的其他三页不推定完成。本轮不追加截图或重置视觉预算。

## 新 Agent 恢复入口

九模块及协调PR104–113均已合入原整合分支，并随PR103进入main；准确冻结SHA／最终远端状态见 [收尾凭证](ui-redesign/evidence/module-integration-closeout-20261013.json)。PR112使用最新`5a04d86a0135b200ead7a61b8f9ad47b507ad787`，包括串页修复；旧9504及其包保留。旧PR98、PR101仍OPEN/Draft，PR102仍OPEN/Ready，目标为各自旧来源分支；其年度／财税／批量源码早已在7ed祖先内并已进入main，此次不重复合入或改动旧PR状态，它们不再是本批运行依赖。PR101历史三个FAILURE保留，不改写为成功。

本轮模块源码／PR103依赖已解除。本次文档收尾PR不增加业务或运行依赖，其最终状态核对远端和Issue52，不因旧待合入快照停工。新任务从上述固定收尾标签在独立worktree开短期分支，PR目标main，遵循 [模块工作流](module-development-workflow.md)，使用 [本轮可发给Agent的启动说明](module-agent-start-20261013.md)。原 `checkpoint/20261011-knowledge-closeout` / `7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9` 与 [2026-10-11启动快照](module-agent-start-20261011.md)仅保留已完成批次，不再作为新批默认起点。

## 直接协调与本轮队列核对

协调入口仍为原slick-emu Codex threadId `01a12aa2-26d9-7e82-ac21-46b022e4523e`，当前整合核验工作树 `C:/Users/10255/.codex/worktrees/caishui-module-integration-20261013`。此ID不是Paseo Agent ID；模块登记Issue精确范围后用`codex_tui.send_message_to_thread`直接通知，GitHub评论不会自动唤醒会话。已确认范围内继续工作，仅协调实质差异，不沿用历史等待记录。

## 回退与现场

源码回退可在另一个独立worktree使用合前main `fdef13c0a298ecf482fdf48739023ed418e01e12` 或原固定7ed；仅回退本次文档使用主线整合标签 `checkpoint/20261013-module-integration-main` / `d9677cca84f80dead0c98295f4bc3da38beeb213`。保留现有目录和未提交工作，不重写main历史。

运行回退用 `C:/Users/10255/Documents/财税分析工具验收/财税工资_统一整合_20261010_02/START.cmd` **整目录**，源码 `a69e2da8b21be0b051d036f2d3283ab1a45d2dbc`，manifest `cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5`、EXE `9aac3b72f38e7f4babacf3243ea29867223eed2105399498076e619c2290c3c4`未变。各模块候选、旧包、工作树、分支和测试输出全部保留，未清理；全局记忆／客户发行／部署不在范围。

交接时先核对本标签、远端PR/head/checks、Issue52与模块Issue，确认本轮已合入事实。后续新功能按其Issue与本固定基线另开任务；新整合包试用验收独立记录。全部历史快照见 [历史版本](current-version-history.md)。

## 个人代开发票模块阶段（Issue77，尚未完成）

- 本模块独立base 11d49319e2e39cd6be86ecff55def5d5366aa50e；分支 codex/next-77-personal-invoice；检查点 checkpoint/20261014-personal-invoice-foundation，Draft PR目标main。此为四区域基础接入，统一完整包入口及runtime218e不变。
- Qt定向测试工程实际编译、77 OFFSCREEN-N1无图功能6Pass/0Fail/0Skip；9组原正文/保存、月额与笔数、结果及旧回复隔离、模式/ABA/权限通过。offscreen字体目录warning保留，未验原生字体/画面；静态检查按实际凭证。
- Q3长正文滚动层级、原生弹窗与布局、完整共享回归、business_engine主程序与新完整包、用户验收均待完成。不能将本阶段称为最终交付。详见 [模块阶段](ui-redesign/PERSONAL_INVOICE_77_STAGE1.md) 与 [N1证据](ui-redesign/evidence/personal-invoice-n1-20261014.json)。
- 运行回退旧财税工资_统一整合_20261010_02整目录；源码回退另树11d。下一步先读取Issue77最新Q3裁决/协调回执，再核Git现场完成尚未验证的范围；本模块本轮截图0张、未启动视觉核验，历史预算不重置。两份报销模板漂移及统一未验限制保留。

### 2026-10-15 阶段测试包准备

- 检查点 checkpoint/20261015-personal-invoice-stage-package，base ad0fd8e8e67bef8ede81424a622ac843f8ed3b65；PR128继续Draft。业务代码仍为ad0；统一包入口不变。
- N6原生Windows弹窗测试实际4Pass/0Fail/0Skip、exit0、0截图。仅修正测试输入为年度证书，保留monthlySpecial为0断言。N2–N5 offscreen崩溃及B01失败均保留。
- 新阶段完整包：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_01/START.cmd；runtime源码ad0fd8e8e67bef8ede81424a622ac843f8ed3b65，manifest3a81f06377e3f76e927378b200cb12f6845e184a363e2305050da417f6a034a8，EXEae48df10cb682b0b0d7fe8d890d6c1a87aa3a384d7889f7bdf4d292c4c325b10。Qt5.9/MinGW5.3 i686 business_engine Release -O2，版本0.2.0.1015；5529声明文件匹配，依赖health exit0；原生正式主窗实际有响应并正常关闭exit0，但自动启动门槛因严格标题不符/插件未核实及52.9秒超预算失败（0截图、不重试）。长正文滚动/布局、资料链接/复制、完整共享回归及用户验收未完成。
- 新目录两份费用模板仅从固定回退包验证恢复，旧包保留；回退用统一整合20261010_02整目录。下一步交用户START.cmd做阶段检查；无滚动要求及完整验收继续待办。

### 2026-10-15 复制与资料入口续做

- 检查点 checkpoint/20261015-personal-invoice-copy-materials；base/源码回退 b51be62754893ed90b8ee0768f8c58962b291ca3。四区新增完整HTML/纯文本复制，清空后禁用；宿主刷新本场景资料并转接原权限/缺件检查，切页重建链接。
- 定向offscreen实跑8Pass/0Fail/0Skip、exit0；九项静态检查通过；完整business_engine增量编译exit0。证据见 ui-redesign/evidence/personal-invoice-copy-materials-20261015.json。本次未运行原生GUI或捕图；完整共享回归、长结果布局和最终验收未完成。
- Runtime暂保持原阶段包ad0/manifest3a81/EXEae48；新候选待打包验证。PR128继续Draft，远端检查因账号付款/额度而未启动，不是通过。
- 下一步：核新包身份与共享回归；用户明确结果框无滚动但整页可滚动，或整页无滚动并分页的选择后完成布局。原B01启动脚本标题/插件/总deadline修正仍待办；统一入口和旧包保留。

### 2026-10-15 第二阶段包与原计算回归

- 证据检查点 checkpoint/20261015-personal-invoice-package-02；base/文档回退 a3781db736696ba013cce10fbf512a0cb99a02d0；应用源码仍a3781db736696ba013cce10fbf512a0cb99a02d0。
- 新入口 C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票阶段测试_20261015_02/START.cmd。manifest 3b4094ddc6a9b86dfb9ce6d926293a6585e11bf44befa9a82b5ed9373d6a2a8f；EXE 6a3533fb6cac79760e5d13f0dc53fd03e464803de954ef0f050ba6f183f8ee75；5529声明文件匹配；包内offscreen health实际exit0。旧01及统一包保留；02仅阶段检查，非最终验收。
- 共享原计算/正文/54场景/边界/保存草稿选定15槽加init/cleanup，17Pass/0Fail/0Skip，exit0；含3564+8745原数值案例、1307原对话框正文、414优化器、924行业表、88工资表、269股权注销报告。不是完整共享UI套件通过。证据 ui-redesign/evidence/personal-invoice-package-02-20261015.json。
- retirementDateRegression无条件生成1张offscreen退休日期截图，虽已设置SYY_SKIP_CAPTURE仍产生；只归档为共享测试副产物，不作为77视觉证据。本模块截图0，未原生启动新包，B01历史失败保留。
- 下一步先核用户长结果滚动层级裁决，再完成布局、底部指定资料、原生启动runner及完整UI回归；用户未验收，PR128仍Draft，远端额度失败不能由本地成功替代。

### 2026-10-16 新参考图与底部资料链接

- checkpoint/20261016-personal-invoice-reference-links；base/源码回退42b9b823c305cefd956bd89252447bc93aa791be。新有效图105109.png SHA256 58012475762ff02e92fd9ab4a4fdaa9fda2dd0498a51ed01f9c32b542486c070；Issue77 R1.2评论6207015034记录。
- 按图接入六个底部入口：劳务合同、工资劳务差异、省税比较、如何开票、缺发票处理、8项证据链。资料缺失禁用，沿用宿主打开和权限检查；重复进入不重复连接，离开页面不响应。原配色和公式不变。
- 本轮Qt测试编译exit0；定向offscreen 8Pass/0Fail/0Skip，exit0；git diff --check通过。检测器仅提示原有3px圆角和#B4233F颜色，沿用当前主题不扩范围。未GUI/未捕图/未构建新的完整业务包；Runtime保持02包a3781db。
- 新图结果为紧凑正文，旧R3要求整份正文：已询问用户是否按图展示紧凑正文、保存与复制仍保留完整测算单；待答后继续结果/几何调整，尚未宣称布局完成。旧原生B01门槛与完整共享UI回归待办保持。
- 旧42b9b82及package-02标签已推送恢复；本阶段仍Draft。下一步核用户结果范围选择，完成其余布局与原生校验后交新候选。源码可另树回退42b9；02及旧包保留。

### 2026-10-16 紧凑结果与原生布局

- checkpoint/20261016-personal-invoice-compact-results；base/源码回退928a59aa6cf16f38bbd79bfb04e2a153c78c1b8c。用户已确认R3.1：结果栏显示参考图紧凑计算正文，保存/复制保留完整测算单；不再等待这项选择。
- 四区预览与完整HTML分离；经营所得/倒算复用原正文，预缴/汇算排列现有结果字段，税率档位元数据复用原GetLWBC_yjse，不增加政策阈值。完整保存字节、原正文9例、结果隔离保留。结果框按实际文档高度布局、正文14px；顶部说明伸展、汇算标签列加宽，底部资料菜单与六个直达链接同排。
- Windows原生全私有套件11Pass/0Fail/0Skip，exit0；含两弹窗及两个真实主窗尺寸1248×828、1360×860的整页滚动范围0/正文不裁切断言。business_engine Release编译exit0；本轮原生视觉第1轮2张已核看，无需第二轮修正。证据ui-redesign/evidence/personal-invoice-compact-20261016.json。初始布局失败日志和测试前提修正均保留，不放宽断言。
- 新候选待打包及实际启动，旧02包和统一入口保留，Runtime暂不冒充已更新。新增模块私有check-personal-invoice-start.py验证版本后缀、Toolhelp32/32位插件和总deadline包含退出，不使用旧无版本严格标题。
- 下一步按本检查点生成财税工资_个人代开发票紧凑结果测试_20261016_01，实跑health和原生启动，核manifest/EXE/head/tag后交用户试用。旧B01失败保留；当前自测不代表用户验收、全共享套件或客户发行。

### 2026-10-16 紧凑结果候选交付

- 交付证据检查点 checkpoint/20261016-personal-invoice-compact-package；base/文档回退 b53fe66895610072763a0d0c40cf63ee33f2299d；runtime应用源码仍 b53fe66895610072763a0d0c40cf63ee33f2299d / checkpoint/20261016-personal-invoice-compact-results。
- 本模块当前试用入口：C:/Users/10255/Documents/财税分析工具验收/财税工资_个人代开发票紧凑结果测试_20261016_01/START.cmd。EXE 98aef6e907d5fe3d7aab29f642e6c2af03f294bc3fa61f279ee3a19f3da3d6cd；最终manifest a7adc95b1914069bef2600fd2c1f9a235acfa134d4f97e48c5480819f57c25ce（写入本机验证记录后重算）。统一整合包入口不变，旧01/02整目录全部保留。
- 5529文件长度/hash匹配；包内health exit0；原生启动主窗有响应、版本后缀匹配、Toolhelp确认包内qwindows.dll路径及hash，正常退出exit0，总4.406秒含退出。运行脚本直接启动START对应同一EXE与工作目录；未把cmd外层退出当应用退出。原B01失败保留。
- 本轮原生私有11/0/0与两窗口布局/正文/截图核验通过；选定共享14槽+init/cleanup实跑16/0/0，含12309原数值及54场景，未重跑无条件截图的retirementDateRegression，不称全共享套件通过。九项静态通过。实际证据ui-redesign/evidence/personal-invoice-compact-package-20261016.json。
- 用户尚未验收；PR128保持Draft，不合并/发行/清理。下一步用户打开新入口检查紧凑正文与六资料链接；按反馈续改，源码回退可另树928a59a，运行回退用旧02或统一整合20261010_02整目录。

## 2026-10-17 开公司类型选择模块阶段（Issue91，独立候选待验）

- 固定base/源码回退 e3d688191af15bfe8bcf53f588d16a1a5405b8f5；分支 codex/business-entity-20261017，检查点 checkpoint/20261017-business-entity-inline，目标 integration/20261017-existing-functionality。PR140为已有基线依赖，PR121不纳入。共享范围由Issue91评论6233003101授权；协调会话01a14461-d238-7520-8213-166ec1adb15f。
- 紧凑蓝白输入、固定元、完整原分析正文内联与搜索/复制/保存已实现；引擎/公式/原输出不改。五项原教学动画缺素材，标签禁用并说明缺件，未称恢复。
- 最终原生10P/0F/0S、exit0、8.547秒，564原输出对照及21场景往返通过；两尺寸核图通过。截图2/2轮、4/4张用完，PID释放。九项静态检查及完整business_engine Release编译通过。原空路径警告可由独立原HTML浏览器复现，保留记录。
- 运行仍以上方existing_fix_02统一包为准；新完整独立候选待核验。当前自测不等于用户验收；原生保存对话框人工操作、干净Windows及全产品等价未验。详见[模块记录](ui-redesign/BUSINESS_ENTITY_20261017.md)。
- 下一步生成独立包、核对清单与依赖健康，申请0截图原生启动槽，再核远端PR/head/tag交用户试用；不合并、不部署、不清理旧目录。运行回退existing_fix_02整目录。

### 2026-10-17 开公司类型选择独立包交付记录

- PR143为OPEN Draft；应用源码395727106243328cee74c07ef3f05caba04aa2d8 / checkpoint/20261017-business-entity-inline。交接检查点checkpoint/20261017-business-entity-handoff补打包器与证据，应用不变；文档/脚本回退3957271，应用回退e3d6881。
- 独立试用入口：C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_01/START_ABSOLUTE.cmd。最终manifest 50adaf8df6d9550e8bb20929f9c8f3efb7471bd963e2e71518e54ecff8eea072；EXE 03c3ea37cc3e86d5929deee0a9446767a9fe2188cb3cf3517c31d915974023a7。统一existing_fix_02未替换，旧包全部保留。
- 5564声明文件全量hash/长度通过，CHECK_COPY实际exit0；包内offscreen健康exit0。0截图原生直启同EXE/cwd一次，版本标题/主窗响应/包内qwindows路径及hash通过，2.063秒正常退出exit0，PID4364释放；未实跑START脚本外层。初始漏拷贝启动脚本已补正，历史失败保留。
- 最终原生私有10P/0F、564原输出对照与21场景生命周期、两尺寸核图、九静态及完整业务Release编译证据见模块记录。远端源码三checks FAILURE，annotation为计费/额度阻止启动，不称CI通过。用户未验收，五项原动画缺素材；原生保存对话框人工操作、干净Windows及全产品等价仍未验。
- 下一步用户在智能算税→开公司类型选择试用并反馈；按原动画素材到位情况续做。内部候选，保持Draft，不合并/部署/客户发布；运行回退existing_fix_02整目录。

### 2026-10-17 开公司类型选择补充：行业面板及阅读放大

- 沿Issue91/PR143，从5f45eca59ae838e19424b6781ccfc1eb05818ff3续做。源码检查点checkpoint/20261017-business-entity-industry-preview。仅私有页面/测试/打包器及模块文档，旧共享接入不扩。
- 依用户录屏改为五组行业选择面板，保留47个原取值；正文15→18px，原图600→1200px且原比例，结果栏内部横滚，整页无新增滚动。公式/原全文/导出保持原样；五项动画缺素材继续明确。
- 本次离屏及Windows原生均12P/0F/0S，含564原输出与21场景往返；原生9.75秒exit0，PID24108释放。补充独立预算1/1轮3/3图已核，旧4/4不重置；不再捕图。完整业务Release增量编译exit0。详见[补充记录](ui-redesign/BUSINESS_ENTITY_SUPPLEMENT_20261017.md)。
- 新02完整候选待打包核验，暂不改变已交付01与统一existing_fix_02身份；源码回退另树5f45eca，运行回退01整目录。下一步完整包健康/串行0图启动及远端身份核验，再交用户试用；不合并、不发布、不清理。

### 2026-10-17 开公司类型选择补充02包交付

- 应用Runtime 343faa2cdb66e97219e2231d986ff9b8ff61cc24 / checkpoint/20261017-business-entity-industry-preview；证据交接checkpoint/20261017-business-entity-supplement-handoff仅文档，应用不变。PR143继续Draft、目标integration/20261017-existing-functionality。
- 新入口 C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_02/START_ABSOLUTE.cmd。最终manifest 6b99904e72c2a877cd18a07a1c4aa1dfd1eff389bcae644c1f39380d09a666f0；EXE c3207271ceec85defbcc8b84310accc735db0c97d9b067fd0a6b0a070ac1dafd。5564文件全量长度/hash及CHECK_COPY通过；health exit0、1.5秒；0图同EXE/cwd直启版本/响应/包内插件通过、exit0、2.078秒、PID15464正常释放；START外层未实跑。
- 用户录屏分组行业面板、18px正文和1200px大图已核；本次离屏/原生均12P/0F，旧4/4及补充3/3截图预算用尽。五原教学动画缺素材、原生保存对话框人工操作/干净Windows/全产品等价未验继续保留。源提交远端3 checks实际FAILURE，annotation为付款/额度阻止启动。
- 旧01及统一existing_fix_02清单复核未变，不覆盖、不合并、不发布、不清理。用户验收待记。下一步用户打开02入口→智能算税→开公司类型选择试用；运行回退旧01整目录，源码另树5f45eca；交接文档回退343faa2。证据见[补充记录](ui-redesign/BUSINESS_ENTITY_SUPPLEMENT_20261017.md)。

### 2026-10-18 开公司类型选择：图片适配小窗口

- 用户新要求替代上一轮固定1200px放大：按结果viewport扣文档边距等比例缩放，上限源图有效像素（七原图均855px宽），考虑DPR，不再超原图放大或横向拖图。18px正文、行业面板、原公式/全文/导出保持。
- 本阶段base/源码回退021943754168691eb013c1e032ef99814502011f，检查点checkpoint/20261018-business-entity-image-fit；沿PR143，私有页面/测试/打包说明/模块文档范围。
- 离屏全12P/0F，DPR2定向3P/0F，原生12P/0F、exit0、9.875秒/PID1680释放；含窄宽反复/重载/等比例/不超原像素/无横滚、564原输出与21场景往返。本补充1轮2图核对通过并用尽，旧4+3图保留不重置。完整业务Release增量编译exit0。
- 03独立完整候选待核验；当前已交付02及统一包身份未变。下一步完整包校验/健康/0图原生启动，核远端head/tag后交用户试用；运行回退02整目录。五项原动画缺素材、用户验收待记。不合并/发布/清理。详见[图片适配记录](ui-redesign/BUSINESS_ENTITY_IMAGE_FIT_20261018.md)。

### 2026-10-18 开公司类型选择图片适配03包交付

- Runtime 9f49690c10a9b2eb5832c848275fe58b8df8b804 / checkpoint/20261018-business-entity-image-fit；文档交接checkpoint/20261018-business-entity-image-fit-handoff，应用不变。沿Draft PR143/既定整合目标。
- 新入口 C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_business_entity_03/START_ABSOLUTE.cmd。最终manifest 51eba979e24857c5ef36227a00054bcd5f60d693143b95bc6932b504185d2af3；EXE 1ec6568aeac2b88048736fe3b8ef5a7722f61e0ad3c94cf0b3f15f6ae2fd1f0a。5564文件全量长度/hash及CHECK_COPY通过，health exit0/1.578秒，0图同EXE/cwd直启响应/版本/包内插件通过、exit0/3.110秒/PID24888释放；START外层未实跑。
- 新要求替代旧固定两倍图宽，图片适配viewport且不超原图有效像素，完整宽度可见、无横滚；18px/行业面板/原计算/保存不变。离屏12P、DPR2定向3P、原生12P均0F；FIT两尺寸2图已核且额度用尽。源提交远端3 checks FAILURE，均计费/额度未启动。
- 旧02及统一包清单复核未变；用户验收待记，原动画缺件及人工保存/干净Windows/全产品等价未验保留。下一步用户打开03→智能算税→开公司类型选择检查图片；运行回退旧02，源码另树0219437，文档回退9f49690。不合并/发布/清理。详见[图片适配记录](ui-redesign/BUSINESS_ENTITY_IMAGE_FIT_20261018.md)。
## 2026-10-17：股权分红转让算税嵌入页（Issue89，模块候选待验）

**本模块最终交接（覆盖本节下方待验过程状态）**：文档证据检查点 `checkpoint/20261017-equity-income-handoff`，运行源码保持 `539a46eee8f59eba670afb16839942479dbc3c7b` / `checkpoint/20261017-equity-income-page`，[PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144) OPEN Draft。新入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_01/START_ABSOLUTE.cmd`；manifest `590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c`，EXE `a3127fbe215e94db37cbba4bb737d6241b65b61d0d271e6c1af1b7fb6578de48`。新包仅替换业务EXE，5561声明文件组包及运行后长度/hash核验通过；统一existing_fix_02保留，未替代整批结论。

最终原生R2 11P/0F/0S、exit0、PID17724释放，两尺寸四态8图逐张通过，DPI96/DPR1；新增2/2轮共16图用完，历史2/2仍保留，R1失败证据保留。系统PATH/offscreen健康、149文库/1506合同、四报告安装验证exit0，HTML资源与17/21页PPTX结构通过。实际START原生0图启动2180ms，wrapper2456/app24468 exit0、正常响应关闭、包内qwindows路径/hash匹配、无强停。源码CI FAILURE且job无steps，不记CI通过；文档head在PR/Issue另行实核。详见模块证据及归档。本文档提交同时修复上一个提交本节末尾经过PS默认管道导致的中文问号，产品源码中文未受影响。

下一步请用户打开上述唯一新入口，进入“智能算税→股权分红转让算税”试用直接溢价输入、完整正文、另存和返回；自测完成，用户尚未验收。源码回退另建工作树固定e3d688191af15bfe8bcf53f588d16a1a5405b8f5，运行回退使用existing_fix_02整目录，不覆盖EXE。没有合并、部署、客户发布或清理。

本模块源码检查点 `checkpoint/20261017-equity-income-page`；起点/源码回退 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5`。任务 [Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89)，父 Issue88，目标分支 `integration/20261017-existing-functionality`；PR140 源码依赖已在起点内，不含 PR121。共享修改按协调回执限定 mainwindow.cpp 股权嵌入/返回/搜索接线，本记录仅末尾追加。

股权页改为主窗口内页面，按用户裁决直接填写转让溢价所得，横向单选/原股东图示/220ms箭头反馈；问号帮助隐藏，原完整正文立即进入结果栏，原公式、HTML另存及其他模块路径保留。162原文样本和18有效身份/模式组合覆盖；原生首轮10P/1F（测试文件框选名问题，OS退出码未取到），保存定向修正后3P/0F、exit0；最终布局离屏3P/0F，跨模块44P/0F、九项静态通过。业务 Release -O2 编译成功，无全局-ffloat-store。新增截图已用1/2轮共8图，原历史2/2保留；最终视觉轮待协调排队，完整包待生成核验。

Runtime仍为本文件顶部统一 existing_fix_02 整包（源码4796a156c58f162790ae065f26479a31c76e8ef5、manifest5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3），不以构建目录冒充交付；候选状态pending。原补充动画资源缺失，仅恢复选择图示反馈；不自编参考资料。不宣称全部报告等价、干净Windows或用户验收。详见 [模块证据](ui-redesign/EQUITY_INCOME_20261017.md)。下一步完成最终原生轮及新包身份/健康/启动验证，提交草稿PR供用户试用；运行回退仍用existing_fix_02完整目录，不合并、不发布、不清理。

## 2026-10-17：股权补充R6–R9（新02候选待生成）

[Issue89](https://github.com/jmgim6276-arch/caishui-suiyue/issues/89)/[PR144](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/144)继续，起点fb4bd4fce763968baf172f3c47a386e5a7d528fb，源码检查点checkpoint/20261017-equity-income-supplement。删除顶部返回/底部说明与个人股东分红页签；结果仅界面隐藏参数尾部，正文16px、蓝标题/绿数字，原文公式/完整HTML导出保留。旧dividend搜索显式转到个人→有限公司分红模式，普通入口草稿、侧栏/Escape保留；共享回执限定原dispatch范围。

本次离屏10P/0F、原生全套11P/0F/0S、exit0、PID24416释放，9502ms、0图；162原文/18组合及旧个人分红数值对照，跨模块44P/0F、九静态、完整业务Release编译通过。新截图追加待用户答复，历史2/2与上一版新增2/2不重置，本次视觉未验。详见[补充记录](ui-redesign/EQUITY_INCOME_SUPPLEMENT_20261017.md)。

Runtime仍为旧01候选539a46e/manifest590e087aef83fcd5cd575dfc10cf238092c1795fd35e45b28b7986292ce6f51c，旧01及统一existing_fix_02均保留。新02状态pending，下一步独立组包/身份健康及实际START验证后交用户试用。源码回退fb4bd4f另建工作树，运行回退旧01完整目录；不合并、发布或清理，不记用户验收。
**R6–R9最终交接**：检查点checkpoint/20261017-equity-income-supplement-handoff，Runtime保持f2efcaa262ec17ae9b26680c3616bec090d0ab7b / checkpoint/20261017-equity-income-supplement。唯一新入口C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_equity_income_02/START_ABSOLUTE.cmd；manifest aecab9edce75ac8aed37b62359817ba0488a4d222339c79e6b50322a4c36e9f8，EXE6b94a19f25acc5957f804f31ec9ae8212519508f2e833f1e34b4fc08b5f8564a。5561文件组包及实际运行后全量校验通过，系统PATH/offscreen健康exit0；实际START wrapper2488/app25568 exit0，2647ms，正常响应关闭、包内qwindows路径/hash匹配，0图、无强停，PID释放。

本次原生11P/0F、跨模块44P/0F和九静态通过；新增截图未获答复，本次没有视觉通过结论，旧历史2/2与上一版新增2/2不重置。证据见补充记录及equity-income-supplement-20261017归档；旧四报告证据不冒充本次重跑。源码CI FAILURE且job无steps，最终文档head在PR144/Issue89另行实核。旧01、统一包及输入保留，下一步用户打开新02入口试用这四项调整；未合并、发布、清理，未记用户验收。
## 2026-10-18：股权结果去包装标题R10

沿PR144/Issue89与591d84b288f096841d5f4b64489c75fa4a537957续做，源码检查点checkpoint/20261018-equity-result-body。仅结果栏开头隐藏用户指明的标题、复核提示及“原版计算过程与说明”；原正文公式数字、16px绿色数值、完整HTML导出及R6–R9保留。私有呈现/测试变动，无共享产品修改。离屏10P/0F（162原文、18组合及其余正文逐字比较）、ui-shell静态与业务Release编译通过；原生及新03候选待验，不新增截图。

Runtime仍为02候选f2efcaa262ec17ae9b26680c3616bec090d0ab7b，03为pending；02与旧包/统一包保留。详见补充记录R10节。下一步集中0图原生保存及03实际START，核身份后交用户试用；本阶段源码回退591d84b另建工作树，运行回退02整目录，不合并发布清理。
**R10最终交接**：checkpoint/20261018-equity-result-body-handoff，Runtime17c5a78a7c7bd5bd19caf5461ebcea2553378c6e / checkpoint/20261018-equity-result-body。新03入口C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_equity_income_03/START_ABSOLUTE.cmd；manifest2e4cf2b124a2b8ecdd518e9857027382fb7daa7c2d2efb93dc2dbc8942a31025，EXE993053217ef579f3d15918e60154a090930f9128ba6890b5aeba2f9891732b28。5561全量核验及健康exit0；原生11P/0F/0S、PID12156 exit0；实际START wrapper21912/app22940 exit0、响应/plugin匹配、正常退出，分别8707/2234ms，无强停、0图。证据在equity-result-body-20261018归档，本文档不改运行源码；远端head/tag/CI状态在PR144/Issue89实核。旧02和统一包保留，下一步用户用03试用结果正文；本次无新增截图视觉结论，不合并发布清理，不记用户验收。
## 2026-10-17：Issue92 票据处理阶段1（独立分支，未整合）

检查点 `checkpoint/20261017-invoice-processing-stage1`，固定起点/源码回退 `e3d688191af15bfe8bcf53f588d16a1a5405b8f5`；目标 `integration/20261017-existing-functionality`。进销项参考布局、交易对方映射与独立清空修复；复用 PDFium 新增私有票据 PDF 合并适配。实际适配器、原发票报告、财税/票据状态及 PDF 生命周期定向回归通过，business_engine Release -O2 已构建。详见 [模块阶段记录](ui-redesign/INVOICE_PROCESSING_20261017.md)。

Runtime 仍为现役 `4796a156c58f162790ae065f26479a31c76e8ef5` / existing_fix_02，manifest `5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3`；本阶段完整候选 pending，打包后另记实际身份。OFD、报销单/明细导出、传统电票、工资条、商品周转报告未完成，四页未全部恢复；用户验收与原版全文等价未验。下一步核对独立候选包清单并试用，缺失功能继续依据原源码/接口补齐。不合并、不替代现役包、不客户发布。
Issue92补充检查点 `checkpoint/20261017-invoice-processing-package-prep`：源码app树与阶段1一致，原生R2局部4图/0F/exit0，2轮额度已用完；修复私有打包脚本并发建目录路径校验问题。Runtime仍pending，现役existing_fix_02身份未变。下一步新目录完整候选校验，不能使用失败01/诊断02目录。
## 2026-10-17：Issue92 候选03交接（仅本模块试用）

文档交接检查点 `checkpoint/20261017-invoice-processing-handoff`；Runtime源码 `43ca76834c066611522a3c23867ab4c4c55d23cd` / `checkpoint/20261017-invoice-processing-package-prep`，app树与阶段1相同。唯一新入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_invoice_stage1_03/START_ABSOLUTE.cmd`。

manifest SHA256 `f0da02bd36ac4194fea4145d3111ddaccbd0f13438a078b60d1b3779a1949b17`；EXE `f7df184ebb99f7738b91ef6131bc0148cb7a6f1582bc14802f464f9ae7c14d16`；PDF worker `e50ba27d230de333f639eded24ce331944fb91b460f0d076d39ff8c78c35cdea`。继承existing_fix_02完整依赖，新增worker，运行后5562文件完整校验exit0；健康/匿名安装验证exit0，149资料/1506合同、财务税务HTML/PPTX四报告通过，包内PDF11项通过。构建Qt5.9/MinGW5.3 Release-O2无全局ffloat-store。证据见模块目录package；原生R2局部0F/exit0，截图预算2/2用完。

[PR145](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/145)为草稿；43ca768远端Source checks实际failure、job无steps，本机验证不等于CI通过。用户未验收，主窗完整操作/生产账号/干净Windows/全部原报告等价未验。未恢复OFD、报销单/明细导出、传统电票、工资条和商品周转报告。回退仍existing_fix_02整目录（旧manifest5801454a…未改），源码回退固定e3d6881另建工作树。下一步试用03候选的进销项/PDF链路，依据原源码和接口继续补齐缺功能；不合并、不部署、不客户发布。01失败包、02诊断目录均保留且不可作为入口。
## 2026-10-18：Issue92 补充修复（候选待绑定）

检查点 `checkpoint/20261018-invoice-import-layout`，起点/源码回退86a1273cc62dafca0f9942645fbb39aba4dc0593。用户新要求整页无滚动覆盖旧允许整页滚动；选Excel后空白已复现3F，拆出独立单侧预览queued链路后主窗实测通过，原完整报告参数/双文件门槛不放宽。四批量操作分区恢复，缺接口项明确置灰；行业和报告动作紧凑排列，其余原参数/完整报告在独立窗口。

真实主窗queued导入/报告/两尺寸无滚动与权限代次共5P0F0S，原财税queued3P0F0S，原状态/HTML/PPTX/金额/PDF两宏回归通过。详情[补充记录](ui-redesign/INVOICE_PROCESSING_20261018.md)。本补充单独原生1轮4图，历史2/2不重置。当前Runtime仍为旧候选03源码43ca76834c066611522a3c23867ab4c4c55d23cd；新包pending，未把本次源码冒称已交付。下一步完整包和实际启动核对后交用户试用；OFD/报销/明细导出/电票/工资条/周转原功能缺口仍保留，不合并/发布/清理。
## 2026-10-18：Issue92 新候选 invoice_fix_01

本节取代上节pending状态。Runtime源码`5545109c6d35ccbd279d73361e7b6676d5108e0e` / `checkpoint/20261018-invoice-import-layout`，入口`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_invoice_fix_01/START_ABSOLUTE.cmd`。manifest `9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4`；EXE `76e3107c654af00932df184c2c40ad421f14cbd803e97e1f34326181919a480a`；worker `e50ba27d230de333f639eded24ce331944fb91b460f0d076d39ff8c78c35cdea`。全5562文件、精确包健康/匿名安装、四报告验证通过；完整主窗两尺寸原生4图已检查，无外层滚动及操作区裁剪。原生图后报告弹窗关闭修补由最终5P0F验证。源码5545109 Source checks实际failure，不称CI通过。

文档交接tag `checkpoint/20261018-invoice-fix-handoff`，Runtime绑定前述5545109。旧stage1_03及existing_fix_02保留。用户真实Excel/生产账号/干净Windows/全部原报告等价与最终验收待记，缺原功能列表不变。下一步用户试用单侧Excel导入与固定页面布局，依据原接口继续补齐缺功能。真实START启动结果见[补充交付记录](ui-redesign/INVOICE_PROCESSING_20261018.md)及package-fix-01/start-native.json。

实际START最终B03已通过：主窗标题含v0.2.0.914、响应及本包qwindows检查通过，app2584/wrapper20012释放，exit0、2592ms、无强制结束、0图。B01启动画面过早关闭及B02缺版本后缀的脚本失败均保留，最终证据`package-fix-01/start-native-b03.json`。不等同用户验收。

## 2026-10-18：Issue92 R7/R9 原进销项报告恢复（新包pending）

检查点`checkpoint/20261018-invoice-original-report`，基于93c03714。恢复只选行业、至少一侧Excel生成原CJxxtj HTML；移除票据额外参数核对按钮，财税四参数不变。同输入实际adapter与用户本机原版25标题/正文、12表全部单元格、15图series/轴数据一致，原随机外观及PPTX等价不在结论内；匿名12项、完整主窗5P0F、原财税3P0F、状态测试通过。见[原报告阶段记录](ui-redesign/INVOICE_ORIGINAL_REPORT_20261018.md)。

Runtime仍invoice_fix_01（源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4），新候选pending；旧包/失败/截图预算保留。回退93c03714。下一步商品周转原表接入及批量能力验证后打独立新包；不合并发布，用户验收待记。

R7/R9源检查补记：首次提交2833fe0新生成原报告适配文件带CRLF，git diff --check把CR标为行尾空白；命令未阻止提交。追加检查点`checkpoint/20261018-invoice-original-report-lf`仅统一这四个新文件为仓库LF，ignore-space-at-eol差异为空，无逻辑变化，源码字符契约不变。Runtime仍invoice_fix_01；下一步R8。

## 2026-10-18：Issue92 R8 商品周转恢复（新包pending）

检查点`checkpoint/20261018-invoice-turnover`，基于/源码回退7d1e0c134acea83745f252e3caddbdde1a49b0d4。恢复四键/两项展示设置及原模板Excel导出；同输入原表191行全表值和类型一致，其他ZIP成员未变。匿名1000行等通过，私有panel8P0F、主窗5P0F，Release构建通过。见[阶段记录](ui-redesign/INVOICE_TURNOVER_20261018.md)。Runtime仍invoice_fix_01：源码5545109c6d35ccbd279d73361e7b6676d5108e0e，manifest9b4a1120f5df41d010538da96282afed6d208acfc8a4867b1c3f4c4a7108eda4；新候选pending。下一步独立完整包验证后交付R7/R8/R9，R10缺口保留；不合并发布，旧包和失败证据保留，用户验收待记。

## 2026-10-18：Issue92 invoice_fix_02 完整候选交付

交接检查点`checkpoint/20261018-invoice-fix02-handoff`，基于adea45c0a06a14f4080a6e23997d2deabb2f7974，仅文档与证据。Runtime仍绑定该adea45c / `checkpoint/20261018-invoice-turnover`。入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_invoice_fix_02/START_ABSOLUTE.cmd`；manifest `124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5`；EXE `c8b6189b003d32e722247fc097bd99cbeca7ba34c14d27b70a007094df25798f`。完整5564文件校验、精确包健康/安装/财税四报告、包内Python -I -S匿名周转8P0F通过。实际START B01：12900/5024均释放，exit0、2318ms、forced=false、0图，标题/响应/qwindows通过。

本次交付R7/R8/R9：原进销项HTML、行业+单侧生成、周转设置/原表Excel；R10报销/明细识别导出/PDF图片/OFD等仍未接通。真实报告与表格仅本机核验，未上传客户数据。Source checks在adea45c实际failure、job无steps，本机结果不替代CI。用户验收/生产账号/干净Windows及所有格式原版等价待验。证据见[周转阶段及完整包](ui-redesign/INVOICE_TURNOVER_20261018.md)。回退源码adea45c前的7d1e0c1另建树，运行回退整个invoice_fix_01（5545109，manifest9b4a1120…eda4）；旧包与失败证据保留。下一步用户试用fix_02的进销项与周转导出，R10待原接口继续恢复；不合并/部署/客户发布/清理。
