param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$application=New-Object -ComObject PowerPoint.Application
$servers=@()
foreach($view in @([Microsoft.Win32.RegistryView]::Registry32,[Microsoft.Win32.RegistryView]::Registry64)) {
    $registry=[Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::ClassesRoot,$view)
    try {$key=$registry.OpenSubKey('CLSID\{91493441-5A91-11CF-8700-00AA0060263B}\LocalServer32')
        if($key){try{$servers+=@{view=$view.ToString();command=$key.GetValue('')}}finally{$key.Dispose()}}
    } finally {$registry.Dispose()}
}
@{progId='PowerPoint.Application';registeredServers=$servers;capturedAt=(Get-Date).ToString('o')} |
    ConvertTo-Json -Depth 5 | Set-Content (Join-Path $destination 'visual-renderer.json') -Encoding UTF8
$holder=$application.Presentations.Add(0);$count=0
try {
    foreach($theme in 6..10) {
        foreach($sample in @('3-0-1','3-2-1','6-0-0','6-0-1','6-1-0','6-1-1')) {
            $case="case-$sample-$theme"
            $kinds=if($sample -eq '3-0-1'){@('native','before','after')}else{@('native')}
            foreach($kind in $kinds) {
                $deck=$application.Presentations.Open((Join-Path (Join-Path $reports $case) "$kind.pptx"),-1,0,0)
                try {$file=Join-Path $destination "$case-$kind.png";$deck.Slides.Item(2).Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered zero-label checks: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 40){throw "Incomplete output: $count"}
Write-Output 'Rendered 40 chart page checks. Before/after graph comparisons use the same surrounding page.'
