param([Parameter(Mandatory=$true)][string]$BeforeDirectory,
      [Parameter(Mandatory=$true)][string]$AfterDirectory,
      [Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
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
    foreach($stage in @(@{name='before';path=$BeforeDirectory},@{name='after';path=$AfterDirectory})) {
        $reports=(Resolve-Path -LiteralPath $stage.path).Path
        foreach($theme in 6..10) {
            foreach($sample in @('5-3-0','5-3-1','15-3-0','15-3-1')) {
                $case="case-$sample-$theme"
                foreach($kind in @('native','original','same-image')) {
                    $path=Join-Path (Join-Path $reports $case) "$kind.pptx"
                    $deck=$application.Presentations.Open($path,-1,0,0)
                    try {
                        if($deck.Slides.Count -lt 3){throw "Missing asset chapter: $case"}
                        $file=Join-Path $destination "$($stage.name)-$case-$kind.png"
                        $deck.Slides.Item(2).Export($file,'PNG',1280,720)
                        if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++
                    } finally {$deck.Close()}
                }
            }
            Write-Output "Rendered $($stage.name) zero-label overview theme $theme"
        }
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 120){throw "Incomplete output: $count"}
Write-Output 'Rendered 120 before/after asset overviews; cross-category readability remains a separate gate.'
