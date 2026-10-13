param(
    [Parameter(Mandatory=$true)][string]$ReportDirectory,
    [Parameter(Mandatory=$true)][string]$OutputDirectory
)
$ErrorActionPreference = 'Stop'
$reports = (Resolve-Path -LiteralPath $ReportDirectory).Path
$destination = [IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$powerPoint = New-Object -ComObject PowerPoint.Application
# Keep a hidden document alive: closing the final document can end the local COM server.
$holder = $powerPoint.Presentations.Add(0)
$rendered = 0
try {
    $cases = @('0-6','0-7','0-8','0-9','0-10','2-6')
    foreach ($case in $cases) {
        foreach ($suffix in @('placement-original','placement-native','candidate-native')) {
            $name = "$case-$suffix"
            $path = Join-Path $reports "$name.pptx"
            $deck = $powerPoint.Presentations.Open($path, -1, 0, 0)
            try {
                if ($deck.Slides.Count -ne 3) { throw "Unexpected slide count: $name" }
                for ($slide = 1; $slide -le 3; $slide++) {
                    $image = Join-Path $destination "$name-$slide.png"
                    $deck.Slides.Item($slide).Export($image, 'PNG', 1280, 720)
                    if (!(Test-Path -LiteralPath $image)) { throw "Missing render: $image" }
                    $rendered++
                }
            } finally { $deck.Close() }
        }
        Write-Output "Rendered chart slide case $case"
    }
} finally {
    $holder.Close()
    try { $powerPoint.Quit() } catch {}
}
Write-Output "Rendered $rendered actual PowerPoint pages; image comparison and review are separate."
