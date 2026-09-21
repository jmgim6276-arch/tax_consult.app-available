param(
    [Parameter(Mandatory=$true)][string]$ReportDirectory,
    [Parameter(Mandatory=$true)][string]$OutputDirectory
)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$powerPoint=New-Object -ComObject PowerPoint.Application
$servers=@()
foreach($view in @([Microsoft.Win32.RegistryView]::Registry32,[Microsoft.Win32.RegistryView]::Registry64)) {
    $registry=[Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::ClassesRoot,$view)
    try {
        $key=$registry.OpenSubKey('CLSID\{91493441-5A91-11CF-8700-00AA0060263B}\LocalServer32')
        if($key) {try {$servers+=@{view=$view.ToString();command=$key.GetValue('')}} finally {$key.Dispose()}}
    } finally {$registry.Dispose()}
}
# WPS may register this ProgID. A successful COM call alone does not identify
# Microsoft PowerPoint or prove that application's compatibility.
@{progId='PowerPoint.Application';registeredServers=$servers;capturedAt=(Get-Date).ToString('o')} |
    ConvertTo-Json -Depth 5 | Set-Content (Join-Path $destination 'visual-renderer.json') -Encoding UTF8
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
Write-Output "Rendered $rendered COM presentation pages; see visual-renderer.json for provider registration. Pixel comparison and review remain separate."
