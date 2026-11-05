param(
    [Parameter(Mandatory=$true)][string]$ApiOrigin,
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [Parameter(Mandatory=$true)][string]$MingwRoot,
    [ValidatePattern('^\d+\.\d+\.\d+\.\d+$')][string]$ApplicationVersion = '',
    [switch]$LocalRehearsal
)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $ApplicationVersion) {
    $versionLine = Select-String -LiteralPath (Join-Path $repo 'app\product-version.pri') -Pattern '^CAISHUI_RELEASE_VERSION\s*=\s*(\d+\.\d+\.\d+\.\d+)\s*$'
    if (-not $versionLine) { throw 'Missing product release version.' }
    $ApplicationVersion = $versionLine.Matches[0].Groups[1].Value
}
$uri = [Uri]$ApiOrigin
if (-not $uri.IsAbsoluteUri -or $uri.UserInfo -or $uri.Query -or $uri.Fragment -or $uri.AbsolutePath -ne '/' -or
    $ApiOrigin -notmatch '^https?://[A-Za-z0-9.-]+(:[0-9]{1,5})?/?$') { throw 'ApiOrigin must be a single HTTP(S) origin without credentials, path, query or fragment.' }
if ($uri.Scheme -ne 'https' -and -not ($LocalRehearsal -and $uri.Scheme -eq 'http' -and $uri.Host -eq '127.0.0.1')) {
    throw 'Production requires HTTPS. Only an explicit local rehearsal can use http://127.0.0.1.'
}
$qmake = Join-Path $QtRoot 'bin\qmake.exe'
$make = Join-Path $MingwRoot 'bin\mingw32-make.exe'
if (-not (Test-Path -LiteralPath $qmake) -or -not (Test-Path -LiteralPath $make)) { throw 'Qt/MinGW tools not found.' }
$variant = if ($LocalRehearsal) { 'account-client-local' } else { 'account-client-production' }
$buildDir = Join-Path $repo "build\$variant"
[void](New-Item -ItemType Directory -Path $buildDir -Force)
$argsForQmake = @((Join-Path $repo 'app\caishui-ui-shell.pro'), 'CONFIG+=release business_engine account_client',
    "CAISHUI_ACCOUNT_URL=$($ApiOrigin.TrimEnd('/'))", "CAISHUI_APP_VERSION=$ApplicationVersion")
if ($LocalRehearsal) { $argsForQmake += 'CONFIG+=account_local_rehearsal' }
$originalToolPath = $env:Path
try {
    $env:Path = "$(Join-Path $MingwRoot 'bin');$(Join-Path $QtRoot 'bin');$originalToolPath"
    Push-Location -LiteralPath $buildDir
    try {
        & $qmake @argsForQmake
        if ($LASTEXITCODE -ne 0) { throw 'qmake failed.' }
        & $make -j2
        if ($LASTEXITCODE -ne 0) { throw 'Account client compilation failed.' }
    } finally { Pop-Location }
} finally { $env:Path = $originalToolPath }
Write-Output "PASS: $buildDir\release\caishui-ui-shell.exe"
