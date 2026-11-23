# 合同下载与智能算税说明动图

桌面分支 `feat/gif-contract-materials-1123` 以 1123 协调提交 `c76ab12f7438454584ea7c2d1ea39e7fc996ac15` 为起点。需求和验收记录见[任务 154](https://github.com/jmgim6276-arch/caishui-suiyue/issues/154)。

## 合同下载

1123 资料库的 1,506 项合同中，「补充资料」84 项、「原版模板」64 项从合同下载的分类、全部、搜索、计数及分页中隐藏。其余 1,358 项可继续浏览。算税入口仍能按原索引读取合同或填写模板。

「资料其他」共 102 项。先展示 58 项原配缩略图，之后展示 44 项首页，两组内部保留各自的原顺序。24 份独立文档取第一张幻灯片或第一打印页，20 份 ZIP 取归档顺序中首份 Office/PDF 文档的第一页。离线资料包内的 `pages.json` 记录每个条目的原文指纹、ZIP 内部文件名和图片指纹。原始资料文件与索引可独立核对。

### 完整包组装

现成外置首页包位于本机 `CaishuiDev/evidence/gif-contract-materials-1123/contract-first-pages.zip`，SHA256 为 `61952f59f9c486259ead394ec74569ee39464ea4597695d21d6a4db9dcaa8644`。使用完整包配方时加入 `--contract-first-pages <该ZIP>`。配方验证索引和资料指纹后，将 44 个文件写入 `program/library/first-pages/` 并纳入运行包清单。打包机可从同版资料库重新生成首页包。客户浏览资料时直接读取 PNG。

```powershell
python packaging/contract_first_pages.py <library目录> <新输出ZIP>
```

生成工具使用 Windows Office 及 Python 的 Pillow、pypdfium2。制作本轮样本时使用本机 Office 16。文档、幻灯片或工作表从临时只读副本导出。ZIP 中包含多个文档时可在 `pages.json` 核对所选成员。字体或 Office 版本变化可能改变重新生成的像素。

## 智能算税

「岁月代码」中的两份原始源码 ZIP 和一份报告候选源码 ZIP 均只有引用或代码。对照五处原代码及本机旧版安装目录的同名 `seps` 媒体，按既有资料恢复方法生成 GIF。修改限于新副本的六字节文件签名。已逐帧解码并核对主题；文件及源码摘要见[素材记录](../app/assets/source-info/provenance.json)。

| 客户入口 | 源素材 | 帧数 |
| --- | --- | ---: |
| 工资个税规划 → 个税测算 → 工资与劳务差异 | gzvslwbc | 91 |
| 工资个税规划 → 个税测算 → 工资组成 | gzzc | 342 |
| 个体户算税 → 成本费用原文 | gthcb | 112 |
| 企业减资算税 → 减资流程动图 | jzlc | 138 |
| 合伙创业股权评估 → 混合持股分红汇总 | gqfhjs | 100 |

Qt 5.9 / MinGW Release 下，图库测试 17 项通过；Windows 图库定向运行 4 项通过。测试逐页比较 102 张实际显示的图片与原图或首页，也验证了搜索、打开与另存。五个算税入口均实际打开弹窗并收到下一帧。Windows 算税说明及主窗资料导航 4 项通过；九份模板、填写和另存等合同回归 7 项通过。生产配置的业务 EXE 编译成功。安装包及客户机复测由下一轮整合执行。
