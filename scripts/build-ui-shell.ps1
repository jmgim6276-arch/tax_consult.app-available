param(
    [ValidateSet('debug', 'release')]
    [string]$Configuration = 'release',
    [ValidatePattern('^\d+\.\d+\.\d+\.\d+$')]
    [string]$ApplicationVersion = '',
    [string]$QtRoot = '',
    [string]$MingwRoot = '',
    [string]$ExcelParserPath = '',
    [string]$PdfParserPath = '',
    [string]$PdfiumDllPath = '',
    [string]$LibraryPath = '',
    [switch]$EnableBusinessEngine,
    [switch]$Deploy,
    [switch]$Clean
)

$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $ApplicationVersion) {
    $versionLine = Select-String -LiteralPath (Join-Path $repoRoot 'app\product-version.pri') -Pattern '^CAISHUI_RELEASE_VERSION\s*=\s*(\d+\.\d+\.\d+\.\d+)\s*$'
    if (-not $versionLine) { throw 'Missing product release version.' }
    $ApplicationVersion = $versionLine.Matches[0].Groups[1].Value
}
$projectFile = Join-Path $repoRoot 'app\caishui-ui-shell.pro'
$buildVariant = if ($EnableBusinessEngine) { 'business-engine' } else { 'ui-shell' }
$buildDir = [IO.Path]::GetFullPath((Join-Path $repoRoot "build\$buildVariant"))
$expectedBuildDir = [IO.Path]::GetFullPath((Join-Path $repoRoot "build\$buildVariant"))
$resolvedExcelParserPath = $null
$resolvedPdfParserPath = $null
$resolvedPdfiumDllPath = $null
$buildPdfParser = $false
$cargoTargetDirectory = $null
$resolvedLibraryPath = $null
if (-not $LibraryPath) { $LibraryPath = $env:SYY_LIBRARY_PATH }
if ($LibraryPath) {
    $resolvedLibraryPath = [IO.Path]::GetFullPath($LibraryPath)
    if (-not (Test-Path -LiteralPath (Join-Path $resolvedLibraryPath 'index.json') -PathType Leaf)) {
        throw 'LibraryPath must point to an imported library directory containing index.json.'
    }
}
if ($EnableBusinessEngine -and $Deploy -and -not $resolvedLibraryPath) {
    throw 'Business deployment requires -LibraryPath <imported library directory> or SYY_LIBRARY_PATH; refusing to create a runnable package with an empty library.'
}

