param(
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [Parameter(Mandatory=$true)][string]$MingwRoot,
    [string]$TestFunction
)
$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildDir = Join-Path $repoRoot 'build\smart-tax-test'
[void](New-Item -ItemType Directory -Force -Path $buildDir)
$originalPath = $env:Path
$effectiveRepoRoot = $repoRoot
$bridgeRoot = $null
try {
    if ($repoRoot -match '[^\u0000-\u007F]') {
        $bridgeRoot = Join-Path ([IO.Path]::GetTempPath()) ('caishui-smart-tax-' + [Guid]::NewGuid().ToString('N'))
        [void](New-Item -ItemType Directory -Path $bridgeRoot)
        $effectiveRepoRoot = Join-Path $bridgeRoot 'repo'
        [void](New-Item -ItemType Junction -Path $effectiveRepoRoot -Target $repoRoot)
    }
    $env:Path = (Join-Path $MingwRoot 'bin') + ';' + (Join-Path $QtRoot 'bin') + ';' + $originalPath
    Push-Location (Join-Path $effectiveRepoRoot 'build\smart-tax-test')
    try {
        & (Join-Path $QtRoot 'bin\qmake.exe') (Join-Path $effectiveRepoRoot 'tests\smart-tax-test.pro') 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) { throw 'Smart-tax qmake failed.' }
        & (Join-Path $MingwRoot 'bin\mingw32-make.exe') '-j2'
        if ($LASTEXITCODE -ne 0) { throw 'Smart-tax compilation failed.' }
        if ($TestFunction) {
            & (Join-Path $buildDir 'release\smart-tax-test.exe') $TestFunction
        } else {
            & (Join-Path $buildDir 'release\smart-tax-test.exe')
        }
        if ($LASTEXITCODE -ne 0) { throw 'Smart-tax tests failed.' }
    } finally { Pop-Location }
} finally {
    $env:Path = $originalPath
    if ($bridgeRoot -and (Test-Path -LiteralPath $effectiveRepoRoot)) {
        $bridge = Get-Item -LiteralPath $effectiveRepoRoot -Force
        $target = [IO.Path]::GetFullPath([string]$bridge.Target)
        if ([StringComparer]::OrdinalIgnoreCase.Equals($target.TrimEnd('\'),$repoRoot.TrimEnd('\'))) {
            [IO.Directory]::Delete($effectiveRepoRoot)
            Remove-Item -LiteralPath $bridgeRoot -Force
        }
    }
}
