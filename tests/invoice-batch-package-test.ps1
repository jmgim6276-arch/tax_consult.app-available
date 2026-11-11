param([string]$SourceVersion = '', [Parameter(Mandatory=$true)][string]$Destination)
$ErrorActionPreference = 'Stop'
$TestRepoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$parent = 'C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261102_report_word_portrait_01'
$oldCandidate = 'C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261103_invoice_batch_p0_01/program'
if ($SourceVersion) { $code = (& git -C $TestRepoRoot show ($SourceVersion + ':scripts/package-invoice-batch.ps1')) -join "`n" }
else { $code = Get-Content -LiteralPath (Join-Path $TestRepoRoot 'scripts/package-invoice-batch.ps1') -Raw -Encoding UTF8 }
# Evaluate unchanged production logic in this test's repo context. Only Copy-Item
# is intercepted, to deterministically alter the copied worker before validation.
$code = $code.Replace('$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot ''..''))', '$repo = $TestRepoRoot')
function Copy-Item {
    param([string]$LiteralPath, [string]$Destination)
    Microsoft.PowerShell.Management\Copy-Item -LiteralPath $LiteralPath -Destination $Destination
    if ($Destination.Replace('\','/').EndsWith('/program/invoice-processing-pdf-worker.exe')) {
        [IO.File]::AppendAllText($Destination, 'CONTROLLED_COPY_RACE')
    }
}
$rejected = $false
try {
    & ([scriptblock]::Create($code)) -SourcePackage $parent -Destination $Destination `
        -SourceCommit '1127848d6e702d334e2c06fb5f155d07f1b567b5' -Checkpoint 'checkpoint/20261103-invoice-batch-p0-source' `
        -Executable (Join-Path $oldCandidate 'caishui-ui-shell.exe') -Worker (Join-Path $oldCandidate 'invoice-processing-pdf-worker.exe') `
        -ExpectedExecutableSha256 'b39c1489b215a39bae90c4b7a7b39e350bbb61f3499510a9aae756e8a309bdb2' `
        -ExpectedWorkerSha256 '451fd7b45d05c89e8625fc0ab09d7ab3889bdbbd4aa91911e3a77582a158299e'
} catch {
    if ($_.Exception.Message -notlike 'Copied build identity mismatch*') { throw }
    $rejected = $true
}
if (-not $rejected -or (Test-Path -LiteralPath (Join-Path $Destination 'manifest.json'))) {
    throw 'FAIL: altered copied worker was accepted into a manifest.'
}
Write-Output 'PASS: copied-worker alteration rejected; failed candidate preserved without manifest.'
