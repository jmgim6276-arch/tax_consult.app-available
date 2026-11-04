# 报告中心单文件综合报告 · 2026-10-25

任务：[Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100)。固定起点 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943`，检查点 `checkpoint/20261025-report-center-integrated-html`，分支 `codex/report-center-20261024` → `main`。本页为模块源码阶段；[当前版本](current-version.md)中的旧统一02完整包没有本次功能。

## 用户结果与组合边界

报告中心不再用六个按钮跳往其他页。在同一页选择财报和进销项 Excel，按需手工填写股权，生成一份固定顺序的 HTML：财务、税务、进销项、商品周转、企业注销、股权结构。财报复用 Excel／文本型 PDF 读取，可用第二个文件补齐资产负债表与利润表；发票复用原明细读取，允许只提供进或销一侧；股权使用原身份、比例、GP及公司／合伙校验。

用户已明确：允许只生成已有资料的章节；缺章必须注明。财报与发票期间不同，分别标章期间，用户确认后允许生成。已识别的不同企业拒绝合并；名称未识别不会假称核验通过，混合资料时要求确认。页面选择的行业、纳税人、规模、地区是用户核对的参数，不是自动识别结论。

私有 `IntegratedReportGenerator` 暴露 Build／Publish：冻结资料、参数及授权对象／版本；调用原财税 Adapter、票据 importer／历史 HTML renderer、注销18项提取与 SmartTaxEngine、原股权入口。仅新增商品 HTML presenter，调用原 `invoice-turnover-worker.py` 的读取和 grouped_rows，不重算商品汇总。原版期初／期末库存空列不补造，未取得库存资料不生成周转天数。

每个原报告全文置于独立 srcdoc，保留样式、脚本、图表和完整正文；资源从已随程序提供的 qrc 转为 data URI，并保留许可。组合层仅加封面／目录、企业／期间与章状态。最终仅一份 HTML，不用外链依赖或报告跳转。窄视口原版固定宽图保留横向滚动，不以缩减图表内容适配宽度。

后台生成和保存分两阶段；取消、改参、文件内容变化、撤权／重新授权都拒绝旧结果。跨期间异步确认后再次检查快照。临时文件完整写入后改名，目标已存在不覆盖；成功自动用默认浏览器打开，打不开显示本机位置。目标模块权限逐章检查，未授权输入不读取。页面和引擎无需网络。

共享修改遵循[装配确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6384789524)：mainwindow仅构造/授权依赖，pro仅私有头与qrc登记；原 OpenReportEntry 的其他消费者、Adapter公共接口、全局QSS、旧worker和原算法文件保持原样。PRODUCT／DESIGN／工作流／代码总览仅更新本功能现役描述。

## 本机验证

Qt5.9／MinGW5.3 i686，business_engine Release，未加全局浮点参数。匿名合成夹具，未上传客户资料。构建/测试在本worktree的build目录内，完整命令入口由各 `.pro` 和测试文件保留；[摘要及哈希](evidence/report-center-20261025.json)绑定报告、EXE、样本、截图与日志。

| 检查 | 实际结论 | 本机证据（worktree相对路径） |
| --- | --- | --- |
| 完整业务源码构建 | 通过，不等于完整包 | `build/report-center-business/build-20261025.log` |
| 未改生产引擎回归 | 14P/0F | `build/integrated-report-test/results-03.log` |
| 固定随机严格全文对照 | 14P/0F；财务、税务、票据、注销、股权完整章相等 | `build/integrated-report-oracle/results-04.log`、`results-04/independent/` |
| 商品汇总原始单元格对照 | 8种条件通过，含0/负数/原单价文本/单侧/特殊字符 | `tests/integrated-turnover-test.py` |
| UI壳／业务原生页面 | 各7P/0F；生成、部分章、权限、取消、改参、两尺寸布局 | `build/report-center-ui/results-02.log`、下列native-tests.log |
| 离线浏览器功能 | 六章；24个ECharts实例+5个Chart.js实例，普通／窄两视口均0脚本／资源错误；全文高度可读；附加DNS拒绝后复测通过、0张新截图 | `build/browser-functional-02/result.json`、`build/browser-offline-final/result.json` |
| 工作流失败场景 | 11P | `build/report-center-workflow-tests.log` |
| 九项源码静态检查 | PowerShell7全部通过 | `build/report-center-pwsh7-static-results.json` |

生产14项包括全六章、财报单独／发票单独／仅股权、缺失与损坏资料、企业不一致、跨期确认及确认快照、目标不覆盖、授权对象/版本/取消、未授权不读文件、源文件变化、元/万元、零负债不适用、文本PDF、既有碎字PDF失败对照、资源及元数据转义。计数包含QtTest init/cleanup，不宣称14种独立业务场景。

复测入口：开发Python3.11＋openpyxl3.1.5执行 `tests/integrated-report-fixtures.py <新夹具目录>`；设置 `INTEGRATED_FIXTURES`、唯一新目录 `INTEGRATED_OUTPUT`，以及 `SYY_REPORT_RUNTIME_ROOT`、`SYY_EXCEL_PARSER_PATH`、`SYY_PDF_PARSER_PATH`、`SYY_PDFIUM_PATH` 为配套业务组件。Qt及MinGW bin加入PATH，Qt插件根和platforms分别设为 `QT_PLUGIN_PATH`／`QT_QPA_PLATFORM_PLUGIN_PATH`。在新build子目录运行 `qmake ../../tests/integrated-report-test.pro`、`mingw32-make -j4`，再运行release测试EXE并以 `-o <新日志>,txt` 保存结果。Oracle另在其build目录的 `oracle-src` 运行生成脚本，再给qmake加 `CONFIG+=integrated_oracle`；原生业务测试入口为 `tests/report-center-business-test.pro`，壳入口为 `tests/report-center-test.pro`。HTML功能测试用 `tests/integrated-report-browser-test.py --browser <Edge.exe> --report <实际HTML> --output <新目录>`；四图额度已满，后续不得自动加 `--capture` 或设置 `REPORT_CENTER_CAPTURE_DIR`。

严格全文测试使用 `prepare-integrated-oracle.py` 生成七个测试副本，固定 mt19937（含 chart compiler 的词云RGB）和时钟shuffle种子。生产七个对应源文件与起点逐字节无差异。原源保留静态随机分支、章节顺序和颜色缓存，因此独立原入口与组合入口在两个新进程从相同初态运行；不删除静态缓存或归一化差异。五个完整章比较不做正文/金额容差；商品章另作八种原数据单元格比较。该结论限本组参数/夹具，不是所有行业和主题等价证明。

## 首轮失败和复测

- 生产首轮 `results-01.log` 为10P/2F：直接跨调用全文比较受到原随机行为影响；Qt绘制合成PDF在资产负债表页输出碎字。`results-02.log` 11P/1F保留。初始两页PDF字节未留存，被下一轮夹具覆盖；该轮提取JSON和日志仍在。后续有封面的失败样本已冻结为 `results-02/pdf-qt-with-cover-failed.pdf`、`pdf-qt-raw.json`，不补称首样本仍存在。
- 标准CID文本PDF独立夹具保留原工作簿相同中文与金额，原reader的财务／税务／注销三章通过。另每轮保存 `qt-fragmented.pdf`，同一失败样本分别送原入口与综合入口：均报缺资产负债表，见 `results-03/qt-pdf-baseline.json`。它只证明该合成排版问题在原入口已有；没有通过改生成器隐藏PDF失败，也不扩展为所有PDF可读。
- 固定随机首轮13P/1F（词云RGB）；纳入第七测试副本后13P/1F（原tax静态初态）；同进程种子重置仍13P/1F。结果和差异保留于oracle的results-01/02/03。改为独立进程同初态后results-04为14P/0F。没有改生产随机数或放宽全文断言。
- 无头首轮保留 `build/browser-functional-01/result.json`：错误地要求原纯文字/表格注销章必须有图表。核对SmartTaxReports及独立原章后，图表断言仅适用于原本有图表的四章，注销仍检完整正文、金额、无错误、全文高度及整文相等；复测两视口通过。
- 本机Windows PowerShell5按非UTF8读取无BOM旧脚本导致3项语法／正则错误，首日志保留；改用已有PowerShell7直接执行同一原脚本，九项全部通过。未改原检查或声称旧main云端失败已修复。

## 视觉与工具限制

[一次最多四图确认](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6385152454)已用4/4，目录 `.impeccable/review/report-center-20261024/round1/`：

- `report-center-1248.png`：1248×828，原生文件区及底部动作。
- `report-center-1360.png`：1360×860，原生股权/参数区及底部动作。
- `html/report-1280.png`、`html/report-840.png`：实际未插桩单HTML，1280×900／840×900截图；功能探针记录的内容视口为1256×808／816×808。

已查看四图：中文正常，上传位可读，股权表和总比例显示，生成动作可见，HTML目录窄屏换行。原生保留Qt控件风格；原报告固定宽图在窄窗口需横向查看。局部复核disposition为ship至Draft内部审查，不代表用户验收或全部原章逐像素审查；未获追加捕获额度。

原生浏览器控制曾停止：可找到Edge窗口但无法可信确认当前URL，连接浏览器列表为空；底层原因未证实，没有继续盲控。隔离无头测试只打开已知匿名本机产物及新建测试profile，不连接用户浏览器/账号；CSP拒绝所有远程资源及连接，另以host-resolver-rules拒绝全部主机名复测，主机网络设置未改变。附加隔离复测的探针视口为1256×761／816×761，不新截图。截图使用实际原HTML。无头功能证据和原生Qt视觉证据分别记录。

## 运行、回退和下一步

现役完整包仍旧02，源码 `33b6de3b8532541433c8d59cef46ad1b3ce77f72`；manifest `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。未写旧包，回退使用整个旧目录；本模块源码回退起点a1f9671另建worktree。

