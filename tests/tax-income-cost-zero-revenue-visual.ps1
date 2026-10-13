param([Parameter(Mandatory=$true)][string]$BeforeDirectory,[Parameter(Mandatory=$true)][string]$AfterDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$before=(Resolve-Path -LiteralPath $BeforeDirectory).Path
$after=(Resolve-Path -LiteralPath $AfterDirectory).Path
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
    foreach($theme in @('commercial','dark','red','green','white')) {
        foreach($mode in 0..2) {foreach($cumulative in 0..1) {
            $case="case-$mode-$cumulative-0-4-0"
            foreach($kind in @('before','after')) {
                $source=if($kind -eq 'before'){$before}else{$after}
                $deck=$application.Presentations.Open((Join-Path (Join-Path $source $case) "$theme.pptx"),-1,0,0)
                try {
                    if($deck.Slides.Count -ne 1){throw "Unexpected page count: $case"}
                    $file=Join-Path $destination "$case-$theme-$kind.png";$deck.Slides.Item(1).Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++
                } finally {$deck.Close()}
            }
        }}
        Write-Output "Rendered table checks: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 60){throw "Incomplete output: $count"}
Write-Output 'Rendered 60 expense table pages; charts intentionally excluded from this table test.'
