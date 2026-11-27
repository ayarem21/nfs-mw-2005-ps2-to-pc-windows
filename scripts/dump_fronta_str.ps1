$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)
$start = 0x003EF800
$len = 0x200
for ($i = 0; $i -lt $len; $i += 16) {
    $hex = ""
    $asc = ""
    for ($j = 0; $j -lt 16; $j++) {
        $b = $bytes[$start + $i + $j]
        $hex += ("{0:X2} " -f $b)
        if ($b -ge 32 -and $b -le 126) { $asc += [char]$b } else { $asc += "." }
    }
    Write-Host ("0x{0:X8}: {1,-48} {2}" -f ($start + $i - 0x1000 + 0x100000), $hex, $asc)
}
