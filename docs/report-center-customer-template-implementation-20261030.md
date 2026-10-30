# 客户模板实施与验证

Issue103，用户已批准第二版与全Sheet补充。起点dd28ffa0de4246526c6a1eb4cf5dd7c31c9c71f8，PR162仍叠加161及前序；本阶段不合并、发行或托管分享。

## 实现与需求映射

| 需求 | 实现 |
| --- | --- |
| 六类上传、任一入口识别整本 | 总入口与六行菜单统一调用batch，同一次读取全部Sheets；内容归类，不以入口裁剪 |
| 财税共用 | 同一balance/profit版本进入既有Review，按勾选Export；科目建议沿用balance期末原引擎 |
| 五组只控制正文 | 请求冻结五个标志；汇总/财务、健康/税务分别随组筛选，附件独立保留 |
| 附件完整 | cashflow/ledger/辅助Sheet及非分析版本保留；发票11列、其他源格沿用；不嵌原文件 |
| 少操作、冲突才核对 | 正常自动关联；仅所选正文需要的balance/profit版本冲突；现金流/余额不强制选一份 |
| 权限与失效 | 单模块必须显式文件；已知混合未授权类型整文件拒绝；清空违规inspection，撤权缓存不可采用；请求变化拒绝旧任务 |
| 单屏布局 | 全宽六行、五组、横排参数在上、股权局部滚动；移除旧按股东数强制增高代码 |
| 交流与分享 | 最后两空白可填写区；粘贴纯文字、自动增高；克隆完整自包含文档到新HTML，保留输入并清理运行时目录/打印克隆 |
| Word可编辑 | 两个原生空白表格区域，不忽略空内容；允许行跨页，不伪造表头；章节上限九章 |

## 已执行的验证与失败保留

本地证据根为本worktree的忽略目录build，各suite分别报告，不把数量简单合计为完整产品验收。

- `integrated/all-fixed-results.txt`：44P，涵盖32无来源勾选组合、请求筛选/冻结、原报表及权限、PDF、源格等回归。
- `word/all-configured-results.txt`：21P/0F/0skip，含实际Edge渲染取消、九章/空白区。
- `ui/all-final-results.txt`：16P/0F，1366×768几何与十股东滚动、七菜单同一匿名四Sheet工作簿、撤权缓存/任务取消；文件选择器为Qt测试模式，非Windows原生对话框验收。
- Python batch15P、生产reader6P。真实XLSX generic Sheet1—4通过内容识别balance/profit/cashflow/ledger，单权限两方向混合拒绝。
- `share/results.json`：实际Edge，输入HTML SHA256 54ec542db204114da33233d9630902945a63e3b1c46ecd63f76052943b11b626；另存39322053字节，SHA256 f0fa5561dfece49bf833b6f602fcd5a874b3674729f786046e7408e269e2caa6。新配置和域名解析阻断下，中文/换行/引号/脚本样文字/emoji保留，九章、31canvas、41目录项，外部加载引用0；连续两次重开再保存hash一致，源文件hash不变。约30秒/轮是整次Edge启动、虚拟时间及dump用时，不冒称另存实际交互耗时。

失败如实保留：综合首轮41P/3F（强制附件导致纯模板Word失败、旧八章/缺失计数预期），修正后44P；界面首轮十股东强制高度越界、后续撤权旧数量预期，修正后16P。菜单新增测试首次Qt文件选择超时300秒、第二次选文件未完成、第三次runtime夹具缺失，分别保留日志，最终七入口通过。首次Qt进程未启动测试日志，核对所有权后取消并增加私有测试DLL/plugin路径，原因未定，不归咎产品。HTML测试首轮自身注入脚本未转义`</script>`导致没有结果，测试夹具修正后通过。无旧包修改。

撤权场景分两层：有旧资料时Ready拒绝，生成不开始；显式清空后无源读取，仅输出选中组的denied/缺失状态与空白交流，不含旧资料附件或成功正文，不计作成功分析。

## 待完成与边界

实际数据只税务/只科目/只进销项/全选/全不选已完成定向3P：各所选正文ready，五次附件原生块逐字节一致，分别留存HTML。此不把32无来源组合扩大成32次全部实际分析。同源native UI→HTML/Word与实际Word/WPS、候选包固定前后清单、EXE健康及7张有限视觉仍待。另一台电脑/Chrome/实际Windows选择器与正常打印尚未验证。现有正文图表裁切/拥挤不在本阶段重排范围，不将新增交流页通过扩成全本视觉通过。

