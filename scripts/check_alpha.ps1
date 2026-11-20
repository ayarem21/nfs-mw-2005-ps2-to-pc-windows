Add-Type -AssemblyName System.Drawing
$path = [System.IO.Path]::GetFullPath("nfs-mw-pc/logs/frame_0_font.bmp")
$bmp = [System.Drawing.Bitmap]::FromFile($path)
$c = $bmp.GetPixel(200, 248) # Somewhere in the text
Write-Host "Pixel at (200, 248): R=$($c.R) G=$($c.G) B=$($c.B) A=$($c.A)"
for ($x = 175; $x -le 250; $x++) {
    $c = $bmp.GetPixel($x, 248)
    if ($c.R -gt 200) {
        Write-Host "Found text pixel at ($x, 248): R=$($c.R) G=$($c.G) B=$($c.B) A=$($c.A)"
        break
    }
}
$bmp.Dispose()
