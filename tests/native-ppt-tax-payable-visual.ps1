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
        foreach($case in @('case-0-0-0','case-2-4-0','case-10-20-0','case-5-0-0','case-10-14-0')) {
            $name="$case-$theme";$expected=if($case -eq 'case-5-0-0'){1}elseif($case -eq 'case-10-14-0'){3}else{4}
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
        Write-Output "Rendered tax-payable text pages: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 120){throw "Incomplete output: $count"}
Write-Output 'Rendered 120 tax-payable text/reference pages. Chart rendering is outside this check.'
