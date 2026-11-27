# P0.1 跨仓测试向量

`manifest.json` 与 `receipt.json` 是按协议签名的完整信封。使用 `inputs.json` 中的 Base64 Ed25519 公钥对解码后的 payload 原文验签。回执的 manifest_sha256 对完整 manifest.json 的原始字节求哈希。对版本字符串作单字节变更后须拒绝原签名。清单内包含一个零字节文件与两个中文路径。`staged-ready.json` 是 deferred 示例，应当配合签名数据验证。

此目录只用于验证协议互通。测试私钥已随临时目录释放，安装器及启动器示例字节不构成 PE；产物发布与 Windows 安装需用独立真实构建验收。实际 Git 工作区中本目录内 JSON 要按原始字节读取，请勿重新格式化。