已验收batch_05保持；新candidate01必须独立目录。拟核心检查点`checkpoint/20261030-report-center-template-core`，源码回退dd28，运行回退05，下一步完成上述实体验证再给桌面测试入口。

## 协调复核后的工作表级修复

568e355协调复核发现：主发票Sheet的身份字段不足以核验全部附件；同簿双balance导入未提示冲突（原Closure不同值在生成时已有拒绝，不能称默选首张）。先增加红测试：17项1F/1E，分别为ready未阻断/全身份数据缺失。最初整文件阻断只作止漏，不当作完整满足“用户不拆文件”的要求；随后实现私有Sheet选择。

财报下拉以“文件/工作表”选择同类版本；每张发票Sheet分别标进销方向、勾选分析版本。独立且不同记录的同方向多Sheet必须选择具体版本，不能按max静默丢一张；完整表头和全部记录值相同、行序相同才可证明重复。相反方向可同簿分别分析，两份私有副本，附件整簿只保留一次。全部本方身份（含空ID时的已知名称）进入主体核验，取消正文不能绕过；原始税号/identityRows均在worker出进程前删除。

`selectedSheets`/`analysisSources`冻结文件索引、原件hash、Sheet索引/名称、角色、分析路径/hash和转换模式。XLSX过滤workbook.xml引用，相关表part/共享字符串/样式/公式已保存值原字节保留；生产reader实读只出现选中表，逐cells及presentation相同。XLS只按生产reader标量创建分析XLSX（行列/数值/字符串/布尔/错误），不计算公式；不把缓存缺失写0、不宣称还原XLS排版，完整原表仍由原件进入附件。不支持类型明确失败。原件与副本在选择前后/生成前检查hash，请求token含完整映射，原件或选择变化使旧结果无效。

本地结果按suite记录：

- `build/sheet-model02.txt`：Python17P，含同簿双balance显式选Sheet与换选他文件、同企不同发票记录/重复证明/混企。
- `build/sheet-reader03.txt`：生产reader11P，含两方向及空/非空ID、同簿进销双副本、日期/合并头/前导零/负数/零/精度、原件变动拒绝、真实XLS标量往返；原簿字节不变，附件清单1份。
- `build/ui/sheet-results.txt`：17P，实际匿名双balance通过核对选Sheet2，analysis映射含profit1/balance2；取消全部正文后分析路径清空、整簿附件仍1份。
- `build/integrated/sheet-full02-results.txt`：46P/0F/1skip。唯一skip为新增严格全文随机对照case，普通构建无oracle配置；既有case未改skip。
- `build/oracle/sheet02-results.txt`：新增Sheet选择→独立工作簿完整财务/税务/科目建议HTML逐字节相同，3P/0F/0skip；旧原文对照`full-original02-results.txt`另3P/0F/0skip。两侧真实生产reader与分析链，各独立进程同初态；没有mock解析或输出。使用仓库已有prepare-integrated-oracle.py，仅私有生成源码冻结随机生成器/时间种子，脚本及每个原/生成源hash、替换数量在build/oracle/oracle-src/manifest.json，产品代码不改。

新增精确对照前两次失败保留：同进程有旧静态随机状态；独立进程仍用时间初始化mt，导致文案与行序变化，不只是配色。启用已有oracle后通过，未删内容/排序/削弱断言。全suite45P1F1skip及旧oracle2P1F仅由于重复使用输出目录，Publish按设计拒绝覆盖现有目标；各自全新目录重跑后结果如上。另一次新增测试Publish参数顺序编译失败已修。构建时发现business初始Makefile缺qrc子文件依赖，已明确环境后重新qmake并强制rcc，旧build日志与过期hash保留，不把旧EXE当修复版。

候选01仅作为修复前证据，停止交付且无视觉捕获；02须固定新源、P1/P2续审及完整包/Office/有限视觉验证。协调者仍未最终关闭两项，不能把上列局部通过扩为完整交付。

## 下载状态独立修复

