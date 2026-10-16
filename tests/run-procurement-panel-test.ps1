param(
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [Parameter(Mandatory=$true)][string]$MingwRoot,
    [switch]$Native
)
$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildDir = Join-Path $repoRoot 'build/procurement-panel-test'
[void](New-Item -ItemType Directory -Force -Path $buildDir)
$previousPath = $env:Path
$previousPlatform = $env:QT_QPA_PLATFORM
$previousFontDir = $env:QT_QPA_FONTDIR
try {
    $env:Path = "$MingwRoot/bin;$QtRoot/bin;$previousPath"
    if ($Native) { $env:QT_QPA_PLATFORM = 'windows' }
    else { $env:QT_QPA_PLATFORM = 'offscreen'; $env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts" }
    Push-Location $buildDir
    try {
        & "$QtRoot/bin/qmake.exe" "$repoRoot/tests/procurement-panel-test.pro" 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) { throw 'Procurement qmake failed.' }
        & "$MingwRoot/bin/mingw32-make.exe" -j2
        if ($LASTEXITCODE -ne 0) { throw 'Procurement compilation failed.' }
        & ./release/procurement-panel-test.exe
        if ($LASTEXITCODE -ne 0) { throw 'Procurement tests failed.' }
    } finally { Pop-Location }
} finally {
    $env:Path = $previousPath
    $env:QT_QPA_PLATFORM = $previousPlatform
    $env:QT_QPA_FONTDIR = $previousFontDir
}
