# 工资条第二版七图复核：一项状态提示待修

关联[任务126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126)和[Draft PR193](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/193)。按协调批准的647e592ac7bd1aa082ee299cef88bf2218c1577ca1ed8fc3cf94b79cb87aa2a8固定计划，一次采完原7帧，无重拍。生产源码仍d48f8ea5b56a6fbeab68f22598da034de82bcc2f，私有执行器来源d1898222de198f4d68b805cdc8885256087140b1；本阶段只记录实际结果，不修改产品或候选包。

## 结果与身份

新增7图，原工资条6图保留，累计13；历史票据36图另记。原79de计划没有采图，更新的647e计划捕获7帧。执行前后均按d48/acbc/4646同一固定身份验证5793项通过，finally后验凭证保留；原完整目录和桌面入口未替换。

| 场景 | 实际PNG像素 | 有效DPR |
| --- | --- | --- |
| 空页 | 1248×828 | 1 |
| 导入后邮件编辑区 | 1248×828 | 1 |
| 工资条及邮件预览 | 700×570 | 1 |
| 发送确认后返回核对 | 337×228 | 1 |
| 模拟失败/未知任务明细 | 1248×828 | 1 |
| 未配置发件邮箱说明 | 409×95 | 1 |
| 继承1.5的邮件编辑区 | 1248×828 | 1 |

索引为外部paseo/artifacts/payslip-modern-assembly-20261109/visual-plan-1109/visual-index.json，SHA256为c69e8ff55c71d85087893127115ed056a8e37e8cc3770358d7942c9edf23e282；PNG及各帧JSON在captures和capture-once。索引记录作者逐张original查看，visualPass=false，开放状态问题没有隐藏。独立Standards随后首次逐张original复核7图，核对尺寸/摘要和记录，未重拍或运行helper；这是原独立规范reviewer的逐图检查，不等于fresh视觉reviewer和documenter两项均完成；新上下文视觉复核正在另行进行，documenter尚未完成。均不替代此前停止的业务Spec评审。

## 确定问题

P2：任务图已经显示失败1、待核对1，本地工资条worker已完成，但上方仍显示“正在读取或生成工资条……”。应在本地准备完成后结束该进度提示，避免用户继续等待。作者与独立复核结论一致；尚未修复或取得修后图片，不称视觉通过。

其余6图未见确定文字重叠或按钮裁切。loaded/task为正常底部滚动，上方内容移出视口符合该状态；任务表、末行及底部操作完整可见。正文编辑器保留自己的滚动条，不把未滚出的末行当作已完整展示。

## 保留的限制与下一步

页面/预览字体13px，消息框12px，与计划一致。继承1.5被生产密度策略归一为DPR1；两张loaded PNG字节相同，不能据此称已验Windows系统150%。Close、Show Details及OK仍为英文标准按钮，是已记录限制。

私有VisualMail的连接可用、失败与未知用于呈现界面，不是实际SMTP连接或发信；没有运行实际生产EXE登录点击自动化。照片不消除既有CI failure、独立Spec未取得或普通Check清空输入限制。

协调已准只在私有RunFrozen成功回调前修正完成提示，先做实际Preview/Task红绿断言并核对Load/Export专属提示和失败/旧回调，独立候选02采用0.4.3.1110。旧1109候选01及7图全部保留。原采图预算已耗尽，task单帧修后差量仅为提议，须新源码/包/helper/计划固定后再协调，不自动新增截图。