旧按钮在anchor.click之后立刻dirty=false，但浏览器没有可靠的下载保存完成/用户取消回执。红测试在实际Edge中点击按钮、模拟浏览器未执行下载，未生成文件，beforeunload提醒由true变false。修复后保留原页dirty，文案仅说下载发起/请确认完成；另存副本的提示初始化为内容已包含，重开未修改时dirty为false。不增加托管或文件系统权限。

证据`build/download-red02/suppressed-result.json`为红；`build/download-green`有模拟未下载与真实按钮下载两组绿。真实落盘文件39312251字节/SHA256 1e421c267e02a18a7f77470b6b0a8e2661aaac919d565e4b610ad0659da2fffa；新配置断网重开九章/31canvas/41目录，填写文字保留，初始beforeunload不拦截。这里只以模拟“不发生下载”覆盖取消/阻止分支，没有声称操作过系统另存对话框取消；真实落盘是另一组。使用旧完整HTML替换本次单文件JS（hash e25b8df33644440a6dd069a352167d61dd9a338e5ffb8a606927c1b8f26fa1c7），最终重新编译EXE/完整包的原生输出仍待；首个夹具因相对profile路径无DOM结果保留。

df23续审：P2已关闭；P1异名反例已拒绝，但同名/空名不同税号仍可绕过，尚未关闭。后续独立身份修复必须给匿名组明确整集合作用域，跨批追加重建、方向/排除变化重核、不同已知ID拒绝、未知不冒充核验，ID与hash不出worker。此处不将P1尚存的df23当完整可交付版。

## 完整集合内的本方身份冲突

P1剩余反例红证据`build/identity-reader-red.txt`，13项2F：同/空名称的已知不同本方税号未被拒绝；跨worker批次不能以碰巧相同的group编号当同主体。修复在原始身份仍在worker内时，从全部候选Sheet建立匿名等价组。每次完整scan产生新随机scope，只返回同scope内组号、conflict/unknown状态，不返回税号或税号哈希；整表/源文件内容指纹仍作去重和冻结，不当作身份ID。客户原始值仍留在既有授权的冻结资料及必要分析副本供原算法读取，metadata不含原税号。

追加从全sources重新stage/inspect，不拼接旧身份组。旧人工方向、Sheet分析版本、排除选择按不可变文件hash重映射；旧的空财报选择不抑制首次新增财报，新发票文件也不会因旧采用列表被静默漏掉。同批已确认唯一主体只匹配一方时可自动采用新资料，两方均匹配或不唯一继续明确核对。追加失败不清旧选择，也不因分析组选项变化把失败自动覆盖为旧目录成功。

select核验所有保留冻结资料及已记录原路径hash，原件变动要求重新导入，纯附件也不跳过。sourceIdentities的scope/组/方向/未知/冲突状态冻结到请求token；生成器再检查已知冲突及跨scope，适用于全不选、财务、税务、发票、科目、全选。缺ID只注明未完全核验并确认同属一家企业，不称核验通过，不覆盖任何已知ID冲突/异名混企。排除/重入/方向切换会重新核对与使旧结果失效。

实际结果：Python模型`identity-model-final.txt`18P；生产reader`identity-reader-final02.txt`18P，覆盖双方向同名/空名、同表/跨文件已知冲突夹有缺ID、跨scope、完整重建追加、同主体自动采用、两侧都匹配不猜、原件变化、合法零值等既有回归。UI`identity-results.txt`18P包含真实追加/保留方向/税号冲突/排除后采用/重入换向；普通综合`identity-full-results.txt`47P/0F/1专门oracle skip。新增多组生成器防线/未知不能覆盖异名/换向旧token拒绝`identity-target02-results.txt`定向3P。最末仅增加规范化后空标识视为缺失的边界，Python重跑18P，资源重新编译；C++产品逻辑未改。

去重别名额外红证据`identity-alias-red.txt`19项1F：原先仅首个原路径检查，第二相同文件来源变化未使核验失效。现stage记录originalPaths，workerselect/请求token/生成与发布指纹覆盖保留条目的所有别名，附件仍只1份；`identity-alias-green.txt`19P，普通最终`identity-alias-full-results.txt`48P/0F/1专门skip，最终UI`identity-alias-results.txt`18P。P1主体阶段旧原文/选表严格oracle分别`identity-original-results.txt`/`identity-sheet-results.txt`各3P，均在别名扩展前；未将其表述为最终运行包验证。

