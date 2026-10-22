param(
    [Parameter(Mandatory=$true)][string]$SourcePackage,
    [Parameter(Mandatory=$true)][string]$Destination,
    [Parameter(Mandatory=$true)][string]$SourceCommit,
    [Parameter(Mandatory=$true)][string]$PdfParser,
    [string]$Executable = '',
    [string]$Checkpoint = 'checkpoint/20261022-report-test-entry',
    [switch]$Staging
)
$ErrorActionPreference = 'Stop'
if ($SourceCommit -notmatch '^[a-f0-9]{40}$') { throw 'SourceCommit must be the full source SHA.' }
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $Executable) { $Executable = Join-Path $repoRoot 'build/report-test-entry/release/caishui-report-test.exe' }
$sourceRoot = (Resolve-Path -LiteralPath $SourcePackage).Path
$destinationRoot = [IO.Path]::GetFullPath($Destination)
if (Test-Path -LiteralPath $destinationRoot) { throw 'Destination already exists; choose a new test directory.' }
$manifestFile = Join-Path $sourceRoot 'manifest.json'
$expectedManifest = 'bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03'
if ((Get-FileHash -LiteralPath $manifestFile -Algorithm SHA256).Hash.ToLowerInvariant() -ne $expectedManifest) {
    throw 'Source package is not the verified 20261018 _02 baseline.'
}
if (-not (Test-Path -LiteralPath $Executable -PathType Leaf)) { throw 'Build the report-test executable first.' }
if (-not (Test-Path -LiteralPath $PdfParser -PathType Leaf)) { throw 'Build the matching PDF parser first.' }
$manifest = Get-Content -LiteralPath $manifestFile -Raw -Encoding UTF8 | ConvertFrom-Json
$directories = @('program/runtime/python/', 'program/templates/ppt/', 'program/platforms/',
    'program/imageformats/', 'program/iconengines/', 'program/printsupport/', 'program/third-party/')
$named = @('program/excel-parser.exe','program/pdf-parser.exe','program/pdfium.dll',
    'program/qt.conf','program/legacy-ppt.ini')
[void](New-Item -ItemType Directory -Path (Join-Path $destinationRoot 'program') -Force)
foreach ($item in $manifest.files) {
    $path = $item.path.Replace('\','/')
    $include = $named -contains $path -or $path -match '^program/[^/]+\.dll$'
    foreach ($prefix in $directories) { if ($path.StartsWith($prefix)) { $include = $true; break } }
    if (-not $include) { continue }
    $source = [IO.Path]::GetFullPath((Join-Path $sourceRoot $path))
    $target = [IO.Path]::GetFullPath((Join-Path $destinationRoot $path))
    if (-not $source.StartsWith($sourceRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or
        -not $target.StartsWith($destinationRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)) {
        throw 'Package path escaped its source or destination.'
    }
    if ((Get-Item -LiteralPath $source).Length -ne $item.bytes -or
        (Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash.ToLowerInvariant() -ne $item.sha256) {
        throw "Source dependency hash mismatch: $path"
    }
    [void](New-Item -ItemType Directory -Path (Split-Path -Parent $target) -Force)
    Copy-Item -LiteralPath $source -Destination $target
}
Copy-Item -LiteralPath $Executable -Destination (Join-Path $destinationRoot 'program/caishui-report-test.exe')
Copy-Item -LiteralPath $PdfParser -Destination (Join-Path $destinationRoot 'program/pdf-parser.exe')
Copy-Item -LiteralPath (Join-Path $sourceRoot '匿名示例.xlsx') -Destination (Join-Path $destinationRoot '匿名示例.xlsx')
[void](New-Item -ItemType Directory -Path (Join-Path $destinationRoot '报告输出'))
$launcher = "@echo off`r`ncd /d `"%~dp0program`"`r`nstart `"`" `"caishui-report-test.exe`"`r`n"
[IO.File]::WriteAllText((Join-Path $destinationRoot '开始报告测试.cmd'),$launcher,[Text.Encoding]::ASCII)
$instructions = @'
财税报告临时测试

1. 双击“开始报告测试.cmd”。只打开财税体检功能。
2. 选择自己的 Excel／文本型 PDF；也可以先选择本文件夹内的“匿名示例.xlsx”。
   两张报表分开时，选择两份同期间文件。请核对页面中的行业、纳税人类型、企业规模、地区。
3. 校验完成后打开分析结果，选择 HTML 或 PPT，再点击生成财务状况分析报告／税务风险评估报告。
4. 生成后自动打开报告。文件统一存放在本文件夹的“报告输出”内。

可重点检查：报告名称、PDF负债和权益金额及分析、负数和零余额关键明细、零收入时的费用明细、PPT多明细续页、HTML与PPT风险等级。
匿名示例为合成数据，报告仅用于测试。测试结果请结合原始报表核对。
这是临时内部测试包，尚未合并发布；请保留整个文件夹，不要只拷贝程序文件。
'@
[IO.File]::WriteAllText((Join-Path $destinationRoot '测试说明.txt'),$instructions,[Text.UTF8Encoding]::new($true))
$entries = @(Get-ChildItem -LiteralPath $destinationRoot -Recurse -File | Sort-Object FullName | ForEach-Object {
    [ordered]@{path=$_.FullName.Substring($destinationRoot.Length+1).Replace('\','/');
        bytes=$_.Length;sha256=(Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash.ToLowerInvariant()}
})
$identity = [ordered]@{
    schemaVersion=1; kind='internal-report-test'; sourceCommit=$(if ($Staging) {$null} else {$SourceCommit});
    sourceBase=$SourceCommit; uncommittedStaging=[bool]$Staging; checkpoint=$Checkpoint;
    buildConfiguration='business_engine report_test_entry release + matching native PDF worker; Qt5.9 MinGW5.3 i686';
    dependencyManifestSha256=$expectedManifest; entry='开始报告测试.cmd'; files=$entries
}
[IO.File]::WriteAllText((Join-Path $destinationRoot 'manifest.json'),($identity|ConvertTo-Json -Depth 8),[Text.UTF8Encoding]::new($false))
Write-Output "Packaged report-only test entry: $destinationRoot"
Write-Output "Verified bundled files: $($entries.Count)"
