param(
    [Parameter(Mandatory)][string]$QtBuild,
    [Parameter(Mandatory)][string]$Mingw,
    [Parameter(Mandatory)][string]$Build
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$qmake = Join-Path $QtBuild 'bin/qmake.exe'
$make = Join-Path $Mingw 'bin/mingw32-make.exe'
if (Test-Path -LiteralPath $Build) { throw 'Use a fresh build directory.' }
New-Item -ItemType Directory -Path $Build | Out-Null
$Build = (Resolve-Path -LiteralPath $Build).Path
$env:PATH = "$(Join-Path $Mingw 'bin');$(Join-Path $QtBuild 'bin');$env:PATH"
$out = Join-Path $Build 'helpers'
New-Item -ItemType Directory -Path $out | Out-Null
foreach ($project in @('pdf-parser/pdf-parser.pro','tests/invoice-processing-pdf-worker.pro')) {
    $name = [IO.Path]::GetFileNameWithoutExtension($project)
    $shadow = Join-Path $Build $name
    New-Item -ItemType Directory -Path $shadow | Out-Null
    Push-Location -LiteralPath $shadow
    try {
        & $qmake (Join-Path $root $project) -spec win32-g++ 'CONFIG+=release' 'QT-=gui' 'QMAKE_LFLAGS+=-Wl,--no-insert-timestamp'
        if ($LASTEXITCODE) { throw "$name qmake failed." }
        & $make -s -j2 release
        if ($LASTEXITCODE) { throw "$name build failed." }
        Copy-Item -LiteralPath (Join-Path $shadow "release/$name.exe") -Destination $out
    } finally { Pop-Location }
}
