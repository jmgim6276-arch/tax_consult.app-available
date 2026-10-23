$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$requiredFiles = @(
    'analysishelpers.h',
    'analysishelpers.cpp',
    'app\analysisparameters.h',
    'app\analysisparameters.cpp',
    'app\businessanalysisadapter.h',
    'app\businessanalysisadapter.cpp',
    'app\businessanalysiscontroller.h',
    'app\businessanalysiscontroller.cpp',
    'app\legacybusinessanalysisadapter.h',
    'app\legacybusinessanalysisadapter.cpp',
    'app\legacyfinancialanalysisengine.h',
    'app\legacyfinancialanalysisengine.cpp',
    'app\smarttaxreports.pri',
    'app\financialworkbook.h',
    'app\financialworkbook.cpp',
    'app\calamineprocessworkbookreader.h',
    'app\calamineprocessworkbookreader.cpp',
    'app\analysisreportcomposer.h',
    'app\analysisreportcomposer.cpp',
    'app\nativereportrenderer.h',
    'app\nativereportrenderer.cpp',
    'cwtjzb.h',
    'cwtjzb.cpp',
    'tests\native-report-smoke.cpp',
    'tests\native-report-smoke.pro',
    'tests\excel-parser-contract.ps1',
    'excel-parser\Cargo.toml',
    'excel-parser\Cargo.lock',
    'excel-parser\src\main.rs'
)

$failures = [Collections.Generic.List[string]]::new()
foreach ($relativePath in $requiredFiles) {
    if (-not (Test-Path -LiteralPath (Join-Path $repoRoot $relativePath))) {
        $failures.Add("Missing business Adapter file: $relativePath")
    }
}

