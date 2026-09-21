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
        foreach($sample in @('1-1-1','2-2-1','5-3-1','6-0-0','15-1-1','10-0-0','10-0-1','15-3-0','15-3-1')) {
            $case="case-$sample-$theme"
            $model=Get-Content (Join-Path (Join-Path $reports $case) 'native.json') -Raw -Encoding UTF8 | ConvertFrom-Json
            foreach($kind in @('native','original','same-image')) {
                $path=Join-Path (Join-Path $reports $case) "$kind.pptx"
                $deck=$application.Presentations.Open($path,-1,0,0)
                try {
                    if(($deck.Slides.Count -lt 3 -or $deck.Slides.Count -gt 13)){throw "Unexpected chapter count: $case"}
                    $overviewCount=[int][Math]::Ceiling([int]($sample.Split('-')[0])/5.0)
                    if($model.wideOverview){$overviewCount*=2}
                    for($page=2;$page -le 1+$overviewCount;$page++) {
                    $file=Join-Path $destination "$case-$kind-$page.png"
                    $deck.Slides.Item($page).Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++
                    }
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered native/original/same-image chapter overviews: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 315){throw "Incomplete output: $count"}
Write-Output 'Rendered 315 grouped overview pages; original PNG parity requires separate visual inspection.'
