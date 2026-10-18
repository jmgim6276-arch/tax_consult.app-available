# 开公司类型选择：图片适配小窗口

沿Issue91 / Draft PR143，起点与回退 `021943754168691eb013c1e032ef99814502011f`，批次base仍e3d6881。只改私有预览、测试、打包说明及模块文档；18px正文、分组行业47项原值、原公式/完整正文/HTML与CSV导出继续保留。

## 新旧要求

用户截图 `屏幕截图 2026-10-18 133042.png` SHA256 `97588943fb9b46c84b0430bd6ca97068e7deae500047743903dde6a4236b07e8` 显示02包1200px图片在小窗口被右侧裁出可见区。新要求“稍微缩小，至少完整显示，不虚化”替代上一轮固定两倍；其余不变，无无法查明的关键选择。

七项原PNG均855像素宽（高491–665），固定1200px属于超原图放大。本次不替换/生成素材，预览显示宽度为 `floor(min(viewport宽－2×文档边距－2, 原图宽/DPR))`，保持原图宽高比；每次从原始PNG平滑缩小，不从上次缩略图反复采样。随窗口变化更新；结果正文仍可纵向滚动，图片完整宽度可见，不需要横向拖动。原图本身的细节上限不由软件凭空增加。

## 验证与边界

- 离屏全套12P/0F/0S，6.219秒、exit0、PID11732释放；DPR2定向图片槽3P/0F/0S、0.563秒、PID12092释放。覆盖620/980/1100宽度来回调整、重新加载、等比例、不超原像素、无横滚、原文字与原导出；保留564原输出SHA及21场景往返。
- 原生I91-FIT-R1实跑12P/0F/0S、exit0、9.875秒、PID1680正常释放。1248×828及1360×860两图已核，原图完整宽度和最右表格列可见，无横滚。证据 `evidence/business-entity-fit-20261018`。本补充独立1轮2图已用尽，旧4+3图已耗尽且不重置。
- 完整business_engine Release -O2增量编译exit0，EXE `1ec6568aeac2b88048736fe3b8ef5a7722f61e0ad3c94cf0b3f15f6ae2fd1f0a`。无引擎/共享接入修改。
- 五项教学动画仍缺原素材；原生保存对话框人工操作、干净Windows、全产品等价未验继续保留。不能将自测当用户验收。

## 交付

应用源码 `9f49690c10a9b2eb5832c848275fe58b8df8b804` / `checkpoint/20261018-business-entity-image-fit` 已推送。新入口 `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261018_business_entity_03/START_ABSOLUTE.cmd`。

最终manifest `51eba979e24857c5ef36227a00054bcd5f60d693143b95bc6932b504185d2af3`；EXE `1ec6568aeac2b88048736fe3b8ef5a7722f61e0ad3c94cf0b3f15f6ae2fd1f0a`。5564文件长度/hash及CHECK_COPY通过。仅系统PATH健康exit0、1.578秒/PID6424释放。协调I91-PACKAGE03-20261018-B01直接消息许可后，0图同EXE/cwd原生直启一次，版本/响应/包内qwindows路径/hash通过，exit0、3.110秒/PID24888正常释放，无强停；没有实跑START外层或冒充人工入口验收。启动manifest `3f0dd0060065010f891a193767d2d686f6c4648d89c5cf96716cb9777f56b86f`，最终只补验证元数据，EXE和声明文件不变。

文档交接检查点 `checkpoint/20261018-business-entity-image-fit-handoff`，Runtime仍9f49690。源提交远端三checks实际FAILURE，annotation为账户付款/额度阻止启动，不称CI通过。旧02与统一包manifest再次核对不变。用户验收待记，下一步从03入口检查小窗口大图；运行回退02整目录，源码回退另树0219437，文档回退9f49690。不合并、不发布、不清理。
