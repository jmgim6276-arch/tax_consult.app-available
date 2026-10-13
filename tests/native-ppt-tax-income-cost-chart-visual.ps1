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
$holder=$application.Presentations.Add(0);$count=0
try {
    foreach($theme in 6..10) {
        foreach($sample in @('1-0-0','13-1-1','19-0-0','42-1-0','43-0-0')) {
            $case="case-$sample-$theme"
            foreach($kind in @('native','reference','same-image')) {
                $path=Join-Path (Join-Path $reports $case) "$kind.pptx"
                $deck=$application.Presentations.Open($path,-1,0,0)
                try {
                    if(($deck.Slides.Count -lt 3 -or $deck.Slides.Count -gt 6)){throw "Unexpected chapter count: $case"}
                    foreach($page in 2..3) { $file=Join-Path $destination "$case-$page-$kind.png"
                    $deck.Slides.Item($page).Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++ }
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered native/original/same-image chapter overviews: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 150){throw "Incomplete output: $count"}
Write-Output 'Rendered 150 chapter overview pages; original PNG parity requires separate visual inspection.'
