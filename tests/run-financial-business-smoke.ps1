param(
    [Parameter(Mandatory = $true)]
    [string[]]$WorkbookPath,
    [string]$ParserPath = '',
    [string]$PdfParserPath = '',
    [string]$PdfiumDllPath = '',
    [string]$QtRoot = '',
    [string]$MingwRoot = '',
    [string]$OutputRoot = '',
    [ValidateRange(0, 9)]
    [int]$Industry = 4,
    [ValidateRange(0, 1)]
    [int]$TaxpayerType = 0,
    [ValidateRange(0, 2)]
    [int]$EnterpriseSize = 0,
    [ValidateRange(0, 2)]
    [int]$Region = 0,
    [ValidateRange(0, 5)]
    [int]$FinancialHtmlTheme = 5,
    [ValidateRange(0, 5)]
    [int]$TaxHtmlTheme = 5
)

$ErrorActionPreference = 'Stop'

if (-not $OutputRoot -and
        ($Industry -ne 4 -or $TaxpayerType -ne 0 -or $EnterpriseSize -ne 0 -or $Region -ne 0 -or
         $FinancialHtmlTheme -ne 5 -or $TaxHtmlTheme -ne 5)) {
    throw 'Custom analysis context requires -OutputRoot so the generated comparison artifact is retained.'
}

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildDir = [IO.Path]::GetFullPath((Join-Path $repoRoot 'build\financial-business-smoke'))
if ($OutputRoot) {
    $OutputRoot = [IO.Path]::GetFullPath($OutputRoot)
}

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

$resolvedWorkbookPaths = @($WorkbookPath | ForEach-Object { [IO.Path]::GetFullPath($_) })
foreach ($resolvedWorkbookPath in $resolvedWorkbookPaths) {
    if (-not (Test-Path -LiteralPath $resolvedWorkbookPath -PathType Leaf)) {
        throw "Workbook does not exist: $resolvedWorkbookPath"
    }
}

if (-not $ParserPath) {
    $ParserPath = Join-Path $repoRoot 'excel-parser\target\release\excel-parser.exe'
}
$resolvedParserPath = [IO.Path]::GetFullPath($ParserPath)
if (-not (Test-Path -LiteralPath $resolvedParserPath -PathType Leaf)) {
    throw "Parser worker does not exist: $resolvedParserPath"
}