本机报告引擎测试借用旧02的Excel parser／PDFium／Python和原商品worker，PDF parser使用报告模块的配套新worker（哈希在摘要），通过环境变量明确指定。未来完整包须带正确worker，不能只替换EXE。生成HTML是合成业务产物，不是新完整运行包或客户交付。

下一步核对远端检查点与Draft PR head及实际CI，由协调方安排配套完整包和用户试用。未验：干净Windows、全部行业/主题、更多XLS/PDF模板、扫描/OCR、综合PPTX和打印导出、全产品组合回归。历史整合67P/14F/4skip、main云端两项失败保留；新PR实际状态以远端为准。无规则/公式改动，无生产、合并或客户发布授权。

## 审查修复 · 2026-10-25

协调方审查PR155发现P1/P2，已在首head `afba7c875c7a38056ea97fa84a87fdbcbac2c758` 后补独立修复检查点 `checkpoint/20261025-report-center-review-fixes`；本节为当前修复结论，上文首阶段证据和原四图不改写。[本阶段摘要](evidence/report-center-review-fixes-20261025.json)记录新构建、源hash、夹具、红绿灯和影响面。

P1：`financialCompany/Period` 原先只在财税Review成功时赋值，并在独立注销读取前核对企业。仅smart-tax＋invoice授权，或缺利润表导致Review失败时，注销虽可生成却失去来源身份，异企业被降级为未知确认。原资产负债表解析器同输入能独立读到企业及2025-12-31，故不是名称规范化问题。修复从实际注销余额表调用原 `ParseCWTJ::GetZCFZB_Content` 取身份/日期，所有已知企业在注销后统一硬核对；期间确认按各成功章本身元数据。原解析器的未知占位名保持未知，不能当作已核验企业。

