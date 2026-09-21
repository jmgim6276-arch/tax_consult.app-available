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
    foreach($theme in @('commercial','dark','red','green','white')) {
        foreach($case in @('case-0-0-0-0','case-1-0-0-0','case-3-0-0-0','case-7-0-0-0','case-15-0-0-0','case-31-0-0-0','case-63-0-0-0','case-0-3-0-0','case-63-1-0-0','case-63-5-0-0')) {
            $name="$case-$theme";$metadata=Get-Content (Join-Path $reports "$case.json") -Raw -Encoding UTF8 | ConvertFrom-Json
            $kept=@(45..60 | Where-Object {$metadata.deleted -notcontains $_});$expected=1+$kept.Count+$metadata.continuations.Count
            foreach($kind in @('native','reference')) {
                $deck=$application.Presentations.Open((Join-Path $reports "$name-$kind.pptx"),-1,0,0)
                try {
                    if($deck.Slides.Count -ne $expected){throw "Unexpected chapter count: $name"}
                    $first=if($expected -eq 1){1}else{2}
                    for($page=$first;$page -le $expected;$page++) {
                        $file=Join-Path $destination "$name-$kind-$page.png"
                        $deck.Slides.Item($page).Export($file,'PNG',1280,720)
                        if(!(Test-Path $file)){throw "Missing export: $file"};$count++
                    }
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered owners-equity text pages: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 290){throw "Incomplete output: $count"}
Write-Output 'Rendered 290 owners-equity text/reference pages. Chart rendering is outside this check.'
