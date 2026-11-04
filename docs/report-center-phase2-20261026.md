# 报告中心二阶段 · 2026-10-26

任务：[Issue100](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100)。用户已验收一阶段独立包，并批准二阶段实施方案、封面与目录设计。此阶段基于 `b5885bc3a0640c3617dcf6807c2c1fc39706f34a`，分支 `codex/report-center-phase2-20261026`，检查点 `checkpoint/20261026-report-center-phase2`；叠加 Draft PR 目标 `codex/report-center-20261024`，依赖未合并 PR155。源码回退同 base。没有合并、客户发布或清理授权。

最新验收状态：用户本轮已通过二阶段03，运行源码a9ef、manifest3ce94092及养老金503组合按[交付回执](current-version.md#二阶段独立测试包交付回执)固定，[用户验收回执](https://github.com/jmgim6276-arch/caishui-suiyue/issues/100#issuecomment-6415052948)已登记。下文“待用户验收”为各历史阶段当时状态。后续仅进入[Word实施前分析](report-center-word-plan-20261026.md)，整案批准前不开发；不据此扩大Word兼容、合并或客户发布结论。

## 已批准的结构

封面 → 二级目录（打印第2页开始，允许续页）→ 一、经营优势与亮点 → 二、税务健康度得分 → 三、财务状况分析报告 → 四、税务风险评估报告 → 五、进销项分析报告 → 六、企业科目建议报告 → 七、股权结构报告 → 八、附件：上传资料与数据表。

财务原总结整块前置，保留词云、优势、风险、建议、综合分析；税务评分、结论、维度明细和雷达图整体前置。原位置不重复正文。企业科目建议仅在综合报告改标题，保留原清账/注销口径。商品周转仅从综合编排与输入选项移除，独立业务不变。资料不足、权限、企业/期间确认、撤权/文件变化失效等规则延续一阶段。

标题编号以实际生成的标题树为准，四级依次为“一、”“（一）”“1.”“（1）”，更深层级延伸小数序号；目录只列前两级。表格列头、指标数值与图表内部标签不作为新标题。保留原图标、内容和图表 ID，目录使用独立锚点。HTML提供定位与返回目录，不虚构 Word 页码。

## 私有实现与兼容性

`integratedreportblocks.h` 只识别明确注释标记，分离指定段落与属于该段的图表初始化；不通过中文正文猜测边界。`historicalreportblocks.h` 提供 thread_local RAII 开关，默认 false，嵌套与异常退出恢复。三个历史源仅插入条件标记；默认导出、随机调用和算法不变。

综合层保留独立 iframe 隔离原主题，新增本地 CSS/JS 内嵌。封面与目录采用已批准蓝白 A4 版式；企业名、财报/发票期间、出具日期分别显示，无虚构出具机构、印章。旧报告固定宽图表仍保留原尺寸和滚动，不声称全面手机适配。

附件 subprocess 复用已有 Excel worker，以新可选 `includePresentation: true` 取得显示元数据；默认 false 时既有 cells/错误协议不变。类型化 Excel 日期在旧路径原本报“Excel 日期数值无效”，此限制未扩大修复；仅可选展示路径使用原始 serial 并给出 1900/1904 日期/时间显示。所有旧消费者继续走默认路径。PDF 仍用既有配套 worker/reader，附件展示完整提取表，不冒充原 PDF 版式，也不增加 OCR。

附件按上传文件/工作表/原行列排列，含隐藏及空工作表、原范围内空格、零值/负数/文本前导零。XLSX注明隐藏行列、合并区域、格式与公式缓存；无缓存明确说明未重算，有缓存零值不误判为空。不执行公式，不嵌原文件。XLS可读取各表，但隐藏行列/合并/格式信息可能不可用，页面明确提示。已知公司名称随隐私选项掩码；不声称自动识别所有敏感信息。超限或失败逐文件注明，不静默截断。附件至多80MB、最终HTML128MB，表范围至多200000行/512列/2000000格；未授权文件不读取。

## 本机验证与首轮失败

- Qt5.9 / MinGW5.3 i686，business_engine Release `-O2`，无全局 `-ffloat-store`；最终业务 EXE 编译成功。Rust release 成功，原3项单元测试通过。
- 生产回归29P/0F/0skip；独立进程冻结随机全文 oracle29P/0F/0skip，包含原先输入、授权、撤销、不同企业/期间和局部失败边界。原生业务与普通壳各7P/0F。
- 六主题每主题5份默认/标记剥除全文对照，共30份通过；simple另5份与 b588 旧二进制默认导出精确一致。随机主题初轮仅跨进程 QSet 脚本依赖顺序不同；测试进程固定 `QT_HASH_SEED=0` 后复测，产品与对照断言不变。
- 附件8项合成 XLSX 回归通过，覆盖三表（含veryHidden和空表）、原行列、公式缺缓存/缓存零、隐私及HTML转义、1900/1904日期/时间、普通数字不改写、旧worker兼容、默认日期错误保持。不是全部 XLS 模板验收。
- 最终实际 HTML 的1280/840两宽离线DOM/图表检查通过，8章、24个ECharts和5个ChartJS、唯一锚点、目录定位、0脚本错误。dark另做一次运行检查。六主题全文对照不等于六主题都完成浏览器视觉验收。
- 实际HTML打印97页，文本检查第1页封面、第2页开始目录；仅验证该分页边界，不代表完整PDF/Word逐页等价。
- 首轮壳原生5P/2F因测试pro未注册新增资源，补注册后7P。早期附件失败（开发Python缺openpyxl、旧日期路径、内置格式映射、缓存零样例构造）和浏览器平滑滚动时序失败日志保留；修正后对应复测通过，不把首败删除。

本地证据位于该工作树 `build/phase2-*`、`build/browser-final`、`build/integrated-report-test/results-final`；可追溯摘要见[证据索引](evidence/report-center-phase2-20261026.json)。测试资料均为匿名合成资料，不提交实际财务文件。九项PowerShell静态检查与工作流11项通过；最终文档门禁129链接/9锚点/0错误。首次新文档门禁因尚未生成证据JSON失败，补齐索引后通过，原日志保留。

## 排版验证边界

一阶段4/4额度为历史记录，未重置。本轮协调允许一次6图：封面、原生上传有效；初始锚点模式的4张headless图空白，原图和hash保留，不记通过。协调追加仅4张替换额度；在实际HTML加载、字体就绪、各iframe完成、定位几何确认后由CDP逐张捕获，4/4全部有效，产品HTML未改写。精确原因未证明，不把原失败归因成已证实产品缺陷。目录、开头、附件、窄目录与实际输入页的6张有效图接受独立finish review。新截图身份和几何记录在 `.impeccable/review/report-center-phase2-20261026/round1` 与 `round2`；无额外截图。字号检测6项提示属于已批准封面/目录/章标题层级，与应用控件字号分开。

独立finish reviewer对上述六张有效截图给出 `disposition: ship`，无该范围的实质阻断；未看页面、移动端与Word不在结论内。documenter核对局部扩展与既有蓝白体系，已更新DESIGN报告中心区块，保留全局sidecar既有漂移；两份报告存于 `build/phase2-finish-review.md` 和 `build/phase2-documenter.md`。

## 候选包与下次续做

最终03已通过限定运行验证，Runtime业务source `a9efceeb6354f0b46ce3138bbe76157959e393b6`。桌面入口、固定hash、实际检查与回退见[当前交付回执](current-version.md#二阶段独立测试包交付回执)和[交付证据](evidence/report-center-phase2-delivery-20261026.json)。下方pending叙述保留为当时的计划历史；判断当前状态以本段和回执为准。用户二阶段成品验收仍待进行。

### 审查修复与数据组合

PR157首业务head为 `787c7002066177f92e083d5f48e202e279be2c97`。协调审阅发现附件两项P2：合法 `t=str` 空字符串公式缓存被当作无缓存；纯时间午夜serial0被显示为日期。两份真实XLSX用例先红2F，修复后附件10P/0F。前者区分存在的空字符串缓存与缺失v节点；后者仅可选worker presentation新增time字段，展示层依原时间格式选择，1900/1904日期系统都测，普通0和日期保持。默认false及旧日期错误协议未变。修复后生产29P、独立oracle29P、Rust3P再次通过，业务EXE/worker/helper已重建；新身份见[修复证据](evidence/report-center-phase2-review-fixes-20261026.json)。

修复检查点 `checkpoint/20261026-report-center-phase2-review-fixes`，base/局部回退787c700（含上述已知P2，不是修复版）。前述六图与ship仅适用于787c700；本次无CSS/outline变化，按协调要求0新截图，两边界显示新视觉未验，documenter已收窄DESIGN证据说明。

封包时协调通知养老金数据已获用户验收，并核定组合依赖。最终候选改为 `Caishui_20261026_report_center_phase2_03`，Runtime提交时仍pending修复检查点。资源底座为 `Caishui_20261026_pension_wage_01`，manifest `3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44`，程序仍b588，承接数据提交 `503f25f7db1cec531a21635e8a652fc7c699325b` / PR156。与一阶段program仅两数据差异：initial.json SHA256 `f121aa0ded291aee227c1dae982d0ee531f855869cc0b6b0cb60bf30e2977aec`、新增provenance.json `4448f073b9cb35b95f0d974f0ea3efa61350f802c0b070f3e1c9ee6aa71e3482`。新包替换修复后的报告EXE/Excel worker，PDF保持原配套；源码不合并PR156，manifest分别记录程序source、dataSourceCommit/父包/数据hash。养老金Panel用既有503 helper指向新包数据做无图只读检查，不能冒充实际新EXE业务验收；实际EXE另做依赖健康检查。

01已封未交付；02复制完成但封包检查器因养老金底座不含CHECK_COPY.cmd失败，保留失败目录与日志、不补改清单消除失败。03使用已验一阶段的只读检查器模板生成本包固定hash。最终包与父包首次/末次固定身份、八章原生helper、PDF、养老金数据检查回执在外部证据目录 `report-center-phase2-20261026/candidate03`。以回执判断是否通过，不从此pending计划推定。首head三项云端failure的annotations均证实付款/消费额度导致job未启动，未执行源码测试。

下面01计划为首提交历史，已由本节03计划取代。

计划独立候选 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_report_center_phase2_01`，提交时 Runtime `pending:checkpoint/20261026-report-center-phase2`；包身份和运行前后固定校验回执写在外部 `C:/Users/22865/Documents/paseo/artifacts/report-center-phase2-20261026`，并回填Issue100/本阶段PR。源码检查成功不等于候选包已验证；须以这些回执判断。

资源来源为用户已验收的一阶段完整独立包 `Caishui_20261025_report_center_acceptance_01`，源码 b5885bc3a0640c3617dcf6807c2c1fc39706f34a，manifest `e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8`，EXE `fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11`，PDF worker `369477bc1761634d5389a98122ade65defd6f3922566bb1604797ff8979f736d`。新包换本阶段业务EXE及Excel worker，其余按原清单复制核对；一阶段包和旧统一02均保留。

下一步核对远端tag/叠加PR head、实际CI与候选包回执，再交用户二阶段试用。尚未验收二阶段、未合并/发布；干净Windows、全部模板/扫描PDF、Word导出、全产品PPT和全模块组合回归不在本轮结论内。云端检查须报告实际状态，不能把历史额度导致的未启动failure算通过。
