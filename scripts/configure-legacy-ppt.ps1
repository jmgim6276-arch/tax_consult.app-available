param(
    [Parameter(Mandatory=$true)][string]$ProgramDirectory,
    [Parameter(Mandatory=$true)][string]$PythonPath,
    [Parameter(Mandatory=$true)][string]$TemplateDirectory,
    [ValidateSet('commercial','dark','red','green','white','color')][string]$FinancialTheme = 'commercial',
    [ValidateSet('commercial','dark','red','green','white','color')][string]$TaxTheme = 'commercial'
)

$ErrorActionPreference = 'Stop'
$programRoot = (Resolve-Path -LiteralPath $ProgramDirectory).Path
$pythonExe = (Resolve-Path -LiteralPath $PythonPath).Path
$templates = (Resolve-Path -LiteralPath $TemplateDirectory).Path
if (-not (Test-Path -LiteralPath (Join-Path $programRoot 'caishui-ui-shell.exe') -PathType Leaf)) {
    throw 'The selected directory does not contain the application.'
}
$requiredTemplates = @()
foreach ($selection in @(@{Prefix='cw';Theme=$FinancialTheme}, @{Prefix='sw';Theme=$TaxTheme})) {
    $sourceThemes = if ($selection.Theme -eq 'color') { @('commercial','dark','red','green','white') } else { @($selection.Theme) }
    foreach ($sourceTheme in $sourceThemes) { $requiredTemplates += "$($selection.Prefix)_$sourceTheme.pptx" }
}
foreach ($templateName in $requiredTemplates) {
    if (-not (Test-Path -LiteralPath (Join-Path $templates $templateName) -PathType Leaf)) {
        throw "Required original template is missing: $templateName"
    }
}
& $pythonExe -I -X utf8 -c "import pptx, matplotlib, numpy, PIL, lxml, squarify; print('Original PPT runtime dependencies loaded.')"
if ($LASTEXITCODE -ne 0) { throw 'The selected Python runtime cannot load the original PPT dependencies.' }
foreach ($pathValue in @($pythonExe, $templates)) {
    if ($pathValue.Contains('"') -or $pathValue.Contains("`r") -or $pathValue.Contains("`n")) {
        throw 'Configuration paths must not contain quotes or line breaks.'
    }
}
$pythonSetting = $pythonExe.Replace('\', '/')
$templateSetting = $templates.Replace('\', '/')
$configuration = @"
[runtime]
pythonPath="$pythonSetting"
templateDirectory="$templateSetting"
[themes]
financial=$FinancialTheme
tax=$TaxTheme
"@
[IO.File]::WriteAllText((Join-Path $programRoot 'legacy-ppt.ini'), $configuration, (New-Object Text.UTF8Encoding($false)))
Write-Output 'Original financial/tax PPT generation is enabled for this application directory.'