本阶段Release业务EXE 4f397b514d466fc6d5c140a7ea37ec6e8fe3512eeb34272bf86bc55d1f97e83d，batch源SHA256 a21deb5e8151e57b66fdfd66b12aab94be5e47dd1fd7e4145d6f241dd9d009d8。P1仍交协调者固定源续审，不自行宣称已关闭；候选02/Office/7图视觉仍待。

## 候选02实测与目录栏收尾

协调者续审已关闭P1/P2（源码及匿名内存reader范围，非独立真实Excel复跑）。私有证据根`C:/Users/22865/Documents/paseo/artifacts/report-center-template-20261030/candidate02`，source8c372b7、manifest3208c180b3796368613b0c277a4dcf9f94313617d9db4d90e655e794fe37b355，5581项前验通过。实际EXE health/install均exit0；同源MainWindow helper四表、PDF、同簿进销、多版本各3P，非EXE UI自动化。四表36表34图；XML与参考相同、参考全部有序块/格/图对账通过，实际图字节仅既有随机词云/液体等差异单列。02旧资源嵌入EXE9项静态精确匹配，不当运行证明。

share-persistence三轮（编辑后两次重开另存）9章/31画布/41目录、中文换行/引号/script字面量/emoji均保留，原文件hash不变，未发现外部script/link/img加载依赖。share-button真实下载与模拟不执行下载均保持原页dirty，避免误报保存完成。均隔离Edge，非另一台电脑/Chrome实测。

office-word03为实际Microsoft Word16.0：空白86页、填写90段后92页，36表34图，目录第2页，9个原生一级编号，两个可编辑空白原生区域；首区90→92页，建议在92页，保存重开通过。office-wps04为WPS12.1.0.29161：空白/填写另存重开通过，PDF90/92页。WPS COM表范围页值不可靠，pdf-flow-proof独立验证90段各一次横跨90—92页、建议92页。先前UTF8无BOM脚本解析失败、文档未关闭前hash锁定失败、WPS03错误依赖COM末页的失败均保留，不改写为通过。仅Word/WPS编辑/结构/续页，不是全文视觉或原生打印验收。

目录DOM回归发现一级/二级标题实际Top47.5/13.5，小于固定保存栏Bottom71.25（build/navigation-red02），02保留不交付。协调者明确允许私有CSS/outline最小修复并新建03，不重置7张预算。本次按实际栏高而非固定像素设置根scroll-padding、二级偏移，ResizeObserver与窗口变化更新；打印CSS清零，reduce-motion沿用系统偏好。默认绿119.5/85.5≥71.25，640窄窗长状态、125%缩放长状态、移除栏、隐藏栏均通过，记录在build/navigation-green*。隐藏栏只是模拟，不声称实际打印。首轮navigation-red因平滑动画未结束、栏未在视口而假绿，保留且不采信；正式回归需实际可见标题和栏底坐标。最终03实际嵌入/保存重开与7张有限视觉仍待。

## 独立03最终成品证据

source7cf8cec6f3c72692ebc58cfdc2e82fbfaf36ec75，`checkpoint/20261030-report-center-toolbar-navigation`，manifest c9fdc559811d120c02912623b29c1c6078b24d5e01808ae1179cb5ff5ca410bc，EXE49cfb13ba472202f7119ed4f53d89f9f4f0eaf1670716000a10fa3422379b3b5。证据根同上替换candidate03；before-runtime/after-runtime各5581项通过，实际CHECK_COPY exit0，health1.87s/install46.70s exit0。9项RCC静态精确匹配。05重建前5572项仍通过，未改旧包。

四表/PDF/同簿进销/多版本各3P。四表37表34图/6附件表；PDF35表/4附件表；同簿36表/4附件表；版本36表/5附件表，后三者也34图。版本实际选择候选Sheet2。各自参考snapshot全部有序块/格/图精确对账，实际Word XML与参考相同；每例2张既有随机图字节差异单列，未放宽图数量/顺序。原税务引擎自行选择旧布局，03税务与02新一轮生成可能不同；本轮未修改其代码，不以02成品的36表/31画布强断言03。

