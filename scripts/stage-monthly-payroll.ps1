param(
    [Parameter(Mandatory=$true)][string]$BasePackage,
    [Parameter(Mandatory=$true)][string]$BuiltExecutable,
    [Parameter(Mandatory=$true)][string]$Destination,
    [Parameter(Mandatory=$true)][string]$SourceCommit,
    [Parameter(Mandatory=$true)][string]$SourceCheckpoint,
    [Parameter(Mandatory=$true)][string]$AnonymousInput,
    [Parameter(Mandatory=$true)][string]$TrialGuide
)
$ErrorActionPreference='Stop'
$taskRepoRoot=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$taskBaseRoot=(Resolve-Path -LiteralPath $BasePackage).Path
$taskTargetRoot=[IO.Path]::GetFullPath($Destination)
$taskExe=(Resolve-Path -LiteralPath $BuiltExecutable).Path
if(Test-Path -LiteralPath $taskTargetRoot){throw 'Target exists; preserve all previous packages.'}
if($taskTargetRoot.StartsWith($taskBaseRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or
   [StringComparer]::OrdinalIgnoreCase.Equals($taskTargetRoot,$taskBaseRoot)){throw 'Target must be separate from the base.'}
$taskHead=& git -C $taskRepoRoot rev-parse HEAD
if($LASTEXITCODE -ne 0 -or $taskHead -ne $SourceCommit){throw 'SourceCommit must match current committed HEAD.'}
$taskTag=& git -C $taskRepoRoot rev-parse ($SourceCheckpoint+'^{commit}')
if($LASTEXITCODE -ne 0 -or $taskTag -ne $SourceCommit){throw 'SourceCheckpoint must resolve to the source commit.'}
& git -C $taskRepoRoot merge-base --is-ancestor '7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9' $SourceCommit
if($LASTEXITCODE -ne 0){throw 'Source is not based on the fixed batch commit.'}
$taskFlags=(Get-Content -LiteralPath (Join-Path (Split-Path (Split-Path $taskExe -Parent) -Parent) 'Makefile.Release') | Where-Object {$_ -match '^CXXFLAGS\s*='})
if($taskFlags -notmatch '-O2' -or $taskFlags -match '-ffloat-store'){throw 'Unexpected compiler profile.'}
$taskManifestPath=Join-Path $taskBaseRoot 'manifest.json'
$taskBaseHash=(Get-FileHash -LiteralPath $taskManifestPath -Algorithm SHA256).Hash.ToLowerInvariant()
if($taskBaseHash -ne 'cf1072e6ce0ae48a629c84a3680df9630761293207a95cde17ef3a3c51a4bdb5'){throw 'Base manifest identity mismatch.'}
$taskBase=Get-Content -LiteralPath $taskManifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
$taskBaseEntries=@($taskBase.files)+@($taskBase.auxiliaryFiles)
$taskSeen=[Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
foreach($taskEntry in $taskBaseEntries){
    $taskSource=[IO.Path]::GetFullPath((Join-Path $taskBaseRoot $taskEntry.path))
    if(-not $taskSource.StartsWith($taskBaseRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or
       -not $taskSeen.Add($taskEntry.path)){throw 'Invalid or duplicate manifest path.'}
    if(-not(Test-Path -LiteralPath $taskSource -PathType Leaf) -or (Get-Item -LiteralPath $taskSource).Length -ne $taskEntry.bytes -or
       (Get-FileHash -LiteralPath $taskSource -Algorithm SHA256).Hash.ToLowerInvariant() -ne $taskEntry.sha256){throw ('Base file mismatch: '+$taskEntry.path)}
}
[void](New-Item -ItemType Directory -Path $taskTargetRoot)
$taskEntries=@()
foreach($taskEntry in $taskBaseEntries){
    $taskTarget=[IO.Path]::GetFullPath((Join-Path $taskTargetRoot $taskEntry.path))
    if(-not $taskTarget.StartsWith($taskTargetRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)){throw 'Invalid target path.'}
    [void](New-Item -ItemType Directory -Force -Path (Split-Path $taskTarget -Parent))
    $taskSource=if($taskEntry.path -eq 'program/caishui-ui-shell.exe'){$taskExe}else{Join-Path $taskBaseRoot $taskEntry.path}
    Copy-Item -LiteralPath $taskSource -Destination $taskTarget
    $taskHash=(Get-FileHash -LiteralPath $taskTarget -Algorithm SHA256).Hash.ToLowerInvariant()
    if($taskEntry.path -ne 'program/caishui-ui-shell.exe' -and $taskHash -ne $taskEntry.sha256){throw ('Inherited file changed: '+$taskEntry.path)}
    $taskEntries += [ordered]@{path=$taskEntry.path;bytes=(Get-Item -LiteralPath $taskTarget).Length;sha256=$taskHash}
}
Copy-Item -LiteralPath $AnonymousInput -Destination (Join-Path $taskTargetRoot 'monthly-input.xlsx')
$taskGuide=Get-Content -LiteralPath $TrialGuide -Raw -Encoding UTF8
[IO.File]::WriteAllText((Join-Path $taskTargetRoot 'README.txt'),$taskGuide,[Text.UTF8Encoding]::new($false))
foreach($taskName in @('monthly-input.xlsx','README.txt')){
    $taskFile=Join-Path $taskTargetRoot $taskName
    $taskEntries += [ordered]@{path=$taskName;bytes=(Get-Item -LiteralPath $taskFile).Length;sha256=(Get-FileHash -LiteralPath $taskFile -Algorithm SHA256).Hash.ToLowerInvariant()}
}
$taskManifest=[ordered]@{
    schemaVersion=1
    scope='independent internal monthly employee payroll candidate; user acceptance pending'
    sourceCommit=$SourceCommit
    sourceCheckpoint=$SourceCheckpoint
    baseSourceCommit='7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9'
    moduleSources=[ordered]@{monthlyEmployeePayroll=$SourceCommit;financial='190c643306df2e7e76e39b00cec85b029f3e1de3';payroll='6c3a2708d46a7eabdc5fe21d34222f114c4addae'}
    baseManifestSha256=$taskBaseHash
    build=[ordered]@{compiler='Qt 5.9 / MinGW 5.3.0 i686';configuration='Release business_engine';flags=$taskFlags.Trim();artifact='build/monthly-business/release/caishui-ui-shell.exe'}
    graphicsProfile='raster-widgets'
    cleanWindowsTested=$false
    userIntegrationAccepted=$false
    files=$taskEntries
}
$taskNewManifest=Join-Path $taskTargetRoot 'manifest.json'
[IO.File]::WriteAllText($taskNewManifest,($taskManifest | ConvertTo-Json -Depth 8),[Text.UTF8Encoding]::new($false))
Write-Output ('STAGED='+$taskTargetRoot)
Write-Output ('FILES='+$taskEntries.Count)
Write-Output ('MANIFEST_SHA256='+(Get-FileHash -LiteralPath $taskNewManifest -Algorithm SHA256).Hash.ToLowerInvariant())
Write-Output ('EXE_SHA256='+(Get-FileHash -LiteralPath (Join-Path $taskTargetRoot 'program/caishui-ui-shell.exe') -Algorithm SHA256).Hash.ToLowerInvariant())
