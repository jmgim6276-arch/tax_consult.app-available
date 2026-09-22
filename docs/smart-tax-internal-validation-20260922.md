# 算税迁移内部验收进度

关联 [Issue #39](https://github.com/jmgim6276-arch/caishui-suiyue/issues/39)、[总任务 #16](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)。程序基线 `24f3216c809524c2283821f4055fcef97df73ae7`（PR #80），内部开发范围。

## 当前已验证范围

现有算税场景为 **54 个唯一 ID**。9 月 22 日定位文档中的 52 个是当时基线，不能作为当前数量。

| 工作 | 已落地 | 剩余边界 |
| --- | --- | --- |
| T1 工资 | [逐月累计、倒算及批量](monthly-payroll-20260922.md)，原工资主流程接入 | 客户会计核准样本 |
| T2 参数 | [版本化查询及缺项提示](tax-parameter-query-20260922.md) | 全国地区/生效期数据、专项扣除资格及分摊助手 |
| T3 帮助 | [场景、字段上下文帮助](calculator-context-help-20260922.md)，查找、复制和返回位置 | 缺源辅助内容的实际业务核对 |
| T4 注销 | [财报余额映射与人工确认](closure-balance-import-20260922.md) | 更多供应商格式与业务核准 |
| T5 合同 | [九模板、314 字段、正文核对及另存](contract-template-fill-20260922.md) | Microsoft Word、更多极端文本与最终条款核准 |
| T6 股权 | [一层股权比例、身份/角色确认](equity-review-20260922.md) | 保持一层边界；业务验收 |
| T7 内部包 | 完整原生算税回归通过；新增受清单约束的打包入口 | 本机依赖复制受阻；新整包尚未完成 |

本次合同 7 项、股权 6 项测试全部通过；最终完整算税测试 **23 passed / 0 failed / 0 skipped**，包括 54 场景、真实 Excel worker 和资料入口。独立原版对照覆盖 3564 函数、8745 主对话框、1307 恢复对话框、414 优化器、924 行业表、88 工资表输出及 269 股权/注销报告。统计口径不同，不能相加作为“场景数”。注销整数截断问题已经[单独修复](closure-oracle-precision-20260922.md)，原金样未改。

Qt 5.9 / MinGW 5.3 i686 业务程序实际编译链接通过。两种本机原生窗口尺寸已有专项证据，不代表跨 DPI 或干净 Windows 通过。

## 内部包现状与续做

`scripts/stage-smart-tax-internal.py` 从既有交付清单逐文件验证 SHA256，只复制清单内 program 资源，用指定业务 EXE 替换主程序，记录完整源码 SHA。输出必须为新目录；复制未结束时保留 `STAGING_INCOMPLETE.txt`，不会把残缺内容记为成功。输出不包含账号配置或原有报告。

旧 `build/complete-report-delivery/program` 中 Excel worker 已缺失；在早期验收目录找到的 worker SHA256 为 `ae6f194b67928f3a4304b3a84a9b40a501e65eca30fb7776b3e3fe79c3e8d11e`，与原清单完全一致。实际整套 Excel 导入回归使用了这一 worker。

首次打包通过原清单依赖哈希预检，复制主程序后，写入 `D3Dcompiler_47.dll` 遭到 `PermissionError: Errno 13`。Windows `Copy-Item` 独立复现相同路径拒绝访问。目标不存在、目录具有写权限，磁盘余量超过 190 GiB；具体拦截来源尚未确认，不能仅凭安装了安全软件就归因。本次没有关闭保护或改动安全软件设置。残缺目录 `build/smart-tax-internal-20260922` 已明确标记，不作为交付。

待写入问题解除后，用**新的输出目录**重新运行：

```powershell
python scripts/stage-smart-tax-internal.py --base <旧交付根目录> --application <本次业务EXE> --excel-worker <与旧清单哈希一致的worker> --source-commit 24f3216c809524c2283821f4055fcef97df73ae7 --output <新目录>
```

随后移除开发工具 PATH 和 `SYY_*`/Python/Qt 插件覆盖变量，设置 Qt offscreen，使用随包程序执行 `--update-health-check 0.2.0.914` 和 `--verify-install <合成完整财报.xlsx> <新的证据JSON>`。需要实际确认 149 篇资料、1506 合同、Excel 分析及财务/税务 HTML/PPTX 四份报告成功；本次因整包未成未执行这些新包检查，不沿用旧包结果声称成功。

更广的项目仍有正式账号/更新服务部署、签名、清洁 Windows 安装升级回滚、更多会计核准样本、缺源辅助业务及跨格式验收门槛。当前提交不合并 PR，不部署或客户发布，也不把历史公式对照等同现行税法认可。
