# 本机18087工资条客户端验收归档

[当前交付与使用说明](../../docs/payslip-v2-local-18087.md)。这里保留实际private helper源码、原recipe、严格status门禁与3项反例、Desktop用户工具的原字节，SHA见identity.json。没有密码、SMTP授权码、DB、密钥或EXE。

CPP复用实际f186生产对象、调用RunAccountApplication，仅使用本机新匿名账号。run recipe需要已核固定且clean的backend源码、受保护root，仅读DPAPI logins内存并将customer字段经stdin交Qt；不调用human show-credentials、不读取SMTP秘密。实际使用后台config-venv Python；主Python缺Django的run01失败发生于凭据读取/客户端启动前，保留在外部凭证。新run02通过不覆盖旧目录。

status门禁同时要求本次runId、开始后UTC、HTTP200/api1/unconfigured/availableFalse/canSendFalse/双flagFalse，发送禁用与本地预览不能单独证明接口成功。纯门禁测试可单独运行test_status_gate.py；3P不是实际HTTP故障注入。实际正例另见外部run02凭证。用户查看.cmd --check仅查源码子树和依赖，不显示凭据；本人明文查看未由agent执行。此归档不得直接当通用安装器盲重跑。
