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
    $cases = @('0-commercial','0-dark','0-red','0-green','0-white','6-commercial','2-commercial')
    foreach ($case in $cases) {
        foreach ($suffix in @('original','native','combined-native')) {
            if ($case -eq '6-commercial' -and $suffix -eq 'combined-native') { continue }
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
        Write-Output "Rendered narrative case $case"
    }
} finally {
    $holder.Close()
    try { $powerPoint.Quit() } catch {}
}
Write-Output "Rendered $rendered actual PowerPoint pages; image comparison and review are separate."
