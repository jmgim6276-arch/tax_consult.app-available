[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$state = Join-Path $repo 'build\backend-local'
. (Join-Path $PSScriptRoot 'backend-local-process.ps1')
$receiptPath = Join-Path $state 'server-process.json'
if (-not (Test-Path -LiteralPath $receiptPath)) { Write-Output 'No local server receipt.'; exit 0 }
$receipt = Get-Content -LiteralPath $receiptPath -Raw | ConvertFrom-Json
$owned = @(Get-OwnedBackendProcesses -Repo $repo -Receipt $receipt)
if (-not $owned.Count) {
    if (Get-NetTCPConnection -LocalPort 8787 -State Listen -ErrorAction SilentlyContinue) {
        throw 'Listener exists without its saved parent; refusing to stop it.'
    }
    Write-Output 'Local backend is already stopped.'; exit 0
}
# Stop the validated listener child first; the venv parent usually exits with it.
for ($index = $owned.Count - 1; $index -ge 0; $index--) {
    $process = $owned[$index]
    if (-not $process.HasExited) { Stop-Process -InputObject $process -ErrorAction Stop }
}
for ($attempt = 0; $attempt -lt 20; $attempt++) {
    if (-not (Get-NetTCPConnection -LocalPort 8787 -State Listen -ErrorAction SilentlyContinue)) { break }
    Start-Sleep -Milliseconds 100
}
if (Get-NetTCPConnection -LocalPort 8787 -State Listen -ErrorAction SilentlyContinue) {
    throw 'Listener remains; no unrelated process was stopped.'
}
Write-Output 'Local backend stopped. Database and credentials retained.'
