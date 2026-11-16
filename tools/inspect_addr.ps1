$elf = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elf)
$off = 0x00572584 - 0x00100000 + 0x1000
for ($i = 0; $i -lt 32; $i += 4) {
    $val = [BitConverter]::ToUInt32($bytes, $off + $i)
    Write-Host ("0x{0:X8}: 0x{1:X8}" -f (0x00572584 + $i), $val)
}
