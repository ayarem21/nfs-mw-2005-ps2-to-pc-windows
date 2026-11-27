$stream = [System.IO.File]::OpenRead("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS\ZZDATA2.BIN")
$pos = [int64]0x000308D7 * 2048L
$stream.Seek($pos, [System.IO.SeekOrigin]::Begin)
$buf = New-Object byte[] 4096
$stream.Read($buf, 0, $buf.Length)
$stream.Close()

Write-Host ("Pos: 0x{0:X8}" -f $pos)
# Print chunks
$offset = 0
while ($offset -lt 4000) {
    $cid = [System.BitConverter]::ToUInt32($buf, $offset)
    $csize = [System.BitConverter]::ToUInt32($buf, $offset + 4)
    if ($cid -eq 0 -or $csize -eq 0) { break }
    
    # Check if there is an ASCII string in this chunk
    $str = ""
    for ($k = 8; $k -lt [Math]::Min(128, $csize + 8); $k++) {
        $b = $buf[$offset + $k]
        if ($b -ge 32 -and $b -le 126) { $str += [char]$b }
        elseif ($str.Length -ge 4) { break }
        else { $str = "" }
    }
    Write-Host ("Chunk at +0x{0:X4}: ID=0x{1:X8} Size=0x{2:X8} Str='{3}'" -f $offset, $cid, $csize, $str)
    $offset += 8 + $csize
}