if ($failures.Count -eq 0) {
    $factory = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\businessanalysisadapter.cpp')
    $controller = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\businessanalysiscontroller.cpp')
    $legacy = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\legacybusinessanalysisadapter.cpp')
    $renderer = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\nativereportrenderer.cpp')
    $reportSmoke = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'tests\native-report-smoke.cpp')
    $parser = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'parsecwtj.cpp')
    $parserHeader = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'parsecwtj.h')
    $workbookInterface = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\financialworkbook.h')
    $calamineAdapter = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\calamineprocessworkbookreader.cpp')
    $calamineWorker = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'excel-parser\src\main.rs')
    $project = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\caishui-ui-shell.pro')
    $sharedProject = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\smarttaxreports.pri')
    $buildScript = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'scripts\build-ui-shell.ps1')

    foreach ($factoryGuard in @('CAISHUI_BUSINESS_ENGINE', 'LegacyBusinessAnalysisAdapter', 'UnavailableBusinessAnalysisAdapter')) {
        if ($factory -notmatch [regex]::Escape($factoryGuard)) {
            $failures.Add("Business Adapter factory is missing: $factoryGuard")
        }
    }
    foreach ($asyncGuard in @('moveToThread', 'Qt::QueuedConnection', 'ValidationFinished', 'GenerationFailed')) {
        if ($controller -notmatch [regex]::Escape($asyncGuard)) {
            $failures.Add("Business requests are not safely routed off the UI thread: $asyncGuard")
        }
    }
    foreach ($businessEntry in @('ParseCWTJ::ParseSelectFiles', 'GetZHFXZB', 'LegacyFinancialAnalysisEngine::Analyze', 'RenderReportPackage')) {
        if ($legacy -notmatch [regex]::Escape($businessEntry)) {
            $failures.Add("Real financial analysis flow is missing: $businessEntry")
        }
    }
    if ($legacy -notmatch 'moduleId\s*!=\s*m_impl->validatedModuleId') {
        $failures.Add('Generation can reuse validation state from a different analysis module.')
    }
    foreach ($contextField in @('parameters.industry', 'parameters.taxpayerType', 'parameters.enterpriseSize', 'parameters.region')) {
        if ($legacy -notmatch [regex]::Escape($contextField)) {
            $failures.Add("Tax-risk request context is not explicit: $contextField")
        }
    }
    if ($legacy -match 'qgetenv\s*\(\s*"SYY_ANALYSIS_') {
        $failures.Add('Business analysis still reads request context from process environment variables.')
    }
    if ($legacy -notmatch 'parameters\s*!=\s*m_impl->validatedParameters') {
        $failures.Add('Generation can reuse validation state from different analysis parameters.')
    }
    if ($legacy -notmatch 'parameters\.Summary\s*\(') {
        $failures.Add('Generated reports do not receive readable analysis-parameter labels.')
    }
    foreach ($formatEvidence in @('财务状况分析报告.html', '财务状况分析报告.pptx', '税务风险评估报告.html', '税务风险评估报告.pptx', '不构成违法、补税或处罚结论')) {
        if ($renderer -notmatch [regex]::Escape($formatEvidence)) {
            $failures.Add("Native report renderer is missing: $formatEvidence")
        }
    }
    foreach ($smokeGuard in @('RenderReportPackage', '<script', 'QFileInfo(financialPptxPath).size() == 0', 'QFileInfo(taxPptxPath).size() == 0')) {
        if ($reportSmoke -notmatch [regex]::Escape($smokeGuard)) {
            $failures.Add("Native report smoke coverage is missing: $smokeGuard")
        }
    }
    if ($parser -match 'CJxxtj::ImportExcelWithAllSheet' -or $parser -match '#include\s+"cjxxtj.h"') {
        $failures.Add('Financial parsing remains coupled to the embedded-Python invoice implementation.')
    }
    if ($parserHeader -match 'libxl' -or $parser -match 'LibXL|xlCreate|SYY_LIBXL') {
        $failures.Add('Active financial parser still depends on LibXL.')
    }
    if ($parserHeader -notmatch 'financialworkbook.h' -or
        $workbookInterface -notmatch 'class\s+FinancialWorkbookReader' -or
        $workbookInterface -notmatch 'virtual\s+bool\s+Read') {
        $failures.Add('Financial parsing is not isolated behind the neutral workbook-reader Interface.')
    }
    foreach ($processGuard in @('QProcess', 'schemaVersion', 'requestId', 'waitForFinished', 'process.kill')) {
        if ($calamineAdapter -notmatch [regex]::Escape($processGuard)) {
            $failures.Add("Calamine process Adapter is missing: $processGuard")
        }
    }
    foreach ($workerGuard in @('calamine', 'MAX_INPUT_BYTES', 'MAX_RANGE_CELLS', 'RESOURCE_LIMIT', 'preflight_ooxml')) {
        if ($calamineWorker -notmatch [regex]::Escape($workerGuard)) {
            $failures.Add("Calamine worker safeguard is missing: $workerGuard")
        }
    }
    if ($parser -match "remove\('，'\)") {
        $failures.Add('Financial parser still uses an invalid multi-byte character literal for the full-width comma.')
    }
    foreach ($unitGuard in @('NormalizeReportCurrencyUnit', 'QStringLiteral("万元")', 'QStringLiteral("元")')) {
        if ($parser -notmatch [regex]::Escape($unitGuard)) {
            $failures.Add("Financial parser does not normalize legacy currency units: $unitGuard")
        }
    }
    foreach ($projectGuard in @('contains(CONFIG, business_engine)', 'QT += printsupport', 'include(smarttaxreports.pri)', 'legacyfinancialanalysisengine.cpp', '../cwtjzb.cpp', '../swtjzb.cpp')) {
        if ($project -notmatch [regex]::Escape($projectGuard)) {
            $failures.Add("qmake business-engine configuration is missing: $projectGuard")
        }
    }
    # Excel readers are shared by the UI shell and business build through this include.
    foreach ($sharedGuard in @('$$PWD/calamineprocessworkbookreader.cpp', '$$PWD/financialworkbook.cpp')) {
        if ($sharedProject -notmatch [regex]::Escape($sharedGuard)) {
            $failures.Add("Shared qmake workbook configuration is missing: $sharedGuard")
        }
    }
    if ($project -match 'LIBXL_ROOT|-lxl' -or $sharedProject -match 'LIBXL_ROOT|-lxl' -or $buildScript -match 'SYY_LIBXL|libxl\.dll|LibXLRoot') {
        $failures.Add('Business build or deployment still carries a LibXL dependency.')
    }
    foreach ($buildGuard in @('EnableBusinessEngine', 'ExcelParserPath', 'SYY_EXCEL_PARSER_PATH', 'cargo.exe', 'excel-parser.exe', '"build\$buildVariant"')) {
        if ($buildScript -notmatch [regex]::Escape($buildGuard)) {
            $failures.Add("Business-engine build guard is missing: $buildGuard")
        }
    }
}

if ($failures.Count -ne 0) {
    throw "Business Adapter regression failed:`n - $($failures -join "`n - ")"
}

Write-Output 'PASS: real financial parsing, tax-risk rules, native reports, and explicit context are wired behind the Adapter.'
