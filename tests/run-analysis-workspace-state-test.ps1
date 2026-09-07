param(
    [string]$QtRoot = '',
    [string]$MingwRoot = ''
)

$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildDir = [IO.Path]::GetFullPath((Join-Path $repoRoot 'build\analysis-workspace-state-test'))
$expectedBuildDir = [IO.Path]::GetFullPath((Join-Path $repoRoot 'build\analysis-workspace-state-test'))

function Resolve-ToolPath {
    param(
        [string]$Name,
        [string]$PreferredPath
    )

    if ($PreferredPath -and (Test-Path -LiteralPath $PreferredPath)) {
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

$effectiveRepoRoot = $repoRoot
$pathBridgeRoot = $null
$originalToolPath = $env:Path

try {
    if ($repoRoot -match '[^\u0000-\u007F]') {
        $pathBridgeRoot = Join-Path ([IO.Path]::GetTempPath()) (
            'caishui-workspace-state-test-' + [Guid]::NewGuid().ToString('N'))
        [void](New-Item -ItemType Directory -Path $pathBridgeRoot)
        $effectiveRepoRoot = Join-Path $pathBridgeRoot 'repo'
        [void](New-Item -ItemType Junction -Path $effectiveRepoRoot -Target $repoRoot)
    }

    if (-not [StringComparer]::OrdinalIgnoreCase.Equals(
            $buildDir.TrimEnd('\'),
            $expectedBuildDir.TrimEnd('\'))) {
        throw "Refusing to use unexpected build path: $buildDir"
    }
    [void](New-Item -ItemType Directory -Force -Path $buildDir)

    $effectiveProjectFile = Join-Path $effectiveRepoRoot 'tests\analysis-workspace-state-test.pro'
    $effectiveBuildDir = Join-Path $effectiveRepoRoot 'build\analysis-workspace-state-test'
    $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalToolPath"

    Push-Location $effectiveBuildDir
    try {
        & $qmake $effectiveProjectFile 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) {
            throw "qmake failed with exit code $LASTEXITCODE"
        }

        & $make -j2
        if ($LASTEXITCODE -ne 0) {
            throw "mingw32-make failed with exit code $LASTEXITCODE"
        }

        $testExe = Join-Path $effectiveBuildDir 'release\analysis-workspace-state-test.exe'
        & $testExe
        if ($LASTEXITCODE -ne 0) {
            throw "Analysis workspace state test failed with exit code $LASTEXITCODE"
        }
    }
    finally {
        Pop-Location
    }
}
finally {
    $env:Path = $originalToolPath
    if ($pathBridgeRoot -and (Test-Path -LiteralPath $effectiveRepoRoot)) {
        $bridge = Get-Item -LiteralPath $effectiveRepoRoot -Force
        $bridgeTarget = [IO.Path]::GetFullPath([string]$bridge.Target)
        if ([StringComparer]::OrdinalIgnoreCase.Equals(
                $bridgeTarget.TrimEnd('\'),
                $repoRoot.TrimEnd('\'))) {
            [IO.Directory]::Delete($effectiveRepoRoot)
            Remove-Item -LiteralPath $pathBridgeRoot -Force
        }
        else {
            Write-Warning "Temporary path bridge target changed; leaving it in place: $effectiveRepoRoot"
        }
    }
}

Write-Output 'PASS: analysis workspace request-lifecycle regression test completed.'