身份选表与原 `ClosureBalanceImport::Extract` 一致：`MapSheet` 依据表名及前15行标题识别named balance并排除利润/现金流量表；`Extract` 的 `hasNamedBalance ? !mapping.balance : mapping.cells.size()<2` 分支决定实际采用表。私有 `NamedClosureSheet` 只对齐该来源选择优先级，再用原Extract判断候选是否可供余额；不重算金额。有明确余额表时，被原流程忽略的无名附表不能提供身份。专用附表含另一企业的夹具先出现2P/1F，修复后通过；原Extract与原算法文件均未改。

P2：原Fingerprint遇到任一初始不可读文件返回空串，使有效发票/股权也全局退出。现在快照区分missing、not-file、unreadable/read-failed与readable内容hash（包括空文件hash），初始失败只使有关章节报错；其他可用章可保存。无权文件不进入checkedFiles，也不打开/读内容。Build结束和Publish前重新比较包含可读状态的快照：文件出现/消失、目录变文件、内容改变仍使整份旧结果失效；不把中途变化当作普通缺资料。

| 验证 | 本轮结果及证据 |
| --- | --- |
| P1/P2最小六行复现 | `build/integrated-report-test/review-fix-red-01.log`：2P/6F；metadata探针 `review-fix-probe-01/source-metadata-*.json`；修复 `review-fix-green-01.log`：8P/0F。均含init/cleanup2项 |
| 选表来源额外复现 | `build/integrated-report-test/source-choice-red-01.log`：2P/1F；最终通过见下行 |
| 原生产引擎完整回归 | `build/integrated-report-test/review-fix-final-02.log`：28P/0F，包括原12项函数/数据行＋新增14行/用例，另init/cleanup2项 |
| 冻结副本严格全文 | `build/integrated-report-oracle/review-fix-final-02.log`：28P/0F；仍为两个新进程同初态五章全文比较，无容差/归一化，商品沿用8条件原分组测试 |
| 原生/业务构建 | 业务EXE与壳、业务UI test重新编译；原生两构建 `review-fix-final-02.log` 各7P/0F，未设置捕获环境变量 |
| 新HTML离线功能 | `build/review-fix-browser-final/result.json`：六章、24 ECharts＋5 Chart.js、两视口零错误、0新截图 |
| 静态与工作流 | `build/review-fix-static-results.json` 九项PowerShell7通过；`build/review-fix-workflow.log` 11P；文档门禁在提交前重跑 |

