param(
    [Parameter(Mandatory=$true)][string]$BasePackage,
    [Parameter(Mandatory=$true)][string]$BuiltExecutable,
    [Parameter(Mandatory=$true)][string]$Destination,
    [Parameter(Mandatory=$true)][string]$SourceCommit
)
$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$baseRoot = (Resolve-Path -LiteralPath $BasePackage).Path
$destinationRoot = [IO.Path]::GetFullPath($Destination)
$executable = (Resolve-Path -LiteralPath $BuiltExecutable).Path
if (Test-Path -LiteralPath $destinationRoot) { throw 'Destination already exists; preserve the complete previous package.' }
$recordedCommit = & git -C $repoRoot rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $recordedCommit -ne $SourceCommit) { throw 'SourceCommit must match the current checkout.' }
$makefile = Join-Path (Split-Path (Split-Path $executable -Parent) -Parent) 'Makefile.Release'
$flags = Get-Content -LiteralPath $makefile | Where-Object { $_ -match '^CXXFLAGS\s*=' }
if ($flags -match '-ffloat-store' -or $flags -notmatch '-O2') { throw 'Expected the approved Release profile without -ffloat-store.' }
$sourceFiles = @{
    'deduction-items/rules.json' = 'app/deduction-items/rules.json'
    'social-contribution/regions.json' = 'app/assets/social-contribution/regions.json'
}
foreach ($relative in $sourceFiles.Keys) {
    if (-not (Test-Path -LiteralPath (Join-Path $repoRoot $sourceFiles[$relative]) -PathType Leaf)) { throw "Missing source data: $relative" }
}
$baseManifestPath = Join-Path $baseRoot 'manifest.json'
$baseManifest = Get-Content -LiteralPath $baseManifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
foreach ($entry in $baseManifest.files) {
    $sourcePath = [IO.Path]::GetFullPath((Join-Path $baseRoot $entry.path))
    if (-not $sourcePath.StartsWith($baseRoot.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Invalid base manifest path.' }
    if (-not (Test-Path -LiteralPath $sourcePath -PathType Leaf)) { throw "Missing base file: $($entry.path)" }
    if ((Get-FileHash -LiteralPath $sourcePath -Algorithm SHA256).Hash.ToLowerInvariant() -ne $entry.sha256) { throw "Base hash mismatch: $($entry.path)" }
}
[void](New-Item -ItemType Directory -Path $destinationRoot)
Copy-Item -LiteralPath (Join-Path $baseRoot 'program') -Destination (Join-Path $destinationRoot 'program') -Recurse
Copy-Item -LiteralPath (Join-Path $baseRoot 'START.cmd') -Destination (Join-Path $destinationRoot 'START.cmd')
Copy-Item -LiteralPath $executable -Destination (Join-Path $destinationRoot 'program/caishui-ui-shell.exe') -Force
$additional = @('deduction-items/rules.json', 'social-contribution/regions.json')
foreach ($relative in $additional) {
    $target = Join-Path $destinationRoot "program/$relative"
    [void](New-Item -ItemType Directory -Force -Path (Split-Path $target -Parent))
    Copy-Item -LiteralPath (Join-Path $repoRoot $sourceFiles[$relative]) -Destination $target
}
$entries = @()
foreach ($entry in $baseManifest.files) {
    $target = Join-Path $destinationRoot $entry.path
    $hash = (Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($entry.path -ne 'program/caishui-ui-shell.exe' -and $hash -ne $entry.sha256) { throw "Inherited file changed: $($entry.path)" }
    $entries += [ordered]@{path=$entry.path; bytes=(Get-Item -LiteralPath $target).Length; sha256=$hash}
}
foreach ($relative in $additional) {
    $target = Join-Path $destinationRoot "program/$relative"
    $entries += [ordered]@{path="program/$relative"; bytes=(Get-Item -LiteralPath $target).Length; sha256=(Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash.ToLowerInvariant()}
}
$manifest = [ordered]@{
    schemaVersion=1
    scope='internal integrated financial review and annual/batch payroll; package runtime verification pending'
    sourceCommit=$SourceCommit
    sourceState='committed-integration'
    moduleSources=[ordered]@{financial='190c643306df2e7e76e39b00cec85b029f3e1de3'; payroll='6c3a2708d46a7eabdc5fe21d34222f114c4addae'}
    baseManifestSha256=(Get-FileHash -LiteralPath $baseManifestPath -Algorithm SHA256).Hash.ToLowerInvariant()
    build=[ordered]@{compiler='Qt 5.9 / MinGW 5.3.0 i686'; configuration='Release business_engine'; flags=$flags.Trim(); artifact='build/integrated-business/release/caishui-ui-shell.exe'}
    graphicsProfile='raster-widgets'
    cleanWindowsTested=$false
    userIntegrationAccepted=$false
    files=$entries
}
$manifestPath = Join-Path $destinationRoot 'manifest.json'
[IO.File]::WriteAllText($manifestPath, ($manifest | ConvertTo-Json -Depth 8), [Text.UTF8Encoding]::new($false))
Write-Output "STAGED=$destinationRoot"
Write-Output "FILES=$($entries.Count)"
Write-Output "SOURCE=$SourceCommit"
Write-Output "MANIFEST_SHA256=$((Get-FileHash -LiteralPath $manifestPath -Algorithm SHA256).Hash.ToLowerInvariant())"
