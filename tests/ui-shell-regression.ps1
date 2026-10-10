$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$requiredFiles = @(
    'app\main.cpp',
    'app\mainwindow.h',
    'app\mainwindow.cpp',
    'app\analysisparameters.h',
    'app\analysisparameters.cpp',
    'app\analysisparameterswidget.h',
    'app\analysisparameterswidget.cpp',
    'app\businessanalysisadapter.h',
    'app\businessanalysisadapter.cpp',
    'app\businessanalysiscontroller.h',
    'app\businessanalysiscontroller.cpp',
    'app\moduledefinition.h',
    'app\modulecatalog.cpp',
    'app\analysisworkspace.h',
    'app\analysisworkspace.cpp',
    'app\fileslotwidget.cpp',
    'app\stepindicator.cpp',
    'app\styles.qss',
    'app\resources.qrc',
    'app\caishui-ui-shell.pro',
    'tests\analysis-workspace-state-test.cpp',
    'tests\analysis-workspace-state-test.pro',
    'tests\run-analysis-workspace-state-test.ps1',
    'scripts\build-ui-shell.ps1'
)

$failures = [Collections.Generic.List[string]]::new()
foreach ($relativePath in $requiredFiles) {
    if (-not (Test-Path -LiteralPath (Join-Path $repoRoot $relativePath))) {
        $failures.Add("Missing UI shell file: $relativePath")
    }
}

