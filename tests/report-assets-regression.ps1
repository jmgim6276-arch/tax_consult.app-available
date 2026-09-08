$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$assetRoot = Join-Path $repoRoot 'app\report-assets'
$manifest = Get-Content -LiteralPath (Join-Path $assetRoot 'provenance.json') -Raw | ConvertFrom-Json
$known = @{}
foreach ($entry in $manifest) {
    if ($known.ContainsKey($entry.file)) { throw "Duplicate asset provenance: $($entry.file)" }
    $assetPath = [IO.Path]::GetFullPath((Join-Path $assetRoot $entry.file))
    if (-not $assetPath.StartsWith($assetRoot + '\', [StringComparison]::OrdinalIgnoreCase)) {
        throw 'Asset provenance escapes the asset directory.'
    }
    if (-not (Test-Path -LiteralPath $assetPath -PathType Leaf)) { throw "Missing asset: $($entry.file)" }
    if ((Get-Item -LiteralPath $assetPath).Length -ne $entry.bytes -or
            (Get-FileHash -LiteralPath $assetPath -Algorithm SHA256).Hash.ToLowerInvariant() -ne $entry.sha256) {
        throw "Asset differs from its upstream capture: $($entry.file)"
    }
    $known[$entry.file] = $true
}
[xml]$resources = Get-Content -LiteralPath (Join-Path $repoRoot 'app\historical-report-resources.qrc') -Raw
foreach ($resource in $resources.RCC.qresource.file) {
    $relative = [string]$resource.'#text'
    if (-not (Test-Path -LiteralPath (Join-Path $repoRoot ('app\' + $relative)) -PathType Leaf)) {
        throw "Missing Qt report resource: $relative"
    }
    if ($relative.StartsWith('report-assets/') -and
            -not $relative.StartsWith('report-assets/licenses/') -and
            $relative -ne 'report-assets/provenance.json' -and
            -not $known.ContainsKey($relative.Substring('report-assets/'.Length))) {
        throw "Runtime report asset has no pinned provenance: $relative"
    }
}
foreach ($required in @('chart.umd.js', 'chartjs-plugin-datalabels.min.js',
        'fontawesome4/css/font-awesome.min.css', 'licenses/chart.js.txt',
        'licenses/chartjs-plugin-datalabels.txt', 'licenses/fontawesome4-OFL.txt')) {
    if (-not $known.ContainsKey($required)) { throw "Missing tax resource provenance: $required" }
}
Write-Output "PASS: $($manifest.Count) pinned report assets/licenses match their hashes; all Qt resources exist."
