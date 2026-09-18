[CmdletBinding()]
param([switch]$NoBrowser)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$backend = Join-Path $repo 'backend'
$python = Join-Path $repo 'build\backend-venv\Scripts\python.exe'
$state = Join-Path $repo 'build\backend-local'
. (Join-Path $PSScriptRoot 'backend-local-process.ps1')
if (-not (Test-Path -LiteralPath $python)) {
    throw 'Backend environment missing. Follow backend/README.md to install locked dependencies first.'
}
$existing = Get-NetTCPConnection -LocalPort 8787 -State Listen -ErrorAction SilentlyContinue
if ($existing) {
    $receiptPath = Join-Path $state 'server-process.json'
    if (-not (Test-Path -LiteralPath $receiptPath)) { throw 'Port 8787 is occupied by an unowned process.' }
    $receipt = Get-Content -LiteralPath $receiptPath -Raw | ConvertFrom-Json
    $owned = @(Get-OwnedBackendProcesses -Repo $repo -Receipt $receipt)
    foreach ($listener in $existing) {
        if (@($owned.Id) -notcontains $listener.OwningProcess -or $listener.LocalAddress -notin @('127.0.0.1', '::1')) {
            throw 'Port 8787 is occupied by another process.'
        }
    }
    $health = Invoke-RestMethod 'http://127.0.0.1:8787/health/' -TimeoutSec 3
    if ($health.service -ne 'caishui-accounts') { throw 'Unexpected service on port 8787.' }
    if (-not $NoBrowser) { Start-Process 'http://127.0.0.1:8787/admin/' }
    Write-Output 'Backend already running at http://127.0.0.1:8787/admin/'
    exit 0
}
New-Item -ItemType Directory -Path $state -Force | Out-Null
# Protect development credentials and database with this Windows user's ACL.
$identity = [Security.Principal.WindowsIdentity]::GetCurrent().User
$acl = New-Object Security.AccessControl.DirectorySecurity
$acl.SetAccessRuleProtection($true, $false)
$rule = New-Object Security.AccessControl.FileSystemAccessRule($identity, 'FullControl', 'ContainerInherit,ObjectInherit', 'None', 'Allow')
$acl.SetAccessRule($rule)
[IO.Directory]::SetAccessControl($state, $acl)
$env:BACKEND_LOCAL = '1'
$env:BACKEND_STATE_DIR = $state
# Do not accidentally use production/test database variables in the local UI.
Get-ChildItem Env: | Where-Object { $_.Name -like 'BACKEND_DB_*' } | ForEach-Object { Remove-Item -LiteralPath ('Env:' + $_.Name) }
Push-Location -LiteralPath $backend
try {
    & $python manage.py migrate --noinput
    if ($LASTEXITCODE -ne 0) { throw 'Database migration failed.' }
    & $python manage.py setup_roles
    if ($LASTEXITCODE -ne 0) { throw 'Role setup failed.' }
    & $python manage.py bootstrap_local
    if ($LASTEXITCODE -ne 0) { throw 'Administrator setup failed.' }
    $process = Start-Process -FilePath $python -ArgumentList 'run_local.py' -WorkingDirectory $backend -WindowStyle Hidden -PassThru -RedirectStandardOutput (Join-Path $state 'server.stdout.log') -RedirectStandardError (Join-Path $state 'server.stderr.log')
    @{ process_id = $process.Id; started_at = $process.StartTime.ToUniversalTime().ToString('o'); executable = $python; script = 'run_local.py' } | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $state 'server-process.json') -Encoding UTF8
    $ready = $false
    for ($attempt = 0; $attempt -lt 30; $attempt++) {
        Start-Sleep -Milliseconds 300
        if ($process.HasExited) { throw 'Backend exited during startup; inspect local server.stderr.log.' }
        try {
            $health = Invoke-RestMethod 'http://127.0.0.1:8787/health/' -TimeoutSec 2
            if ($health.service -eq 'caishui-accounts') { $ready = $true; break }
        } catch { }
    }
    if (-not $ready) { throw 'Backend did not become ready.' }
    if (-not $NoBrowser) { Start-Process 'http://127.0.0.1:8787/admin/' }
    Write-Output 'Backend ready at http://127.0.0.1:8787/admin/'
    Write-Output ('Credentials: ' + (Join-Path $state 'local-admin.private.json'))
} finally {
    Pop-Location
}
