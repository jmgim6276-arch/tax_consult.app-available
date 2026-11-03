---
version: 1
slug: "app-invoiceprocessingpdfpanel-h"
primary_target: "app/invoiceprocessingpdfpanel.h"
related_targets: ["app/invoiceprocessingpdfworker.cpp"]
---

# 票据批量处理 P0

Issue115；现有 Windows Qt Operate 工作面的局部完善。用户已授权实施，继承白底、克制蓝色、紧凑中文及原生控件，不更换视觉世界。PRODUCT.md 为功能边界；根 DESIGN 及侧车历史漂移不在本轮修复。

## 局部方向契约

THESIS：用户能看清哪些 PDF 参与本次合并，并获得可核对的打印文件。

STORY：选择/拖入文件 → 检查逐项状态 → 勾选与排序 → 原页或 A4 拼版/裁剪 → 生成 → 打开文件或目录。

FIRST VIEWPORT：队列表格是主体；下方保留智能合并、报销、Excel、转换四组和状态/结果动作。1248×828 与1360×860均无需外层滚动，长列表仅表内滚动。

OWN-WORLD：沿用既有 Qt 按钮、细边框、白色工作区和蓝色导航。重复有效项默认勾选，参与数量/页数与生成按钮同步；异常行保留说明但不参与。长路径/状态原生省略并可查看提示。

FORM：原页禁用方向；2/4源页按A4横竖版拼入，末页空位保留。智能裁剪默认关闭，旋转/批注/不确定页保留并说明；批注页不允许2/4拼版。处理中可取消，过期结果不得出现可用入口。后续三组明确未接入，不能误示已完成。

## 验证范围

固定业务源码c42c2425ec5dc594df049740e9db620edfd0066b；plan04批准9图且实际9/9，无重试。两张链接真实产品对象的probe主窗为96 DPI/DPR1，七张合成PDF覆盖外围裁剪、旋转回退、图像/矢量、2/4页与末页。独立fresh视觉审查disposition ship，无本范围material finding。

主窗图片不是实际EXE点击自动化；实际EXE启动/health/install另有运行凭证。Computer Use连接不可用，真实点击链待人工试用；高DPI、所有交互状态、真实扫码及完整打印机验证不在上述视觉结论中。合成黑白图形不是可扫二维码。原计划冻结的“0 captures”是捕获前状态，最终索引/交付收据记录9/9已消耗，不再新增捕获。
