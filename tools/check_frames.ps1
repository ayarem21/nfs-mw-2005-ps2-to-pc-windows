Add-Type -AssemblyName System.Drawing
$dir = [System.IO.Path]::GetFullPath("nfs-mw-pc/logs")
$files = Get-ChildItem -Path $dir -Filter "frame_*.bmp" | Sort-Object Name
Write-Host "Found $($files.Count) frames in $dir"

$hasNonZero = 0
foreach ($f in $files) {
    try {
        $bmp = [System.Drawing.Bitmap]::FromFile($f.FullName)
        $nonZero = 0
        $total = 0
        $maxB = 0
        for ($x = 0; $x -lt $bmp.Width; $x += 4) {
            for ($y = 0; $y -lt $bmp.Height; $y += 4) {
                $c = $bmp.GetPixel($x, $y)
                $total++
                $b = [Math]::Max($c.R, [Math]::Max($c.G, $c.B))
                if ($b -gt $maxB) { $maxB = $b }
                if ($b -gt 15) { $nonZero++ }
            }
        }
        $bmp.Dispose()
        if ($nonZero -gt 0) {
            Write-Host "$($f.Name) : total=$total nonZero=$nonZero maxBrightness=$maxB" -ForegroundColor Green
            $hasNonZero++
        }
    } catch {
        Write-Host "Error reading $($f.Name): $_"
    }
}
Write-Host "Total non-zero frames: $hasNonZero"