if ($failures.Count -eq 0) {
    $main = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\main.cpp')
    $windowHeader = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\mainwindow.h')
    $windowSource = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\mainwindow.cpp')
    $catalog = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\modulecatalog.cpp')
    $parameters = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\analysisparameters.cpp')
    $parameterWidget = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\analysisparameterswidget.cpp')
    $workspace = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\analysisworkspace.cpp')
    $fileSlot = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\fileslotwidget.cpp')
    $project = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\caishui-ui-shell.pro')
    $controller = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\businessanalysiscontroller.cpp')
    $adapter = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\businessanalysisadapter.cpp')
    $styles = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\styles.qss')
    $product = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'PRODUCT.md')
    $workspaceStateTest = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'tests\analysis-workspace-state-test.cpp')
    $appSources = @(Get-ChildItem -LiteralPath (Join-Path $repoRoot 'app') -File |
        Where-Object { $_.Extension -in @('.cpp', '.h', '.qss') })

    if ($main -notmatch '\bint\s+main\s*\(') {
        $failures.Add('UI shell has no main entry point.')
    }
    if ($main -notmatch 'BusinessAnalysisController' -or $main -notmatch 'CreateBusinessAnalysisAdapter') {
        $failures.Add('UI shell does not own the business-analysis adapter controller.')
    }
    if ($windowHeader -notmatch 'RegisterModule\s*\(') {
        $failures.Add('MainWindow does not expose the module registration seam.')
    }
    if ($windowSource -notmatch 'QScrollArea' -or
        $windowSource -notmatch 'setWidgetResizable\s*\(\s*true\s*\)') {
        $failures.Add('The analysis workspace does not remain usable at the minimum window height.')
    }
    foreach ($interfaceName in @('ValidationRequested', 'GenerationRequested', 'SetValidationResult', 'SetReportReady', 'SetModuleError')) {
        if ($windowHeader -notmatch [regex]::Escape($interfaceName)) {
            $failures.Add("MainWindow module interface is missing: $interfaceName")
        }
    }
    if ($windowHeader -notmatch 'ValidationRequested\([\s\S]*?quint64\s+requestId' -or
        $windowHeader -notmatch 'GenerationRequested\([\s\S]*?quint64\s+requestId') {
        $failures.Add('MainWindow async adapter signals do not carry request correlation IDs.')
    }
    foreach ($requestSignal in @('ValidationRequested', 'GenerationRequested')) {
        if ($windowHeader -notmatch "$requestSignal\([\s\S]*?AnalysisParameters") {
            $failures.Add("MainWindow request does not carry an analysis-parameter snapshot: $requestSignal")
        }
    }
    foreach ($moduleId in @('financial-statements', 'purchase-sales-invoices')) {
        if ($catalog -notmatch [regex]::Escape($moduleId)) {
            $failures.Add("Default module is not registered: $moduleId")
        }
    }
    foreach ($requiredLabel in @('资产负债表', '利润表', '进项发票', '销项发票')) {
        if ($catalog -notmatch [regex]::Escape($requiredLabel)) {
            $failures.Add("Required upload role is missing: $requiredLabel")
        }
    }
    if ($workspace -notmatch 'm_validationPassed\s*&&\s*!m_generating') {
        $failures.Add('Generate action is not gated by validation state.')
    }
    foreach ($fieldLabel in @('行业', '纳税人类型', '企业规模', '地区')) {
        if ($parameterWidget -notmatch [regex]::Escape($fieldLabel)) {
            $failures.Add("Required analysis parameter is missing from the upload workflow: $fieldLabel")
        }
    }
    foreach ($parameterGuard in @('IsComplete', 'ToggleExpanded', 'analysisParametersSummary')) {
        if ($parameterWidget -notmatch [regex]::Escape($parameterGuard)) {
            $failures.Add("Analysis-parameter disclosure is missing: $parameterGuard")
        }
    }
    foreach ($stableValue in @('manufacturing', 'general', 'small-micro', 'urban')) {
        if ($parameters -notmatch [regex]::Escape($stableValue)) {
            $failures.Add("Analysis-parameter catalog is missing a stable value: $stableValue")
        }
    }
    if ($workspace -notmatch 'm_parametersWidget->IsComplete\(\)[\s\S]*?m_validationPassed') {
        $failures.Add('Generate action is not gated by complete analysis parameters.')
    }
    if ($workspace -notmatch 'parameters\s*!=\s*m_lastValidationParameters') {
        $failures.Add('Parameter changes do not invalidate the previous validation request.')
    }
    if ($workspace -notmatch 'startsNewAnalysis\s*=\s*m_freshParametersRequired[\s\S]*?m_parametersWidget->Clear\(\)') {
        $failures.Add('Completed-report parameter isolation has no durable lifecycle state.')
    }
    foreach ($stateTransitionEvidence in @(
        'C:/anonymous/company-a.xlsx',
        'software-internet',
        'C:/anonymous/company-b.xlsx',
        'workspace.SelectedParameters().taxpayerType',
        'small-scale',
        'new company retained prior context or accepted stale values')) {
        if ($workspaceStateTest -notmatch [regex]::Escape($stateTransitionEvidence)) {
            $failures.Add("Runtime workspace regression is missing transition evidence: $stateTransitionEvidence")
        }
    }
    if ($workspace -notmatch 'ValidationRequested') {
        $failures.Add('Completed uploads do not request business validation.')
    }
    foreach ($activeRequest in @('m_activeValidationRequest', 'm_activeGenerationRequest')) {
        if ($workspace -notmatch [regex]::Escape($activeRequest)) {
            $failures.Add("Async result correlation is missing: $activeRequest")
        }
    }
    if ($workspace -notmatch 'requestId\s*==\s*0\s*\|\|\s*requestId\s*!=\s*m_activeValidationRequest') {
        $failures.Add('Stale validation results are not rejected.')
    }
    if ($workspace -notmatch 'requestId\s*==\s*0\s*\|\|\s*requestId\s*!=\s*m_activeGenerationRequest') {
        $failures.Add('Stale generation results are not rejected.')
    }
    if ($fileSlot -notmatch 'if\s*\(!AcceptsFile\(filePath\)\)[\s\S]*?m_filePath\.clear\(\)[\s\S]*?emit FileChanged\(m_requirement\.id, QString\(\)\)') {
        $failures.Add('An unsupported replacement file does not revoke the previous valid selection.')
    }
    if ($fileSlot -notmatch 'Qt::ElideMiddle') {
        $failures.Add('Long customer file names are not elided safely inside upload cards.')
    }
    if ($workspace -notmatch 'QGridLayout') {
        $failures.Add('Upload requirements do not use the extensible two-column grid.')
    }
    if ($workspace -notmatch 'm_generateAnimation[\s\S]*?enabled\s*&&\s*!wasEnabled') {
        $failures.Add('The validated-state transition does not reveal the generate action smoothly.')
    }
    foreach ($asyncSafeguard in @('moveToThread', 'Qt::QueuedConnection', 'ValidationFinished', 'GenerationFailed')) {
        if ($controller -notmatch [regex]::Escape($asyncSafeguard)) {
            $failures.Add("Business-analysis controller is missing: $asyncSafeguard")
        }
    }
    if ($adapter -notmatch 'UnavailableBusinessAnalysisAdapter' -or
        $adapter -notmatch 'AnalysisValidationResult\(false') {
        $failures.Add('Missing business dependencies are not exposed as an explicit unavailable state.')
    }
    if ($project -notmatch 'QT\s*\+=\s*core\s+gui\s+widgets') {
        $failures.Add('qmake project does not declare the Qt Widgets shell dependency.')
    }
    foreach ($parameterSource in @('analysisparameters.cpp', 'analysisparameterswidget.cpp')) {
        if ($project -notmatch [regex]::Escape($parameterSource)) {
            $failures.Add("qmake project is missing the analysis-parameter source: $parameterSource")
        }
    }
    if ($project -match '(?im)^\s*(cjxxtj|swtjzb|parsecwtj|func)\.cpp') {
        $failures.Add('UI shell project is entangled with incomplete business dependencies.')
    }
    $buildScript = Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'scripts\build-ui-shell.ps1')
    foreach ($buildSafeguard in @('MingwRoot', 'ItemType Junction', 'windeployqt.exe')) {
        if ($buildScript -notmatch [regex]::Escape($buildSafeguard)) {
            $failures.Add("UI shell build script is missing: $buildSafeguard")
        }
    }
    if ($styles -match '(?i)gradient|glassmorphism|backdrop-filter') {
        $failures.Add('UI shell stylesheet reintroduced a disallowed decorative surface effect.')
    }
    if ($product -match '(?ms)## Platform\s+web\s*(?:\r?\n|$)') {
        $failures.Add('Product platform is incorrectly classified as web instead of Windows desktop.')
    }

    foreach ($file in $appSources) {
        $content = Get-Content -Raw -LiteralPath $file.FullName
        if ($content -match '企业工作台|切换企业|企业档案') {
            $failures.Add("Enterprise-management concept leaked into UI shell: $($file.Name)")
        }
    }
}

if ($failures.Count -ne 0) {
    throw "UI shell regression failed:`n - $($failures -join "`n - ")"
}

Write-Output 'PASS: modular Qt UI shell structure and workflow safeguards are present.'