新增用例覆盖financial无权/Review缺利润表两条路径的同/异企业、未知企业保持未知、实际选表优先级、初始缺文件/目录/可读空文件、初始缺票据、Build中文件出现/消失/目录转文件/内容改变，以及初始失败源在Publish前变可读；原授权对象/Revision、取消、改参、内容变更、目标不覆盖等旧回归保留。首阶段夹具未被覆盖，新夹具另存 `fixtures-fix-01`、`fixtures-fix-final`、最终 `fixtures-fix-complete`，旧红灯与过渡23P日志保留。Qt失败日志的qPrintable正文可能混用本机编码，原字节和hash保留，关键元数据另有UTF8 JSON；通过数只解析ASCII Totals行。

旧四图绑定afba及其EXE/HTML，只继续说明未改变的原生布局和HTML外壳。注销章期间显示由Review月份变成自身余额表日期，初始不可读资料现在输出章错误，这些显示变化本轮未新增视觉取证；无头功能不是视觉替代。4/4额度已满，未拍第五张图。源生成器和新HTML hash见本阶段摘要，不能把旧截图重标成新构建。

本修复仅私有组合层/测试及阶段文档，原七个源、公共接口、页面布局、全局QSS和金额算法保持不变。旧02包身份、用户/干净机/全模板/综合PPT及全产品未验边界保留。首head实际三项云端failure为GitHub付款/消费额度未启动（步骤为空）；新head云端状态以PR155和Issue100最新回执为准，不推定通过。下一步交协调方复核P1/P2；不自行合并或发布。
