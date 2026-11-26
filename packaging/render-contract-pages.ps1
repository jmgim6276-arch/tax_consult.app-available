param([Parameter(Mandatory=$true)][string]$Directory)
$ErrorActionPreference = 'Stop'
$word = $excel = $slides = $null
$oldUpdateLinks = $null
$oldSlideSecurity = $oldSlideAlerts = $null
try {
    foreach ($file in Get-ChildItem -LiteralPath $Directory -File) {
        $pdf = [IO.Path]::ChangeExtension($file.FullName, '.pdf')
        switch -Regex ($file.Extension) {
            '^\.docx?$' {
                if (!$word) {
                    $word = New-Object -ComObject Word.Application
                    $word.Visible = $false
                    $word.DisplayAlerts = 0
                    $word.AutomationSecurity = 3
                    $oldUpdateLinks = $word.Options.UpdateLinksAtOpen
                    $word.Options.UpdateLinksAtOpen = $false
                }
                $doc = $word.Documents.Open($file.FullName, $false, $true, $false)
                try { $doc.ExportAsFixedFormat($pdf, 17, $false, 0, 3, 1, 1) }
                finally { $doc.Close(0) }
            }
            '^\.xlsx?$' {
                if (!$excel) {
                    $excel = New-Object -ComObject Excel.Application
                    $excel.DisplayAlerts = $false
                    $excel.EnableEvents = $false
                    $excel.AutomationSecurity = 3
                }
                $book = $excel.Workbooks.Open($file.FullName, 0, $true)
                try { $book.ExportAsFixedFormat(0, $pdf, 0, $true, $false, 1, 1) }
                finally { $book.Close($false) }
            }
            '^\.pptx?$' {
                if (!$slides) {
                    $slides = New-Object -ComObject PowerPoint.Application
                    $oldSlideSecurity = $slides.AutomationSecurity
                    $oldSlideAlerts = $slides.DisplayAlerts
                    $slides.AutomationSecurity = 3
                    $slides.DisplayAlerts = 1
                }
                $deck = $slides.Presentations.Open($file.FullName, -1, 0, 0)
                try { $deck.Slides.Item(1).Export([IO.Path]::ChangeExtension($file.FullName, '.png'), 'PNG') }
                finally { $deck.Close() }
            }
        }
    }
} finally {
    if ($null -ne $word) {
        if ($null -ne $oldUpdateLinks) { $word.Options.UpdateLinksAtOpen = $oldUpdateLinks }
        $word.Quit()
    }
    if ($null -ne $excel) { $excel.Quit() }
    if ($null -ne $slides) {
        $slides.AutomationSecurity = $oldSlideSecurity
        $slides.DisplayAlerts = $oldSlideAlerts
        if (!$slides.Presentations.Count) { $slides.Quit() }
    }
}
