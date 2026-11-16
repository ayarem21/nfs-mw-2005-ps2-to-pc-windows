$bun = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS\IRX281B.BUN"
$bytes = [System.IO.File]::ReadAllBytes($bun)
Write-Host "Total length: $($bytes.Length)"
$offset = 0
$idx = 0
while ($offset -lt $bytes.Length) {
    $tag = [BitConverter]::ToUInt32($bytes, $offset)
    $len = [BitConverter]::ToUInt32($bytes, $offset + 4)
    Write-Host ("Chunk #{0}: offset=0x{1:X8} tag=0x{2:X8} len={3} (0x{3:X})" -f $idx, $offset, $tag, $len)
    $offset += $len + 8
    $idx++
    if ($len -eq 0 -or $idx -gt 50) { break }
}
Write-Host "Total chunks found: $idx, final offset: 0x$($offset.ToString('X8'))"
