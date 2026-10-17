# 开公司类型选择：用户补充修订

沿 [Issue91](https://github.com/jmgim6276-arch/caishui-suiyue/issues/91)、[PR143](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/143)，起点/源码回退 `5f45eca59ae838e19424b6781ccfc1eb05818ff3`。固定批次base仍e3d6881，原模块要求见 [前阶段记录](BUSINESS_ENTITY_20261017.md)。仅私有页面/测试/打包器/模块记录，current-version只追加模块段落；统一existing_fix_02和旧business_entity_01完整包保留。

## 要求核对

用户录屏 `C:/Users/22865/Videos/屏幕录制/屏幕录制 2026-10-17 210012.mp4`，3.97秒、1228×814、SHA256 `86056e7f5defe050ed29aaec4869a748fd51c96591d5809af0a02b1f42fa388f`。从现有视频提取参考帧，不是新软件截图。

1. 点击“所处行业”打开五组按钮面板，当前值高亮，点选立即回填收起；Esc/点击外部不更改已选值，离开页面关闭面板。保留蓝白配色。全部47项原模型行业和值保留，按录屏五类组织；原模型额外“医疗及医疗器械制造”仍在制造业组，不能因为视频只有46项而删业务值。
2. 结果正文15px→18px（+20%）。
3. 原图显示宽度600px→1200px，保持原图宽高比，内部结果栏可横向滚动。整页无新增滚动，原正文/公式/HTML及CSV导出不变。

三项是局部细化，与固定元、蓝白、保留原全文/默认值/导出等旧要求不冲突，无需用户补选。五项原教学动画素材缺口照旧；没有使用生成图替换原图。

## 证据与限制

- 新增行业47项/回填/高亮/Esc/切页关闭，18px字号/1200px图宽及原600px导出断言。原564例完整输出SHA、21场景往返等测试保留。
- 离屏12P/0F/0S、exit0，5.609秒，PID26408释放。首次未加载开发环境DLL PATH，exit3221225781且无有效测试输出；加载env.ps1后通过，失败记录保留。
- 完整business_engine Release -O2增量编译exit0；EXE `c3207271ceec85defbcc8b84310accc735db0c97d9b067fd0a6b0a070ac1dafd`。仅本页私有header变化，无引擎修改。
- 旧预算2/2轮4/4已耗尽；补充经协调评论6234274516单独追加1轮最多3图（两主窗结果、一个行业面板），不是旧预算重置。
- 新原生I91-SUPPLEMENT-R1实际12P/0F/0S、exit0、9.75秒、PID24108释放，无强停；三图已核，正文/大图/五组行业标签可见，原图右部用内部横滚可达。补充1/1轮3/3用完，不再捕图。证据目录 `evidence/business-entity-supplement-20261017`。
- 旧QFSFileEngine空路径警告保留；人工原生保存对话框、干净Windows及全产品完整等价仍未验。

## 交接

应用源码 `343faa2cdb66e97219e2231d986ff9b8ff61cc24` / `checkpoint/20261017-business-entity-industry-preview` 已推。02独立入口：`C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_02/START_ABSOLUTE.cmd`。

最终manifest SHA256 `6b99904e72c2a877cd18a07a1c4aa1dfd1eff389bcae644c1f39380d09a666f0`；EXE SHA256 `c3207271ceec85defbcc8b84310accc735db0c97d9b067fd0a6b0a070ac1dafd`。5564声明文件长度/hash通过，CHECK_COPY实际exit0；仅系统PATH的包内offscreen健康exit0，1.5秒、PID21976释放。协调评论6234977905批准一次0图原生直启，同EXE/cwd、版本标题/响应及包内qwindows路径/hash通过，exit0、2.078秒、PID15464正常释放，无强停。并非START外层实跑。启动时manifest `d3a9dec1efc57f76a8fe26dd0b5c2ce19bd2bc3361257f833c434e8ec1a146b0`，最终只补清单验证元数据；所有声明文件再次完整核验通过。

交接文档检查点 `checkpoint/20261017-business-entity-supplement-handoff`，Runtime仍343faa2。应用源码的远端三checks均FAILURE，annotation为账户付款/额度阻止启动，不记CI通过。旧01 manifest 50adaf8d…eea072及统一包manifest 5801454a…94fcf3复核未变。

用户验收待记。下一步从02入口检查行业面板、正文和大图；源码回退另树5f45eca，运行回退旧01或统一existing_fix_02整目录。五项原动画仍缺素材，不合并、不部署、不客户发布、不清理。
