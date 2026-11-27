$bytes = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS\ZDIR.BIN")
$off = 0x2748
for ($i = $off; $i -lt $off + 24; $i += 4) {
    Write-Host ("[0x{0:X4}] 0x{1:X8}" -f $i, [System.BitConverter]::ToUInt32($bytes, $i))
}
