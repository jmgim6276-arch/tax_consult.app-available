# 纯算税模块提取与验收（2026-09-22）

关联需求：[Issue #16 / P5](https://github.com/jmgim6276-arch/caishui-suiyue/issues/16)。基线 `7b16ad554b840da39a752cec2415c08429bd195e`，依赖 PR #67。本阶段让算税函数能够只链接 Qt Core 使用，避免引入根目录 func.cpp 的加密、UI、网络和 Python 依赖；不调整税率或规则。

## 接口与依赖

- `app/taxcalculators.h/.cpp` 提供要求的 11 个原始函数名及参数/返回类型。既有 10 个函数从已经过对照的 `historicaltaxcalculations` 实现移入；`GetYBNSR_ZZSSL` 从根目录 `func.cpp` 原样提取。
- 原七参数 `GetLWBC_yjse` 保留；现有 App 使用的八参数附加税优惠比例接口作为重载保留。七参数使用现有 App 默认比例 0.5；经营所得也保持现有 App 固定 0.5。这不承诺恢复旧程序可变全局优惠比例的所有运行配置。
- `historicaltaxcalculations.h` 用 using 声明保持现有命名空间调用源码兼容；只有一个实现。不是旧二进制 ABI 兼容承诺，调用方需要重新编译。
- 保留 Qt Core：行业函数原签名需要 QString；最优方案原实现的 QString 两位小数格式化参与相等判断，不用另一套舍入代替。数值函数的公开头文件不要求包含 QString，只有前向声明。
- `historicalsmarttaxflows.cpp` 的两份重复税率函数删除，改为使用共用实现；原有开发用代码生成脚本同步，不再生成重复定义。没有新增 Python 或网络运行依赖。
- qmake 通过 `app/taxcalculators.pri` 接入业务 App 和算税集成测试。独立测试只依赖 Qt Core/Test。修复原集成测试工程漏列 AnalysisResultWidget 与 reading.pri 的链接配置。
- GCC 的 float-store 仅限定在新模块翻译单元，以保持 i686 上对照所需的双精度计算行为；不传播给其他业务文件。验证时发现全目标使用该选项会改变旧开票临界值，因此最终使用全新构建目录重新验证。
- 不迁移日期、加密、UI、系统工具。根目录 func.cpp 保持不变，SHA256：`392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e`。

## 测试覆盖

先以原 `historicaltaxcalculations.cpp` 运行特征测试，再迁移实现并复跑；期望值没有按新实现重算。金额统一为元。模块保持旧函数的负值行为；输入合法性仍由 SmartTaxEngine 承担，分配函数要求月份大于零、输入有限且处于原有上限内。

| 函数 | 用例及独立依据 |
|---|---|
| GetGZGS | 原版 228 例；另有 10 组固定税额及 6 个档位边界上下各 0.01 元，覆盖负数、零、正常、高值 |
| GetNZJGS | 原版 228 例，包含负数、零、各档边界、正常及高值 |
| GetCZGTH_GS | 原版 228 例，包含负数、零、各档边界、正常及高值 |
| GetLWBC_yjse | 八参数原版 1,368 例；七参数 7 种金额 × 3 地区验证重载兼容，含 -100、0、800、1010、4040、101000、1000000 |
| GetGZOptgs | 原版 1,368 例；另有 5 组强制分开计税的负值、零、正常、边界及高值 |
| GetMingsGZNZJ | 原版 144 例；另有 5 组固定分配结果，含负数、零、扣除临界值、正常与高值 |
| GetGZSL_KCS | 16 组固定税率/速算扣除数，覆盖负值、零及全部档位 |
| GetNZJSL_KCS | 16 组固定税率/速算扣除数，覆盖负值、零及全部档位 |
| GetLWBCSL_KCS | 8 组固定税率/速算扣除数，覆盖负值、零及全部档位 |
| GetGTHSL_KCS | 12 组固定税率/速算扣除数，覆盖负值、零及全部档位 |
| GetYBNSR_ZZSSL | 5 个已知行业核对税率和原说明全文；空串、字符串 0/-1、未知行业及超长字符串核对返回零且保留原描述。该签名是分类字符串，数值边界不适用 |

### 2024 工资个税依据

[税务机关公开的《中华人民共和国个人所得税法》](https://guangxi.chinatax.gov.cn/xwdt/ztzl/lszt/gsgg/zcwj/202206/t20220607_368115.html)，2018 年修正，自 2019-01-01 起施行，使用其中 2024 年适用的居民个人综合所得年度税率表。适用对象为居民个人综合所得，不限企业行业。这里输入是扣除后的全年应纳税所得额，不是月工资总额；该函数没有风险等级输出。

边界为 36,000 / 144,000 / 300,000 / 420,000 / 660,000 / 960,000 元，税率 3% / 10% / 20% / 25% / 30% / 35% / 45%，速算扣除数 0 / 2,520 / 16,920 / 31,920 / 52,920 / 85,920 / 181,920。例如 36,000 元税额 1,080 元，144,000 元税额 11,880 元，1,200,000 元税额 358,080 元。测试覆盖每个边界及上下 0.01 元。

此依据只核对本任务指定的工资税率，不把其他历史优惠比例、行业说明或旧版算法宣称为当前政策核准结果。

## 复现

使用 Qt 5.9 / MinGW GCC 5.3 i686，先将两者 bin 加入 PATH。从仓库根目录执行：

```powershell
New-Item -ItemType Directory -Force build/taxcalculators-test | Out-Null
Set-Location build/taxcalculators-test
qmake ../../tests/taxcalculators-test.pro CONFIG+=release
mingw32-make -j4
./release/taxcalculators-test.exe
```

算税集成检查在独立新目录用 `qmake ../../tests/smart-tax-test.pro CONFIG+=release` 构建后运行：

```powershell
./release/smart-tax-test.exe sourceOracle dialogOracle restoredDialogOracle restoredWorkerOracle restoredTableOracle restoredPayrollOracle scenarioContracts calculationExamples boundaryAndValidation reportSourceOracle reportValidation
```

业务版在另一新目录执行 `qmake ../../app/caishui-ui-shell.pro CONFIG+=business_engine CONFIG+=release` 和 `mingw32-make -j4`。

## 实际结果与限制

- 提取前特征测试：7 passed / 0 failed（含初始化、清理）；提取后扩充独立测试：9 passed / 0 failed，含原版 3,564 组函数对照。
- 全新目录业务版编译、链接成功。本次没有做安装包、Office 或全界面验收。
- 集成测试：12 passed / 1 failed（含初始化、清理）。通过的原版对照分别为函数 3,564、对话框 8,745、恢复对话框 1,307、优化器 414、行业表 924、工资表 88、专题报告模板/图表 269，共 15,311 组；另通过计算示例、边界/校验和报告验证。
- 唯一失败为 `scenarioContracts` 中退休年龄示例的日期有效性错误（tests/smart-tax-test.cpp:172）。在基线提交的独立 git archive 副本中，仅补齐原测试工程缺失的链接文件后，运行相同测试同样失败，属于已复现的基线问题。本阶段不改变退休日期逻辑或测试期望，不能宣称整个算税套件全绿。
- 本地构建日志位于 build/；不提交生成报告、客户数据、可执行文件或整套旧程序。未合并、未发布。

后续状态更新：上述退休日期遗留失败已定位为本地化日期字符串转整数失败，修复与最新验证见[日期修复记录](smart-tax-date-fix-20260922.md)。本页原测试结果保留为阶段历史。
