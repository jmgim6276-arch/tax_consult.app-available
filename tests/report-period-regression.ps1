$ErrorActionPreference = 'Stop'

$sourcePath = Join-Path $PSScriptRoot '..\parsecwtj.cpp'
$source = Get-Content -Raw -LiteralPath $sourcePath

if ($source -match '#if\s+0\s*//\s*先暂时不做期间的校对') {
    throw 'Report-period comparison is compiled out in the financial-statement merge path.'
}

if ($source -match 'QDate::currentDate\(\)') {
    throw 'Missing report dates are still being replaced with the current date.'
}

$requiredFragments = @(
    'eReportPeriodExact',
    'eReportDateFallback',
    'eReportPeriodConflict',
    'eReportPeriodIndeterminate',
    'ReportDatesReferToSameMonth',
    'left.year() == right.year()',
    'left.month() == right.month()',
    'matchingIndexes.size() > 1',
    '报告期间不匹配',
    '报告期间缺失或不完整'
)

foreach ($fragment in $requiredFragments) {
    if (-not $source.Contains($fragment)) {
        throw "Missing report-period safeguard: $fragment"
    }
}

Write-Output 'PASS: report-period matching, fallback, ambiguity, conflict, and missing-date guards are active.'
