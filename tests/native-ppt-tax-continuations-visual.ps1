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
        foreach($case in @('case-5-2-9','case-65-1-5','case-92-2-17','case-multi')) {
            $definition=Get-Content (Join-Path $reports "$case.json") -Raw -Encoding UTF8 | ConvertFrom-Json
            $pages=$definition.chunks.Count;$name="$case-$theme"
            $deck=$application.Presentations.Open((Join-Path $reports "$name.pptx"),-1,0,0)
            try {
                if($deck.Slides.Count -ne $pages+2){throw "Unexpected count: $name"}
                for($page=1;$page -le $pages;$page++) {
                    $candidate=Join-Path $destination "$name-native-$page.png"
                    $deck.Slides.Item($page+1).Export($candidate,'PNG',1280,720)
                    $reference=$application.Presentations.Open((Join-Path $reports "$name-reference-$page.pptx"),-1,0,0)
                    try {
                        if($reference.Slides.Count -ne 1){throw 'Unexpected reference slide count'}
                        $original=Join-Path $destination "$name-reference-$page.png"
                        $reference.Slides.Item(1).Export($original,'PNG',1280,720)
                    } finally {$reference.Close()}
                    if(!(Test-Path $candidate) -or !(Test-Path $original)){throw "Missing output: $name/$page"}
                    $count+=2
                }
            } finally {$deck.Close()}
        }
        Write-Output "Rendered continuation pages: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 150){throw "Incomplete output: $count"}
Write-Output 'Rendered 150 COM continuation/reference pages; provider registration is recorded.'
