param(
    [Parameter(Mandatory = $true)]
    [string]$ReferenceFinancialHtml,
    [Parameter(Mandatory = $true)]
    [string]$ReferenceTaxHtml,
    [Parameter(Mandatory = $true)]
    [string]$CandidateDirectory
)

$ErrorActionPreference = 'Stop'

function Read-RequiredFile {
    param([string]$Path)

    $resolved = [IO.Path]::GetFullPath($Path)
    if (-not (Test-Path -LiteralPath $resolved -PathType Leaf)) {
        throw "Required parity artifact is missing: $resolved"
    }
    return Get-Content -LiteralPath $resolved -Raw -Encoding UTF8
}

function Get-HeadingTexts {
    param([string]$Html, [string]$Level)

    $pattern = "(?is)<$Level\b[^>]*>(.*?)</$Level>"
    return @([regex]::Matches($Html, $pattern) | ForEach-Object {
        $withoutTags = [regex]::Replace($_.Groups[1].Value, '(?is)<[^>]+>', '')
        [Net.WebUtility]::HtmlDecode($withoutTags).Trim()
    })
}

function Get-ReportShape {
    param([string]$Html)

    return [PSCustomObject]@{
        H1 = @(Get-HeadingTexts -Html $Html -Level 'h1')
        H2 = @(Get-HeadingTexts -Html $Html -Level 'h2')
        H3 = @(Get-HeadingTexts -Html $Html -Level 'h3')
        Tables = ([regex]::Matches($Html, '(?is)<table\b')).Count
        NativeCharts = ([regex]::Matches($Html, '(?is)<img\b[^>]*class="report-chart"')).Count
        LegacyCharts = ([regex]::Matches($Html, '(?is)<div\b[^>]*class="chart-container"')).Count
        Scripts = ([regex]::Matches($Html, '(?is)<script\b')).Count
    }
}

function Assert-Headings {
    param([object]$Shape, [string[]]$Required, [string]$ReportName)

    $allHeadings = @($Shape.H1) + @($Shape.H2) + @($Shape.H3)
    foreach ($heading in $Required) {
        if (-not ($allHeadings | Where-Object { $_ -like "*$heading*" })) {
            throw "$ReportName is missing the historical section: $heading"
        }
    }
}

function Assert-OrderedHeadings {
    param([string[]]$Actual, [string[]]$Required, [string]$ReportName)

    $lastIndex = -1
    foreach ($requiredHeading in $Required) {
        $foundIndex = -1
        for ($index = $lastIndex + 1; $index -lt $Actual.Count; ++$index) {
            if ($Actual[$index] -like "*$requiredHeading*") {
                $foundIndex = $index
                break
            }
        }
        if ($foundIndex -lt 0) {
            throw "$ReportName section order regressed near: $requiredHeading"
        }
        $lastIndex = $foundIndex
    }
}

$candidateRoot = [IO.Path]::GetFullPath($CandidateDirectory)
$candidateFinancialPath = Join-Path $candidateRoot '财务状况分析报告.html'
$candidateTaxPath = Join-Path $candidateRoot '税务风险评估报告.html'
$candidateFinancial = Read-RequiredFile $candidateFinancialPath
$candidateTax = Read-RequiredFile $candidateTaxPath
$referenceFinancial = Read-RequiredFile $ReferenceFinancialHtml
$referenceTax = Read-RequiredFile $ReferenceTaxHtml

$referenceFinancialShape = Get-ReportShape $referenceFinancial
$referenceTaxShape = Get-ReportShape $referenceTax
$candidateFinancialShape = Get-ReportShape $candidateFinancial
$candidateTaxShape = Get-ReportShape $candidateTax

Assert-Headings $candidateFinancialShape @(
    '资产负债表分析',
    '利润表分析',
    '关键财务指标分析',
    '总结'
) 'Financial report'
Assert-Headings $candidateTaxShape @(
    '收入、成本、费用相关税务风险分析',
    '税负率相关指标分析',
    '所有者权益相关税务风险分析',
    '应交税费税务风险分析',
    '资产类科目税务风险分析',
    '企业往来款项税务风险分析'
) 'Tax report'
Assert-OrderedHeadings $candidateTaxShape.H1 @(
    '企业往来款项税务风险分析',
    '应交税费税务风险分析',
    '税负率相关指标分析',
    '资产类科目税务风险分析',
    '收入、成本、费用相关税务风险分析',
    '所有者权益相关税务风险分析'
) 'Tax report'

if ($candidateFinancialShape.Tables -lt 7) {
    throw "Financial report table coverage regressed: $($candidateFinancialShape.Tables) < 7"
}
if ($candidateTaxShape.Tables -lt 7) {
    throw "Tax report table coverage regressed: $($candidateTaxShape.Tables) < 7"
}
if ($candidateFinancialShape.NativeCharts -lt $referenceFinancialShape.LegacyCharts) {
    throw "Financial report chart coverage regressed: $($candidateFinancialShape.NativeCharts) < $($referenceFinancialShape.LegacyCharts)"
}
if ($candidateTaxShape.NativeCharts -lt $referenceTaxShape.LegacyCharts) {
    throw "Tax report chart coverage regressed: $($candidateTaxShape.NativeCharts) < $($referenceTaxShape.LegacyCharts)"
}
$hasForbiddenRuntime = ($candidateFinancialShape.Scripts -ne 0) `
        -or ($candidateTaxShape.Scripts -ne 0) `
        -or ($candidateFinancial -match '(?i)pyecharts|python') `
        -or ($candidateTax -match '(?i)pyecharts|python')
if ($hasForbiddenRuntime) {
    throw 'Candidate reports reintroduced a script or Python report dependency.'
}

foreach ($reportName in @('财务状况分析报告.pptx', '税务风险评估报告.pptx')) {
    $pptxPath = Join-Path $candidateRoot $reportName
    $missingPptx = -not (Test-Path -LiteralPath $pptxPath -PathType Leaf)
    if ($missingPptx -or (Get-Item -LiteralPath $pptxPath).Length -eq 0) {
        throw "Candidate PPTX is missing or empty: $pptxPath"
    }
}

[PSCustomObject]@{
    ReferenceFinancial = "tables=$($referenceFinancialShape.Tables), charts=$($referenceFinancialShape.LegacyCharts)"
    CandidateFinancial = "tables=$($candidateFinancialShape.Tables), charts=$($candidateFinancialShape.NativeCharts), scripts=$($candidateFinancialShape.Scripts)"
    ReferenceTax = "tables=$($referenceTaxShape.Tables), charts=$($referenceTaxShape.LegacyCharts)"
    CandidateTax = "tables=$($candidateTaxShape.Tables), charts=$($candidateTaxShape.NativeCharts), scripts=$($candidateTaxShape.Scripts)"
}

Write-Output 'PASS: native report package preserves the historical section/table/chart envelope without Python.'