03原生完整HTML SHA98391291dc5ca9f5930a9b695d860cd95817550047a8072910e5b9fa3f66a414（39328057字节）；实际按钮下载 SHA048d51672098724e676239204557aea1d383c244b28c43f1465e0459f7a5dc6b（39325157字节）。share-button首轮真实下载CLI150s超时但文件已落盘，失败保留；无其他同轮浏览器导出并发时，独立real-only重试exit0，不能把首失败改为通过或证明其成因。两个字段重开均保留，beforeunload初始false；原页下载前后均dirty。模拟不下载的分支也保留提醒。share-persistence三轮全部9章/29画布/41目录，特殊文字保留，输出SHA dbc252f98194211f88e5c707d9a5578fdd0a0e3b5c44ad2df96dcfe72bd92792稳定，原件不变。navigation-native一级119.5/二级85.5≥栏底71.25；实际下载副本125%长状态为171.8/138.2≥123.55，均在视口内。

03 actual Microsoft Word（office-word）空白87页/填写93页，目录2，37表34图，九一级编号，第一交流区91→93页、建议93页，保存重开通过。WPS（office-wps04）空白91页/填写93页，PDF独立核90段各一次跨91—93页、建议93页。首次直接调用PS1被ExecutionPolicy阻止，没有打开Office；仅新子进程Bypass执行私有测试脚本后通过，不改机器策略。WPS COM末页不可靠边界仍保留。

有限视觉按固定capture-plan：3个MainWindow1366×768同源helper、2个实际HTML1342×761交流状态、WPS Word格式91/93页120dpi。首批index SHA994de06df25ca500bbbda38e709205984a105569f4af1575e8a9ee58b52d53df，逐张打开发现HTML2图全灰，DOM正确不作视觉通过。协调明确仅准2次同状态补取，不重置预算；先无截图CDP预检字体/可见/rAF，再各1图，replacement index SHA2ae5d83cb83e6fb7ccfa01f611d7668dcb45f39b4e9ddad62518680b47dac586，supersedes原失败2图。累计9捕获/7有效态，全部实际查看；5张原有效图未重拍，产品/源文件hash不变。viewed-capture-summary SHA0155593a6c446b62a777cc8446ea8da17ed13fd3b5464a5338f24f6d50287f39。独立finish-review/documenter另行核定，非全文/实际EXE UI/实际Word像素声明。

单次web detector 8项（6字号advisory、字体fallback warning、selection色advisory）交独立评审，原封面/字号等既有世界不擅自改。native不运行web detector。CI7cf8 run40970506266 failure，原因未知；最终文档head另核，不以本机结果冒充CI成功。另一电脑、Chrome、正常打印与原图裁切/拥挤均未扩大验证。

无历史fork的fresh finish-reviewer实际开7图核尺寸/hash，五段完整、disposition ship，仅7态且无material fixes；finish-review.md SHA995ec146a9c511590767f08a04e983f5285608fa8bbf8d253ca866a68e46f70e。8条detector判断为既有/误解析且非material，不再运行。documenter实际开7图与源码/设计对比，documentation-review.md SHA6f7a6e44a606273e54ff652a89c7d5f2c70381e7139b35d08334845aeb4b1aab；只同步PRODUCT报告定位，DESIGN SHA79d4ac26679880471cb1a66a13c827392cf1c4d4ba8c7a68661994441366bc78/sidecar SHA30b1066dbf5f4bed49f46a71a9f1641d4be475aa018ab70f095d5e769b51b8ab均不变。既有旧布局/视频叙述漂移披露而未修复，无新增shipping raster。

协调独立coordinator-verify-01.json为5581/5581；桌面新入口`C:/Users/22865/Desktop/报告中心客户模板验收_03_20261030`单独准备，desktop-entry.json列4样例源/目标/hash及两个启动/校验脚本。实际桌面CMD拉起精确新03路径的自有进程14476、窗口响应；只结束该测试进程，非EXE报告操作自动化。桌面校验exit0；after-desktop-runtime再次5581项通过。内部样例包括完整HTML空白/真实按钮填写副本、Microsoft Word保存重开的空白/90段填写副本，三个匿名示例分别测试；指导明确本包为报告新功能、不包含PR164年薪修复，保留双入口。旧05/annual/01/02不覆盖，用户本阶段验收待反馈。
