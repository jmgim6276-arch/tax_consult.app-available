$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildScriptPath = Join-Path $repoRoot 'scripts\build-ui-shell.ps1'
$buildScript = Get-Content -LiteralPath $buildScriptPath -Raw

if ($buildScript -notmatch '\$cargoTargetDirectory\s*=') {
    throw 'The business build does not isolate Cargo output from a non-ASCII repository path.'
}

if ($buildScript -notmatch 'build\s+--locked\s+--release\s+--target-dir\s+\$cargoTargetDirectory') {
    throw 'The business build does not pass its ASCII-safe target directory to Cargo.'
}

if ($buildScript -notmatch 'Join-Path\s+\$cargoTargetDirectory\s+''release\\excel-parser\.exe''') {
    throw 'The business build does not resolve the worker from the isolated Cargo target directory.'
}

if ($buildScript -notmatch 'Remove-Item\s+-LiteralPath\s+\$cargoTargetDirectory\s+-Recurse\s+-Force') {
    throw 'The business build does not clean its isolated Cargo target directory.'
}

Write-Output 'PASS: Excel parser source builds use an ASCII-safe, cleaned Cargo target directory.'
