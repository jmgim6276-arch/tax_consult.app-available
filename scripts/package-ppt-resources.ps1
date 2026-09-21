param([Parameter(Mandatory=$true)][string]$TemplateDirectory,
      [Parameter(Mandatory=$true)][string]$ApplicationDirectory)
$ErrorActionPreference = 'Stop'
# Ten allowlisted resource files only; never copy the legacy runtime directory.
$names = foreach ($kind in @('cw','sw')) {
    foreach ($theme in @('commercial','dark','red','green','white')) { "${kind}_${theme}.pptx" }
}
foreach ($name in $names) {
    if (-not (Test-Path -LiteralPath (Join-Path $TemplateDirectory $name) -PathType Leaf)) {
        throw "Missing original template: $name"
    }
}
$destination = Join-Path $ApplicationDirectory 'resources/ppt'
New-Item -ItemType Directory -Path $destination -Force | Out-Null
foreach ($name in $names) {
    $source = Join-Path $TemplateDirectory $name
    $target = Join-Path $destination $name
    Copy-Item -LiteralPath $source -Destination $target -Force
    if ((Get-FileHash -LiteralPath $source).Hash -ne (Get-FileHash -LiteralPath $target).Hash) {
        throw "Template copy verification failed: $name"
    }
}
Write-Output 'PASS: ten original PPT resources copied and SHA256 verified'
