$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)

$startVa = 0x001E8500
$endVa = 0x001E8600
$fileBase = $startVa - 0x100000 + 0x1000

for ($va = $startVa; $va -lt $endVa; $va += 4) {
    $fo = $va - 0x100000 + 0x1000
    $w = [System.BitConverter]::ToUInt32($bytes, $fo)
    Write-Host ("0x{0:X8}: 0x{1:X8}" -f $va, $w)
}
