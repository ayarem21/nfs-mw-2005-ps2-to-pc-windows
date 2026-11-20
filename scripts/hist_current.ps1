Add-Type -AssemblyName System.Drawing
$path = [System.IO.Path]::GetFullPath("nfs-mw-pc/logs/frame_0_font.bmp")
$bmp = [System.Drawing.Bitmap]::FromFile($path)
$hist = @{}
for ($y = 0; $y -lt $bmp.Height; $y++) {
    for ($x = 0; $x -lt $bmp.Width; $x++) {
        $c = $bmp.GetPixel($x, $y)
        if ($c.R -gt 0 -or $c.G -gt 0 -or $c.B -gt 0) {
            $key = "$($c.R),$($c.G),$($c.B)"
            $hist[$key] = [int]$hist[$key] + 1
        }
    }
}
$bmp.Dispose()
Write-Host "Total non-black colors in frame_0_font.bmp: $($hist.Count)"
$hist.GetEnumerator() | Sort-Object Value -Descending | Select-Object -First 10 | ForEach-Object {
    Write-Host "$($_.Key): $($_.Value)"
}
