param([Parameter(Mandatory=$true)][string]$SmokeExe,[Parameter(Mandatory=$true)][string]$PythonPath,[Parameter(Mandatory=$true)][string]$TemplateDirectory,[Parameter(Mandatory=$true)][string]$Output)
$ErrorActionPreference='Stop'
$exe=(Resolve-Path -LiteralPath $SmokeExe).Path
$python=(Resolve-Path -LiteralPath $PythonPath).Path.Replace('\','/')
$templates=(Resolve-Path -LiteralPath $TemplateDirectory).Path.Replace('\','/')
if(-not(Test-Path (Join-Path (Split-Path $exe) 'resources/ppt/sw_commercial.pptx'))){throw 'Native candidate resources must exist to exercise precedence.'}
New-Item -ItemType Directory -Force $Output | Out-Null
$root=(Resolve-Path -LiteralPath $Output).Path
$config=Join-Path $root 'runtime.ini'
$previous=$env:SYY_LEGACY_PPT_CONFIG
try {
 $env:SYY_LEGACY_PPT_CONFIG=$config
 [IO.File]::WriteAllText($config,"[runtime]`npythonPath=$python.missing`ntemplateDirectory=$templates`n",(New-Object Text.UTF8Encoding($false)))
 & $exe (Join-Path $root 'invalid') commercial commercial tax pptx
 if($LASTEXITCODE -ne 2){throw 'Explicit invalid runtime was bypassed by native candidate.'}
 if(Get-ChildItem (Join-Path $root 'invalid') -Recurse -Filter '*.pptx'){throw 'Invalid configuration left a partial report.'}
 [IO.File]::WriteAllText($config,"[runtime]`npythonPath=$python`ntemplateDirectory=$templates`n[themes]`nfinancial=commercial`ntax=commercial`n",(New-Object Text.UTF8Encoding($false)))
 foreach($theme in @('commercial','dark','red','green','white')) {
  & $exe (Join-Path $root $theme) $theme $theme
  if($LASTEXITCODE -ne 0){throw "Complete package failed: $theme"}
 }
 & $exe (Join-Path $root 'selected-tax') commercial commercial tax pptx
 if($LASTEXITCODE -ne 0){throw 'Selected tax original route failed.'}
 if(Get-ChildItem (Join-Path $root 'selected-tax') -Recurse -Filter 'sw_commercial.pptx'){throw 'Native candidate used instead of original runtime.'}
 Write-Output 'PASS configured original precedence, explicit failure cleanup, five complete HTML/PPTX packages, selected tax.'
} finally {
 if($null -eq $previous){Remove-Item Env:SYY_LEGACY_PPT_CONFIG -ErrorAction SilentlyContinue}else{$env:SYY_LEGACY_PPT_CONFIG=$previous}
}
