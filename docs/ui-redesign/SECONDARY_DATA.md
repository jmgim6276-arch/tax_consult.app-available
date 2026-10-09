# 财税与进销项真实数据展示

关联 [Issue #45](https://github.com/jmgim6276-arch/caishui-suiyue/issues/45)，基于 `_19` 完整包应用源码 `7944a8974811ff822a1ef1af70c6bce97e817d45`。本次源码候选把已经存在于业务引擎中的数据接给 Qt 页面：财税分析简报显示本期收入、成本、税金及附加、期间费用、利润总额以及 `AnalysisReportComposer` 已算出的营业利润率、毛利率、净利率；进销项校验通过后，上下双表展示导入文件里的真实发票号码、企业名称、日期、商品、金额、税率原值、税额等。预览最多承载前 1000 行，每页 3 行，全部发票仍由原引擎形成完整报告。改文件或参数时旧预览失效，旧异步校验结果不会回填新文件。

`费用金额（期间费用）`是现有报告的销售、管理、研发、财务费用四行本期数值之和；`利润金额（利润总额）`和 `营业利润率`使用明确的业务字段名，避免把录屏中含义不明的“利润金额／利润率”误标为其它指标。所有金额使用原报告合成器给出的“万元”单位。发票税率字段只显示导入控制器已解析的数值；源 Excel 同时可能出现 `0.06` 和 `6` 等写法，在未建立受测格式契约前不擅自加 `%`。

| 检查 | 本轮结果 |
| --- | --- |
| 匿名财务 Excel、发票 Excel 经真实 `LegacyBusinessAnalysisAdapter` | 八项卡数值与报表值一致；进销项真实行进入预览；缺列文件没有旧记录残留。见[数据烟测](logs/u4-300-secondary-realdata-smoke.log) |
| Qt 工作区状态与分页 | 旧请求不能污染新文件，三行分页显示连续真实记录；见[状态回归](logs/u4-301-secondary-realdata-state.log) |
| 财税结果页展示 | 元／万元文本与已有比率文本传递正确；见[结果流程](logs/u4-302-secondary-realdata-result-flow.log) |
| 1248×828 | 财税与票据四页签整页横纵滚动上限为 0，现有算税页面几何回归 4 Pass；见[几何日志](logs/u4-303-secondary-realdata-geometry.log) |
| 已获准的额外原生 Qt 第三轮空态画面 | [截图批次](logs/u4-304-secondary-realdata-visual.log) 3 Pass、0 Fail；[财税体检](screenshots/u4-realdata-financial-1248.png)、[进销项](screenshots/u4-realdata-invoice-1248.png)、[票据批量](screenshots/u4-realdata-batch-1248.png)。来自同源码测试程序，不是新完整包 EXE 的直接截图 |

现有财税总览卡位于“全屏查看”的结果页，原录屏 `frame_240` 则在导入后的主工作区；本次**没有完成这一位置对齐**，也未复刻 `frame_250` 的完整报告页。进销项空态双表与 `frame_256` 更接近，但原帧的导入／清空按钮、行业位置与真实记录展示还需视觉验收。票据批量、传统电票和工资条仍缺工程接口；文库、合同、课程和账号的录屏差异继续见[七板块台账](MODULE_PARITY_AUDIT.md)。本轮修正后截图额度已用完，后续自动视觉核验须重新获准；非截图回归不受此限制。

## 独立构建与 `_21` 完整内部包

从源码提交 `0b5f35585e4ddd05621bb540050e3ec9edcd0a30` 的干净独立工作树，用 Qt 5.9/MinGW、`business_engine` Release、`-ffloat-store` 编译了[测试程序](logs/u4-308-realdata-clean-qt-build.log)与[完整业务 EXE](logs/u4-309-realdata-clean-business-build.log)，两者退出码均为 0。[无截图的 1248×828 原生 Qt 回归](logs/u4-310-realdata-clean-geometry.log)为 4 Pass、0 Fail；[请求状态回归](logs/u4-311-realdata-clean-state.log)通过；[匿名 Excel 真实数据烟测](logs/u4-312-realdata-clean-data-smoke.log)通过；结果页流程测试从独立[编译日志](logs/u4-315-realdata-clean-flow-build.log)对应的 EXE 运行，退出码 0。这些是功能与几何证据，不替代录屏逐像素验收。

完整包入口：`C:\Users\10255\Documents\财税分析工具验收\U7_蓝白布局_内部测试候选_21\START.cmd`。`manifest.json` SHA256 `5657a19189bd01de227aadd30244cb29dde0ffc40bdeb531e8e4faa7f5743e3f`，包内业务 EXE SHA256 `d58b28ec8b463afd16f544408dbfceea5a97520d8bd00919a9ad847e682cc1a0`；清单 5519 文件，资源基线 `_19` manifest SHA256 `b51d3d2b3fd8fa1e8c783d0d3c1b99178ab58ae837f230e26ae0e2d25a9d26ba`。[装配日志](logs/u4-313-realdata-package-stage.log)与[包级校验](logs/u4-314-realdata-package-verify.log)均退出 0；[结果 JSON](evidence/u4-realdata-package-result.json)记录逐件哈希、Windows Qt 健康检查及匿名财务／税务 HTML、PPTX 四份实物报告。未在干净 Windows、生产账号、真实高 DPI 环境验证；四报告生成也不等于全部报告的原版同输入同参数等价。先前三张修正后图片来自**同源码测试程序**，不是 `_21` 包内 EXE 的直接截图。
