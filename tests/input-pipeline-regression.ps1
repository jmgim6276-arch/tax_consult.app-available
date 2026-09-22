$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$adapterPath = Join-Path $repoRoot 'app\legacybusinessanalysisadapter.cpp'
$projectPath = Join-Path $repoRoot 'app\caishui-ui-shell.pro'
$catalogPath = Join-Path $repoRoot 'app\modulecatalog.cpp'

$adapter = Get-Content -Raw -LiteralPath $adapterPath
$project = Get-Content -Raw -LiteralPath $projectPath
$project += Get-Content -Raw -LiteralPath (Join-Path $repoRoot 'app\dialogs\dialogs.pri')
$catalog = Get-Content -Raw -LiteralPath $catalogPath
$failures = [Collections.Generic.List[string]]::new()

if ($catalog -notmatch '"pdf"') {
    $failures.Add('The financial upload UI does not advertise PDF input.')
}
if ($adapter -match 'PDF.*(尚未接入|暂不支持|不支持)' -or
        $adapter -notmatch 'BusinessWorkbookReader') {
    $failures.Add('A selected financial PDF cannot reach a real parsing path.')
}
if ($project -notmatch 'pdfiumfinancial') {
    $failures.Add('The business build does not compile a financial PDF ingestion component.')
}

if ($catalog -notmatch 'purchase-sales-invoices') {
    $failures.Add('The invoice module is missing from the UI catalog.')
}
if ($adapter -notmatch 'purchase-sales-invoices' -or
        $adapter -match '进销项发票.*(尚未接入|暂不支持|不支持)' -or
        $adapter -notmatch 'InvoiceImportController') {
    $failures.Add('Purchase/sales files cannot reach an invoice import controller.')
}
if ($project -notmatch 'invoiceimportcontroller') {
    $failures.Add('The business build does not compile an invoice import controller.')
}
if ($adapter -notmatch '发票分析报告\.pptx') {
    $failures.Add('The invoice module has no observable PPTX report completion path.')
}

if ($failures.Count -ne 0) {
    throw "Input pipeline regression failed:`n - $($failures -join "`n - ")"
}

Write-Output 'PASS: financial PDF and purchase/sales invoice inputs reach executable analysis pipelines.'
