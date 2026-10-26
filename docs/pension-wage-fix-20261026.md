# 养老金2025年度平均工资数据修复

任务：[Issue101](https://github.com/jmgim6276-arch/caishui-suiyue/issues/101)，关联历史Issue70/72。用户2026-10-26确认现有32地区平均月工资表按2025年度用于当前养老金估算，先修正计算与展示，再讨论后台。此为本次业务依据，不声明官方各地区养老金计发基数核验。

## 数据与修改范围

固定起点 `a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943` / `checkpoint/20261023-three-modules-main`，独立分支 `codex/retirement-pension-fix-20261026`，PR目标main。协调会话 `01a157d5-3dae-77d0-a7fa-9a2c58db1c86` 已确认数据、专用测试、私有封包脚本和本分支版本阶段范围。

旧initial包含37条2025年度、金额全部2025.00的记录。新值对应 `SeveranceUi::Wages()` 32地区表：河北6678、北京11937、上海12434元/月等。辽宁三子地区沿用辽宁7264；吉林两子地区沿用吉林7322；湖北三子地区沿用湖北7496；广东除深圳8807、深圳14553.33。这些是本次明确的省级继承映射，不冒充各细分地区官方数据。

完整映射、来源代码块hash、用户确认日期和新payload指纹见[数据来源](../app/assets/retirement-pension/provenance.json)。初始版本仍为0，年份和金额独立，不抬版本覆盖有效发布数据。缺其他年度仍返回缺项。原公式、完整HTML oracle、工资模块和后台不变。

## 本轮实际验证

- 新增真实Panel→Request→计算引擎→结果文本用例。旧seed红：实际2025、北京预期11937；修正后37地区×元/万元共74请求通过。
- Qt5.9/MinGW5.3 Release专用测试实际12通过、0失败、1跳过，exit0。原324样本双单位648请求、数据/缓存校验、跨年缺项、社保确认取消、保存/返回及过期结果回归保留。跳过项为Django LiveServer更新，后台在本轮范围外。
- 同一测试按正式程序的组织名/应用名，使用真实用户缓存路径，只读加载新数据，3通过/0失败/0跳过。无SYY养老金路径外部覆盖；真实用户published.json不存在，未改写或清理用户缓存。运行加载版本0、payload SHA256 `d8ab0c4db69b5e8ecf736e30e50c22ff84867feaa0b8765f58d198d4975af0a6`。
- 河北截图同输入：测算2026-10-26，男1970-01，参保20年、缴费6000元；基数6678，基础1837.16、个人账户1224.59、合计3061.75元/月。此为原公式使用新输入的结果。
- 首次构建moc读取引用头内原始字符串出现命名空间识别错误，测试include增加Q_MOC_RUN保护后构建通过。首次PATH试跑未找到依赖、次跑初始化阻滞；该自有进程正常关闭，改用已验包的匹配Qt/MinGW DLL及Qt5Test后通过。早期两次全套失败仅是北京/沈阳旧2025测试预期未逐项更新，修正为各地区真实值后全绿。原日志留build，不隐藏为通过。
- 无截图，本轮离屏字体警告保留，不作原生视觉验收。原70两轮截图2/2保持历史状态。

脱敏[红灯日志](evidence/pension-wage-20261026/before.txt)、[绿灯日志](evidence/pension-wage-20261026/after.txt)及[实际用户缓存加载日志](evidence/pension-wage-20261026/actual-user-cache.txt)可复核。

## 交付身份与下一步

源码数据检查点 `checkpoint/20261026-pension-wage-data`，base/源码回退a1f9671。当前用户运行的报告中心已验包EXE源码 `b5885bc3a0640c3617dcf6807c2c1fc39706f34a`，manifest `e0ece6c53c30e9c89904027a018889f67f2e383dbec9129d2734cb04cc3c03b8`、EXE `fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11`。原包5571项全量校验通过。a1与b588的养老金Panel、catalog、地区、历史计算和工资表文件逐件无差异，因此采用保留原EXE的独立数据补丁完整候选；数据提交单列，不把新JSON提交当作EXE源码。

私有封包器[stage-pension-wage-package.py](../scripts/stage-pension-wage-package.py)先校验固定原包身份、冻结数据与tag，再仅复制声明文件到全新目录，替换养老金initial并增加来源文件，manifest另记数据来源提交。原启动器使用自身目录，不指回旧包。候选在首次/最后运行前后另做固定身份校验。原PID32476、旧包、源分支/证据保留。下一步完成新候选及实际候选路径加载核验后交用户测试；后台PR121不合入、不启动、不迁移或发布数据。

本轮无新增流程规则；沿用工作流检查、固定身份校验和真实失败回归。云端检查与用户验收在PR/Issue按真实状态交接，不从本机通过推断。

## 完整数据补丁候选已验证

运行入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261026_pension_wage_01/START_ABSOLUTE.cmd`；桌面独立“退休金修复测试_20261026”。数据源码 `503f25f7db1cec531a21635e8a652fc7c699325b`，EXE源码仍b5885bc、EXE hash仍fc8a6e101a3ad1efb3b129bda0f801db7248e4253bfb094c3914ecebc4fa1c11。新manifest SHA256 `3800379cc8b8db5afdb913a11f745ceaed739838e74cc8f28a1576119f49dc44`。交付记录检查点 `checkpoint/20261026-pension-wage-delivery`，文档base/回退503f25f。

5572声明项在运行前后全部长度/hash匹配；相对原包只有initial替换、provenance新增及新manifest身份，其他5570声明项和启动器相同，无未声明文件。实际候选initial路径、正式应用缓存路径的Panel测试3P/0F/0skip，读取版本0与上方payload hash，全部37地区×两单位通过。准确候选EXE健康由PID27924实际WaitForExit/ExitCode0核实，进程释放。第一次直接PowerShell调用未捕获GUI程序退出码，未记成功；改用显式等待得到实际退出码。首轮封包冻结比对因工作文件CRLF与Git blob的LF不同而拒绝，统一为已提交字节后重试成功，未改数据内容或绕过校验。

详见[运行前](evidence/pension-wage-20261026/package-before.json)、[运行后](evidence/pension-wage-20261026/package-after.json)、[候选实际加载](evidence/pension-wage-20261026/candidate-path.txt)和[差异/进程交付记录](evidence/pension-wage-20261026/delivery.json)。没有启动完整可见窗口或追加截图；这不是本轮人工视觉/用户验收。桌面快捷方式目标已复核，原用户PID32476仍响应，原目录和EXE保留。用户需从新入口启动以加载新数据；后台集成另行讨论。

## 用户验收记录

2026-10-26，执行会话 `01a1764a-816c-7d80-b51d-2a1a0064e6f4` 中用户回复：“ok，验收通过”。本次退休养老金2025年度平均工资数据修复及上述独立完整候选已获用户验收。验收绑定 [PR156](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/156) 交付head `2c7de5f3f9029d0fb513572558f8fddfcf8515e5`、数据源码503f25f、运行EXE源码b5885bc和manifest3800379c…dc44；原文未逐项列出操作，不扩写用户测试细节。交付JSON中的userAccepted=false保留为验收前冻结证据，以本节更新状态。

本阶段仅更新验收文档，检查点 `checkpoint/20261026-pension-wage-user-accepted`，文档base/回退2c7de5f；运行包、快捷方式和数据hash不变。实际执行现役文档链接/锚点门禁与本记录检查，未重跑业务、GUI或截图。远端本次文档head的检查另核，旧交付head的CI失败/原因未核仍保留。用户验收不扩大为主线合并、后台集成、生产数据发布或客户发行授权；PR保持原状态。下一步同步协调者和Issue101，讨论后台维护与客户端读取的后续范围。
