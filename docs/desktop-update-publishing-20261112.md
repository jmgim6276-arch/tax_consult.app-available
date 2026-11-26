# 后台发布桌面更新

## 自动更新过渡版

2026-11-18用户确认以[自动下载、正常退出后安装重启](automatic-installer-update-20261118.md)替代浏览器下载。1120 引入此流程。1123 的账号工作窗口缺少退出安装标记，受影响设备须手动安装一次 1125；1125 的后续升级已完成隔离验证。后台仍上传EXE并单独发布更高版本，客户端不改用另一种发布格式。下文“浏览器下载/用户手动安装”仅适用于旧客户端；候选是否已封包与当前入口统一见[当前版本](current-version.md)。后台界面显示2.0不替代PE四段版本，同版不会触发更新。

## 当前填写口径（2026-11-18）

后台“源码提交”填写**本次上传EXE安装器的构建源码提交**，必须是完整40位小写十六进制值。它用于制品追溯并作为sourceCommit返回客户端；已核对后台clientupdates/services.py只做格式校验，没有解包比对内部manifest。客户端app/manualupdates.h也只校验其格式，不拿它判定是否有新版。1120填写值见[自动更新完整包交付](automatic-installer-update-20261118.md#完整包交付)；1119历史值见[安装修复包交付](installer-recovery-20261118.md#后台上传填写值)。文档收尾提交不能替换实际构建源码。

版本号必须与EXE的四段PE版本一致；客户端只提示高于本地版本的更新。同版本安装修复可手动运行，但不构成同版本客户端的在线升级。同渠道已有该版本记录时不能另建同版记录，已发布后必须重新生成更高内部版本的安装包；不能只改文件名或表单版本。上传仅保存草稿，发布是独立操作。

2026-11-18知识收尾只读核对canonical stable API，返回2.0.0.1119、sourceCommit a2c3e0d2ce10017436c5ba467300479a2aa75931及直接setup.exe下载地址；1120尚未出现在此渠道。此结果不证明1120已上传为草稿，也不代表生产端到端自动安装已验收。下文为2026-11-12设计与当时验收记录，不代表今天的发布状态。

2026-11-12后续用户决定：“可以后台页面显示验收通过”。登记为用户显示验收通过；下文视觉OPEN及工具受限均是此前技术证据，不删除、不追认工具通过。用户已被明确告知当前只有静态预览、没有持续运行的可登录预览后台，正式服务未部署。此次不代表实际上传/发布/下载/升级或生产验收，也不触发部署；源码和运行包不变。

总任务[Issue143](https://github.com/jmgim6276-arch/caishui-suiyue/issues/143)，后台实现[Issue144](https://github.com/jmgim6276-arch/caishui-suiyue/issues/144)。用户已接受0.4.7.1111实机效果，并同意管理员上传安装包/更新说明、单独确认发布、用户收到提示后下载安装。首版复用现有浏览器下载流程，不承诺程序内下载安装或代码签名已完成。

## 管理员流程

上传Setup和四段版本、说明、源码身份，选测试或正式渠道，保存草稿。服务端流式写入独立制品目录、计算SHA256/大小并检查PE版本。管理员核对确认页后单独发布；保存草稿不会推给用户。两个渠道独立，不自动给指定账号灰度。已发布制品不覆盖，后续修复发更高版本。

撤回当前发布后，渠道返回无发布；不自动回落历史旧版本。撤回制品的旧下载URL拒绝访问。已被用户下载到电脑的文件无法远程收回。保留历史与审计，现有工资邮件生产模块不随本任务改动。

## 冻结的接口

`GET /api/v2/updates/test/latest.json` 或 `GET /api/v2/updates/stable/latest.json`。匿名HTTPS443，无query/重定向/cookie/账号/设备/财务参数。无发布为204空响应；有发布200 JSON，不超过131072bytes。响应必须禁止缓存，撤回后不能由旧缓存继续推荐。

```json
{
  "schemaVersion": 1,
  "product": "caishui-expert",
  "channel": "test",
  "version": "0.4.8.1112",
  "notes": "公开更新说明",
  "downloadUrl": "https://updates.example.test/api/v2/updates/releases/1/download",
  "bytes": 312312224,
  "sha256": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
  "sourceCommit": "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
}
```

上例域名/版本/哈希仅为协议示例，不是真实发布。notes上限4000 UTF16代码单元；非BMP字符占两单位。版本四段整数各0..65535，不接受多余前导零。下载同HTTPS主机/443，无query、fragment或userinfo。后台上传上限512MiB，当前已验收Setup312312224bytes可容纳。sha256为实际文件64位小写hex；sourceCommit40位小写hex。仅暴露已发布制品。

客户端网络失败、错误响应/身份/渠道/元数据不显示“最新版”，可继续业务；204显示此渠道暂无发布。同版和旧版不提示安装。每次点击重新获取发布状态并清除旧offer，已有说明弹窗关闭，防止无限使用缓存。用户点击已知“下载新版”时重新核对后显示最新说明。下载到浏览器，服务端下载URL再次检查撤回；客户端此模式不声称自动验证下载完成的文件。

## 过渡与验证

当前已验收0.4.7.1111的feedUrl为空，无法凭空获知新服务地址。上线并验证真实HTTPS后生成升版过渡包，用户手动安装一次，才有后续通知。不得修改已封存包的配置或沿用已分发版本号。正式源、部署整合树和真实安装升级需单独核验；准备阶段不启用未经验证URL。

客户端起点6bbf5f8a957a906555b1c5d0359504edb1b6433a（依赖PR201，运行源7f2d94f8），后台另从main07a7847开发，不借此宣称PR142回归已修复。生产集成必须保留现有a7bba0c工资模块，不能用旧main覆盖生产。测试包括204/新版本/同旧版/撤回/错误清缓存、渠道隔离、权限/CSRF、上传PE/大小/哈希、草稿下载拒绝、发布确认过期/并发及撤回旧链接。

本地客户端44项协议断言通过；包含真实WinHTTP取消路径。第一轮测试运行器误用目标EXE名称，纠正为qmake实际release-protocol-test.exe后通过。第一次构建脚本被PowerShell执行策略阻止，没有编译；通过单次子进程ExecutionPolicy Bypass重跑，未修改机器执行策略。完整编译、后台联调、生产HTTPS和过渡安装包状态随阶段记录更新，不能将本地协议通过称为已上线。

## 2026-11-12 固定源码验证结果

客户端固定`8d0abc931bfc6c64ea3fd5dc95653963f6f01d04`，[PR202](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/202)叠PR201。最终44协议断言、11工作流测试、236文档链接/12锚点通过；正式HTTPS Qt5.9/MinGW account_client/business_engine Release完整构建及最后增量均exit0，EXE SHA256 `9c1510bc73e736f6a74d9352c32e7bd484e8764d6f387e44ac612c4f83ce3959`。仅用于构建验证，没有把同版本号的不同EXE分发成新包。Standards/Spec两轴分别0确定finding，只覆盖该客户端差异。源码CI43142963686失败，不记通过。

后台候选`cc7c10ffca939862542b10176f090b968262e948`在独立数据库生成匿名API响应，协调用实际Qt parser读取`paseo/artifacts/client-updates-20261112/test-latest-fixture.json`通过；同目录`fixture-receipt.json`记录200、no-store/no-cache、撤回feed204、旧download404。该fixture使用合成PE和源码a×40，不是可分发包，也不是生产HTTPS请求。协调读取最终后台日志113项通过；不代替生产或真实下载验收。

后台视觉尚未通过：协调实际检查原desktop图中文乱码，定位为预览导出丢HTTP UTF8 charset；保留原HTML/图。补预览charset后的desktop/mobile图中文恢复，但主题图形尺寸和样式/移动横溢仍异常，不能仅凭源码CSS或HTTP200称视觉正常。后台owner报告自动审批拒绝Start-Process Edge截图操作（blocked by policy），官方cua浏览器工具返回host unavailable；未绕过、未继续盲截。当前仅完成可评审代码和本地协议/业务测试；待恢复受支持的页面验证后再收尾，不请求生产上线批准。旧0.4.7.1111安装及包保持不变。
