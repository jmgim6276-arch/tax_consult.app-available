param(
    [Parameter(Mandatory=$true)][string]$PackageRoot,
    [Parameter(Mandatory=$true)][string]$OutputRoot,
    [Parameter(Mandatory=$true)][string]$ExpectedSourceCommit,
    [Parameter(Mandatory=$true)][string]$ExpectedManifestSha256,
    [Parameter(Mandatory=$true)][string]$InnoCompiler,
    [Parameter(Mandatory=$true)][string]$ChineseMessages,
    [string]$Python = 'python'
)

$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$package = [IO.Path]::GetFullPath($PackageRoot)
$output = [IO.Path]::GetFullPath($OutputRoot)
$compiler = [IO.Path]::GetFullPath($InnoCompiler)
$language = [IO.Path]::GetFullPath($ChineseMessages)
$guide = Join-Path $repoRoot 'packaging\hosted-preview-user-guide.txt'
$setupName = 'CaishuiAnalysis-Hosted-Preview-20260923-Setup.exe'

if (Test-Path -LiteralPath $output) { throw 'Use a new output directory; existing deliveries are retained.' }
foreach ($required in @(
    (Join-Path $package 'manifest.json'),
    (Join-Path $package 'program\caishui-ui-shell.exe'),
    (Join-Path $package 'samples\synthetic-financial.xlsx'),
    $guide, $compiler, $language)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) { throw "Missing build input: $required" }
}
if (Test-Path -LiteralPath (Join-Path $package 'STAGING_INCOMPLETE.txt')) { throw 'Package staging is incomplete.' }
if ($ExpectedSourceCommit -notmatch '^[0-9a-f]{40}$' -or $ExpectedManifestSha256 -notmatch '^[0-9a-fA-F]{64}$') {
    throw 'Require full source and manifest hashes.'
}
$manifestHash = (Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $package 'manifest.json')).Hash
if ($manifestHash -ne $ExpectedManifestSha256.ToUpperInvariant()) { throw 'Manifest identity mismatch.' }
$manifest = Get-Content -LiteralPath (Join-Path $package 'manifest.json') -Raw -Encoding UTF8 | ConvertFrom-Json
if ($manifest.sourceCommit -ne $ExpectedSourceCommit -or @($manifest.files).Count -lt 1000) {
    throw 'Not a complete hosted business package from the requested source.'
}
$listedProgramFiles = @($manifest.files | ForEach-Object { [string]$_.path })
if (@($listedProgramFiles | Where-Object { $_ -notmatch '^program/[^.].*' -or $_ -match '(^|/)\.\.(/|$)' }).Count -gt 0) {
    throw 'The program manifest contains an unexpected path.'
}
$actualProgramFiles = @(Get-ChildItem -LiteralPath (Join-Path $package 'program') -Recurse -File |
    ForEach-Object { $_.FullName.Substring($package.Length + 1).Replace('\', '/') })
if (@(Compare-Object -ReferenceObject $listedProgramFiles -DifferenceObject $actualProgramFiles).Count -gt 0) {
    throw 'The program directory contains files outside the verified manifest or is incomplete.'
}
$sampleHashes = [ordered]@{
    'purchase.xlsx' = '504DB5801BCFD9FBCE7B6892B84C558915B44D891AA9DCD35F7BF3BB0F0320D1'
    'sales.xlsx' = '83A0FC56D92F1860580798D7E73DA3923AB5A13440AECF9B1796AF1C6FEEA1E1'
    'synthetic-financial.xlsx' = 'C91FCD754CC4A177E50E98B66FCA4EC8275DEF38C3686DF2900FDEEA66DF6D3C'
}
$actualSamples = @(Get-ChildItem -LiteralPath (Join-Path $package 'samples') -Recurse -File)
if ($actualSamples.Count -ne $sampleHashes.Count -or
    @(Compare-Object -ReferenceObject @($sampleHashes.Keys) -DifferenceObject @($actualSamples | ForEach-Object Name)).Count -gt 0) {
    throw 'Only the three reviewed synthetic sample workbooks may be packaged.'
}
foreach ($name in $sampleHashes.Keys) {
    if ((Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $package ('samples\' + $name))).Hash -ne $sampleHashes[$name]) {
        throw "Synthetic sample identity mismatch: $name"
    }
}

[void](New-Item -ItemType Directory -Path $output)
$verification = Join-Path $output 'verification'
$delivery = Join-Path $output 'delivery'
[void](New-Item -ItemType Directory -Path $verification)
[void](New-Item -ItemType Directory -Path $delivery)

& $Python (Join-Path $repoRoot 'tests\verify-smart-tax-internal.py') `
    --package $package --workbook (Join-Path $package 'samples\synthetic-financial.xlsx') `
    --evidence (Join-Path $verification 'package-hashes-and-health') --platform windows --account-gated
if ($LASTEXITCODE -ne 0) { throw 'Program package hash/health verification failed.' }
& $Python (Join-Path $repoRoot 'tests\verify-hosted-gate.py') `
    --package $package --evidence (Join-Path $verification 'unauthenticated-gate')
if ($LASTEXITCODE -ne 0) { throw 'Unauthenticated gate verification failed.' }

& $compiler ('--define=PayloadDir=' + $package) ('--define=OutputDir=' + $delivery) `
    ('--define=ChineseMessages=' + $language) ('--define=GuideFile=' + $guide) `
    '--define=AppVersion=0.2.0.914' '--quiet-progress' `
    (Join-Path $repoRoot 'packaging\hosted-customer-preview.iss')
if ($LASTEXITCODE -ne 0) { throw 'Inno Setup compilation failed.' }
$setup = Join-Path $delivery $setupName
if (-not (Test-Path -LiteralPath $setup -PathType Leaf)) { throw 'Installer was not produced.' }
$installerHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $setup).Hash
$identity = [ordered]@{
    sourceCommit = $ExpectedSourceCommit
    programManifestSha256 = $manifestHash
    installerFile = $setupName
    installerSha256 = $installerHash
    installerBytes = (Get-Item -LiteralPath $setup).Length
    cleanWindowsTested = $false
}
$json = $identity | ConvertTo-Json -Depth 3
[IO.File]::WriteAllText((Join-Path $delivery 'installer-identity.json'), $json, [Text.UTF8Encoding]::new($false))
Write-Output "Installer built: $setup"
Write-Output "SHA256: $installerHash"
