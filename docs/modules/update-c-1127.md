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

## Qt 和完整包

检查点 `checkpoint/20261127-update-c-media`。以 Qt 5.9 MinGW 5.3 的 qmake 生成 Release，启用 `business_engine account_client`。可用 `HELP_ASSET_PYTHON=<python.exe>` 指定 Python 3。常规 make 会把两份 QRC 定义的 136 个别名放到 EXE 旁的 assets，生成构建目录中的 help-assets.json。内容目录的发布、撤回及回退选择仍由 ContentCatalog 判断。税负率的显式测试目录仍可覆盖默认资源。

在隔离构建机运行以下命令。base 为已解出的固定 1126 包，清单 SHA256 为 `f6f3b725f482b17313d224feaa1b7779ef702d84dd964a6c13e1fb4f457106c5`。各 output 参数使用新目录。构建输入及测试公钥另外固定；源码、签名种子和测试探针不进入版本负载。

```text
python packaging/shuicanmou-2-recipe.py stage-managed --base <1126> --program <Qt release目录> --inventory <help-assets.json> --inventory-sha <资源清册哈希> --exe-sha <Qt EXE哈希> --source <实际构建HEAD> --version 2.0.0.1127 --release-id c-test-1127 --channel test --sequence 1127 --expires-at <Unix秒> --output <staged>
update-publisher manifest <staged/payload> <staged/candidate.json> <pool> <config> <key_id> --test-seed <测试种子>
python packaging/shuicanmou-2-recipe.py seal-managed --payload <staged/payload> --envelope <pool/manifest.json> --config <config> --bootstrap <固定根引导PE> --bootstrap-sha <引导哈希> --publisher <update-publisher.exe> --output <完整包目录>
python scripts/package-unified-tester.py installer --package <完整包目录> --output <setup> --compiler <makensis.exe> --expected-manifest <完整包目录/manifest.json哈希> --verifier-compiler <g++.exe> --product-id CaishuiUpdateCTest
update-publisher receipt <pool/manifest.json> <最终安装器> <固定根引导PE> <receipt.json> <config> <key_id> --test-seed <测试种子>
python tests/update-c-inventory.py app <staged/payload> <pool/manifest.json>
python tests/update-c-media.py --build <产品对象目录> --program <staged/payload/program> --qt <Qt目录> --mingw <编译器bin> --evidence <新目录>
```

NSIS 调用使用带 E 组托管安装逻辑的固定源码。独立用例以 Qt 实际 DPR 1.5 和 3 验证登录图、工资与年薪页面收入问号的 342 帧原版 GIF、悬停文字以及财务报告按钮播放，输出每档八张 PNG。差异用例给临时 GIF 字节增加合法注释，量出一个新增 blob，保留其他成员哈希；联合第二次真实构建在协调任务登记。回退可使用协议检查点或固定 1126 包。

## 旧版更新配置与说明清理

检查点 `checkpoint/20261127-update-c-managed-metadata`。完整检查 1126 基线受管清册及可读设置，发现旧构建说明与 program/desktop-update.json 的公网 v2 stable 配置。托管组装跳过旧整包执行器和其旁路配置；已有客户端独立安装包仍按各自旧协议运行。版本内测试说明保留业务入口，写明“立即重启”和“稍后”的处理时机，签入版本清单。安装器可从该文件读取一致的根说明来源。复跑 inventory 测试同时校验内容、清单哈希和旧文件缺席。

已签 1127/test、1128/test 原物作为早期证据保留。协调给修正后的 test 包使用新身份 1129；隔离 stable 的兼容包独立签署。回退本次组装规则可取上一个 C 组媒体检查点。实际 SHA 和封包放行均由 #161/#95 的协调回执记录。
