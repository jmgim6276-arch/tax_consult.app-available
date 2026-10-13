# 客户安装与权益报告修复（2026-09-14）

保留的独立修复基线：0.1.1.914 的 PPT 路径及权益明细修复已纳入后续自动更新验证版。当前安装入口与更新验收见[A 阶段记录](auto-update-phase-a-20260914.md)；两者使用不同 AppId，自动更新验收不代表已完成老版本原位置迁移。

关联 [Issue #10](https://github.com/jmgim6276-arch/caishui-suiyue/issues/10)、[Issue #13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13)。用户已授权逐项修复，并要求权益明细缺失时继续生成报告。

## 行为变化

- PPT 配置按配置文件所在目录解析相对路径，安装器写入纯 ASCII 的 `runtime/python/python.exe`、`templates/ppt`，支持中文安装目录和目录迁移。旧默认配置中的失效绝对路径可回退到包内对应资源；显式指定的外部配置保持优先。运行环境、模板目录、主题失败分别提示。
- 财务 HTML 和原版财务 PPT 遇到权益明细为空或两期全零时，继续生成其余报告。在权益章节写明未作明细分析；有已解析的权益合计行时，直接展示其期初、期末金额，没有合计行时不生成零合计。
- 报告层兼容已有「股东权益」分组的子项；不修改解析结果和税务规则，也不从合计虚构实收资本、未分配利润等明细。
- PPT 说明页复用原版权益单项页的主题和标题，移除示例内容；原先其余权益候选页继续按原机制删除。
- 修复版应用及安装版本为 `0.1.1.914`，安装文件为 `CaishuiAnalysis-Preview-20260914-Fix1-Setup.exe`，沿用旧验证版 AppId，可覆盖升级。

## 原版参照与证据边界

只读核对桌面《财报分析相关代码.zip》中的 `cwtjdccw.cpp`、`cwtjdccwppt.cpp`、`cwtjbase.cpp`。归档 PPT 已有“过滤后明细全零 → 删除权益候选页并继续”的处理，但最初权益列表为空仍返回失败；归档 HTML 在这两类分支都会返回失败。本次按用户明确要求扩展继续出报告的行为，并加报告内数据说明，不能说归档源码原本已覆盖全部情况。

客户无法提供报表或配置，且「源码文件」实际版本无法确认，因此不将合成复现认定为客户案例最终归因。当前修复针对已确认的路径配置问题及用户明确指定的缺失数据导出行为。

## 验证入口

`tests/run-customer-feedback-regression.ps1` 复用实际业务构建的目标文件（先完成业务 release 构建），调用真实读取和报告生成函数。

- `-Mode config`：UTF-8 绝对路径；中文配置目录的相对路径；缺文件、错误主题；旧 GBK 默认配置回退包内资源。配置探针使用假运行文件，只验证配置路径，不将它当作 Python 渲染验证。
- `-Mode html` / `-Mode ppt`：先读取合成 Excel，再验证正常、仅合计、全零、股东权益别名、负数、完全缺少权益六种模型的完整财务报告。
- `tests/verify-feedback-reports.py <PPT输出目录>`：校验 ZIP/XML、实际在幻灯片列表中的页面、说明页次数及模板示例占位内容。剔除原删除机制遗留的未引用页面，不能按 ZIP 内 XML 个数当作实际页数。
- `packaging/Test-CustomerInstaller.ps1 -InstallerPath <修复包> -EvidenceRoot <新目录>`：中文/空格目录全新安装、实际依赖加载、全部文件、资料库、PDF worker、财务/税务 HTML/PPT、卸载。
- 同一工具附加 `-UpgradeFromInstaller <旧验证包>`：先安装旧版，设置旧 GBK 失效路径，再用新包覆盖；验证升级后相对配置和真实导出。

回归已先观察失败：中文相对配置失败；权益仅合计、零值、别名完整 HTML 失败。修改后六种 HTML/PPT均可生成；新增合计保留断言也先失败再通过。完整验收以最终安装产物和结果 JSON 为准。

构建与诊断日志位于 `build/client-feedback-20260914/`，最终报告样例位于 `build/customer-feedback-regression/final-html` 和 `final-ppt`。原验证包及中间样例保留用于回溯，不作为本次交付。

## 尚未覆盖

本机运行库隔离与合成案例通过不等于干净 Windows 实机或全部财务规则验收；没有客户失败原件，不能声称其所有报表格式已覆盖。正常报告原版随机措辞保留；未完成全部固定主题逐页、完整跨格式内容或会计核准基准验收。
最终安装产物：build/customer-preview-fix1-final-20260914/delivery/CaishuiAnalysis-Preview-20260914-Fix1-Setup.exe，258,230,183 字节，SHA256：5fc02a69f0e00ca75ef52069b6a8d0f0c07eb95b72d9cf9255099ecb8918ee3a。包内主程序与最终业务构建 SHA256 一致（de09d64666f7cb6bfe420c460c3df342e9cd32ae6d7ea0ee20e028f1b3182346）。商业与彩色缺明细说明页已由 PowerPoint 实际渲染并查看，原主题保留，金额清楚，无模板示例残留。

## 最终安装包验收结果

最终产物的 verification-fresh、verification-upgrade 两份 installer-result.json 均为 passed。新安装和从 0.1.0.914 升级后的版本均为 0.1.1.914，升级前设置的 GBK 失效绝对路径已替换为相对路径。两次均验证桌面快捷方式、主窗口响应、包内运行库、5,519 项文件、资料库、PDF worker、合成数据分析和四份财务/税务 HTML/PPTX 导出，卸载后保留报告。

六种财务 HTML、六种财务 PPT、仅合计的彩色 PPT、元/万元合计一致性均通过。完整交付记录：build/customer-preview-fix1-final-20260914/delivery-receipt.json。

交付时的桌面副本为“财税分析工具-修复版-20260914”，当时复制后 SHA256 与验收的安装器相同。2026-09-14 清场时该桌面副本已不在原位置；上文 `build/customer-preview-fix1-final-20260914/delivery/` 中的最终修复版安装器仍存在，SHA256 与原记录一致，已保留。未改动客户资料或原版源码压缩包。
