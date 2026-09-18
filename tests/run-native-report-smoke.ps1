param(
    [string]$QtRoot = '',
    [string]$MingwRoot = '',
    [string]$OutputRoot = ''
)

$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))

function Resolve-ToolPath {
    param([string]$Name, [string]$PreferredPath)

    if ($PreferredPath -and (Test-Path -LiteralPath $PreferredPath -PathType Leaf)) {
        return [IO.Path]::GetFullPath($PreferredPath)
    }
    $command = Get-Command $Name -ErrorAction SilentlyContinue
    if ($command) {
        return $command.Source
    }
    return $null
}

$qmakePreferred = if ($QtRoot) { Join-Path $QtRoot 'bin\qmake.exe' } else { '' }
$qmake = Resolve-ToolPath -Name 'qmake.exe' -PreferredPath $qmakePreferred
if (-not $qmake) {
    throw 'qmake.exe was not found. Pass -QtRoot <Qt kit directory>.'
}

$qtBin = Split-Path -Parent $qmake
$makePreferred = if ($MingwRoot) {
    Join-Path $MingwRoot 'bin\mingw32-make.exe'
}
elseif ($QtRoot) {
    Join-Path ([IO.Path]::GetFullPath((Join-Path $QtRoot '..\..'))) 'Tools\mingw530_32\bin\mingw32-make.exe'
}
else {
    Join-Path $qtBin 'mingw32-make.exe'
}
$make = Resolve-ToolPath -Name 'mingw32-make.exe' -PreferredPath $makePreferred
if (-not $make) {
    throw 'mingw32-make.exe was not found. Pass -MingwRoot <MinGW kit directory>.'
}

$stageRoot = Join-Path ([IO.Path]::GetTempPath()) (
    'caishui-native-report-' + [Guid]::NewGuid().ToString('N'))
$stageRepo = Join-Path $stageRoot 'repo'
$buildDir = Join-Path $stageRepo 'build'
$originalToolPath = $env:Path
$originalQtPlatform = $env:QT_QPA_PLATFORM
$originalQtFontDirectory = $env:QT_QPA_FONTDIR

try {
    [void](New-Item -ItemType Directory -Path $stageRepo)
    [void](New-Item -ItemType Directory -Path (Join-Path $stageRepo 'app'))
    [void](New-Item -ItemType Directory -Path (Join-Path $stageRepo 'tests'))

    foreach ($relativePath in @(
        'app\nativereportrenderer.cpp', 'app\nativereportrenderer.h',
            'app\nativepresentationwriter.cpp', 'app\nativepresentationwriter.h',
        'app\analysisreportcomposer.cpp', 'app\analysisreportcomposer.h',
        'app\historicalfinancialrenderer.cpp', 'app\historicalfinancialrenderer.h',
        'app\historicalfinancialsource.cpp', 'app\historicalfinancialsource.h',
        'app\historicaltaxrenderer.cpp', 'app\historicaltaxrenderer.h',
        'app\historicaltaxsource.cpp', 'app\historicaltaxsource.h',
        'app\historicalhtmlrenderer.cpp', 'app\historicalhtmlrenderer.h',
        'app\historicalchartcompiler.cpp', 'app\historicalchartcompiler.h',
        'app\historical-chart-schema.json', 'app\historical-report-resources.qrc',
        'app\financialworkbook.h',
        'tests\native-report-smoke.cpp', 'tests\native-report-smoke.pro',
        'analysishelpers.cpp', 'analysishelpers.h', 'parsecwtj.h',
        'cwtjbase.cpp', 'cwtjbase.h', 'cwtjms.cpp', 'cwtjms.h',
        'cwtjzb.cpp', 'cwtjzb.h', 'swtjzb.cpp', 'swtjzb.h')) {
        $sourcePath = Join-Path $repoRoot $relativePath
        if (-not (Test-Path -LiteralPath $sourcePath -PathType Leaf)) {
            throw "Native report smoke input is missing: $relativePath"
        }
        Copy-Item -LiteralPath $sourcePath -Destination (Join-Path $stageRepo $relativePath)
    }
    Copy-Item -LiteralPath (Join-Path $repoRoot 'app\report-assets') `
        -Destination (Join-Path $stageRepo 'app') -Recurse
    Copy-Item -LiteralPath (Join-Path $repoRoot 'app\legacy-ppt') `
        -Destination (Join-Path $stageRepo 'app') -Recurse
    foreach ($legacyPptInput in @('analysisparameters.h', 'legacy-ppt.pri', 'legacy-ppt.qrc', 'legacypresentationrenderer.cpp', 'legacypresentationrenderer.h')) {
        Copy-Item -LiteralPath (Join-Path $repoRoot "app\$legacyPptInput") -Destination (Join-Path $stageRepo 'app')
    }

    [void](New-Item -ItemType Directory -Path $buildDir)
    $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalToolPath"
    $env:QT_QPA_PLATFORM = 'offscreen'
    if (Test-Path -LiteralPath "$env:WINDIR\Fonts") {
        $env:QT_QPA_FONTDIR = "$env:WINDIR\Fonts"
    }
    Push-Location -LiteralPath $buildDir
    try {
        & $qmake (Join-Path $stageRepo 'tests\native-report-smoke.pro') 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) {
            throw "qmake failed with exit code $LASTEXITCODE"
        }
        & $make -j2
        if ($LASTEXITCODE -ne 0) {
            throw "mingw32-make failed with exit code $LASTEXITCODE"
        }
        $arguments = @()
        if ($OutputRoot) {
            $arguments += [IO.Path]::GetFullPath($OutputRoot)
        }
        & (Join-Path $buildDir 'release\native-report-smoke.exe') @arguments
        if ($LASTEXITCODE -ne 0) {
            throw "Native report smoke failed with exit code $LASTEXITCODE"
        }
    }
    finally {
        Pop-Location
    }
}
finally {
    $env:Path = $originalToolPath
    $env:QT_QPA_PLATFORM = $originalQtPlatform
    $env:QT_QPA_FONTDIR = $originalQtFontDirectory
    if (Test-Path -LiteralPath $stageRoot) {
        $resolvedStage = [IO.Path]::GetFullPath($stageRoot)
        $resolvedTemp = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
        if ($resolvedStage.StartsWith($resolvedTemp, [StringComparison]::OrdinalIgnoreCase) -and
                ([IO.Path]::GetFileName($resolvedStage)).StartsWith('caishui-native-report-')) {
            Remove-Item -LiteralPath $resolvedStage -Recurse -Force
        }
        else {
            throw "Refusing to remove unexpected temporary path: $resolvedStage"
        }
    }
}
