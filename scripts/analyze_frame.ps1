Add-Type -AssemblyName System.Drawing

function Analyze-Bitmap([string]$path) {
    if (-not (Test-Path $path)) {
        Write-Output "File not found: $path"
        return
    }
    $file = Resolve-Path $path
    $bmp = [System.Drawing.Bitmap]::FromFile($file)
    Write-Output "=== Analyzing $path ($($bmp.Width)x$($bmp.Height)) ==="
    
    $nonBlack = 0
    $colors = @{}
    for ($y = 0; $y -lt $bmp.Height; $y += 2) {
        for ($x = 0; $x -lt $bmp.Width; $x += 2) {
            $c = $bmp.GetPixel($x, $y)
            if ($c.R -gt 15 -or $c.G -gt 15 -or $c.B -gt 15) {
                $nonBlack++
                $bucket = "{0:D3},{1:D3},{2:D3}" -f ([int]($c.R/16)*16), ([int]($c.G/16)*16), ([int]($c.B/16)*16)
                if (-not $colors.ContainsKey($bucket)) { $colors[$bucket] = 0 }
                $colors[$bucket]++
            }
        }
    }
    Write-Output "Sampled NonBlack (step 2): $nonBlack / $(($bmp.Width/2)*($bmp.Height/2))"
    Write-Output "Top Colors (RGB bucketed):"
    $colors.GetEnumerator() | Sort-Object Value -Descending | Select-Object -First 10 | ForEach-Object {
        Write-Output "  RGB($($_.Key)): $($_.Value) pixels"
    }
    $bmp.Dispose()
}

Analyze-Bitmap "nfs-mw-pc\logs\frame_latest.bmp"
Analyze-Bitmap "nfs-mw-pc\logs\frame_27.bmp"
Analyze-Bitmap "nfs-mw-pc\logs\frame_1.bmp"
