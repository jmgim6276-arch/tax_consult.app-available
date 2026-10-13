param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$application=New-Object -ComObject PowerPoint.Application
$servers=@()
foreach($view in @([Microsoft.Win32.RegistryView]::Registry32,[Microsoft.Win32.RegistryView]::Registry64)) {
    $registry=[Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::ClassesRoot,$view)
    try {
        $key=$registry.OpenSubKey('CLSID\{91493441-5A91-11CF-8700-00AA0060263B}\LocalServer32')
        if($key){try{$servers+=@{view=$view.ToString();command=$key.GetValue('')}}finally{$key.Dispose()}}
    } finally {$registry.Dispose()}
}
@{progId='PowerPoint.Application';registeredServers=$servers;capturedAt=(Get-Date).ToString('o')} |
    ConvertTo-Json -Depth 5 | Set-Content (Join-Path $destination 'visual-renderer.json') -Encoding UTF8
$holder=$application.Presentations.Add(0)
$count=0
try {
    foreach($theme in @('commercial','dark','red','green','white')) {
        foreach($case in @('5-14','23-14','36-14','52-14','65-14','79-14','92-14','65-18','5-10')) {
            foreach($kind in @('original','native')) {
                $name="case-$case-$theme-$kind"
                $deck=$application.Presentations.Open((Join-Path $reports "$name.pptx"),-1,0,0)
                try {
                    if($deck.Slides.Count -ne 1){throw "Unexpected count: $name"}
                    $file=Join-Path $destination "$name.png"
                    $deck.Slides.Item(1).Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing image: $name"}
                    $count++
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered risk pages: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 90){throw "Incomplete render count: $count"}
Write-Output 'Rendered 90 COM risk pages; provider identity is in visual-renderer.json.'