function Copy-LibraryAssets([string]$destinationRoot) {
    if (-not $resolvedLibraryPath) { return }
    $targetLibrary = [IO.Path]::GetFullPath((Join-Path $destinationRoot 'library'))
    if ([StringComparer]::OrdinalIgnoreCase.Equals($targetLibrary.TrimEnd('\'), $resolvedLibraryPath.TrimEnd('\'))) { return }
    [void](New-Item -ItemType Directory -Force -Path $targetLibrary)
    Get-ChildItem -LiteralPath $resolvedLibraryPath | ForEach-Object {
        Copy-Item -LiteralPath $_.FullName -Destination $targetLibrary -Recurse -Force
    }
}

if (-not (Test-Path -LiteralPath $projectFile)) {
    throw "UI shell project is missing: $projectFile"
}

if ($EnableBusinessEngine) {
    if (-not $ExcelParserPath) {
        $ExcelParserPath = $env:SYY_EXCEL_PARSER_PATH
    }
    if (-not $ExcelParserPath) {
        $parserCandidate = Join-Path $repoRoot 'excel-parser\target\release\excel-parser.exe'
        if (-not (Test-Path -LiteralPath $parserCandidate)) {
            $cargo = Get-Command 'cargo.exe' -ErrorAction SilentlyContinue
            if (-not $cargo) {
                throw 'Business engine build requires Rust 1.88+ on PATH or -ExcelParserPath <excel-parser.exe>.'
            }
            $parserProject = Join-Path $repoRoot 'excel-parser'
            if ($repoRoot -match '[^\u0000-\u007F]') {
                $cargoTargetDirectory = Join-Path ([IO.Path]::GetTempPath()) (
                    'caishui-excel-parser-' + [Guid]::NewGuid().ToString('N'))
                [void](New-Item -ItemType Directory -Path $cargoTargetDirectory)
            }
            Push-Location -LiteralPath $parserProject
            try {
                if ($cargoTargetDirectory) {
                    # GNU ld cannot create outputs below a non-ASCII path. Keep the
                    # Rust output isolated in an ASCII-safe temporary directory.
                    & $cargo.Source build --locked --release --target-dir $cargoTargetDirectory
                }
                else {
                    & $cargo.Source build --locked --release
                }
                if ($LASTEXITCODE -ne 0) {
                    throw "excel-parser build failed with exit code $LASTEXITCODE"
                }

                if ($cargoTargetDirectory) {
                    $isolatedParser = Join-Path $cargoTargetDirectory 'release\excel-parser.exe'
                    if (-not (Test-Path -LiteralPath $isolatedParser -PathType Leaf)) {
                        throw "Cargo completed without the expected worker: $isolatedParser"
                    }
                    [void](New-Item -ItemType Directory -Force -Path (Split-Path -Parent $parserCandidate))
                    Copy-Item -LiteralPath $isolatedParser -Destination $parserCandidate -Force
                }
            }
            finally {
                Pop-Location
                if ($cargoTargetDirectory -and (Test-Path -LiteralPath $cargoTargetDirectory)) {
                    $resolvedCargoTarget = [IO.Path]::GetFullPath($cargoTargetDirectory)
                    $resolvedTempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
                    $cargoTargetName = Split-Path -Leaf $resolvedCargoTarget
                    if ($resolvedCargoTarget.StartsWith($resolvedTempRoot, [StringComparison]::OrdinalIgnoreCase) -and
                            $cargoTargetName.StartsWith('caishui-excel-parser-')) {
                        Remove-Item -LiteralPath $cargoTargetDirectory -Recurse -Force
                    }
                    else {
                        Write-Warning "Unexpected Cargo target path; leaving it in place: $cargoTargetDirectory"
                    }
                }
            }
        }
        $ExcelParserPath = $parserCandidate
    }
    $resolvedExcelParserPath = [IO.Path]::GetFullPath($ExcelParserPath)
    if (-not (Test-Path -LiteralPath $resolvedExcelParserPath -PathType Leaf)) {
        throw "Excel parser worker is missing: $resolvedExcelParserPath"
    }

    if (-not $PdfParserPath) {
        $PdfParserPath = $env:SYY_PDF_PARSER_PATH
    }
    if (-not $PdfParserPath) {
        $PdfParserPath = Join-Path $repoRoot 'build\tools\pdf-parser\pdf-parser.exe'
    }
    $resolvedPdfParserPath = [IO.Path]::GetFullPath($PdfParserPath)
    $buildPdfParser = -not (Test-Path -LiteralPath $resolvedPdfParserPath -PathType Leaf)

    if (-not $PdfiumDllPath) {
        $PdfiumDllPath = $env:SYY_PDFIUM_PATH
    }
    if (-not $PdfiumDllPath) {
        $PdfiumDllPath = Join-Path $repoRoot 'build\dependencies\pdfium-chromium-8035-x86\bin\pdfium.dll'
    }
    $resolvedPdfiumDllPath = [IO.Path]::GetFullPath($PdfiumDllPath)
    if (-not (Test-Path -LiteralPath $resolvedPdfiumDllPath -PathType Leaf)) {
        throw "PDFium runtime is missing. Pass -PdfiumDllPath <pdfium.dll>: $resolvedPdfiumDllPath"
    }
}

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
    throw 'qmake.exe was not found. Install Qt 5.9 MinGW 5.3 32-bit or pass -QtRoot <Qt kit directory>.'
}

$qtBin = Split-Path -Parent $qmake
$makePreferred = ''
if ($MingwRoot) {
    $makePreferred = Join-Path $MingwRoot 'bin\mingw32-make.exe'
}
elseif ($QtRoot) {
    $qtInstallRoot = [IO.Path]::GetFullPath((Join-Path $QtRoot '..\..'))
    $makePreferred = Join-Path $qtInstallRoot 'Tools\mingw530_32\bin\mingw32-make.exe'
}
else {
    $makePreferred = Join-Path $qtBin 'mingw32-make.exe'
}

$make = Resolve-ToolPath -Name 'mingw32-make.exe' -PreferredPath $makePreferred
if (-not $make) {
    throw 'mingw32-make.exe was not found. Pass -MingwRoot <MinGW kit directory> or add it to PATH.'
}

if ($EnableBusinessEngine -and $buildPdfParser) {
    $pdfParserStage = Join-Path ([IO.Path]::GetTempPath()) (
        'caishui-pdf-parser-' + [Guid]::NewGuid().ToString('N'))
    $pdfParserSource = Join-Path $pdfParserStage 'src'
    $pdfParserBuild = Join-Path $pdfParserStage 'build'
    [void](New-Item -ItemType Directory -Path $pdfParserSource)
    [void](New-Item -ItemType Directory -Path $pdfParserBuild)
    foreach ($file in 'main.cpp','extractor.cpp','extractor.h','pdf-parser.pro') {
        Copy-Item -LiteralPath (Join-Path $repoRoot "pdf-parser\$file") -Destination $pdfParserSource
    }
    [void](New-Item -ItemType Directory -Path (Join-Path $pdfParserStage 'packaging'))
    Copy-Item -Recurse -LiteralPath (Join-Path $repoRoot 'packaging\windows') -Destination (Join-Path $pdfParserStage 'packaging')
    $originalPdfBuildPath = $env:Path
    try {
        $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalPdfBuildPath"
        Push-Location -LiteralPath $pdfParserBuild
        try {
            & $qmake (Join-Path $pdfParserSource 'pdf-parser.pro') 'CONFIG+=release'
            if ($LASTEXITCODE -ne 0) {
                throw "pdf-parser qmake failed with exit code $LASTEXITCODE"
            }
            & $make -j2
            if ($LASTEXITCODE -ne 0) {
                throw "pdf-parser build failed with exit code $LASTEXITCODE"
            }
        }
        finally {
            Pop-Location
        }
        $builtPdfParser = Join-Path $pdfParserBuild 'release\pdf-parser.exe'
        if (-not (Test-Path -LiteralPath $builtPdfParser -PathType Leaf)) {
            throw "PDF parser build completed without the expected worker: $builtPdfParser"
        }
        [void](New-Item -ItemType Directory -Force -Path (Split-Path -Parent $resolvedPdfParserPath))
        Copy-Item -LiteralPath $builtPdfParser -Destination $resolvedPdfParserPath -Force
    }
    finally {
        $env:Path = $originalPdfBuildPath
        if (Test-Path -LiteralPath $pdfParserStage) {
            $resolvedPdfStage = [IO.Path]::GetFullPath($pdfParserStage)
            $resolvedTempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
            if ($resolvedPdfStage.StartsWith($resolvedTempRoot, [StringComparison]::OrdinalIgnoreCase) -and
                    (Split-Path -Leaf $resolvedPdfStage).StartsWith('caishui-pdf-parser-')) {
                Remove-Item -LiteralPath $resolvedPdfStage -Recurse -Force
            }
        }
    }
}

$effectiveRepoRoot = $repoRoot
$pathBridgeRoot = $null
$stagedBuild = $false
$originalToolPath = $env:Path

try {
    if ($repoRoot -match '[^\u0000-\u007F]') {
        $pathBridgeRoot = Join-Path ([IO.Path]::GetTempPath()) (
            'caishui-ui-shell-' + [Guid]::NewGuid().ToString('N'))
        [void](New-Item -ItemType Directory -Path $pathBridgeRoot)
        $effectiveRepoRoot = Join-Path $pathBridgeRoot 'repo'
        if ($EnableBusinessEngine) {
            # The old MinGW make intermittently fails while enumerating the large
            # legacy source set through a junction. Stage only build inputs in an
            # ASCII path and copy the resulting EXE back after linking.
            [void](New-Item -ItemType Directory -Path $effectiveRepoRoot)
            Copy-Item -LiteralPath (Join-Path $repoRoot 'app') -Destination $effectiveRepoRoot -Recurse
            foreach ($legacyInput in @(
                'analysishelpers.cpp', 'analysishelpers.h',
                'cwtjbase.cpp', 'cwtjbase.h',
                'cwtjms.cpp', 'cwtjms.h',
                'cwtjzb.cpp', 'cwtjzb.h',
                'parsecwtj.cpp', 'parsecwtj.h',
                'swtjzb.cpp', 'swtjzb.h')) {
                Copy-Item -LiteralPath (Join-Path $repoRoot $legacyInput) -Destination $effectiveRepoRoot
            }
            $stagedBuild = $true
        }
        else {
            [void](New-Item -ItemType Junction -Path $effectiveRepoRoot -Target $repoRoot)
        }
    }

    $effectiveProjectFile = Join-Path $effectiveRepoRoot 'app\caishui-ui-shell.pro'
    $effectiveBuildDir = Join-Path $effectiveRepoRoot "build\$buildVariant"
    $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalToolPath"

    if ($Clean -and (Test-Path -LiteralPath $buildDir)) {
        if (-not [StringComparer]::OrdinalIgnoreCase.Equals($buildDir.TrimEnd('\'), $expectedBuildDir.TrimEnd('\'))) {
            throw "Refusing to clean unexpected path: $buildDir"
        }
        Remove-Item -LiteralPath $buildDir -Recurse -Force
    }

    [void](New-Item -ItemType Directory -Force -Path $buildDir)
    [void](New-Item -ItemType Directory -Force -Path $effectiveBuildDir)

    Push-Location $effectiveBuildDir
    try {
        $qmakeArguments = @($effectiveProjectFile, "CONFIG+=$Configuration")
        $qmakeArguments += "CAISHUI_APP_VERSION=$ApplicationVersion"
        if ($EnableBusinessEngine) {
            $qmakeArguments += 'CONFIG+=business_engine'
        }
        & $qmake @qmakeArguments
        if ($LASTEXITCODE -ne 0) {
            throw "qmake failed with exit code $LASTEXITCODE"
        }

        if ($EnableBusinessEngine) {
            # MinGW 5.3 can fail inside readdir when this large legacy source set is
            # compiled through the temporary non-ASCII path bridge in parallel.
            & $make
        }
        else {
            & $make -j2
        }
        if ($LASTEXITCODE -ne 0) {
            throw "mingw32-make failed with exit code $LASTEXITCODE"
        }

        if ($stagedBuild) {
            $stagedExe = Join-Path $effectiveBuildDir "$Configuration\caishui-ui-shell.exe"
            if (-not (Test-Path -LiteralPath $stagedExe)) {
                throw "Staged build completed without the expected EXE: $stagedExe"
            }
            $actualOutputDirectory = Join-Path $buildDir $Configuration
            [void](New-Item -ItemType Directory -Force -Path $actualOutputDirectory)
            Copy-Item -LiteralPath $stagedExe -Destination (Join-Path $actualOutputDirectory 'caishui-ui-shell.exe') -Force
        }
    }
    finally {
        Pop-Location
    }
}
finally {
    $env:Path = $originalToolPath
    if ($stagedBuild -and $pathBridgeRoot -and (Test-Path -LiteralPath $pathBridgeRoot)) {
        $resolvedStage = [IO.Path]::GetFullPath($pathBridgeRoot)
        $tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
        $stageName = Split-Path -Leaf $resolvedStage
        $stageIsUnderTemp = $resolvedStage.StartsWith($tempRoot, [StringComparison]::OrdinalIgnoreCase)
        $stageHasExpectedName = $stageName.StartsWith('caishui-ui-shell-')
        if ($stageIsUnderTemp -and $stageHasExpectedName) {
            Remove-Item -LiteralPath $resolvedStage -Recurse -Force
        }
        else {
            Write-Warning "Unexpected staging path; leaving it in place: $resolvedStage"
        }
    }
    elseif ($pathBridgeRoot -and (Test-Path -LiteralPath $effectiveRepoRoot)) {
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

$exePath = Join-Path $buildDir "$Configuration\caishui-ui-shell.exe"
if (-not (Test-Path -LiteralPath $exePath)) {
    $fallbackExe = Join-Path $buildDir 'caishui-ui-shell.exe'
    if (Test-Path -LiteralPath $fallbackExe) {
        $exePath = $fallbackExe
    }
    else {
        throw "Build completed but the expected EXE was not found under $buildDir"
    }
}

if ($env:CAISHUI_SIGN_MODE -and $env:CAISHUI_SIGN_MODE -ne 'off') {
    $signPython = if ($env:CAISHUI_SIGN_PYTHON) { $env:CAISHUI_SIGN_PYTHON } else { 'python.exe' }
    & $signPython -B (Join-Path $PSScriptRoot 'sign_pe.py') business $exePath
    if ($LASTEXITCODE -ne 0) { throw 'Publisher signing of the business application failed.' }
}

if ($EnableBusinessEngine) {
    Copy-Item -LiteralPath $resolvedExcelParserPath `
        -Destination (Join-Path (Split-Path -Parent $exePath) 'excel-parser.exe') `
        -Force
    Copy-Item -LiteralPath $resolvedPdfParserPath `
        -Destination (Join-Path (Split-Path -Parent $exePath) 'pdf-parser.exe') `
        -Force
    Copy-Item -LiteralPath $resolvedPdfiumDllPath `
        -Destination (Join-Path (Split-Path -Parent $exePath) 'pdfium.dll') `
        -Force
}

Copy-LibraryAssets (Split-Path -Parent $exePath)
if ($resolvedLibraryPath) { $resolvedLibraryPath = Join-Path (Split-Path -Parent $exePath) 'library' }

if ($Deploy) {
    $deployTool = Join-Path $qtBin 'windeployqt.exe'
    if (-not (Test-Path -LiteralPath $deployTool)) {
        throw "windeployqt.exe was not found: $deployTool"
    }

    $deployDir = [IO.Path]::GetFullPath((Join-Path $buildDir "deploy\$Configuration"))
    $expectedDeployDir = [IO.Path]::GetFullPath((Join-Path $buildDir "deploy\$Configuration"))
    if (-not [StringComparer]::OrdinalIgnoreCase.Equals(
            $deployDir.TrimEnd('\'),
            $expectedDeployDir.TrimEnd('\'))) {
        throw "Refusing to replace unexpected deployment path: $deployDir"
    }
    if (Test-Path -LiteralPath $deployDir) {
        Remove-Item -LiteralPath $deployDir -Recurse -Force
    }
    [void](New-Item -ItemType Directory -Force -Path $deployDir)

    $deployedExePath = Join-Path $deployDir 'caishui-ui-shell.exe'
    Copy-Item -LiteralPath $exePath -Destination $deployedExePath
    $socialDataSource = Join-Path $repoRoot 'app\assets\social-contribution\regions.json'
    $socialDataDirectory = Join-Path $deployDir 'social-contribution'
    [void](New-Item -ItemType Directory -Force -Path $socialDataDirectory)
    Copy-Item -LiteralPath $socialDataSource -Destination (Join-Path $socialDataDirectory 'regions.json') -Force
    $deductionDataSource = Join-Path $repoRoot 'app\deduction-items\rules.json'
    $deductionDataDirectory = Join-Path $deployDir 'deduction-items'
    New-Item -ItemType Directory -Path $deductionDataDirectory -Force | Out-Null
    Copy-Item -LiteralPath $deductionDataSource -Destination (Join-Path $deductionDataDirectory 'rules.json') -Force
    if ($EnableBusinessEngine) {
        # Inputs may come from a previous deployment. Use the copies already
        # staged beside the built EXE, which survive replacing deployDir.
        $businessRuntimeDirectory = Split-Path -Parent $exePath
        Copy-Item -LiteralPath (Join-Path $businessRuntimeDirectory 'excel-parser.exe') `
            -Destination (Join-Path $deployDir 'excel-parser.exe') `
            -Force
        Copy-Item -LiteralPath (Join-Path $businessRuntimeDirectory 'pdf-parser.exe') `
            -Destination (Join-Path $deployDir 'pdf-parser.exe') `
            -Force
        Copy-Item -LiteralPath (Join-Path $businessRuntimeDirectory 'pdfium.dll') `
            -Destination (Join-Path $deployDir 'pdfium.dll') `
            -Force

        $pdfiumRoot = [IO.Path]::GetFullPath((Join-Path (Split-Path -Parent $resolvedPdfiumDllPath) '..'))
        $pdfiumNotices = Join-Path $deployDir 'third-party\pdfium'
        [void](New-Item -ItemType Directory -Force -Path $pdfiumNotices)
        if (Test-Path -LiteralPath (Join-Path $pdfiumRoot 'LICENSE') -PathType Leaf) {
            Copy-Item -LiteralPath (Join-Path $pdfiumRoot 'LICENSE') -Destination $pdfiumNotices -Force
        }
        if (Test-Path -LiteralPath (Join-Path $pdfiumRoot 'licenses') -PathType Container) {
            Copy-Item -LiteralPath (Join-Path $pdfiumRoot 'licenses') -Destination $pdfiumNotices -Recurse -Force
        }
    }

    $deployMode = if ($Configuration -eq 'debug') { '--debug' } else { '--release' }
    $originalDeployPath = $env:Path
    try {
        $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalDeployPath"
        & $deployTool $deployMode --compiler-runtime --no-translations $deployedExePath
        if ($LASTEXITCODE -ne 0) {
            throw "windeployqt failed with exit code $LASTEXITCODE"
        }
    }
    finally {
        $env:Path = $originalDeployPath
    }

    Copy-LibraryAssets $deployDir
    $exePath = $deployedExePath
}

Write-Output "PASS: UI shell built at $exePath"
