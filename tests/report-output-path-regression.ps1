$ErrorActionPreference = 'Stop'

$sourcePath = Join-Path $PSScriptRoot '..\cjxxtj.cpp'
$source = Get-Content -Raw -LiteralPath $sourcePath

if ($source -match 'strHtmlPath\.replace\s*\(') {
    throw 'Invoice report generation still mutates the caller-owned output path.'
}

$requiredFragments = @(
    'strTemp = strHtmlPath;',
    'strTemp.replace("/", "\\\\");',
    'strHtmlPath += strTemp;'
)

foreach ($fragment in $requiredFragments) {
    if (-not $source.Contains($fragment)) {
        throw "Missing report output-path safeguard: $fragment"
    }
}

Write-Output 'PASS: invoice report path escaping uses a copy and preserves the caller-owned path.'