$resolvedPdfParserPath = $null
$resolvedPdfiumDllPath = $null
$hasPdfInput = @($resolvedWorkbookPaths | Where-Object {
    [StringComparer]::OrdinalIgnoreCase.Equals([IO.Path]::GetExtension($_), '.pdf')
}).Count -gt 0
if ($hasPdfInput) {
    if (-not $PdfParserPath) {
        $PdfParserPath = Join-Path $repoRoot 'build\tools\pdf-parser\pdf-parser.exe'
    }
    if (-not $PdfiumDllPath) {
        $PdfiumDllPath = Join-Path $repoRoot 'build\dependencies\pdfium-chromium-8035-x86\bin\pdfium.dll'
    }
    $resolvedPdfParserPath = [IO.Path]::GetFullPath($PdfParserPath)
    $resolvedPdfiumDllPath = [IO.Path]::GetFullPath($PdfiumDllPath)
    if (-not (Test-Path -LiteralPath $resolvedPdfParserPath -PathType Leaf)) {
        throw "PDF parser worker does not exist: $resolvedPdfParserPath"
    }
    if (-not (Test-Path -LiteralPath $resolvedPdfiumDllPath -PathType Leaf)) {
        throw "PDFium runtime does not exist: $resolvedPdfiumDllPath"
    }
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
$effectiveBuildDir = $buildDir
$pathBridgeRoot = $null
$stagedBuild = $false
$originalToolPath = $env:Path
$originalQtPlatform = $env:QT_QPA_PLATFORM
$originalQtFontDirectory = $env:QT_QPA_FONTDIR
$originalPdfParserPath = $env:SYY_PDF_PARSER_PATH
$originalPdfiumPath = $env:SYY_PDFIUM_PATH

try {
    if ($repoRoot -match '[^\u0000-\u007F]') {
        $pathBridgeRoot = Join-Path ([IO.Path]::GetTempPath()) (
            'caishui-financial-smoke-' + [Guid]::NewGuid().ToString('N'))
        [void](New-Item -ItemType Directory -Path $pathBridgeRoot)
        $effectiveRepoRoot = Join-Path $pathBridgeRoot 'repo'
        [void](New-Item -ItemType Directory -Path $effectiveRepoRoot)
        Copy-Item -LiteralPath (Join-Path $repoRoot 'app') -Destination $effectiveRepoRoot -Recurse
        [void](New-Item -ItemType Directory -Path (Join-Path $effectiveRepoRoot 'tests'))
        Copy-Item -LiteralPath (Join-Path $repoRoot 'tests\financial-business-smoke.cpp') `
            -Destination (Join-Path $effectiveRepoRoot 'tests')
        Copy-Item -LiteralPath (Join-Path $repoRoot 'tests\financial-business-smoke.pro') `
            -Destination (Join-Path $effectiveRepoRoot 'tests')
        foreach ($legacyInput in @(
            'analysishelpers.cpp', 'analysishelpers.h',
            'cwtjbase.cpp', 'cwtjbase.h',
            'cwtjms.cpp', 'cwtjms.h',
            'cwtjzb.cpp', 'cwtjzb.h',
            'parsecwtj.cpp', 'parsecwtj.h',
            'swtjzb.cpp', 'swtjzb.h')) {
            Copy-Item -LiteralPath (Join-Path $repoRoot $legacyInput) -Destination $effectiveRepoRoot
        }
        $effectiveBuildDir = Join-Path $effectiveRepoRoot 'build\financial-business-smoke'
        $stagedBuild = $true
    }

    [void](New-Item -ItemType Directory -Force -Path $effectiveBuildDir)
    $effectiveProjectFile = Join-Path $effectiveRepoRoot 'tests\financial-business-smoke.pro'
    $env:Path = "$(Split-Path -Parent $make);$qtBin;$originalToolPath"
    $env:QT_QPA_PLATFORM = 'offscreen'
    if (Test-Path -LiteralPath "$env:WINDIR\Fonts") {
        $env:QT_QPA_FONTDIR = "$env:WINDIR\Fonts"
    }
    if ($resolvedPdfParserPath) {
        $env:SYY_PDF_PARSER_PATH = $resolvedPdfParserPath
        $env:SYY_PDFIUM_PATH = $resolvedPdfiumDllPath
    }

    Push-Location $effectiveBuildDir
    try {
        & $qmake $effectiveProjectFile 'CONFIG+=release'
        if ($LASTEXITCODE -ne 0) {
            throw "qmake failed with exit code $LASTEXITCODE"
        }
        if ($pathBridgeRoot) {
            # MinGW 5.3 make can fail with "INTERNAL: readdir" when a junction-backed
            # source tree is built in parallel.
            & $make
        }
        else {
            & $make -j2
        }
        if ($LASTEXITCODE -ne 0) {
            throw "mingw32-make failed with exit code $LASTEXITCODE"
        }

        $testExe = Join-Path $effectiveBuildDir 'release\financial-business-smoke.exe'
        foreach ($financialInputPath in $resolvedWorkbookPaths) {
            $testArguments = @($financialInputPath, $resolvedParserPath)
            if ($OutputRoot) {
                $resolvedOutputRoot = [IO.Path]::GetFullPath($OutputRoot)
                [void](New-Item -ItemType Directory -Force -Path $resolvedOutputRoot)
                $testArguments += @(
                    $resolvedOutputRoot,
                    [string]$Industry,
                    [string]$TaxpayerType,
                    [string]$EnterpriseSize,
                    [string]$Region,
                    [string]$FinancialHtmlTheme,
                    [string]$TaxHtmlTheme)
            }
            & $testExe @testArguments
            if ($LASTEXITCODE -ne 0) {
                throw "Financial business smoke test failed for $financialInputPath with exit code $LASTEXITCODE"
            }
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
    $env:SYY_PDF_PARSER_PATH = $originalPdfParserPath
    $env:SYY_PDFIUM_PATH = $originalPdfiumPath
    if ($stagedBuild -and $pathBridgeRoot -and (Test-Path -LiteralPath $pathBridgeRoot)) {
        $resolvedTempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
        $resolvedBridgeRoot = [IO.Path]::GetFullPath($pathBridgeRoot)
        if (-not $resolvedBridgeRoot.StartsWith($resolvedTempRoot, [StringComparison]::OrdinalIgnoreCase) -or
                -not ([IO.Path]::GetFileName($resolvedBridgeRoot)).StartsWith('caishui-financial-smoke-')) {
            throw "Refusing to remove unexpected temporary path: $resolvedBridgeRoot"
        }
        Remove-Item -LiteralPath $resolvedBridgeRoot -Recurse -Force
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
