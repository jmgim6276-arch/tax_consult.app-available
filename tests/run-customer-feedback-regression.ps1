param(
    [ValidateSet('config','html','ppt')][string]$Mode = 'config',
    [string]$BusinessBuild = '',
    [string]$OutputDirectory = '',
    [string]$PythonRuntime = '',
    [ValidateSet('all','normal','summary-only','zero','alias','negative','absent')][string]$Scenario = 'all',
    [ValidateSet('commercial','dark','red','green','white','color')][string]$Theme = 'commercial',
    [string]$TemplateDirectory = ''
)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $BusinessBuild) { $BusinessBuild = Join-Path $repo 'build\business-engine' }
$testBuild = Join-Path $repo 'build\customer-feedback-regression'
[void](New-Item -ItemType Directory -Path $testBuild -Force)
if (-not $OutputDirectory) { $OutputDirectory = Join-Path $testBuild ($Mode + '-' + [Guid]::NewGuid().ToString('N')) }
$payload = Join-Path $repo 'build\customer-preview-final-20260914\payload'
if (-not $PythonRuntime) { $PythonRuntime = Join-Path $payload 'runtime\python\python.exe' }
if (-not $TemplateDirectory) { $TemplateDirectory = Join-Path $payload 'templates\ppt' }
$qt = 'C:\Users\10255\Qt\5.9\mingw53_32'
$compiler = 'C:\Users\10255\Qt\Tools\mingw530_32\bin\g++.exe'
$env:PATH = (Split-Path $compiler -Parent) + ';' + $qt + '\bin;' + $env:PATH
$make = [IO.File]::ReadAllText((Join-Path $BusinessBuild 'Makefile.Release'))
$includes = [regex]::Match($make,'(?m)^INCPATH\s*=\s*(.*)$').Groups[1].Value.Trim() -split '\s+'
$libs = [regex]::Match($make,'(?m)^LIBS\s*=\s*(.*)$').Groups[1].Value.Trim() -split '\s+'
$object = (Join-Path $testBuild 'test.o') -replace '\\','/'
$objects = [IO.File]::ReadAllText((Join-Path $BusinessBuild 'object_script.caishui-ui-shell.Release')).Replace('./release\main.o', $object)
[IO.File]::WriteAllText((Join-Path $testBuild 'objects.txt'),$objects)
Push-Location -LiteralPath $BusinessBuild
try {
    & $compiler -c -std=gnu++11 -finput-charset=UTF-8 -fexec-charset=UTF-8 -DCAISHUI_BUSINESS_ENGINE @includes (Join-Path $PSScriptRoot 'customer-feedback-regression.cpp') -o $object
    if ($LASTEXITCODE -ne 0) { throw 'Test compilation failed.' }
    $exe = Join-Path $testBuild 'customer-feedback-regression.exe'
    & $compiler -mthreads -o $exe (Join-Path $testBuild 'objects.txt') @libs
    if ($LASTEXITCODE -ne 0) { throw 'Test link failed.' }
    Set-Location -LiteralPath $testBuild
    & $exe $Mode (Join-Path $repo 'build\customer-preview-final-20260914\delivery\verification\synthetic-financial.xlsx') (Join-Path $payload 'excel-parser.exe') $OutputDirectory $PythonRuntime $TemplateDirectory $Scenario $Theme
    $testExit = $LASTEXITCODE
    Write-Output ('Artifacts: ' + $OutputDirectory)
} finally { Pop-Location }
exit $testExit
