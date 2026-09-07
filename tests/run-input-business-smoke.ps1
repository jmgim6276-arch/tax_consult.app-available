param(
    [Parameter(Mandatory = $true)]
    [string]$WorkbookPath,
    [Parameter(Mandatory = $true)]
    [string]$PurchasePath,
    [Parameter(Mandatory = $true)]
    [string]$SalesPath,
    [string]$ExcelParserPath = '',
    [string]$PdfParserPath = '',
    [string]$PdfiumDllPath = '',
    [string]$OutputRoot = '',
    [string]$QtRoot = '',
    [string]$MingwRoot = ''
)

$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))

function Resolve-ToolPath {
    param([string]$Name, [string]$PreferredPath)
    if ($PreferredPath -and (Test-Path -LiteralPath $PreferredPath -PathType Leaf)) {
        return [IO.Path]::GetFullPath($PreferredPath)
    }
    $command = Get-Command $Name -ErrorAction SilentlyContinue
    if ($command) { return $command.Source }
    return $null
}

$inputs = @($WorkbookPath, $PurchasePath, $SalesPath)
for ($index = 0; $index -lt $inputs.Count; ++$index) {
    $inputs[$index] = [IO.Path]::GetFullPath($inputs[$index])
    if (-not (Test-Path -LiteralPath $inputs[$index] -PathType Leaf)) {
        throw "Sample is missing: $($inputs[$index])"
    }
}
if (-not $ExcelParserPath) { $ExcelParserPath = Join-Path $repoRoot 'excel-parser\target\release\excel-parser.exe' }
if (-not $PdfParserPath) { $PdfParserPath = Join-Path $repoRoot 'build\tools\pdf-parser\pdf-parser.exe' }
if (-not $PdfiumDllPath) { $PdfiumDllPath = Join-Path $repoRoot 'build\dependencies\pdfium-chromium-8035-x86\bin\pdfium.dll' }
$workers = @($ExcelParserPath, $PdfParserPath, $PdfiumDllPath)
for ($index = 0; $index -lt $workers.Count; ++$index) {
    $workers[$index] = [IO.Path]::GetFullPath($workers[$index])
    if (-not (Test-Path -LiteralPath $workers[$index] -PathType Leaf)) {
        throw "Parser dependency is missing: $($workers[$index])"
    }
}

$qmakePreferred = if ($QtRoot) { Join-Path $QtRoot 'bin\qmake.exe' } else { '' }
$qmake = Resolve-ToolPath -Name 'qmake.exe' -PreferredPath $qmakePreferred
if (-not $qmake) { throw 'qmake.exe was not found. Pass -QtRoot <Qt kit directory>.' }
$qtBin = Split-Path -Parent $qmake
$makePreferred = if ($MingwRoot) { Join-Path $MingwRoot 'bin\mingw32-make.exe' }
elseif ($QtRoot) { Join-Path ([IO.Path]::GetFullPath((Join-Path $QtRoot '..\..'))) 'Tools\mingw530_32\bin\mingw32-make.exe' }
else { Join-Path $qtBin 'mingw32-make.exe' }
$make = Resolve-ToolPath -Name 'mingw32-make.exe' -PreferredPath $makePreferred
if (-not $make) { throw 'mingw32-make.exe was not found. Pass -MingwRoot <MinGW kit directory>.' }

$stageRoot = Join-Path ([IO.Path]::GetTempPath()) ('caishui-input-smoke-' + [Guid]::NewGuid().ToString('N'))
$stageRepo = Join-Path $stageRoot 'repo'
$stageBuild = Join-Path $stageRoot 'build'
[void](New-Item -ItemType Directory -Path $stageRepo,$stageBuild)
Copy-Item -LiteralPath (Join-Path $repoRoot 'app') -Destination $stageRepo -Recurse
[void](New-Item -ItemType Directory -Path (Join-Path $stageRepo 'tests'))
Copy-Item -LiteralPath (Join-Path $repoRoot 'tests\input-business-smoke.cpp') -Destination (Join-Path $stageRepo 'tests')
Copy-Item -LiteralPath (Join-Path $repoRoot 'tests\input-business-smoke.pro') -Destination (Join-Path $stageRepo 'tests')
Copy-Item -LiteralPath (Join-Path $repoRoot 'analysishelpers.cpp'),(Join-Path $repoRoot 'analysishelpers.h'), `
    (Join-Path $repoRoot 'cwtjbase.cpp'),(Join-Path $repoRoot 'cwtjbase.h'), `
    (Join-Path $repoRoot 'parsecwtj.cpp'),(Join-Path $repoRoot 'parsecwtj.h') -Destination $stageRepo

if (-not $OutputRoot) { $OutputRoot = Join-Path $repoRoot 'build\input-business-smoke-output' }
$OutputRoot = [IO.Path]::GetFullPath($OutputRoot)
[void](New-Item -ItemType Directory -Force -Path $OutputRoot)

$originalPath = $env:Path
$originalPlatform = $env:QT_QPA_PLATFORM
$originalFontDirectory = $env:QT_QPA_FONTDIR
try {
    $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalPath"
    $env:QT_QPA_PLATFORM = 'offscreen'
    if (Test-Path -LiteralPath "$env:WINDIR\Fonts") { $env:QT_QPA_FONTDIR = "$env:WINDIR\Fonts" }
    Push-Location -LiteralPath $stageBuild
    try {
        & $qmake (Join-Path $stageRepo 'tests\input-business-smoke.pro') 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) { throw "qmake failed with exit code $LASTEXITCODE" }
        & $make -j2
        if ($LASTEXITCODE -ne 0) { throw "build failed with exit code $LASTEXITCODE" }
        & (Join-Path $stageBuild 'release\input-business-smoke.exe') `
            $inputs[0] $inputs[1] $inputs[2] $workers[0] $workers[1] $workers[2] $OutputRoot
        if ($LASTEXITCODE -ne 0) { throw "Input business smoke failed with exit code $LASTEXITCODE" }
    }
    finally { Pop-Location }
}
finally {
    $env:Path = $originalPath
    $env:QT_QPA_PLATFORM = $originalPlatform
    $env:QT_QPA_FONTDIR = $originalFontDirectory
    if (Test-Path -LiteralPath $stageRoot) {
        $resolvedStage = [IO.Path]::GetFullPath($stageRoot)
        $resolvedTemp = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
        if ($resolvedStage.StartsWith($resolvedTemp, [StringComparison]::OrdinalIgnoreCase) -and
                (Split-Path -Leaf $resolvedStage).StartsWith('caishui-input-smoke-')) {
            Remove-Item -LiteralPath $resolvedStage -Recurse -Force
        }
    }
}
