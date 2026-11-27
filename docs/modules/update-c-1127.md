# #161 外置资源与离线签名构建

工作起点 `0696cd6a289aa4d645b0d8d16af5203adc0697b6`。1127/test 版本配置由协调提交 `24d518fe4c79eb905d7f18d3341c178fa3f4f85c` 固定。1126 正式包身份见 [当前交付记录](../current-version.md)。

## 签名工具

检查点 `checkpoint/20261127-update-c-protocol`。撤回本阶段可回到上述协调配置提交。使用锁定的 Rust 1.88 GNU 与 Cargo.lock，在 updater 下构建 `cargo build --locked --bin update-publisher`。固定协议向量由协调提供，原始字节不得改写。

```text
python tests/update-c-protocol.py <update-publisher.exe> <update-protocol-p01目录> <实际PE>
update-publisher manifest <最终受管目录> <candidate.json> <新的文件池目录> <update-config.json> <key_id> --signer <签名程序绝对路径>
update-publisher receipt <manifest.json> <最终安装器> <根启动器> <新的receipt.json> <update-config.json> <key_id> --signer <签名程序绝对路径>
```

配置含 product、channel、feed 和 public_keys。受控签名程序接受单一 key_id 参数，从 stdin 读取原始 payload，从 stdout 返回 64 字节 Ed25519 签名；发布工具用配置中的公钥复核。隔离 test 渠道另支持 `--test-seed <临时文件>`。稳定渠道必须使用受控接口。阶段一按清单核对整个最终目录，输出完整签名信封及按 SHA256 去重的文件池。阶段二绑定安装器字节、引导器和清单信封。验签接口为 Rust `manifest::verify(bytes, &config, check_expiry)` 与 `manifest::verify_receipt(bytes, &config)`。序号单调性及相同序号的清单身份由掌握渠道或安装历史的调用方判断。

首轮独立测试通过 28 项，含协调向量、中文/零字节、重复键与受损签名、身份和路径错误、实际 PE 回执及文件池可复现性。下一步在 1127/test 上核验完整 Qt/NSIS 负载。运行证据目录为 `CaishuiDev/evidence/update-system-1127/c`。线上状态由协调另行记录。
