[CmdletBinding()]
param([string]$Python = '', [switch]$PrepareOnly)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$state = Join-Path $repo 'build/pension-trial-72'
if (-not $Python) { $Python = Join-Path $repo 'build/backend-venv/Scripts/python.exe' }
if (-not (Test-Path -LiteralPath $Python -PathType Leaf)) { throw 'Install backend/requirements.lock in build/backend-venv, or pass -Python with that environment.' }
if (-not $PrepareOnly -and (Get-NetTCPConnection -LocalPort 18772 -State Listen -ErrorAction SilentlyContinue)) {
    throw 'Port 18772 is occupied. No existing process will be stopped.'
}
$marker = Join-Path $state 'pension-trial.marker'
if ((Test-Path -LiteralPath $state) -and -not (Test-Path -LiteralPath $marker)) { throw 'Unowned trial directory; existing contents are preserved.' }
New-Item -ItemType Directory -Path $state -Force | Out-Null
$identity = [Security.Principal.WindowsIdentity]::GetCurrent().User
$acl = New-Object Security.AccessControl.DirectorySecurity
$acl.SetAccessRuleProtection($true, $false)
$acl.SetAccessRule((New-Object Security.AccessControl.FileSystemAccessRule($identity, 'FullControl', 'ContainerInherit,ObjectInherit', 'None', 'Allow')))
[IO.Directory]::SetAccessControl($state, $acl)
if (-not (Test-Path -LiteralPath $marker)) { [IO.File]::WriteAllText($marker, 'Issue72 isolated local trial') }
$env:BACKEND_LOCAL = '1'
$env:BACKEND_STATE_DIR = $state
$env:DJANGO_SETTINGS_MODULE = 'config.settings'
Get-ChildItem Env: | Where-Object { $_.Name -like 'BACKEND_DB_*' } | ForEach-Object { Remove-Item -LiteralPath ('Env:' + $_.Name) }
Push-Location -LiteralPath (Join-Path $repo 'backend')
try {
    & $Python manage.py migrate --noinput
    if ($LASTEXITCODE -ne 0) { throw 'Trial migration failed.' }
    & $Python manage.py bootstrap_pension_trial
    if ($LASTEXITCODE -ne 0) { throw 'Trial setup failed.' }
    Write-Output 'Local pension trial: http://127.0.0.1:18772/admin/'
    Write-Output ('Credentials (private): ' + (Join-Path $state 'pension-admin.private.json'))
    if (-not $PrepareOnly) {
        Write-Output 'Keep this window open. Ctrl+C stops this trial and preserves its database.'
        & $Python -m pensiondata.run_trial
        if ($LASTEXITCODE -ne 0) { throw 'Trial server stopped with an error.' }
    }
} finally { Pop-Location }
