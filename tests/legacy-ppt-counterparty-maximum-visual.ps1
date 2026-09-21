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
        foreach($file in Get-ChildItem -LiteralPath $reports -Filter "*-$theme-*.pptx") {
            $deck=$application.Presentations.Open($file.FullName,-1,0,0)
            try {
                if($deck.Slides.Count -ne 1){throw 'Expected an isolated money-card page'}
                $png=Join-Path $destination ($file.BaseName+'.png')
                $deck.Slides.Item(1).Export($png,'PNG',1280,720)
                if(!(Test-Path -LiteralPath $png)){throw 'Missing money-card page'};$count++
            } finally {$deck.Close()}
        }
        Write-Output "Rendered before/after counterparty overviews: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
if($count -ne 60){throw "Unexpected page count: $count"}
Write-Output 'Rendered 60 actual counterparty overview pages; inspect highlighted subjects and unchanged controls.'
