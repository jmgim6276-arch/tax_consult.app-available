param(
    [Parameter(Mandatory=$true)][string]$SourcePackage,
    [Parameter(Mandatory=$true)][string]$Destination,
    [Parameter(Mandatory=$true)][string]$SourceCommit,
    [Parameter(Mandatory=$true)][string]$Checkpoint,
    [Parameter(Mandatory=$true)][string]$Executable,
    [Parameter(Mandatory=$true)][string]$Worker,
    [Parameter(Mandatory=$true)][string]$ExpectedExecutableSha256,
    [Parameter(Mandatory=$true)][string]$ExpectedWorkerSha256
)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$parentSource = 'a85c157685cb8303b810cbc50bbc651ee923af57'
$parentManifest = 'ee04c03d6d248c94cc505496c6ce67fc94cc011d879effd6b6614bb0237f0a54'
$developmentBase = '67d231b0dda8832ed355904dede0a733c74b10b6'
function Hash([string]$Path) { (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToLowerInvariant() }
function Inside([string]$Root, [string]$Relative) {
    if ($Relative -match '(^/|\\|:|(^|/)\.\.?(/|$))') { throw 'Invalid manifest path.' }
    $resolved = [IO.Path]::GetFullPath((Join-Path $Root $Relative))
    if (-not $resolved.StartsWith($Root.TrimEnd('\')+'\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Path escapes package.' }
    return $resolved
}
function VerifyFile([string]$Path, $Entry) {
    $item = Get-Item -LiteralPath $Path
    if (($item.Attributes -band [IO.FileAttributes]::ReparsePoint) -or $item.Length -ne $Entry.bytes -or (Hash $Path) -ne $Entry.sha256) {
        throw "File identity mismatch: $($Entry.path)"
    }
}
if ($SourceCommit -notmatch '^[a-f0-9]{40}$' -or $ExpectedExecutableSha256 -notmatch '^[a-f0-9]{64}$' -or $ExpectedWorkerSha256 -notmatch '^[a-f0-9]{64}$') { throw 'Full lowercase identities required.' }
if ($Checkpoint -notmatch '^checkpoint/[a-zA-Z0-9/-]+$') { throw 'Invalid checkpoint.' }
$resolvedTag = & git -C $repo rev-parse --verify "refs/tags/$Checkpoint^{commit}"
if ($LASTEXITCODE -ne 0 -or $resolvedTag -ne $SourceCommit) { throw 'Source checkpoint mismatch.' }
$sourceRoot = (Resolve-Path -LiteralPath $SourcePackage).Path
$targetRoot = [IO.Path]::GetFullPath($Destination)
if (Test-Path -LiteralPath $targetRoot) { throw 'Destination exists. Use a new independent directory.' }
if ($targetRoot.StartsWith($sourceRoot.TrimEnd('\')+'\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Destination must not be inside parent package.' }
$manifestPath = Join-Path $sourceRoot 'manifest.json'
if ((Hash $manifestPath) -ne $parentManifest) { throw 'Parent manifest mismatch.' }
$parent = Get-Content -LiteralPath $manifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
if ($parent.sourceCommit -ne $parentSource -or $parent.files.Count -ne 5581) { throw 'Unexpected parent package.' }
if ((Hash $Executable) -ne $ExpectedExecutableSha256 -or (Hash $Worker) -ne $ExpectedWorkerSha256) { throw 'Build identity mismatch.' }
$seen = @{}
foreach ($entry in $parent.files) {
    if ($seen.ContainsKey($entry.path)) { throw 'Duplicate parent manifest path.' }
    $seen[$entry.path] = $true
    VerifyFile (Inside $sourceRoot $entry.path) $entry
}
[void](New-Item -ItemType Directory -Path $targetRoot)
$replacements = @{'program/caishui-ui-shell.exe'=$Executable; 'program/invoice-processing-pdf-worker.exe'=$Worker}
foreach ($entry in $parent.files) {
    $target = Inside $targetRoot $entry.path
    [void](New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target))
    if ($replacements.ContainsKey($entry.path)) { Copy-Item -LiteralPath $replacements[$entry.path] -Destination $target }
    else { Copy-Item -LiteralPath (Inside $sourceRoot $entry.path) -Destination $target; VerifyFile $target $entry }
}
foreach ($relative in $replacements.Keys) { if (-not $seen.ContainsKey($relative)) { throw 'Replacement missing from parent manifest.' } }
if ((Hash (Inside $targetRoot 'program/caishui-ui-shell.exe')) -ne $ExpectedExecutableSha256 -or
    (Hash (Inside $targetRoot 'program/invoice-processing-pdf-worker.exe')) -ne $ExpectedWorkerSha256) {
    throw 'Copied build identity mismatch. Candidate directory retained for diagnosis; no manifest published.'
}
$launcher = "@echo off`r`ncd /d `"%~dp0program`"`r`nstart `"`" `"%~dp0program\caishui-ui-shell.exe`"`r`n"
[IO.File]::WriteAllText((Join-Path $targetRoot 'START_INVOICE_BATCH.cmd'), $launcher, [Text.Encoding]::ASCII)
$instructions = @'
票据批量处理 P0 内部试用

请使用 START_INVOICE_BATCH.cmd 启动，再进入“票据处理 → 票据批量处理”。
支持 PDF 多选、拖入、移除、单项排序；错误行保留显示且不参与合并，不阻止有效文件。
首列勾选决定本次参与文件；默认所有有效文件参与。生成前请核对参与数量、页数和不参与项。
相同内容文件会提示重复，默认保留，可由你选择移除。这里尚不识别票号或购方信息。
保留原页或每张 A4 拼入 2/4 个源页面，可选横向、纵向。含批注、印章或表单的页面禁止2/4页拼版，请选择原页模式。
智能裁剪默认关闭；开启后检查全部可见像素并交叉核对对象与文字边界，保留留白。已有裁切框的票据可去掉外围纸张空白。旋转、批注、边界不明或超出资源上限时保留原页并提示。
生成后请打开文件核对二维码、印章、备注及多票内容，再打印。原 PDF 不修改。
每批最多 100 文件、200 页，单文件 50 MiB、总计 100 MiB；输出选择新的 PDF 文件名。
处理时可以取消；检查后文件变化需要重新添加或调整列表触发检查。
报销单、Excel 明细导出、OFD 转换等属于后续阶段，本包不冒称已完成。
本目录保留父包资料和历史说明，票据本轮请以本文件为准。旧已验收包保持原样。
这是内部试用候选，尚未合并或客户发布；请保留完整目录。
'@
[IO.File]::WriteAllText((Join-Path $targetRoot 'INVOICE_BATCH_README.txt'), $instructions, [Text.UTF8Encoding]::new($true))
$entries = @(Get-ChildItem -LiteralPath $targetRoot -Recurse -File | Sort-Object FullName | ForEach-Object {
    [ordered]@{path=$_.FullName.Substring($targetRoot.Length+1).Replace('\','/'); bytes=$_.Length; sha256=(Hash $_.FullName)}
})
$recordedExe = @($entries | Where-Object { $_.path -eq 'program/caishui-ui-shell.exe' })
$recordedWorker = @($entries | Where-Object { $_.path -eq 'program/invoice-processing-pdf-worker.exe' })
if ($recordedExe.Count -ne 1 -or $recordedWorker.Count -ne 1 -or
    $recordedExe[0].sha256 -ne $ExpectedExecutableSha256 -or $recordedWorker[0].sha256 -ne $ExpectedWorkerSha256 -or
    (Hash (Inside $targetRoot 'program/caishui-ui-shell.exe')) -ne $ExpectedExecutableSha256 -or
    (Hash (Inside $targetRoot 'program/invoice-processing-pdf-worker.exe')) -ne $ExpectedWorkerSha256) {
    throw 'Copied build identity mismatch. Candidate directory retained for diagnosis; no manifest published.'
}
$manifest = [ordered]@{
    schemaVersion=1; scope='Issue115 invoice batch P0 internal trial; dependent on PR167; not merged or customer released';
    sourceCommit=$SourceCommit; sourceCheckpoint=$Checkpoint; developmentBase=$developmentBase;
    baseRuntimeSource=$parentSource; baseManifestSha256=$parentManifest;
    dataSourceCommit=$parent.dataSourceCommit; dataSourceCheckpoint=$parent.dataSourceCheckpoint;
    dataDependency=$parent.dataDependency; dataReplacements=$parent.dataReplacements;
    externalDependencies=$parent.externalDependencies;
    build=[ordered]@{compiler='Qt5.9 / MinGW5.3 i686'; configuration='Release business_engine -O2; invoice PDF worker QtCore Release'; globalFloatStore=$false};
    replacements=@([ordered]@{path='program/caishui-ui-shell.exe';sha256=$ExpectedExecutableSha256},[ordered]@{path='program/invoice-processing-pdf-worker.exe';sha256=$ExpectedWorkerSha256});
    entry='START_INVOICE_BATCH.cmd'; userIntegrationAccepted=$false; cleanWindowsTested=$false; files=$entries
}
[IO.File]::WriteAllText((Join-Path $targetRoot 'manifest.json'), ($manifest | ConvertTo-Json -Depth 12), [Text.UTF8Encoding]::new($false))
if ((Hash $manifestPath) -ne $parentManifest) { throw 'Parent manifest changed during packaging.' }
Write-Output ([ordered]@{package=$targetRoot;sourceCommit=$SourceCommit;manifestSha256=(Hash (Join-Path $targetRoot 'manifest.json'));exeSha256=$ExpectedExecutableSha256;workerSha256=$ExpectedWorkerSha256;files=$entries.Count} | ConvertTo-Json)
