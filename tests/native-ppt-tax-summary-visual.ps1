param(
    [Parameter(Mandatory=$true)][string]$ReportDirectory,
    [Parameter(Mandatory=$true)][string]$OutputDirectory
)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$powerPoint=New-Object -ComObject PowerPoint.Application
$holder=$powerPoint.Presentations.Add(0)
$rendered=0
try {
    foreach($theme in @('commercial','dark','red','green','white')) {
        foreach($case in @('0-6','4-7','5-7')) {
            foreach($kind in @('original','native')) {
                $name="$case-$theme-$kind"
                $deck=$powerPoint.Presentations.Open((Join-Path $reports "$name.pptx"),-1,0,0)
                try {
                    if($deck.Slides.Count -ne 2){throw "Unexpected slide count: $name"}
                    for($slide=1;$slide -le 2;$slide++) {
                        $image=Join-Path $destination "$name-$slide.png"
                        $deck.Slides.Item($slide).Export($image,'PNG',1280,720)
                        if(!(Test-Path -LiteralPath $image)){throw "Missing render: $image"}
                        $rendered++
                    }
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered tax summary theme $theme"
    }
} finally {
    $holder.Close()
    try {$powerPoint.Quit()} catch {}
}
Write-Output "Rendered $rendered PowerPoint pages; pixel comparison and review remain separate."
