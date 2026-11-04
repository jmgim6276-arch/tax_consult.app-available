# 2026-11-04 三项授权源码整合

关联[Issue119](https://github.com/jmgim6276-arch/caishui-suiyue/issues/119)。用户通过桌面《合并.txt》授权先合并年薪、综合 Word 全竖版、客户资料管理简化版；正在进行的票据任务下一轮处理。旧包、分支、工作区、历史失败及私有证据保留。

## 固定来源与边界

| 项目 | 原 PR | 固定提交 |
| --- | --- | --- |
| 年薪预览、页签文字 | PR164 | e885fc50039c018193b75ee6851a05358cb9ec01 |
| 综合 Word 全竖版 | PR167 | 67d231b0dda8832ed355904dede0a733c74b10b6 |
| 客户资料管理客户端 | PR170 | 35b00c726bc7bf3ab714ec8ea01f8ce2279f20b5 |
| 客户资料管理后台 | 后台 PR117 | 02fd18be86993cce1e6e7f706ddf45f1f0cb5ca2 |

桌面起点和整体源码回退为 a1f9671214f42ddbeca9ecf49b2a84b2ddd9b943。独立树 `integration-accepted-three-20261104` 按报告、年薪、客户顺序 merge，保留所需祖先历史。PR169/171 的票据提交未纳入；相应 PDF panel/worker 与报告基线相同。

业务代码无冲突。PRODUCT 同段同时保留全 A4 竖版和账号 v2，版本文档冲突保留双方历史。在固定 d2a5f03e0de96286f13768853509f6c235452e77，两轴独立核对报告三个生产文件逐字节等于67d、workspace两个生产文件等于e885，其余 app 文件等于35b；未发现确定组合缺陷。

后台远端起点 d6e3fecde7b95fa7e40cc70e60adeb519d3414b0 是02fd祖先。PR117 已 retarget main、按固定02fd合并，合并提交 1b8ed0a74a2eb0b2fe49fa0620c56fabb6dcd7c3。`checkpoint/20261104-customer-service-main` 是远端分支而非 tag：后台 CLI 无非交互凭据，沿用已披露的连接器检查点例外。现役服务没有重新部署。

## 本轮实际验证

- 整合代码 Qt5.9/MinGW5.3 Release-O2，完整 `business_engine account_client account_verification` helper 从本树编译通过；使用固定后台02fd的临时 SQLite/随机 loopback 服务实跑89P/0F，网络字段白名单、无财务标记外发通过，捕获0，隔离服务已停止。
- 后台独立树 `accounts pensiondata contentcatalog` 全套93P/0F，Django系统检查通过；没有连接生产数据库。
- Word helper本树重新编译，23P/0F/1既有浏览器取消专用skip；未设置该专用冻结 HTML 环境，不把跳过记为通过。
- 年薪本树重新编译，预览、隐藏再显示失效、单位规则、可选公积金、结果和两尺寸页签绘制等定向12P/0F/0skip。首次 smart-tax-test 目标链接失败，因 MainWindow 已引用综合 Word renderer 而旧测试 .pro 未列其实现；仅在该测试目标加入既有 reportword.pri 后链接通过，业务源未改。
- 流程测试11P；文档门禁173本地链接/10锚点（最终文档另复验）。后台仓库没有桌面 `check-development-workflow.py`，首次调用缺文件已记录，不声称后台门禁脚本执行成功。
- 两轴独立审查整合边界和异步生命周期通过。全祖先 diff 的既有空白告警不改写成新增业务错误；本轮 authored diff 单独检查。

证据在本树 `build/integration-account/`、`build/integration-annual/`、`build/integration-word/`、`build/customer-v2-verification/05fc1512eb2e/`，后台证据在独立服务整合树 `build/integration119/tests.log`。均为本轮隔离回归；模块历史试用、截图和 Office 证据继续仅适用原提交。

## 运行与交付身份

本次是源码主线整合，没有生成新的统一完整运行包。现役后台仍30f8b056a95cc033254ba83db13b8333996e1917；云端客户端仍cf7b4aacc220a8c8eab8ae358f53961b4602b9af，完整包 `Caishui_20261104_content_cloud_02`，manifest `6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282`。客户资料页面视觉仍待验收，用户授权合并不改写该结论。

报告全竖版包仍a85、manifest ee04，年薪独立包仍f6d、manifest6d42，完整值见各原版本记录。新整合源码和上述旧运行身份明确分开。部署公钥按用户要求保留；没有迁移现役数据库、更新DNS或发行客户包。

本轮检查点 `checkpoint/20261104-accepted-three-verified`，base d2a5f03，Runtime unchanged:cf7b4aa。下一步：核最终整合 PR/head/CI后按授权合入桌面main，登记远端主线与合并检查点；后续统一完整包需从该主线重新构建并验证，票据工作待下一轮合并。

## 合并终态

桌面PR172已合main=b7b71a1e2dc03a25dd4d8d748f3d142b6084da59，原PR164/167/170均显示merged。验证head3e18af5的Source checks run41791097260 success。远端annotated checkpoint/20261104-accepted-three-main指向b7b71a1。后台PR117及收尾PR120均merged，main=07a78470990077649e66c76f33019d6f0c26eea5；文档head073ee1b Source checks run41791452070 success，远端检查点按已披露例外为分支。部署和原运行包未替换。

本收尾检查点checkpoint/20261104-accepted-three-closeout，base/文档回退b7b71a1；以后通过该检查点解析本文档版本，不把文档提交当新EXE。此处更新替代前面当时的下一步待合并描述。
