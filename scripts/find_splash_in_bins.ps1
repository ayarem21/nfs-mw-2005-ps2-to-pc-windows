$gameDir = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS"
$files = Get-ChildItem -Path $gameDir -Filter "*.BIN"
$files += Get-ChildItem -Path $gameDir -Filter "*.BUN"

foreach ($file in $files) {
    Write-Host ("Scanning {0} ({1} bytes)..." -f $file.Name, $file.Length)
    $stream = [System.IO.File]::OpenRead($file.FullName)
    $bufSize = 1048576 # 1MB
    $buffer = New-Object byte[] $bufSize
    $foundCount = 0
    [int64]$totalRead = 0
    
    while ($true) {
        $read = $stream.Read($buffer, 0, $buffer.Length)
        if ($read -le 0) { break }
        
        # Search ASCII for "Splash" or "splash"
        $str = [System.Text.Encoding]::ASCII.GetString($buffer, 0, $read)
        $idx = 0
        while ($idx -ge 0 -and $idx -lt $str.Length) {
            $idx = $str.IndexOf("Splash", $idx, [System.StringComparison]::OrdinalIgnoreCase)
            if ($idx -ge 0) {
                $start = [Math]::Max(0, $idx - 30)
                $len = [Math]::Min($str.Length - $start, 80)
                $snippet = $str.Substring($start, $len).Replace("`0", ".")
                $filePos = $totalRead + $idx
                Write-Host ("  [{0}] At offset 0x{1:X8} ({1}): {2}" -f $file.Name, $filePos, $snippet)
                $foundCount++
                if ($foundCount -ge 10) {
                    Write-Host "  ... max results reached for this file"
                    break
                }
                $idx += 6
            }
        }
        $totalRead += $read
        if ($foundCount -ge 10) { break }
    }
    $stream.Close()
}
