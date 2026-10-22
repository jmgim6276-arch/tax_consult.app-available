# 四模块整合与报告中心

状态：PR142–145固定来源及PR146均已MERGED；整合main为`ba1eb06f586c8e43546ca87f3655d2017514dc4c`。实际主线构建/44P回归已完成，见[最终交接](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93#issuecomment-6251665107)。现役包身份、验收限制和下一步统一查[当前版本](current-version.md)；下文保留本阶段来源与验证证据。

任务：[Issue93](https://github.com/jmgim6276-arch/caishui-suiyue/issues/93)。用户于2026-10-18以桌面“模块说明/合并.txt”授权合并指定提交，并要求剔除视频课程、接入报告中心。用户已确认先接已有报告入口，不添加历史、归档或检索。独立核查会话转达原六类报告清单，按下表实现。

## 固定来源与回退

| 模块 | PR | 用户指定提交 |
|---|---|---|
| 合伙创业股权评估 | 142 | b69e3fb1cbc46336508bb4bbf545d52a260de741 |
| 开公司类型选择 | 143 | 517ef0d32943179c5a0f00182c94a51790f15d40 |
| 股权分红转让税费 | 144 | b1310215d132dd0431c432e473ed7b2837a06401 |
| 票据处理 fix02 | 145 | 7afb1fd530eb8bfd7496c8e92e96fcbffa74323c |

固定基线e3d688191af15bfe8bcf53f588d16a1a5405b8f5，主线整合前回退2dfc08fda9b6a750fe7060828d6166358ebc8ce2。四次no-ff保留原提交；共享smarttaxworkspace和mainwindow自动合并，current-version的并列历史追加冲突保留双方内容。原始分支/工作区/运行包均保留。

## 六类入口与既有能力

| 入口 | 既有流程 | 输出 |
|---|---|---|
| 财务状况分析 | financial-statements | 原HTML/PPTX |
| 税务风险评估 | financial-statements | 原HTML/PPTX |
| 进销项分析 | purchase-sales-invoices，分析页签 | 原HTML |
| 商品周转分析 | purchase-sales-invoices，商品设置及生成 | 原模板XLSX |
| 企业注销 | smart-tax/company-closure | 原HTML |
| 股权结构评估 | smart-tax/equity-structure | 原HTML |

报告中心是统一导航，不复制引擎，不自动生成/导出，不建立第二份输入状态。回到同一模块也显式激活；原数据与结果保留。每次点击检查真实目标模块授权，未授权进入“我的”，不新增report-center授权键。财税已有结果时聚焦对应导出按钮，否则进入导入流程；票据跳分析页签，周转聚焦设置；注销/股权进入对应原场景。

桌面“报告中心可复用材料_20261016”只读核对。其24份原源码、完整旧运行副本和定位清单是来源证据；当前工程已有恢复后的生成器及票据fix02实现，不把旧依赖覆盖进现工程。源码ZIP缺失不等于当前程序功能缺失。视频课程按钮、占位页面、槽函数和活动图标引用已删除，旧历史记录保留。

## 验证与限制

统一business_engine Release -O2、Qt5.9/MinGW5.3，不添加全局-ffloat-store。新包从已固定invoice_fix_02的5564文件资源清单构建，保留PDF worker、商品周转worker/template、资料库和PPT运行环境，重绑统一源码及EXE身份。源码与完整包结果见下文及最终交接，不再处于待合主线状态。

原来源有EOF空行检查警告；不改写归档证据内容/hash。CI历史因计费未执行，不称通过。R10批量四组完整恢复、生产账号、干净Windows、全报告严格等价及统一包用户验收仍未完成。六入口导航通过不等于每种报告全内容验收。

源码回退另建固定SHA工作区；运行回退使用完整Caishui_20261017_existing_fix_02或各模块完整候选。未授权清理或客户发布。

本阶段源码验证：完整业务编译exit0；六入口离屏/原生各5P，跨模块44P，公司类型12P，股权收入11P，股权自动打开6P，票据真实queued5P，九静态通过。报告中心两尺寸各1张共2张截图。原生全部测试进程已退出。旧equity-review初始行假设失效不作为当前回归；专用auto-open测试重置后读悬空表，重查表后原断言通过，两次失败保留。证据见docs/evidence/integration-report-center-20261018。

## 完整候选02

本机完整包唯一入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_integrated_report_center_02/START_ABSOLUTE.cmd`。manifest SHA256 `bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03`，EXE SHA256 `d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a`。Release -O2/Qt5.9/MinGW5.3，无全局-ffloat-store；全部5564项资源继承invoice_fix_02清单124b8af7，缓存例外按相同原hash从existing_fix_02取回。新包运行验证另存证据，清单pending字段是封包时快照，未覆写其身份。

02健康exit0、仅系统PATH匿名安装exit0：149文库/1506合同，财务与税务HTML/PPTX生成通过；周转8P且缓存仍5ed0bda1；最新源码报告中心5P。实际START PID25400/包装进程6176均正常退出，响应/完整标题/本包Qt插件通过，2.291秒，0截图/无强杀。源码阶段已有跨模块44P、公司类型12P、股权收入11P、股权自动打开6P、票据queued5P、九静态检查；报告中心原生两尺寸2图无裁切。双轴独立复审无阻断，独立验包前后5564项核对记录见`docs/evidence/integration-report-center-20261018/final-package-02`。

01包因周转改写缓存被否决并保留；修复为Python隔离进程显式-B，非业务算法变化。旧套件初始行假设失效及测试重置后悬空指针失败保留；专用测试只重新查表，原断言不减。CI实查FAILURE，GitHub注释为付款/额度导致作业未启动，不能称CI通过。整合回归与用户验收分开；生产账号、干净Windows、全报告等价、R10完整恢复未完成。

源码回退固定`2dfc08fda9b6a750fe7060828d6166358ebc8ce2`另建工作区，运行回退完整`Caishui_20261017_existing_fix_02`。原分支、工作区、包均保留；本次不清理、不客户发布。下一步先核对上述源码标签/PR/完整包身份，使用02包人工试用六入口并反馈具体模块问题；不再接入历史列表、归档或检索。

